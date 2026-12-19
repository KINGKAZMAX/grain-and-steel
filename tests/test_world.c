// Visual & performance test for Step 2: Nature, Transition, and City world renderer.
#include "../src/engine/core.h"
#include "../src/engine/jobs.h"
#include "../src/engine/post.h"
#include "../src/world/world.h"
#include <sys/time.h>

static double now_ms(void) {
  struct timeval tv; gettimeofday(&tv, NULL);
  return tv.tv_sec * 1000.0 + tv.tv_usec * 0.001;
}

static void render_scene(MapId map, TimeOfDay tod, float cx, float cy, const char *path, int addJet) {
  curMap = map;
  core_set_tod(tod);
  world_clear_grids();
  camX = floorf(cx - W * 0.5f); camY = floorf(cy * SY - H * 0.5f);
  camXi = (int)camX; camYi = (int)camY;
  // Simulate 90 frames of wind + jet downwash + water ripples
  for (frameN = 0; frameN < 90; frameN++) {
    simT = frameN * DT;
    nsrc = npush = nlights = 0;
    if (addJet && frameN > 20) {
      add_jet(cx - 28.0f, cy + 12.0f, 28.0f, 190.0f, 0.55f);
      add_jet(cx + 28.0f, cy + 12.0f, 28.0f, 190.0f, -0.55f);
    }
    field_update(simT);
  }
  if (map == MAP_HARVEST) {
    stamp(burn, cx + 65.0f, cy - 10.0f, 18.0f, 0.9f, 0);
    stamp(heat, cx + 65.0f, cy - 10.0f, 14.0f, 0.8f, 0);
    stamp(blood, cx - 55.0f, cy + 35.0f, 12.0f, 0.9f, 0);
  }
  if (map == MAP_CROSSING) {
    stamp_ripple(cx - 40.0f, crossing_river_y(cx - 40.0f), 26.0f, 1.8f);
    for (int k = 0; k < 18; k++) { simT += DT; field_update(simT); }
  }
  double t0 = now_ms();
  int iters = 30;
  for (int i = 0; i < iters; i++) {
    simT += DT;
    nsrc = npush = nlights = 0;
    if (addJet) {
      add_jet(cx - 28.0f, cy + 12.0f, 28.0f, 190.0f, 0.55f);
      add_jet(cx + 28.0f, cy + 12.0f, 28.0f, 190.0f, -0.55f);
    }
    if (tod != TOD_DAY) {
      add_light(v3(cx, cy - 20.0f, 26.0f), 1.8f, 1.2f, 0.5f, 110.0f);
      add_light(v3(cx + 90.0f, cy + 20.0f, 22.0f), 0.3f, 1.4f, 1.8f, 95.0f);
    }
    field_update(simT);
    sm_clear();
    draw_ground(simT);
    draw_fields(simT);
    post_finish();
  }
  double ms = (now_ms() - t0) / iters;
  printf("map=%d tod=%d avg_frame=%.2f ms (%.1f FPS)\n", (int)map, (int)tod, ms, 1000.0 / ms);
  write_ppm(path);
}

int main(void) {
  core_init_luts();
  field_init();
  jobs_init(0);
  printf("Workers active: %d\n", g_jobs.num_workers);
  render_scene(MAP_HARVEST,  TOD_DAY,   1220.0f, 710.0f, "captures/w_harvest.ppm", 1);
  render_scene(MAP_CROSSING, TOD_DUSK,   980.0f, 750.0f, "captures/w_crossing.ppm", 1);
  render_scene(MAP_SKYLINE,  TOD_NIGHT, 1024.0f, 750.0f, "captures/w_skyline.ppm", 0);
  jobs_shutdown();
  return 0;
}
