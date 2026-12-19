// 100% Real-Time Procedural C DSP Audio Synthesizer (48 kHz Stereo Float32, zero audio samples).
// Synthesizes wind/wheat rustle, urban wind-tunnel, fire crackle, live thruster roar & turbine whine,
// modal mech footsteps, autocannon/railgun/pulse/rifle/missile/explosions/collapses, and adaptive synth score!
#ifndef AUDIO_SYNTH_H
#define AUDIO_SYNTH_H

#include <math.h>
#include <stdint.h>
#include <string.h>
#ifndef __EMSCRIPTEN__
#include <pthread.h>
#endif

static int g_audio_sr = 48000;
static float g_audio_inv_sr = 1.0f / 48000.0f;
#define AUDIO_SR g_audio_sr
#define AUDIO_INV_SR g_audio_inv_sr
#define AUDIO_MAX_VOICES 64
#define AUDIO_CMD_CAP 128

#ifndef PI
#define PI 3.14159265f
#endif
#ifndef TAU
#define TAU 6.2831853f
#endif

typedef enum {
  SFX_NONE = 0,
  SFX_CANNON,
  SFX_RAILGUN,
  SFX_PULSE,
  SFX_RIFLE,
  SFX_PING,
  SFX_RPG,
  SFX_MISSILE,
  SFX_AIRBURST,
  SFX_EXPLOSION,
  SFX_COLLAPSE,
  SFX_LAND_STOMP,
  SFX_FOOTSTEP_DIRT,
  SFX_FOOTSTEP_CONC,
  SFX_FOOTSTEP_WATER,
  SFX_POWERUP,
  SFX_DASH,
  SFX_KILL,
  SFX_UI_CLICK,
  SFX_UI_LOCK,
  SFX_VICTORY,
  SFX_PLASMA_LANCE,
  SFX_FLAK,
  SFX_AEGIS,
  SFX_THUNDER,
  SFX_HORN,
  SFX_TRANSFORM
} SfxKind;

typedef enum {
  BGM_EASTERN = 0, // D Minor Pentatonic (Eastern Commonwealth Wheat Frontier)
  BGM_NORDIC  = 1, // A Aeolian Industrial March (Nordic Iron Bridge)
  BGM_PACIFIC = 2, // D Dorian Dark Synthwave (Neo-Pacific Metroplex)
  BGM_DESERT  = 3, // E Phrygian Dominant (Sunsea Desert Oasis)
  BGM_FOUNDRY = 4, // C Harmonic Minor Dieselpunk Anthem (Red Foundry Winter)
  BGM_BOSS    = 5, // 138 BPM Overdrive Boss Theme!
  BGM_COUNT   = 6
} BgmTheme;

// Direct Form 2 Transposed Biquad Filter
typedef struct {
  float b0, b1, b2, a1, a2;
  float z1, z2;
} Biquad;

static inline void bq_reset(Biquad *q) { q->z1 = q->z2 = 0.0f; }

static void bq_set_lp(Biquad *q, float fc, float Q) {
  fc = fc < 20.0f ? 20.0f : fc > AUDIO_SR * 0.45f ? AUDIO_SR * 0.45f : fc;
  float w = TAU * fc * AUDIO_INV_SR;
  float cw = cosf(w), sw = sinf(w), alpha = sw / (2.0f * Q);
  float a0 = 1.0f + alpha;
  q->b0 = (1.0f - cw) * 0.5f / a0;
  q->b1 = (1.0f - cw) / a0;
  q->b2 = q->b0;
  q->a1 = -2.0f * cw / a0;
  q->a2 = (1.0f - alpha) / a0;
}
static void bq_set_hp(Biquad *q, float fc, float Q) {
  fc = fc < 20.0f ? 20.0f : fc > AUDIO_SR * 0.45f ? AUDIO_SR * 0.45f : fc;
  float w = TAU * fc * AUDIO_INV_SR;
  float cw = cosf(w), sw = sinf(w), alpha = sw / (2.0f * Q);
  float a0 = 1.0f + alpha;
  q->b0 = (1.0f + cw) * 0.5f / a0;
  q->b1 = -(1.0f + cw) / a0;
  q->b2 = q->b0;
  q->a1 = -2.0f * cw / a0;
  q->a2 = (1.0f - alpha) / a0;
}
static void bq_set_bp(Biquad *q, float fc, float Q) {
  fc = fc < 25.0f ? 25.0f : fc > AUDIO_SR * 0.45f ? AUDIO_SR * 0.45f : fc;
  float w = TAU * fc * AUDIO_INV_SR;
  float cw = cosf(w), sw = sinf(w), alpha = sw / (2.0f * Q);
  float a0 = 1.0f + alpha;
  q->b0 = alpha / a0;
  q->b1 = 0.0f;
  q->b2 = -alpha / a0;
  q->a1 = -2.0f * cw / a0;
  q->a2 = (1.0f - alpha) / a0;
}
static inline float bq_step(Biquad *q, float x) {
  float y = q->b0 * x + q->z1;
  q->z1 = q->b1 * x - q->a1 * y + q->z2;
  q->z2 = q->b2 * x - q->a2 * y;
  if (fabsf(q->z1) < 1e-20f) q->z1 = 0.0f;
  if (fabsf(q->z2) < 1e-20f) q->z2 = 0.0f;
  return y;
}

typedef struct {
  SfxKind kind;
  float age, dur;
  float gain, panL, panR;
  float phase, phase2, f0, f1;
  float seed;
  Biquad flt1, flt2;
} Voice;

typedef struct {
  SfxKind kind;
  float gain, pan, pitch;
} SfxCmd;

typedef struct {
#ifndef __EMSCRIPTEN__
  pthread_mutex_t mtx;
#endif
  SfxCmd cmds[AUDIO_CMD_CAP];
  int cmdHead, cmdTail;

  Voice voices[AUDIO_MAX_VOICES];
  uint32_t rng;

  // Live continuous game parameters (smoothed in audio thread)
  float targetThruster, thruster;
  float targetWind, wind;
  float targetUrban, urban;
  float targetFire, fire;
  float targetCombat, combat;
  float targetRain, rain;
  float targetBlizzard, blizzard;
  float masterVol;
  int musicEnabled;
  int muted;

  // Continuous bed filter states (L/R stereo)
  Biquad windMid[2], windHi[2], windLfo[2], urbanHum[2];
  Biquad rainMid[2], rainHi[2], blizzWhistle[2];
  Biquad thrLow[2], thrMid[2], thrHi[2];
  float brown[2];
  float turbPhase;
  Biquad fireHi, fireLow;
  float fireImpEnv;

  // Adaptive procedural multi-nation synth music state
  BgmTheme bgmTheme;
  double musicSample;
  float bassPhase, leadPhase, arpPhase, padPhase[3];
  float leadFreq, leadTargetFreq, leadEnv, arpFreq, arpEnv;
  Biquad bassFlt, leadFlt, hatFlt, snareFlt;
  float kickEnv, kickPhase, snareEnv, hatEnv;
  int lastStep;
  // Compact stereo ping-pong delay line (~0.27s @ 48kHz) for lush melodic cinema depth
  #define BGM_DELAY_LEN 13107
  float dlyL[BGM_DELAY_LEN], dlyR[BGM_DELAY_LEN];
  int dlyIdx;
} SynthEngine;

static SynthEngine g_synth;

static inline float synth_noise(void) {
  g_synth.rng = g_synth.rng * 1664525u + 1013904223u;
  return ((int32_t)g_synth.rng) * (1.0f / 2147483648.0f);
}
static inline float synth_rand01(void) {
  g_synth.rng = g_synth.rng * 1664525u + 1013904223u;
  return (g_synth.rng >> 8) * (1.0f / 16777216.0f);
}

static void synth_init_sr(int sr) {
  if (sr < 22050 || sr > 96000) sr = 48000;
  g_audio_sr = sr;
  g_audio_inv_sr = 1.0f / (float)sr;
  memset(&g_synth, 0, sizeof g_synth);
#ifndef __EMSCRIPTEN__
  pthread_mutex_init(&g_synth.mtx, NULL);
#endif
  g_synth.rng = 0x51A7F319u;
  g_synth.masterVol = 0.85f;
  g_synth.musicEnabled = 1;
  g_synth.targetWind = 0.85f;

  for (int ch = 0; ch < 2; ch++) {
    bq_set_bp(&g_synth.windMid[ch], 460.0f + ch * 35.0f, 0.85f);
    bq_set_bp(&g_synth.windHi[ch],  5200.0f + ch * 280.0f, 1.1f);
    bq_set_lp(&g_synth.windLfo[ch], 0.45f, 0.707f);
    bq_set_bp(&g_synth.urbanHum[ch], 135.0f + ch * 14.0f, 1.4f);
    bq_set_bp(&g_synth.rainMid[ch], 1150.0f + ch * 110.0f, 0.75f);
    bq_set_hp(&g_synth.rainHi[ch],  4200.0f + ch * 240.0f, 0.707f);
    bq_set_bp(&g_synth.blizzWhistle[ch], 740.0f + ch * 65.0f, 3.8f);

    bq_set_bp(&g_synth.thrLow[ch],  140.0f, 0.75f);
    bq_set_bp(&g_synth.thrMid[ch],  950.0f, 0.75f);
    bq_set_bp(&g_synth.thrHi[ch],  4600.0f, 0.90f);
  }
  bq_set_bp(&g_synth.fireHi, 3400.0f, 1.2f);
  bq_set_bp(&g_synth.fireLow, 260.0f, 0.9f);
  bq_set_lp(&g_synth.bassFlt, 420.0f, 2.2f);
  bq_set_lp(&g_synth.leadFlt, 2400.0f, 1.5f);
  bq_set_hp(&g_synth.hatFlt, 6800.0f, 0.9f);
  bq_set_bp(&g_synth.snareFlt, 1800.0f, 0.85f);
  g_synth.lastStep = -1;
}

static void synth_set_bgm_theme(BgmTheme theme) {
  if (theme >= 0 && theme < BGM_COUNT) g_synth.bgmTheme = theme;
}

static void synth_init(void) { synth_init_sr(48000); }

static void synth_shutdown(void) {
#ifndef __EMSCRIPTEN__
  pthread_mutex_destroy(&g_synth.mtx);
#endif
}

static void synth_set_env(float thruster, float wind, float urban, float fire, float combat) {
  g_synth.targetThruster = thruster;
  g_synth.targetWind     = wind;
  g_synth.targetUrban    = urban;
  g_synth.targetFire     = fire;
  g_synth.targetCombat   = combat;
}
static void synth_set_weather(float rainAmt, float blizzardAmt) {
  g_synth.targetRain     = rainAmt;
  g_synth.targetBlizzard = blizzardAmt;
}

// Called from game thread (world pan & distance attenuation computed by caller)
static void synth_play(SfxKind kind, float gain, float pan, float pitch) {
  if (kind == SFX_NONE || gain <= 0.002f) return;
  if (pan < -1.0f) pan = -1.0f; if (pan > 1.0f) pan = 1.0f;
#ifndef __EMSCRIPTEN__
  pthread_mutex_lock(&g_synth.mtx);
#endif
  int next = (g_synth.cmdHead + 1) % AUDIO_CMD_CAP;
  if (next != g_synth.cmdTail) {
    g_synth.cmds[g_synth.cmdHead].kind  = kind;
    g_synth.cmds[g_synth.cmdHead].gain  = gain;
    g_synth.cmds[g_synth.cmdHead].pan   = pan;
    g_synth.cmds[g_synth.cmdHead].pitch = pitch > 0.1f ? pitch : 1.0f;
    g_synth.cmdHead = next;
  }
#ifndef __EMSCRIPTEN__
  pthread_mutex_unlock(&g_synth.mtx);
#endif
}

static void synth_spawn_voice(const SfxCmd *cmd) {
  int slot = -1;
  float maxAge = -1.0f;
  for (int i = 0; i < AUDIO_MAX_VOICES; i++) {
    if (g_synth.voices[i].kind == SFX_NONE) { slot = i; break; }
    float prog = g_synth.voices[i].age / (g_synth.voices[i].dur + 1e-4f);
    if (prog > maxAge) { maxAge = prog; slot = i; }
  }
  Voice *v = &g_synth.voices[slot];
  memset(v, 0, sizeof *v);
  v->kind = cmd->kind;
  v->gain = cmd->gain;
  v->panL = sqrtf(0.5f * (1.0f - cmd->pan));
  v->panR = sqrtf(0.5f * (1.0f + cmd->pan));
  v->seed = synth_rand01();
  float pm = cmd->pitch * (0.94f + 0.12f * v->seed);

  switch (cmd->kind) {
    case SFX_CANNON:
      v->dur = 0.28f; v->f0 = 108.0f * pm; v->f1 = 40.0f * pm;
      bq_set_bp(&v->flt1, 900.0f, 0.7f); bq_set_hp(&v->flt2, 3000.0f, 0.8f);
      break;
    case SFX_RAILGUN:
      v->dur = 0.65f; v->f0 = 2600.0f * pm; v->f1 = 180.0f * pm;
      bq_set_lp(&v->flt1, 1400.0f, 1.8f); bq_set_bp(&v->flt2, 650.0f, 2.2f);
      break;
    case SFX_PULSE:
      v->dur = 0.14f; v->f0 = 720.0f * pm; v->f1 = 140.0f * pm;
      bq_set_bp(&v->flt1, 2400.0f, 1.3f);
      break;
    case SFX_RIFLE:
      v->dur = 0.15f; v->f0 = 220.0f * pm; v->f1 = 110.0f * pm;
      bq_set_bp(&v->flt1, 1900.0f, 0.9f);
      break;
    case SFX_PING:
      v->dur = 0.13f; v->f0 = (2200.0f + 2800.0f * v->seed) * pm; v->f1 = v->f0;
      bq_set_hp(&v->flt1, 4800.0f, 0.9f);
      break;
    case SFX_RPG:
      v->dur = 0.75f; v->f0 = 450.0f * pm; v->f1 = 2400.0f * pm;
      bq_set_bp(&v->flt1, 520.0f, 1.4f); bq_set_bp(&v->flt2, 2200.0f, 1.4f);
      break;
    case SFX_MISSILE:
      v->dur = 0.85f; v->f0 = 600.0f * pm; v->f1 = 2900.0f * pm;
      bq_set_bp(&v->flt1, 680.0f, 1.3f); bq_set_bp(&v->flt2, 2700.0f, 1.4f);
      break;
    case SFX_AIRBURST:
      v->dur = 1.45f; v->f0 = 84.0f; v->f1 = 30.0f;
      bq_set_lp(&v->flt1, 1200.0f, 0.7f); bq_set_lp(&v->flt2, 280.0f, 0.7f);
      break;
    case SFX_EXPLOSION:
      v->dur = 2.40f; v->f0 = 68.0f; v->f1 = 24.0f;
      bq_set_lp(&v->flt1, 1050.0f, 0.7f); bq_set_lp(&v->flt2, 240.0f, 0.75f);
      break;
    case SFX_COLLAPSE:
      v->dur = 2.90f; v->f0 = 56.0f; v->f1 = 20.0f;
      bq_set_lp(&v->flt1, 680.0f, 0.65f); bq_set_bp(&v->flt2, 1600.0f, 0.9f);
      break;
    case SFX_LAND_STOMP:
      v->dur = 1.95f; v->f0 = 64.0f; v->f1 = 23.0f;
      bq_set_lp(&v->flt1, 1300.0f, 0.7f); bq_set_lp(&v->flt2, 230.0f, 0.7f);
      break;
    case SFX_FOOTSTEP_DIRT:
      v->dur = 0.24f; v->f0 = 72.0f * pm; v->f1 = 28.0f * pm;
      bq_set_bp(&v->flt1, 420.0f, 0.9f); bq_set_bp(&v->flt2, 1800.0f, 1.1f);
      break;
    case SFX_FOOTSTEP_CONC:
      v->dur = 0.26f; v->f0 = 86.0f * pm; v->f1 = 34.0f * pm;
      bq_set_bp(&v->flt1, 640.0f, 1.3f); bq_set_bp(&v->flt2, 2600.0f, 1.5f);
      break;
    case SFX_FOOTSTEP_WATER:
      v->dur = 0.34f; v->f0 = 68.0f * pm; v->f1 = 30.0f * pm;
      bq_set_bp(&v->flt1, 1250.0f, 0.9f); bq_set_hp(&v->flt2, 2800.0f, 0.8f);
      break;
    case SFX_POWERUP:
      v->dur = 0.85f; v->f0 = 110.0f; v->f1 = 960.0f;
      bq_set_bp(&v->flt1, 800.0f, 1.2f);
      break;
    case SFX_DASH:
      v->dur = 0.42f; v->f0 = 180.0f; v->f1 = 42.0f;
      bq_set_bp(&v->flt1, 680.0f, 0.85f); bq_set_bp(&v->flt2, 2400.0f, 1.0f);
      break;
    case SFX_KILL:
      v->dur = 0.14f; v->f0 = 140.0f; v->f1 = 55.0f;
      bq_set_lp(&v->flt1, 520.0f, 0.8f);
      break;
    case SFX_UI_CLICK:
      v->dur = 0.06f; v->f0 = 880.0f * pm; v->f1 = 1320.0f * pm;
      break;
    case SFX_UI_LOCK:
      v->dur = 0.12f; v->f0 = 1175.0f; v->f1 = 1760.0f;
      break;
    case SFX_VICTORY:
      v->dur = 1.60f; v->f0 = 293.66f; v->f1 = 587.33f;
      break;
    case SFX_PLASMA_LANCE:
      v->dur = 0.72f; v->f0 = 1850.0f * pm; v->f1 = 160.0f * pm;
      bq_set_bp(&v->flt1, 1400.0f, 2.4f); bq_set_lp(&v->flt2, 480.0f, 1.2f);
      break;
    case SFX_FLAK:
      v->dur = 0.36f; v->f0 = 145.0f * pm; v->f1 = 36.0f * pm;
      bq_set_bp(&v->flt1, 720.0f, 0.65f); bq_set_hp(&v->flt2, 2400.0f, 0.8f);
      break;
    case SFX_AEGIS:
      v->dur = 0.85f; v->f0 = 220.0f; v->f1 = 880.0f;
      bq_set_bp(&v->flt1, 950.0f, 2.8f);
      break;
    case SFX_THUNDER:
      v->dur = 2.85f; v->f0 = 76.0f * pm; v->f1 = 26.0f * pm;
      bq_set_lp(&v->flt1, 310.0f, 0.7f); bq_set_bp(&v->flt2, 1950.0f, 0.85f);
      break;
    case SFX_HORN:
      v->dur = 0.28f; v->f0 = 392.0f * pm; v->f1 = 493.88f * pm;
      bq_set_lp(&v->flt1, 1450.0f, 0.9f);
      break;
    case SFX_TRANSFORM:
      v->dur = 0.56f; v->f0 = 180.0f * pm; v->f1 = 640.0f * pm;
      bq_set_bp(&v->flt1, 920.0f, 2.2f); bq_set_bp(&v->flt2, 2400.0f, 1.6f);
      break;
    default: v->kind = SFX_NONE; break;
  }
}

static inline float voice_eval(Voice *v) {
  float t = v->age;
  float k = t / v->dur;
  float atk = t < 0.002f ? (t * 500.0f) : 1.0f;
  float n = synth_noise();
  float out = 0.0f;

  switch (v->kind) {
    case SFX_CANNON: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float body = sinf(v->phase) * expf(-t / 0.085f) * 1.45f;
      float crack = bq_step(&v->flt1, n) * expf(-t / 0.045f) * 1.35f;
      float snap = bq_step(&v->flt2, n) * expf(-t / 0.012f) * 0.65f;
      out = (body + crack + snap) * atk * 0.42f;
    } break;
    case SFX_RAILGUN: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      v->phase2 += TAU * (160.0f * powf(0.22f, k)) * AUDIO_INV_SR;
      float zap = (sinf(v->phase) + 0.45f * sinf(v->phase * 1.5f)) * expf(-t / 0.16f) * 0.7f;
      float sub = sinf(v->phase2) * expf(-t / 0.24f) * 1.6f;
      float blast = bq_step(&v->flt1, n) * expf(-t / 0.18f) * 1.5f;
      out = (zap + sub + blast) * atk * 0.48f;
    } break;
    case SFX_PULSE: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float sq = sinf(v->phase) > 0 ? 0.55f : -0.55f;
      out = (sinf(v->phase) * 0.8f + sq * 0.35f + bq_step(&v->flt1, n) * 0.7f) * expf(-t / 0.038f) * atk * 0.34f;
    } break;
    case SFX_RIFLE: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      out = (bq_step(&v->flt1, n) * expf(-t / 0.022f) * 1.3f + sinf(v->phase) * expf(-t / 0.020f) * 0.6f) * atk * 0.22f;
    } break;
    case SFX_PING: {
      v->phase += TAU * v->f0 * AUDIO_INV_SR;
      float ring = (sinf(v->phase) + 0.5f * sinf(v->phase * 1.52f)) * expf(-t / 0.022f);
      float tick = bq_step(&v->flt1, n) * expf(-t / 0.005f) * 0.8f;
      out = (ring + tick) * 0.14f;
    } break;
    case SFX_RPG: case SFX_MISSILE: {
      float a = bq_step(&v->flt1, n), b = bq_step(&v->flt2, n);
      float env = (t < 0.02f ? t * 50.0f : 1.0f) * expf(-t / (v->dur * 0.45f));
      out = (a * (1.0f - k) + b * k) * env * 0.85f;
    } break;
    case SFX_AIRBURST: case SFX_EXPLOSION: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float sub = sinf(v->phase) * expf(-t / 0.48f) * 1.6f;
      float mid = bq_step(&v->flt1, n) * expf(-t / 0.22f) * 1.5f;
      float low = bq_step(&v->flt2, n) * expf(-t / 0.85f) * 1.8f;
      float crk = (t > 0.04f && synth_rand01() < 0.003f) ? (synth_noise() * 1.6f * expf(-t / 0.7f)) : 0.0f;
      out = (sub + mid + low + crk) * atk * (v->kind == SFX_AIRBURST ? 0.38f : 0.52f);
    } break;
    case SFX_COLLAPSE: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float rum = bq_step(&v->flt1, n) * (0.4f + 0.6f * sinf(t * 9.0f)) * expf(-t / 1.35f) * 2.1f;
      float sub = sinf(v->phase) * expf(-t / 0.9f) * 1.4f;
      float deb = bq_step(&v->flt2, (synth_rand01() < 0.015f ? n * 3.5f : n * 0.2f)) * expf(-t / 1.1f);
      out = (rum + sub + deb) * atk * 0.50f;
    } break;
    case SFX_LAND_STOMP: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float sub = sinf(v->phase) * expf(-t / 0.45f) * 1.8f;
      float n1 = bq_step(&v->flt1, n) * expf(-t / 0.16f) * 1.4f;
      float n2 = bq_step(&v->flt2, n) * expf(-t / 0.68f) * 1.3f;
      // 5-mode metallic mech chassis resonance
      float m = (sinf(TAU * 196.0f * t) * 1.0f + sinf(TAU * 311.0f * t) * 0.7f +
                 sinf(TAU * 523.0f * t) * 0.5f + sinf(TAU * 797.0f * t) * 0.35f) * expf(-t / 0.20f) * 0.26f;
      out = (sub + n1 + n2 + m) * atk * 0.52f;
    } break;
    case SFX_FOOTSTEP_DIRT: case SFX_FOOTSTEP_CONC: case SFX_FOOTSTEP_WATER: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float thud = sinf(v->phase) * expf(-t / 0.065f) * 1.15f;
      float c1 = bq_step(&v->flt1, n) * expf(-t / (v->kind == SFX_FOOTSTEP_WATER ? 0.11f : 0.055f));
      float c2 = bq_step(&v->flt2, n) * expf(-t / (v->kind == SFX_FOOTSTEP_WATER ? 0.16f : 0.032f));
      float metal = (sinf(TAU * 240.0f * t) + 0.5f * sinf(TAU * 412.0f * t)) * expf(-t / 0.05f) * 0.18f;
      float scale = v->kind == SFX_FOOTSTEP_CONC ? 0.34f : (v->kind == SFX_FOOTSTEP_WATER ? 0.38f : 0.28f);
      out = (thud + c1 * 1.1f + c2 * 0.65f + metal) * atk * scale;
    } break;
    case SFX_POWERUP: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float e = (t < 0.04f ? t * 25.0f : 1.0f) * expf(-t / 0.42f);
      out = (sinf(v->phase) + 0.4f * sinf(v->phase * 2.0f) + bq_step(&v->flt1, n) * 0.25f) * e * 0.22f;
    } break;
    case SFX_DASH: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float e = (t < 0.015f ? t * 66.0f : 1.0f) * expf(-t / 0.16f);
      out = (sinf(v->phase) * 0.9f + bq_step(&v->flt1, n) * 1.3f + bq_step(&v->flt2, n) * 0.7f) * e * 0.36f;
    } break;
    case SFX_KILL: {
      out = bq_step(&v->flt1, n) * expf(-t / 0.035f) * 0.24f;
    } break;
    case SFX_UI_CLICK: {
      float f = t < 0.025f ? v->f0 : v->f1;
      v->phase += TAU * f * AUDIO_INV_SR;
      out = sinf(v->phase) * expf(-t / 0.025f) * 0.16f;
    } break;
    case SFX_UI_LOCK: {
      float f = t < 0.055f ? v->f0 : v->f1;
      v->phase += TAU * f * AUDIO_INV_SR;
      out = (sinf(v->phase) + 0.3f * sinf(v->phase * 2.0f)) * expf(-t / 0.05f) * 0.18f;
    } break;
    case SFX_VICTORY: {
      static const float notes[4] = {293.66f, 349.23f, 440.00f, 587.33f};
      int ni = (int)(t / 0.18f); if (ni > 3) ni = 3;
      v->phase += TAU * notes[ni] * AUDIO_INV_SR;
      v->phase2 += TAU * (notes[ni] * 1.5f) * AUDIO_INV_SR;
      float e = expf(-fmodf(t, 0.18f) / 0.25f) * (1.0f - k * 0.5f);
      out = (sinf(v->phase) * 0.7f + sinf(v->phase2) * 0.35f) * e * 0.25f;
    } break;
    case SFX_PLASMA_LANCE: {
      float f = v->f0 * powf(v->f1 / v->f0, k * 0.85f);
      v->phase += TAU * f * AUDIO_INV_SR;
      v->phase2 += TAU * (f * 0.502f) * AUDIO_INV_SR;
      float sizzle = bq_step(&v->flt1, n) * expf(-t / 0.24f) * 1.6f;
      float burn = bq_step(&v->flt2, n) * expf(-t / 0.36f) * 1.4f;
      float core = (sinf(v->phase) + 0.6f * sinf(v->phase2)) * expf(-t / 0.22f) * 0.9f;
      out = (core + sizzle + burn) * atk * 0.48f;
    } break;
    case SFX_FLAK: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float punch = sinf(v->phase) * expf(-t / 0.11f) * 1.7f;
      float boom = bq_step(&v->flt1, n) * expf(-t / 0.085f) * 1.8f;
      float pellets = bq_step(&v->flt2, n) * expf(-t / 0.045f) * 1.1f;
      out = (punch + boom + pellets) * atk * 0.46f;
    } break;
    case SFX_AEGIS: {
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      v->phase2 += TAU * (f * 1.5f) * AUDIO_INV_SR;
      float shimmer = (sinf(v->phase) + 0.5f * sinf(v->phase2) + 0.3f * bq_step(&v->flt1, n));
      out = shimmer * expf(-t / 0.38f) * atk * 0.32f;
    } break;
    case SFX_THUNDER: {
      // Sharp electric lightning crack + deep rolling sub-bass + dual canyon echoes!
      float f = v->f0 * powf(v->f1 / v->f0, k);
      v->phase += TAU * f * AUDIO_INV_SR;
      float crack = bq_step(&v->flt2, n) * expf(-t / 0.085f) * 1.65f;
      float rollMod = 0.55f + 0.45f * sinf(t * 7.5f + v->seed * 6.0f) * sinf(t * 2.9f);
      float echo1 = (t > 0.38f) ? expf(-(t - 0.38f) / 0.55f) * 0.65f : 0.0f;
      float echo2 = (t > 1.05f) ? expf(-(t - 1.05f) / 0.85f) * 0.48f : 0.0f;
      float rum = bq_step(&v->flt1, n) * (expf(-t / 1.15f) + echo1 + echo2) * rollMod * 2.4f;
      float sub = sinf(v->phase) * expf(-t / 0.72f) * 1.15f;
      out = (crack + rum + sub) * atk * 0.58f;
    } break;
    case SFX_HORN: {
      // Dual-tone civilian car/bus horn (G4 + B4 soft brass reed)
      v->phase += TAU * v->f0 * AUDIO_INV_SR;
      v->phase2 += TAU * v->f1 * AUDIO_INV_SR;
      float env = (t < 0.02f ? t * 50.0f : 1.0f) * (t > v->dur - 0.04f ? maxf(0.0f, (v->dur - t) * 25.0f) : 1.0f);
      float s1 = sinf(v->phase) + 0.35f * sinf(v->phase * 2.0f) + 0.18f * sinf(v->phase * 3.0f);
      float s2 = sinf(v->phase2) + 0.35f * sinf(v->phase2 * 2.0f) + 0.18f * sinf(v->phase2 * 3.0f);
      out = bq_step(&v->flt1, (s1 + s2) * 0.5f) * env * 0.22f;
    } break;
    case SFX_TRANSFORM: {
      // Classic 3-stage robotic servo-gear clunk + hydraulic latch transformation!
      int stg = (int)(k * 3.0f); if (stg > 2) stg = 2;
      float sf = (stg == 0 ? v->f0 : (stg == 1 ? (v->f0 + v->f1) * 0.55f : v->f1));
      float stepK = fmodf(k * 3.0f, 1.0f);
      float f = sf * (0.85f + 0.35f * stepK);
      v->phase += TAU * f * AUDIO_INV_SR;
      v->phase2 += TAU * (f * 1.498f) * AUDIO_INV_SR;
      float clunk = expf(-stepK / 0.16f) * (sinf(v->phase) * 0.8f + sinf(v->phase2) * 0.55f);
      float servo = bq_step(&v->flt1, sinf(v->phase * 2.0f) + n * 0.45f) * 0.65f;
      float hiss = bq_step(&v->flt2, n) * expf(-(1.0f - k) / 0.25f) * 0.35f;
      out = (clunk + servo + hiss) * (1.0f - k * 0.35f) * atk * 0.42f;
    } break;
    default: break;
  }
  return out;
}

static inline float midi_to_hz(int midi) {
  return 440.0f * powf(2.0f, (midi - 69) * (1.0f / 12.0f));
}

// 6-Nation + Boss Adaptive Procedural BGM Composer (Pentatonic, Aeolian, Dorian, Phrygian Dominant, Harmonic Minor, Boss Overdrive!)
static void synth_music_sample(float combat, float *oL, float *oR) {
  static const double bpms[BGM_COUNT] = {108.0, 114.0, 120.0, 116.0, 112.0, 138.0};
  // 16-step basslines (MIDI notes) for each nation + boss
  static const int bassSeq[BGM_COUNT][16] = {
    {38,38,45,38, 36,36,43,36, 34,34,41,34, 36,38,41,45}, // Eastern (D min pentatonic)
    {33,33,40,33, 29,29,36,29, 31,31,38,31, 28,28,35,40}, // Nordic (A Aeolian heavy march)
    {38,38,41,38, 36,36,38,40, 34,34,36,38, 36,41,40,36}, // Neo-Pacific (D Dorian synthwave)
    {40,40,41,40, 40,44,41,40, 38,38,40,41, 40,41,44,41}, // Sunsea Desert (E Phrygian Dominant!)
    {36,36,43,36, 44,44,43,39, 35,35,36,43, 39,38,36,35}, // Red Foundry (C Harmonic Minor anthem)
    {38,39,38,45, 38,39,44,45, 34,36,38,41, 44,43,41,39}  // Boss Overdrive (138 BPM!)
  };
  // 32-step iconic national lead melodies (0 = sustain/rest)
  static const int leadSeq[BGM_COUNT][32] = {
    // Eastern: sweeping heroic D pentatonic folk/erhu motif
    {62,0,65,67, 69,0,67,65, 62,0,60,0, 57,0,60,62,  65,0,67,69, 72,0,69,67, 65,67,62,0, 60,0,62,0},
    // Nordic: stoic cold A Aeolian horn anthem
    {57,0,0,64, 60,0,59,0, 57,0,60,62, 64,0,0,0,     65,0,64,62, 60,0,59,57, 62,0,60,59, 57,0,0,0},
    // Neo-Pacific: shimmering cyberpunk Dorian synthwave riff
    {62,65,69,0, 67,65,62,0, 60,62,67,0, 65,62,60,0, 58,62,65,0, 69,67,65,62, 64,67,72,0, 69,0,67,0},
    // Sunsea Desert: hypnotic E Phrygian Dominant (E F G# A B C D)
    {64,0,65,68, 69,0,68,65, 64,65,68,0, 65,64,62,0, 64,68,71,0, 72,71,68,65, 68,65,64,0, 62,0,64,0},
    // Red Foundry: grim powerful Slavic C Harmonic Minor march
    {60,0,63,67, 68,0,67,0, 63,0,62,60, 59,0,60,0,   67,0,68,71, 72,0,68,67, 63,65,62,0, 59,0,60,0},
    // Boss Overdrive: relentless double-time battle lead
    {62,63,62,69, 68,69,62,0, 65,67,69,70, 69,67,65,63, 62,69,74,0, 70,69,67,65, 68,67,65,63, 62,63,62,0}
  };
  static const int padChords[BGM_COUNT][4][3] = {
    {{50,57,62},{48,55,60},{46,53,58},{48,55,62}}, // Eastern open fifths
    {{45,52,57},{41,48,53},{43,50,55},{40,47,52}}, // Nordic power chords
    {{50,57,60},{48,55,59},{46,53,57},{48,55,62}}, // Neo-Pacific Dm7/Cmaj7
    {{52,56,59},{53,57,60},{50,53,57},{52,56,59}}, // Sunsea E maj / F maj Phrygian
    {{48,51,55},{56,60,63},{47,50,55},{48,51,55}}, // Red Foundry Cm / Ab / G
    {{50,57,62},{51,58,63},{46,53,58},{49,56,61}}  // Boss tense chromatic shifts
  };

  BgmTheme th = g_synth.bgmTheme;
  if (th < 0 || th >= BGM_COUNT) th = BGM_EASTERN;
  const double stepDur = 60.0 / bpms[th] / 4.0;
  double sec = g_synth.musicSample * AUDIO_INV_SR;
  int step = (int)(sec / stepDur);
  float stepFrac = (float)fmod(sec, stepDur) / (float)stepDur;
  int step16 = step & 15;
  int step32 = step & 31;
  int bar4 = (step >> 4) & 3;
  float drive = (th == BGM_BOSS) ? maxf(0.85f, combat) : combat;

  if (step != g_synth.lastStep) {
    g_synth.lastStep = step;
    int lnote = leadSeq[th][step32];
    if (lnote > 0) {
      g_synth.leadTargetFreq = midi_to_hz(lnote);
      if (g_synth.leadFreq < 40.0f) g_synth.leadFreq = g_synth.leadTargetFreq;
      g_synth.leadEnv = 1.0f;
    }
    // Arpeggio / national pluck note on every 8th or 16th step
    int arpIdx = (step16 % 3);
    int arpOct = (step16 & 4) ? 12 : 0;
    g_synth.arpFreq = midi_to_hz(padChords[th][bar4][arpIdx] + arpOct);
    g_synth.arpEnv = (th == BGM_DESERT || th == BGM_EASTERN || drive > 0.25f) ? 1.0f : 0.45f;

    // Rhythm patterns customized per nation!
    if (drive > 0.14f || th == BGM_BOSS) {
      int hitKick = (th == BGM_BOSS) ? ((step16 % 2) == 0)
                  : (th == BGM_DESERT) ? (step16 == 0 || step16 == 3 || step16 == 6 || step16 == 10 || step16 == 12)
                  : (step16 == 0 || step16 == 6 || step16 == 10 || (drive > 0.55f && step16 == 14));
      if (hitKick) { g_synth.kickEnv = 1.0f; g_synth.kickPhase = 0.0f; }
      if (step16 == 4 || step16 == 12 || (th == BGM_FOUNDRY && step16 == 14)) g_synth.snareEnv = 0.85f * drive;
      if ((step16 & 1) == 1) g_synth.hatEnv = (0.38f + 0.18f * (step16 % 4 == 3)) * drive;
    }
    bq_set_lp(&g_synth.bassFlt, 210.0f + drive * 640.0f + ((step16 % 4 == 0) ? 160.0f : 0.0f), 2.3f);
    bq_set_lp(&g_synth.leadFlt, 1200.0f + drive * 2200.0f, (th == BGM_DESERT || th == BGM_EASTERN) ? 2.2f : 1.3f);
  }
  g_synth.musicSample += 1.0;

  // 1. Bassline
  float bf = midi_to_hz(bassSeq[th][step16]);
  g_synth.bassPhase += bf * AUDIO_INV_SR;
  if (g_synth.bassPhase >= 1.0f) g_synth.bassPhase -= 1.0f;
  float saw = g_synth.bassPhase * 2.0f - 1.0f;
  float sub = sinf(TAU * g_synth.bassPhase);
  float bassEnv = expf(-stepFrac * (3.0f - 1.3f * drive));
  float bass = bq_step(&g_synth.bassFlt, saw * 0.72f + sub * 0.45f) * bassEnv * (0.055f + 0.085f * drive);

  // 2. Signature National Lead Melody (smooth portamento + vibrato!)
  float glide = (th == BGM_EASTERN || th == BGM_DESERT) ? 0.0014f : 0.006f;
  g_synth.leadFreq += (g_synth.leadTargetFreq - g_synth.leadFreq) * glide;
  float vib = 1.0f + ((th == BGM_EASTERN || th == BGM_DESERT) ? 0.011f : 0.004f) * sinf((float)sec * 34.0f);
  g_synth.leadPhase += g_synth.leadFreq * vib * AUDIO_INV_SR;
  if (g_synth.leadPhase >= 1.0f) g_synth.leadPhase -= 1.0f;
  float lWave = 0.0f;
  if (th == BGM_EASTERN) {
    // Expressive bowed erhu / flute tone (rich odd harmonics + triangle core)
    float p = g_synth.leadPhase;
    lWave = sinf(TAU * p) * 0.55f + sinf(TAU * p * 2.0f) * 0.25f + sinf(TAU * p * 3.0f) * 0.22f;
  } else if (th == BGM_DESERT) {
    // Reedy desert oud/zurna pulse wave (narrow 25% pulse)
    lWave = (g_synth.leadPhase < 0.25f ? 0.8f : -0.45f) + 0.35f * sinf(TAU * g_synth.leadPhase);
  } else if (th == BGM_PACIFIC || th == BGM_BOSS) {
    // Cutting retro-synthwave saw + sub-square
    lWave = (g_synth.leadPhase * 2.0f - 1.0f) * 0.65f + (g_synth.leadPhase < 0.5f ? 0.35f : -0.35f);
  } else {
    // Heroic brassy saw/triangle blend (Nordic / Foundry)
    lWave = (g_synth.leadPhase * 2.0f - 1.0f) * 0.55f + (2.0f * fabsf(2.0f * g_synth.leadPhase - 1.0f) - 1.0f) * 0.45f;
  }
  float lead = bq_step(&g_synth.leadFlt, lWave) * g_synth.leadEnv * (0.048f + 0.032f * drive);
  g_synth.leadEnv *= (th == BGM_EASTERN || th == BGM_NORDIC) ? 0.99992f : 0.99985f;

  // 3. National Plucked Arpeggio (Guzheng / Oud / Icy Chime / Synth Arp)
  g_synth.arpPhase += g_synth.arpFreq * AUDIO_INV_SR;
  if (g_synth.arpPhase >= 1.0f) g_synth.arpPhase -= 1.0f;
  float aWave = (th == BGM_NORDIC) ? sinf(TAU * g_synth.arpPhase)
              : (2.0f * fabsf(2.0f * g_synth.arpPhase - 1.0f) - 1.0f) * 0.7f + (g_synth.arpPhase * 2.0f - 1.0f) * 0.3f;
  float arp = aWave * g_synth.arpEnv * 0.036f;
  g_synth.arpEnv *= 0.99945f;

  // 4. Wide Stereo Atmospheric Pad
  float padL = 0.0f, padR = 0.0f;
  for (int i = 0; i < 3; i++) {
    float pf = midi_to_hz(padChords[th][bar4][i]);
    g_synth.padPhase[i] += TAU * pf * AUDIO_INV_SR;
    if (g_synth.padPhase[i] > TAU) g_synth.padPhase[i] -= TAU;
    float s = sinf(g_synth.padPhase[i]) + 0.25f * sinf(g_synth.padPhase[i] * 2.004f);
    float pan = (i == 0) ? -0.45f : (i == 1 ? 0.0f : 0.45f);
    padL += s * (0.5f - pan * 0.5f);
    padR += s * (0.5f + pan * 0.5f);
  }
  float padGain = 0.017f + 0.010f * (1.0f - drive * 0.4f);

  // 5. Percussion (Taiko / Anvil / Synthwave / Darbuka / Steam Hammer)
  float drum = 0.0f;
  if (g_synth.kickEnv > 0.001f) {
    float kf = (th == BGM_EASTERN ? 54.0f : 42.0f) + 92.0f * g_synth.kickEnv * g_synth.kickEnv;
    g_synth.kickPhase += TAU * kf * AUDIO_INV_SR;
    drum += sinf(g_synth.kickPhase) * g_synth.kickEnv * 0.16f * maxf(0.35f, drive);
    g_synth.kickEnv *= 0.99935f;
  }
  if (g_synth.snareEnv > 0.001f) {
    float sn = bq_step(&g_synth.snareFlt, synth_noise());
    if (th == BGM_NORDIC || th == BGM_FOUNDRY) sn += sinf(TAU * 380.0f * (float)sec) * 0.35f; // metallic anvil clang!
    drum += sn * g_synth.snareEnv * 0.11f;
    g_synth.snareEnv *= 0.9991f;
  }
  if (g_synth.hatEnv > 0.001f) {
    drum += bq_step(&g_synth.hatFlt, synth_noise()) * g_synth.hatEnv * 0.052f;
    g_synth.hatEnv *= 0.9975f;
  }

  // 6. Stereo Ping-Pong Delay on Lead & Arp for Lush Cinematic Space!
  int di = g_synth.dlyIdx;
  float wetL = g_synth.dlyL[di], wetR = g_synth.dlyR[di];
  g_synth.dlyL[di] = lead * 0.65f + arp * 0.45f + wetR * 0.32f;
  g_synth.dlyR[di] = lead * 0.45f + arp * 0.65f + wetL * 0.32f;
  g_synth.dlyIdx = (di + 1) % BGM_DELAY_LEN;

  *oL = bass + drum + padL * padGain + lead * 0.85f + arp * 0.65f + wetL * 0.35f;
  *oR = bass + drum + padR * padGain + lead * 0.65f + arp * 0.85f + wetR * 0.35f;
}

// Render stereo interleaved float32 samples (used by BOTH SDL2 real-time audio callback & offline WAV export!)
static void synth_render_frames(float *stereoOut, int nframes) {
  // Drain command queue safely
#ifndef __EMSCRIPTEN__
  pthread_mutex_lock(&g_synth.mtx);
#endif
  while (g_synth.cmdTail != g_synth.cmdHead) {
    synth_spawn_voice(&g_synth.cmds[g_synth.cmdTail]);
    g_synth.cmdTail = (g_synth.cmdTail + 1) % AUDIO_CMD_CAP;
  }
#ifndef __EMSCRIPTEN__
  pthread_mutex_unlock(&g_synth.mtx);
#endif

  if (g_synth.muted) {
    memset(stereoOut, 0, (size_t)nframes * 2 * sizeof(float));
    return;
  }

  const float smooth = 1.0f - expf(-25.0f * AUDIO_INV_SR);
  const float invTanh = 1.0f / tanhf(1.25f);

  for (int i = 0; i < nframes; i++) {
    g_synth.thruster += (g_synth.targetThruster - g_synth.thruster) * smooth;
    g_synth.wind     += (g_synth.targetWind     - g_synth.wind)     * smooth;
    g_synth.urban    += (g_synth.targetUrban    - g_synth.urban)    * smooth;
    g_synth.fire     += (g_synth.targetFire     - g_synth.fire)     * smooth;
    g_synth.combat   += (g_synth.targetCombat   - g_synth.combat)   * (smooth * 0.15f);
    g_synth.rain     += (g_synth.targetRain     - g_synth.rain)     * smooth;
    g_synth.blizzard += (g_synth.targetBlizzard - g_synth.blizzard) * smooth;

    float L = 0.0f, R = 0.0f;

    // 1. Stereo Wind + Rain / Arctic Blizzard Weather Beds
    float wAmp = g_synth.wind;
    float uMix = g_synth.urban;
    float rAmp = g_synth.rain;
    float bAmp = g_synth.blizzard;
    for (int ch = 0; ch < 2; ch++) {
      float wn = synth_noise();
      float lfo = 0.58f + 0.42f * clampf(bq_step(&g_synth.windLfo[ch], synth_noise()) * 14.0f, -1.0f, 1.0f);
      float rustle = bq_step(&g_synth.windMid[ch], wn) * lfo * 0.095f * (1.0f - uMix * 0.55f)
                   + bq_step(&g_synth.windHi[ch],  wn) * (lfo * lfo) * 0.042f * (1.0f - uMix * 0.70f);
      float canyon = bq_step(&g_synth.urbanHum[ch], wn) * (0.5f + 0.5f * lfo) * 0.085f * uMix;
      float wv = (rustle + canyon) * wAmp;
      if (rAmp > 0.01f) {
        float rn = synth_noise();
        float drop = (synth_rand01() < 0.0018f * rAmp) ? (rn * 2.8f) : 0.0f;
        float pat = bq_step(&g_synth.rainMid[ch], rn + drop) * 0.125f + bq_step(&g_synth.rainHi[ch], rn) * 0.042f;
        wv += pat * rAmp;
      }
      if (bAmp > 0.01f) {
        float bn = synth_noise();
        float howl = bq_step(&g_synth.blizzWhistle[ch], bn) * (0.55f + 0.45f * lfo) * 0.11f;
        wv += howl * bAmp;
      }
      if (ch == 0) L += wv; else R += wv;
    }

    // 2. Live Mech Thruster Roar + Turbine Whine
    float tl = g_synth.thruster;
    if (tl > 0.008f) {
      float tl12 = tl * sqrtf(sqrtf(tl));
      float tl15 = tl * sqrtf(tl);
      float tl22 = tl * tl;
      for (int ch = 0; ch < 2; ch++) {
        float tn = synth_noise();
        g_synth.brown[ch] = g_synth.brown[ch] * 0.992f + tn * 0.09f;
        float low = bq_step(&g_synth.thrLow[ch], g_synth.brown[ch]) * 1.85f * tl12;
        float mid = bq_step(&g_synth.thrMid[ch], tn) * 0.34f * tl15;
        float hi  = bq_step(&g_synth.thrHi[ch],  tn) * 0.14f * tl22;
        float tv = (low + mid + hi) * 0.38f;
        if (ch == 0) L += tv; else R += tv;
      }
      g_synth.turbPhase += TAU * (260.0f + 520.0f * tl) * AUDIO_INV_SR;
      if (g_synth.turbPhase > TAU * 100.0f) g_synth.turbPhase -= TAU * 100.0f;
      float wh = (sinf(g_synth.turbPhase) * 0.6f + sinf(g_synth.turbPhase * 1.503f) * 0.3f
                + sinf(g_synth.turbPhase * 2.01f) * 0.15f) * tl15 * 0.036f;
      L += wh; R += wh;
    }

    // 3. Nearby Burning Fires Crackle & Flame Rumble
    if (g_synth.fire > 0.01f) {
      float fc = minf(1.5f, g_synth.fire);
      if (synth_rand01() < 0.00075f * fc) {
        float r = synth_rand01();
        g_synth.fireImpEnv += (synth_noise() > 0 ? 1.0f : -1.0f) * r * r * 2.4f;
      }
      float cr = bq_step(&g_synth.fireHi, g_synth.fireImpEnv) * 0.24f + bq_step(&g_synth.fireLow, synth_noise()) * 0.025f * fc;
      g_synth.fireImpEnv *= 0.96f;
      L += cr * 0.72f; R += cr * 0.85f;
    }

    // 4. Adaptive Procedural Synth Soundtrack
    if (g_synth.musicEnabled) {
      float mL, mR;
      synth_music_sample(g_synth.combat, &mL, &mR);
      L += mL; R += mR;
    }

    // 5. Polyphonic One-Shot Voices
    for (int v = 0; v < AUDIO_MAX_VOICES; v++) {
      Voice *vc = &g_synth.voices[v];
      if (vc->kind == SFX_NONE) continue;
      float s = voice_eval(vc) * vc->gain;
      L += s * vc->panL;
      R += s * vc->panR;
      vc->age += AUDIO_INV_SR;
      if (vc->age >= vc->dur) vc->kind = SFX_NONE;
    }

    // Master warm analog tanh saturation + safety guard
    L *= g_synth.masterVol; R *= g_synth.masterVol;
    if (!isfinite(L)) L = 0.0f;
    if (!isfinite(R)) R = 0.0f;
    L = tanhf(L * 1.25f) * invTanh;
    R = tanhf(R * 1.25f) * invTanh;
    if (L >  0.98f) L =  0.98f; if (L < -0.98f) L = -0.98f;
    if (R >  0.98f) R =  0.98f; if (R < -0.98f) R = -0.98f;
    stereoOut[i * 2 + 0] = L;
    stereoOut[i * 2 + 1] = R;
  }
}

#endif // AUDIO_SYNTH_H
