// Core math, projection, shared depth/frame buffers, shadow map, dynamic lights, LUTs, and Bayer dithering.
// Evolved from juneins/voxel-pixel-film for real-time 60fps multi-threaded gameplay.
#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __EMSCRIPTEN__
#define W 512
#define H 288
#else
#define W 640
#define H 360
#endif
#define FPS 60
#define DT (1.0f / FPS)
static int g_quality = 1; // 0 = mobile fast, 1 = balanced, 2 = ultra
#define PI 3.14159265f
#define TAU 6.2831853f

typedef struct { float x, y, z; } V3;
static inline V3 v3(float x, float y, float z) { V3 v = {x, y, z}; return v; }
static inline V3 vadd(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V3 vsub(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V3 vmul(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static inline float vdot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3 vcross(V3 a, V3 b) { return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static inline float vlen(V3 a) { return sqrtf(vdot(a, a)); }
static inline float vlen2(V3 a) { return vdot(a, a); }
static inline V3 vnorm(V3 a) { float l = vlen(a); return l > 1e-6f ? vmul(a, 1.0f / l) : v3(0, 0, 1); }
static inline V3 vlerp(V3 a, V3 b, float t) { return v3(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t); }
static inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static inline float sstep(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }
static inline float maxf(float a, float b) { return a > b ? a : b; }
static inline float minf(float a, float b) { return a < b ? a : b; }
static inline float wrap_angle(float a) { while (a > PI) a -= TAU; while (a < -PI) a += TAU; return a; }

// 3x3 rotation matrices (row major), column vectors
typedef struct { float m[9]; } M3;
static inline M3 m3id(void) { M3 r = {{1, 0, 0, 0, 1, 0, 0, 0, 1}}; return r; }
static inline M3 m3mul(M3 a, M3 b) {
  M3 r;
  for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++)
    r.m[i * 3 + j] = a.m[i * 3] * b.m[j] + a.m[i * 3 + 1] * b.m[3 + j] + a.m[i * 3 + 2] * b.m[6 + j];
  return r;
}
static inline V3 m3v(M3 a, V3 v) {
  return v3(a.m[0] * v.x + a.m[1] * v.y + a.m[2] * v.z,
            a.m[3] * v.x + a.m[4] * v.y + a.m[5] * v.z,
            a.m[6] * v.x + a.m[7] * v.y + a.m[8] * v.z);
}
static inline M3 rotZ(float a) { float c = cosf(a), s = sinf(a); M3 r = {{c, -s, 0, s, c, 0, 0, 0, 1}}; return r; }
static inline M3 rotY(float a) { float c = cosf(a), s = sinf(a); M3 r = {{c, 0, s, 0, 1, 0, -s, 0, c}}; return r; }
static inline M3 rotX(float a) { float c = cosf(a), s = sinf(a); M3 r = {{1, 0, 0, 0, c, -s, 0, s, c}}; return r; }

// ---------------------------------------------------------------- hashing / noise
static inline uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
static inline uint32_t hash2(int x, int y) { return hash32((uint32_t)x * 0x9E3779B1U ^ hash32((uint32_t)y + 0x85ebca6bU)); }
static inline float rnd01(uint32_t h) { return (h >> 8) * (1.0f / 16777216.0f); }

static uint32_t rng_state = 0x1234567u;
static inline float frand(void) { rng_state = rng_state * 1664525u + 1013904223u; return (rng_state >> 8) * (1.0f / 16777216.0f); }
static inline float frands(void) { return frand() * 2.0f - 1.0f; }

static inline float vnoise(float x, float y) {
  int xi = (int)floorf(x), yi = (int)floorf(y);
  float fx = x - xi, fy = y - yi;
  fx = fx * fx * (3.0f - 2.0f * fx); fy = fy * fy * (3.0f - 2.0f * fy);
  float a = rnd01(hash2(xi, yi)), b = rnd01(hash2(xi + 1, yi));
  float c = rnd01(hash2(xi, yi + 1)), d = rnd01(hash2(xi + 1, yi + 1));
  return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}
static inline float fbm(float x, float y, int oct) {
  float s = 0, a = 0.5f, n = 0;
  for (int i = 0; i < oct; i++) {
    s += a * vnoise(x, y); n += a;
    x = x * 2.03f + 17.1f; y = y * 2.03f + 9.7f; a *= 0.5f;
  }
  return s / n;
}
static inline float srgb2lin(float c) { return powf(clampf(c, 0.0f, 1.0f), 2.2f); }
static inline void hexlin(uint32_t hex, float *o) {
  o[0] = srgb2lin(((hex >> 16) & 255) / 255.0f);
  o[1] = srgb2lin(((hex >> 8) & 255) / 255.0f);
  o[2] = srgb2lin((hex & 255) / 255.0f);
}

// ---------------------------------------------------------------- camera / projection / lighting
// Elevation E above horizon: screen y = y*sinE - z*cosE ; nearness = y*cosE + z*sinE (no bias, ever).
static float SY, SZ, CY, CZ;
static float camX, camY;          // integer-valued world x of left edge, screen-space y of top edge
static int camXi, camYi;          // cached integer camX/camY for fast Bayer lock
static V3 SUN, VIEW, HALFV;
static float sunCol[3], skyCol[3], bounceCol[3];
static float LGX, LGY;            // ground-plane slide of shadow per unit height
static float lsx, lsy, lsz;       // sun direction in screen space, for puff shading
static float cloudDim = 0.36f;    // share of sun left under cloud
static float nightFactor = 0.0f;  // 0 = day, 0.45 = dusk, 1.0 = night (drives lamps/windows/neon)

typedef enum { TOD_DAY = 0, TOD_DUSK = 1, TOD_NIGHT = 2, TOD_COUNT = 3 } TimeOfDay;
static TimeOfDay curTod = TOD_DAY;

typedef enum { WTH_CLEAR = 0, WTH_RAIN = 1, WTH_SNOW = 2, WTH_STORM = 3, WTH_COUNT = 4 } WeatherType;
static WeatherType curWeather = WTH_CLEAR;
static float wetFactor = 0.0f;       // 0 = dry, 0.72 = rain slick, 1.0 = storm drenched
static float stormFlashK = 0.0f;     // 0..1 dramatic electric lightning flash
static float lightningTimer = 0.0f;  // countdown to next lightning bolt
static float thunderDelay = -1.0f;   // realistic speed-of-sound thunderclap delay
static float lightningSX = 240.0f, lightningSY = 120.0f;
static uint32_t lightningSeed = 1u;

static inline void core_apply_atmosphere(void) {
  float E = 48.0f * PI / 180.0f;
  SY = sinf(E); SZ = cosf(E); CY = cosf(E); CZ = sinf(E);
  VIEW = v3(0, cosf(E), sinf(E));
  if (curTod == TOD_DAY) {
    SUN = vnorm(v3(-0.50f, -0.36f, 0.79f));
    sunCol[0] = 1.18f; sunCol[1] = 1.05f; sunCol[2] = 0.86f;
    skyCol[0] = 0.20f; skyCol[1] = 0.27f; skyCol[2] = 0.40f;
    bounceCol[0] = 0.30f; bounceCol[1] = 0.22f; bounceCol[2] = 0.08f;
    cloudDim = 0.36f; nightFactor = 0.0f;
  } else if (curTod == TOD_DUSK) {
    SUN = vnorm(v3(-0.74f, -0.30f, 0.60f));
    sunCol[0] = 1.38f; sunCol[1] = 0.64f; sunCol[2] = 0.30f;
    skyCol[0] = 0.24f; skyCol[1] = 0.16f; skyCol[2] = 0.30f;
    bounceCol[0] = 0.32f; bounceCol[1] = 0.14f; bounceCol[2] = 0.06f;
    cloudDim = 0.28f; nightFactor = 0.55f;
  } else {
    SUN = vnorm(v3(-0.44f, -0.38f, 0.81f));
    sunCol[0] = 0.22f; sunCol[1] = 0.32f; sunCol[2] = 0.54f;
    skyCol[0] = 0.055f; skyCol[1] = 0.085f; skyCol[2] = 0.165f;
    bounceCol[0] = 0.035f; bounceCol[1] = 0.045f; bounceCol[2] = 0.08f;
    cloudDim = 0.42f; nightFactor = 1.0f;
  }
  wetFactor = 0.0f;
  if (curWeather == WTH_RAIN) {
    sunCol[0] *= 0.60f; sunCol[1] *= 0.66f; sunCol[2] *= 0.76f;
    skyCol[0] *= 0.82f; skyCol[1] *= 0.90f; skyCol[2] *= 1.06f;
    bounceCol[0] *= 0.65f; bounceCol[1] *= 0.72f; bounceCol[2] *= 0.85f;
    cloudDim = minf(cloudDim + 0.18f, 0.72f);
    nightFactor = maxf(nightFactor, 0.38f);
    wetFactor = 0.75f;
  } else if (curWeather == WTH_SNOW) {
    sunCol[0] *= 0.76f; sunCol[1] *= 0.82f; sunCol[2] *= 0.92f;
    skyCol[0] = skyCol[0] * 0.90f + 0.055f;
    skyCol[1] = skyCol[1] * 0.95f + 0.070f;
    skyCol[2] = skyCol[2] * 1.05f + 0.095f;
    cloudDim = minf(cloudDim + 0.22f, 0.78f);
    wetFactor = 0.12f;
  } else if (curWeather == WTH_STORM) {
    sunCol[0] *= 0.36f; sunCol[1] *= 0.44f; sunCol[2] *= 0.58f;
    skyCol[0] *= 0.58f; skyCol[1] *= 0.68f; skyCol[2] *= 0.90f;
    bounceCol[0] *= 0.45f; bounceCol[1] *= 0.52f; bounceCol[2] *= 0.70f;
    cloudDim = 0.76f;
    nightFactor = maxf(nightFactor, 0.68f); // headlights, streetlamps & windows turn on in storms!
    wetFactor = 1.0f;
  }
  HALFV = vnorm(vadd(SUN, VIEW));
  LGX = SUN.x / SUN.z; LGY = SUN.y / SUN.z;
  lsx = SUN.x; lsy = SUN.y * SY - SUN.z * SZ; lsz = vdot(SUN, VIEW);
}

static inline void core_set_tod(TimeOfDay tod) {
  curTod = tod;
  core_apply_atmosphere();
}

static inline void core_set_weather(WeatherType w) {
  curWeather = (WeatherType)(((int)w % WTH_COUNT + WTH_COUNT) % WTH_COUNT);
  if (curWeather == WTH_STORM) lightningTimer = 0.65f;
  else { stormFlashK = 0.0f; thunderDelay = -1.0f; }
  core_apply_atmosphere();
}

// ---------------------------------------------------------------- frame buffers
static float fb[H][W][3], zb[H][W], em[H][W];
static uint8_t ob[H][W];          // object class of the pixel (for outlines)
enum {
  O_GROUND = 0,
  O_WATER,
  O_VEG,
  O_MECH,
  O_HUMAN,
  O_VEHICLE,
  O_PROP,
  O_FX,
  O_TREE,
  O_BLDG
};

static inline void put(int sx, int sy, float d, float r, float g, float b, float e, uint8_t o) {
  if ((unsigned)sx >= W || (unsigned)sy >= H) return;
  if (d <= zb[sy][sx]) return;
  zb[sy][sx] = d; fb[sy][sx][0] = r; fb[sy][sx][1] = g; fb[sy][sx][2] = b; em[sy][sx] = e; ob[sy][sx] = o;
}
static inline void put_clipped(int sx, int sy, int minx, int maxx, float d, float r, float g, float b, float e, uint8_t o) {
  if (sx < minx || sx >= maxx || (unsigned)sy >= H) return;
  if (d <= zb[sy][sx]) return;
  zb[sy][sx] = d; fb[sy][sx][0] = r; fb[sy][sx][1] = g; fb[sy][sx][2] = b; em[sy][sx] = e; ob[sy][sx] = o;
}
static inline void proj(float x, float y, float z, int *sx, int *sy, float *d) {
  *sx = (int)floorf(x - camX);
  *sy = (int)floorf(y * SY - z * SZ - camY);
  *d = y * CY + z * CZ;
}
static inline void screen_to_world(float sx, float sy, float z, float *wx, float *wy) {
  *wx = sx + camX;
  *wy = (sy + camY + z * SZ) / SY;
}

// ---------------------------------------------------------------- shadow map (ground-plane parameterised)
#ifdef __EMSCRIPTEN__
#define SMW 680
#define SMH 560
#else
#define SMW 880
#define SMH 740
#endif
static float sm[SMH][SMW];
static float smX0, smY0;
static inline void sm_clear(void) {
  smX0 = camX - 96.0f;
  smY0 = camY / SY - 130.0f;
  float *p = &sm[0][0];
  int tot = SMW * SMH;
  for (int i = 0; i < tot; i++) p[i] = -1.0f;
}
static inline void sm_put(float x, float y, float z) {
  int ix = (int)(x - LGX * z - smX0), iy = (int)(y - LGY * z - smY0);
  if ((unsigned)ix < SMW && (unsigned)iy < SMH && z > sm[iy][ix]) sm[iy][ix] = z;
}
// Fast PCF soft shadow lookup (5-tap cross on WASM, 9-tap on native)
static inline float sm_get(float x, float y, float z) {
  float gx = x - LGX * z - smX0, gy = y - LGY * z - smY0;
  int ix = (int)gx, iy = (int)gy;
  if (ix < 2 || iy < 2 || ix >= SMW - 3 || iy >= SMH - 3) return 1.0f;
  float zz = z + 1.8f;
#ifdef __EMSCRIPTEN__
  if (g_quality == 0) return (sm[iy][ix] > zz) ? 0.0f : 1.0f;
  int s = (sm[iy][ix] > zz)
        + (sm[iy - 2][ix] > zz) + (sm[iy + 2][ix] > zz)
        + (sm[iy][ix - 2] > zz) + (sm[iy][ix + 2] > zz);
  return 1.0f - s * 0.20f;
#else
  int s = (sm[iy][ix] > zz)
        + (sm[iy - 2][ix] > zz) + (sm[iy + 2][ix] > zz)
        + (sm[iy][ix - 2] > zz) + (sm[iy][ix + 2] > zz)
        + (sm[iy - 1][ix - 1] > zz) + (sm[iy - 1][ix + 1] > zz)
        + (sm[iy + 1][ix - 1] > zz) + (sm[iy + 1][ix + 1] > zz);
  return 1.0f - s * (1.0f / 9.0f);
#endif
}

// ---------------------------------------------------------------- dynamic point lights
typedef struct { V3 p; float r, g, b, rad, invR2; } Light;
#define MAXL 28
static Light lights[MAXL];
static int nlights;
static inline void add_light(V3 p, float r, float g, float b, float rad) {
  if (nlights >= MAXL || rad < 1.0f) return;
  // Tight camera frustum reject so offscreen city lamps never waste lighting cycles
  if (p.x + rad < camX - 16.0f || p.x - rad > camX + W + 16.0f) return;
  float wyMin = camY / SY - 36.0f, wyMax = (camY + H) / SY + 64.0f;
  if (p.y + rad < wyMin || p.y - rad > wyMax) return;
  Light l = {p, r, g, b, rad, 1.0f / (rad * rad)};
  lights[nlights++] = l;
}

static inline void dyn_light(float x, float y, float z, const V3 *T, float *o) {
  o[0] = o[1] = o[2] = 0.0f;
  for (int i = 0; i < nlights; i++) {
    const Light *l = &lights[i];
    float dx = l->p.x - x, dy = l->p.y - y, dz = l->p.z - z;
    float d2 = dx * dx + dy * dy + dz * dz;
    float a = 1.0f - d2 * l->invR2;
    if (a <= 0.0f) continue;
    a *= a;
    if (T) {
      float inv = 1.0f / sqrtf(d2 + 1.0f);
      float tl = (T->x * dx + T->y * dy + T->z * dz) * inv;
      float s2 = 1.0f - tl * tl;
      a *= 0.35f + 0.65f * (s2 > 0.0f ? sqrtf(s2) : 0.0f);
    }
    o[0] += l->r * a; o[1] += l->g * a; o[2] += l->b * a;
  }
}

// ---------------------------------------------------------------- world-locked 4x4 Bayer stipple
static const float BAYER4[4][4] = {
  { 0.5f / 16.0f,  8.5f / 16.0f,  2.5f / 16.0f, 10.5f / 16.0f},
  {12.5f / 16.0f,  4.5f / 16.0f, 14.5f / 16.0f,  6.5f / 16.0f},
  { 3.5f / 16.0f, 11.5f / 16.0f,  1.5f / 16.0f,  9.5f / 16.0f},
  {15.5f / 16.0f,  7.5f / 16.0f, 13.5f / 16.0f,  5.5f / 16.0f}
};
static inline float stip(int sx, int sy) { return BAYER4[(sy + camYi) & 3][(sx + camXi) & 3]; }
static inline float stip_vis(float v, int sx, int sy) { return v >= 0.999f ? 1.0f : (v > stip(sx, sy) ? 1.0f : 0.0f); }

// ---------------------------------------------------------------- precomputed LUTs (eliminates millions of powf/frame)
#define BLADE_LUT_N 64
static float lut_t17[BLADE_LUT_N + 1];
static float lut_t085[BLADE_LUT_N + 1];
static float lut_dt07[BLADE_LUT_N + 1];
static float lut_dt_m15[BLADE_LUT_N + 1];
#define GAMMA_LUT_N 4096
static uint8_t lut_gamma5[GAMMA_LUT_N + 1];

static inline void core_init_luts(void) {
  for (int i = 0; i <= BLADE_LUT_N; i++) {
    float t = (float)i / BLADE_LUT_N;
    lut_t17[i] = powf(t, 1.7f);
    lut_t085[i] = powf(t, 0.85f);
    lut_dt07[i] = powf(t + 0.02f, 0.7f);
    lut_dt_m15[i] = powf(t + 0.02f, -0.15f);
  }
  for (int i = 0; i <= GAMMA_LUT_N; i++) {
    float lin = (float)i / GAMMA_LUT_N;
    float s = powf(lin, 1.0f / 2.2f);
    int q = (int)(s * 31.0f + 0.5f);
    if (q > 31) q = 31;
    lut_gamma5[i] = (uint8_t)(q * 255 / 31);
  }
}

// Fast power approximation for specular exponent (n=20)
static inline float pow20_fast(float x) {
  if (x <= 0.0f) return 0.0f;
  float x2 = x * x;      // ^2
  float x4 = x2 * x2;    // ^4
  float x8 = x4 * x4;    // ^8
  float x16 = x8 * x8;   // ^16
  return x16 * x4;       // ^20
}

static float simT = 0.0f;
static int frameN = 0;

#endif // ENGINE_CORE_H
