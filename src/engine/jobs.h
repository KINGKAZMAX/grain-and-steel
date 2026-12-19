// Lightweight persistent pthread worker pool for parallel software rasterization.
// Under Emscripten/WASM, compiles to zero-overhead inline execution (no SharedArrayBuffer required!).
#ifndef ENGINE_JOBS_H
#define ENGINE_JOBS_H

typedef void (*JobRangeFn)(int start, int end, int worker_id, void *ctx);

#ifdef __EMSCRIPTEN__

typedef struct { int num_workers; } JobSystem;
static JobSystem g_jobs = {1};
static inline void jobs_init(int requested_workers) { (void)requested_workers; g_jobs.num_workers = 1; }
static inline void jobs_shutdown(void) {}
static inline void jobs_parallel_for(int count, JobRangeFn fn, void *ctx) {
  if (count > 0 && fn) fn(0, count, 0, ctx);
}

#else

#include <pthread.h>
#include <unistd.h>

#define MAX_WORKERS 8

typedef struct {
  pthread_t threads[MAX_WORKERS];
  int num_workers;         // total execution lanes including main thread
  int initialized;

  pthread_mutex_t mtx;
  pthread_cond_t cv_start;
  pthread_cond_t cv_done;

  int shutdown;
  uint64_t generation;
  int active_workers;

  JobRangeFn fn;
  void *ctx;
  int total_items;
} JobSystem;

static JobSystem g_jobs;

static void *job_worker_main(void *arg) {
  int wid = (int)(intptr_t)arg;
  uint64_t seen_gen = 0;
  for (;;) {
    pthread_mutex_lock(&g_jobs.mtx);
    while (!g_jobs.shutdown && g_jobs.generation == seen_gen) {
      pthread_cond_wait(&g_jobs.cv_start, &g_jobs.mtx);
    }
    if (g_jobs.shutdown) {
      pthread_mutex_unlock(&g_jobs.mtx);
      return NULL;
    }
    seen_gen = g_jobs.generation;
    JobRangeFn fn = g_jobs.fn;
    void *ctx = g_jobs.ctx;
    int total = g_jobs.total_items;
    int nw = g_jobs.num_workers;
    pthread_mutex_unlock(&g_jobs.mtx);

    int start = (wid * total) / nw;
    int end = ((wid + 1) * total) / nw;
    if (start < end && fn) fn(start, end, wid, ctx);

    pthread_mutex_lock(&g_jobs.mtx);
    g_jobs.active_workers--;
    if (g_jobs.active_workers == 0) {
      pthread_cond_signal(&g_jobs.cv_done);
    }
    pthread_mutex_unlock(&g_jobs.mtx);
  }
}

static void jobs_init(int requested_workers) {
  if (g_jobs.initialized) return;
  long ncpu = sysconf(_SC_NPROCESSORS_ONLN);
  int nw = requested_workers > 0 ? requested_workers : (int)ncpu;
  if (nw < 1) nw = 1;
  if (nw > MAX_WORKERS) nw = MAX_WORKERS;
  g_jobs.num_workers = nw;
  g_jobs.shutdown = 0;
  g_jobs.generation = 0;
  g_jobs.active_workers = 0;
  pthread_mutex_init(&g_jobs.mtx, NULL);
  pthread_cond_init(&g_jobs.cv_start, NULL);
  pthread_cond_init(&g_jobs.cv_done, NULL);
  // Worker 0 runs on the calling main thread; spawn 1..nw-1
  for (int i = 1; i < nw; i++) {
    pthread_create(&g_jobs.threads[i], NULL, job_worker_main, (void *)(intptr_t)i);
  }
  g_jobs.initialized = 1;
}

static void jobs_shutdown(void) {
  if (!g_jobs.initialized) return;
  pthread_mutex_lock(&g_jobs.mtx);
  g_jobs.shutdown = 1;
  pthread_cond_broadcast(&g_jobs.cv_start);
  pthread_mutex_unlock(&g_jobs.mtx);
  for (int i = 1; i < g_jobs.num_workers; i++) {
    pthread_join(g_jobs.threads[i], NULL);
  }
  pthread_mutex_destroy(&g_jobs.mtx);
  pthread_cond_destroy(&g_jobs.cv_start);
  pthread_cond_destroy(&g_jobs.cv_done);
  g_jobs.initialized = 0;
}

static void jobs_parallel_for(int count, JobRangeFn fn, void *ctx) {
  if (count <= 0) return;
  if (!g_jobs.initialized || g_jobs.num_workers <= 1 || count < 4) {
    fn(0, count, 0, ctx);
    return;
  }
  pthread_mutex_lock(&g_jobs.mtx);
  g_jobs.fn = fn;
  g_jobs.ctx = ctx;
  g_jobs.total_items = count;
  g_jobs.active_workers = g_jobs.num_workers - 1;
  g_jobs.generation++;
  pthread_cond_broadcast(&g_jobs.cv_start);
  pthread_mutex_unlock(&g_jobs.mtx);

  // Main thread executes slice 0
  int end0 = count / g_jobs.num_workers;
  if (end0 > 0) fn(0, end0, 0, ctx);

  pthread_mutex_lock(&g_jobs.mtx);
  while (g_jobs.active_workers > 0) {
    pthread_cond_wait(&g_jobs.cv_done, &g_jobs.mtx);
  }
  pthread_mutex_unlock(&g_jobs.mtx);
}

#endif // __EMSCRIPTEN__

#endif // ENGINE_JOBS_H
