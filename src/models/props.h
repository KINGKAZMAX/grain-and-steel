// Nature & Urban Props: swaying poplar & pine trees, haystacks, scarecrow (loses hat in downwash!),
// red tractor, power poles + sagging catenary wires, city streetlights, sedans, barricades, park fountain.
#ifndef MODELS_PROPS_H
#define MODELS_PROPS_H

#include "materials.h"
#include "../world/world.h"

static Model *T_poplar[3], *T_pine[2], *T_palm, *T_snowpine, *P_hay, *P_scare, *P_scare_nohat;
static Model *P_tractor, *P_tractorB, *P_pole, *P_lamp;
static Model *P_car[3], *P_carB, *P_barricade, *P_fountain, *P_flagpole, *P_goal;
static Model *P_ore_gold, *P_ore_ruby;
static Model *P_sandbag, *P_howitzer, *P_radar_dish, *P_tank_trap;
static Model *P_container[3], *P_hk_arch;

static Model *build_poplar(uint32_t seed) {
  Model *m = mnew(-17, 17, -17, 17, 0, 122);
  uint32_t st = seed;
  #define PRAND() (st = st * 1664525u + 1013904223u, (st >> 8) * (1.0f / 16777216.0f))
  mcap(m, v3(0, 0, 0), v3(0.5f, 0.3f, 46), 1.8f, M_BARK, 0);
  for (int k = 0; k < 9; k++) {
    float z = 4.0f + PRAND() * 34.0f, a = PRAND() * TAU;
    mell(m, cosf(a) * 1.5f, sinf(a) * 1.5f, z, 1.2f, 1.2f, 1.6f, M_TDARK, 1);
  }
  V3 sd = vnorm(v3(-0.50f, -0.36f, 0.0f));
  for (int k = 0; k < 64; k++) {
    float t = PRAND();
    float z = 34.0f + t * 80.0f;
    float env = 11.5f * powf(sinf(PI * (0.10f + 0.86f * t)), 0.75f) * (1.05f - 0.30f * t);
    float a = PRAND() * TAU, rr = env * sqrtf(PRAND()) * 0.72f;
    float ox = cosf(a) * rr, oy = sinf(a) * rr;
    float s = (ox * sd.x + oy * sd.y) / (env + 1.0f) + (t - 0.5f) * 0.5f + (PRAND() - 0.5f) * 0.7f;
    int mt = s > 0.34f ? M_LEAF3 : s > -0.12f ? M_LEAF2 : M_LEAF1;
    float rx = 3.4f + PRAND() * 2.6f;
    float ry = 3.4f + PRAND() * 2.6f;
    float rz = 4.5f + PRAND() * 4.0f;
    mell(m, ox, oy, z, rx, ry, rz, mt, 0);
  }
  #undef PRAND
  mfinish(m); return m;
}

static Model *build_street_tree(uint32_t seed) {
  Model *m = mnew(-18, 18, -18, 18, 0, 74);
  uint32_t st = seed;
  #define PRAND() (st = st * 1664525u + 1013904223u, (st >> 8) * (1.0f / 16777216.0f))
  mcap(m, v3(0, 0, 0), v3(0.4f, -0.3f, 28), 2.1f, M_WOOD, 0);
  for (int k = 0; k < 38; k++) {
    float t = PRAND(), a = PRAND() * TAU;
    float rr = (13.0f - 6.0f * fabsf(t - 0.45f)) * sqrtf(PRAND());
    float ox = cosf(a) * rr, oy = sinf(a) * rr, oz = 24.0f + t * 38.0f;
    int mt = (ox < 0 && oz > 42.0f) ? M_LEAF3 : (t > 0.35f ? M_LEAF2 : M_LEAF1);
    float r = 4.0f + PRAND() * 3.0f;
    mell(m, ox, oy, oz, r, r, r * 0.85f, mt, 0);
  }
  #undef PRAND
  mfinish(m); return m;
}

static Model *build_tractor(int burnt) {
  Model *m = mnew(-20, 20, -13, 13, 0, 27);
  int red = burnt ? M_DARK : M_TRED, dk = burnt ? M_NOZ : M_TDARK;
  int gl = burnt ? M_NOZ : M_GLASS, wh = burnt ? M_TDARK : M_WHITE;
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(-9, s * 7.0f, 7.5f), v3(-9, s * 10.0f, 7.5f), 7.4f, M_TIRE, 0);
    mell(m, -9, s * 11.2f, 7.5f, 3.2f, 1.2f, 3.2f, burnt ? M_TDARK : M_GOLD, 0);
    mcap(m, v3(11, s * 6.5f, 4.2f), v3(11, s * 8.5f, 4.2f), 4.1f, M_TIRE, 0);
    mell(m, 11, s * 9.4f, 4.2f, 1.8f, 0.9f, 1.8f, burnt ? M_TDARK : M_GOLD, 0);
    mbox(m, -14, -3, s > 0 ? 5 : -11, s > 0 ? 11 : -5, 14.5f, 16, red, 0);
  }
  mbox(m, -20, 20, -13, -11.6f, 0, 27, 0, 2); mbox(m, -20, 20, 11.6f, 13, 0, 27, 0, 2);
  mbox(m, -14, 15, -3.5f, 3.5f, 5, 9.5f, dk, 0);
  mbox(m, 1, 16, -4.5f, 4.5f, 9, 15, red, 0);
  mbox(m, 15, 17, -5, 5, 9.5f, 14.5f, M_DARK, 1);
  mbox(m, 16, 16.8f, -4, -2.4f, 11.5f, 13.5f, wh, 0); mbox(m, 16, 16.8f, 2.4f, 4, 11.5f, 13.5f, wh, 0);
  mbox(m, 1, 16, -5, 5, 13.2f, 14.2f, wh, 1);
  mbox(m, -12, 1, -5, 5, 9, 14, red, 0);
  mbox(m, -11, 0, -4.6f, 4.6f, 14, 22, gl, 0);
  mbox(m, -12, 1, -5.6f, 5.6f, 22, 23.6f, red, 0);
  mbox(m, -12, -10, -6, 6, 14, 22, dk, 1); mbox(m, -1, 1, -6, 6, 14, 22, dk, 1);
  mcap(m, v3(8, 3.4f, 15), v3(8, 3.4f, 21.5f), 0.8f, dk, 0);
  mfinish(m); return m;
}

static Model *build_sedan(int bodyMat, int burnt) {
  Model *m = mnew(-17, 18, -9, 9, 0, 15);
  int bm = burnt ? M_DARK : bodyMat;
  int gl = burnt ? M_NOZ : M_GLASS;
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(-9, s * 6.0f, 3.2f), v3(-9, s * 7.8f, 3.2f), 3.1f, M_TIRE, 0);
    mcap(m, v3( 9, s * 6.0f, 3.2f), v3( 9, s * 7.8f, 3.2f), 3.1f, M_TIRE, 0);
  }
  mbox(m, -15, 15, -7.2f, 7.2f, 3.0f, 8.2f, bm, 0);
  mbox(m, -8, 6, -6.2f, 6.2f, 8.0f, 13.2f, gl, 0);
  mbox(m, -7.5f, 5.5f, -6.4f, 6.4f, 12.2f, 13.8f, bm, 0);
  mbox(m, -8.2f, -6.8f, -6.5f, 6.5f, 8.0f, 13.0f, bm, 1);
  mbox(m, 4.8f, 6.2f, -6.5f, 6.5f, 8.0f, 13.0f, bm, 1);
  if (!burnt) {
    mbox(m, 14.5f, 15.6f, -6.2f, -3.8f, 5.0f, 7.0f, M_WHITE, 0);
    mbox(m, 14.5f, 15.6f,  3.8f,  6.2f, 5.0f, 7.0f, M_WHITE, 0);
    mbox(m, -15.6f, -14.5f, -6.2f, -3.8f, 5.0f, 7.0f, M_RED, 0);
    mbox(m, -15.6f, -14.5f,  3.8f,  6.2f, 5.0f, 7.0f, M_RED, 0);
  }
  mfinish(m); return m;
}

static Model *build_scarecrow(int withHat) {
  Model *m = mnew(-6, 6, -11, 11, 0, 30);
  mbox(m, -0.8f, 0.8f, -0.8f, 0.8f, 0, 24, M_WOOD, 0);
  mbox(m, -0.6f, 0.6f, -9, 9, 17, 18.2f, M_WOOD, 0);
  mbox(m, -1.6f, 1.6f, -4, 4, 9.5f, 19.5f, M_CLOTH, 0);
  mbox(m, -1.3f, 1.3f, -8, 8, 15.8f, 19.4f, M_CLOTH, 0);
  mbox(m, -2, 2, -1, 1, 10, 19, M_CLOTH2, 1);
  mbox(m, -1.1f, 1.1f, -10.4f, -8, 15.5f, 19, M_STRAW, 0);
  mbox(m, -1.1f, 1.1f, 8, 10.4f, 15.5f, 19, M_STRAW, 0);
  mell(m, 0, 0, 22, 2.7f, 2.7f, 2.7f, M_STRAW, 0);
  if (withHat) {
    mell(m, 0, 0, 24.3f, 5.4f, 5.4f, 0.9f, M_STRAWD, 0);
    mell(m, 0, 0, 26, 2.6f, 2.6f, 2.4f, M_STRAWD, 0);
  }
  mfinish(m); return m;
}

static Model *build_palm(void) {
  Model *m = mnew(-20, 20, -20, 20, 0, 82);
  // Gently curved desert date palm trunk + 7 arching frond plumes!
  mcap(m, v3(0, 0, 0), v3(3.0f, 1.5f, 34), 2.4f, M_WOOD, 0);
  mcap(m, v3(3.0f, 1.5f, 34), v3(5.5f, 2.0f, 64), 1.9f, M_SANDSTONED, 0);
  for (int f = 0; f < 7; f++) {
    float a = f * (TAU / 7.0f) + 0.3f;
    float dx = cosf(a), dy = sinf(a);
    V3 p0 = v3(5.5f, 2.0f, 64.0f);
    V3 p1 = v3(5.5f + dx * 10.0f, 2.0f + dy * 10.0f, 70.0f);
    V3 p2 = v3(5.5f + dx * 17.0f, 2.0f + dy * 17.0f, 61.0f);
    mcap(m, p0, p1, 2.2f, M_PALM_LEAF, 0);
    mcap(m, p1, p2, 1.8f, M_LEAF2, 0);
  }
  mfinish(m); return m;
}

static Model *build_snow_pine(void) {
  Model *m = mnew(-16, 16, -16, 16, 0, 92);
  mcap(m, v3(0, 0, 0), v3(0, 0, 24), 2.2f, M_WOODD, 0);
  for (int tier = 0; tier < 5; tier++) {
    float z = 22.0f + tier * 13.5f;
    float r = 13.5f - tier * 2.3f;
    mell(m, 0, 0, z, r, r, 6.2f, (tier & 1) ? M_PINE2 : M_PINE1, 0);
    mell(m, -1.2f, -0.8f, z + 3.2f, r * 0.85f, r * 0.85f, 3.0f, M_SNOW_PINE, 1);
  }
  mell(m, 0, 0, 86, 3.0f, 3.0f, 4.5f, M_SNOW_ROOF, 0);
  mfinish(m); return m;
}

static Model *build_ore_cluster(int matMain, uint32_t seed) {
  Model *m = mnew(-16, 16, -16, 16, 0, 26);
  uint32_t st = seed;
  #define ORND() (st = st * 1664525u + 1013904223u, (st >> 8) * (1.0f / 16777216.0f))
  int tipMat = (matMain == M_ORE_GOLD) ? M_PRISM_CRYSTAL : M_WHITE;
  // Dark rocky ore crust mounds
  mell(m, 0, 0, 1.5f, 13.0f, 12.2f, 5.2f, M_CHARCOAL, 0);
  for (int k = 0; k < 7; k++) {
    float j0 = ORND(), j1 = ORND(), j2 = ORND(), j3 = ORND(), j4 = ORND();
    float a = k * (TAU / 7.0f) + j0 * 0.5f;
    float rr = 6.5f + j1 * 4.5f;
    float rx = 4.4f + j2 * 2.0f, ry = 4.0f + j3 * 2.0f, rz = 3.2f + j4 * 1.8f;
    mell(m, cosf(a) * rr, sinf(a) * rr, 1.2f, rx, ry, rz, (k & 1) ? M_E_DARK : M_CONCD, 0);
  }
  // Central tall jagged crystal spire
  mcap(m, v3(0.0f, 0.0f, 2.0f), v3(0.8f, -0.5f, 16.0f), 2.8f, matMain, 0);
  mcap(m, v3(0.8f, -0.5f, 16.0f), v3(1.5f, -0.9f, 23.0f), 1.4f, matMain, 0);
  mell(m, 1.5f, -0.9f, 23.2f, 1.3f, 1.3f, 1.5f, tipMat, 0);
  // Radial cluster of medium angled crystal spires
  for (int k = 0; k < 6; k++) {
    float j0 = ORND(), j1 = ORND(), j2 = ORND(), j3 = ORND(), j4 = ORND();
    float a = k * (TAU / 6.0f) + j0 * 0.45f;
    float dx = cosf(a), dy = sinf(a);
    float bx = dx * (2.6f + j1 * 2.2f), by = dy * (2.6f + j2 * 2.2f);
    float h = 11.5f + j3 * 6.5f;
    float lean = 4.2f + j4 * 3.0f;
    mcap(m, v3(bx, by, 2.0f), v3(bx + dx * lean * 0.65f, by + dy * lean * 0.65f, h * 0.65f), 2.1f, matMain, 0);
    mcap(m, v3(bx + dx * lean * 0.65f, by + dy * lean * 0.65f, h * 0.65f), v3(bx + dx * lean, by + dy * lean, h), 1.0f, matMain, 0);
    if ((k & 1) == 0) mell(m, bx + dx * lean, by + dy * lean, h + 0.4f, 0.9f, 0.9f, 1.1f, tipMat, 0);
  }
  // Small satellite crystal nuggets bursting from the rocky rim
  for (int k = 0; k < 6; k++) {
    float j0 = ORND(), j1 = ORND(), j2 = ORND();
    float a = k * (TAU / 6.0f) + 0.52f + j0 * 0.35f;
    float rr = 7.2f + j1 * 3.2f;
    float h = 5.5f + j2 * 4.5f;
    mcap(m, v3(cosf(a) * rr, sinf(a) * rr, 1.5f), v3(cosf(a) * (rr + 2.2f), sinf(a) * (rr + 2.2f), h), 1.3f, matMain, 0);
  }
  #undef ORND
  mfinish(m); return m;
}

static Model *build_sandbag(void) {
  Model *m = mnew(-16, 16, -9, 9, 0, 12);
  // Curved low stacked sandbag fortification wall
  for (int row = 0; row < 3; row++) {
    float zc = 1.4f + row * 2.1f;
    int count = 6 - (row & 1);
    float xStart = -11.5f + (row & 1) * 2.3f;
    for (int k = 0; k < count; k++) {
      float bx = xStart + k * 4.6f;
      float curve = 2.6f * (1.0f - (bx / 14.0f) * (bx / 14.0f));
      int sm = ((k + row) & 1) ? M_SANDBAG : M_KHAKI;
      mell(m, bx, curve, zc, 2.7f, 2.1f, 1.4f, sm, 0);
    }
  }
  mfinish(m); return m;
}

static Model *build_howitzer(void) {
  Model *m = mnew(-22, 22, -16, 16, 0, 24);
  // Curved protective front sandbag rim
  for (int row = 0; row < 2; row++) {
    float zc = 1.4f + row * 2.1f;
    for (int k = -3; k <= 3; k++) {
      float ang = k * 0.24f;
      float sx = 8.0f + cosf(ang) * 7.5f;
      float sy = sinf(ang) * 12.5f;
      mell(m, sx, sy, zc, 2.2f, 2.4f, 1.4f, ((k + row) & 1) ? M_SANDBAG : M_KHAKI, 0);
    }
  }
  // Rubber artillery carriage wheels & olive hubs
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(0, s * 7.5f, 4.2f), v3(0, s * 9.8f, 4.2f), 4.1f, M_TIRE, 0);
    mell(m, 0, s * 10.4f, 4.2f, 1.9f, 0.9f, 1.9f, M_OLIVE_DRAB, 0);
  }
  // Axle, armored gun shield & split trail legs w/ earth anchor spades
  mcap(m, v3(0, -8.5f, 4.2f), v3(0, 8.5f, 4.2f), 1.4f, M_OLIVE_DRAB, 0);
  mbox(m, 2.0f, 4.2f, -7.2f, 7.2f, 4.2f, 13.8f, M_OLIVE_DRAB, 0);
  mbox(m, 2.2f, 4.4f, -2.5f, 2.5f, 9.0f, 14.0f, 0, 2); // barrel notch in shield
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(-1.0f, s * 3.0f, 4.6f), v3(-17.5f, s * 10.0f, 1.6f), 1.5f, M_OLIVE_DRAB, 0);
    mbox(m, -19.5f, -16.5f, s * 10.0f - 2.0f, s * 10.0f + 2.0f, 0.0f, 3.6f, M_OLIVED, 0);
  }
  // Breech block, recuperator & elevated artillery barrel w/ muzzle brake
  mbox(m, -4.5f, 2.5f, -2.4f, 2.4f, 6.0f, 10.2f, M_OLIVED, 0);
  mcap(m, v3(1.0f, 0.0f, 8.2f), v3(10.5f, 0.0f, 12.6f), 1.3f, M_STEEL, 0);
  mcap(m, v3(-1.5f, 0.0f, 8.6f), v3(19.5f, 0.0f, 18.8f), 1.35f, M_OLIVE_DRAB, 0);
  mcap(m, v3(18.5f, 0.0f, 18.3f), v3(21.0f, 0.0f, 19.5f), 1.9f, M_GUN, 0);
  mfinish(m); return m;
}

static Model *build_radar_dish(void) {
  Model *m = mnew(-14, 14, -14, 14, 0, 38);
  // Stabilized olive/navy mobile trailer base + 4 outrigger jacks
  mbox(m, -9.0f, 9.0f, -7.5f, 7.5f, 2.5f, 9.0f, M_OLIVE_DRAB, 0);
  mbox(m, -9.5f, 9.5f, -8.0f, 8.0f, 2.5f, 4.8f, M_NAVY_DARK, 0);
  for (int sx = -1; sx <= 1; sx += 2) for (int sy = -1; sy <= 1; sy += 2) {
    mcap(m, v3(sx * 8.0f, sy * 6.5f, 4.0f), v3(sx * 11.5f, sy * 9.5f, 1.0f), 1.0f, M_STEEL, 0);
    mbox(m, sx * 11.5f - 1.5f, sx * 11.5f + 1.5f, sy * 9.5f - 1.5f, sy * 9.5f + 1.5f, 0.0f, 1.6f, M_HAZARD, 0);
  }
  // Side diagnostic panel with green glowing radar display
  mbox(m, -5.0f, 5.0f, 6.8f, 8.2f, 4.8f, 8.4f, M_RADAR_GREEN, 0);
  // Pedestal mast & swivel yoke
  mcyl(m, 0.0f, 0.0f, 9.0f, 19.5f, 3.0f, M_NAVY_GRAY, 0);
  mbox(m, -3.5f, 3.5f, -4.5f, 4.5f, 18.5f, 22.5f, M_NAVY_DARK, 0);
  // Concave parabolic radar dish tilted up/forward + glowing green feed horn!
  mell(m, 1.5f, 0.0f, 27.5f, 4.8f, 10.5f, 9.5f, M_SAM_WHITE, 0);
  mell(m, 4.8f, 0.0f, 28.8f, 4.2f, 9.0f, 8.0f, 0, 2);
  mcap(m, v3(0.5f, 0.0f, 27.5f), v3(8.5f, 0.0f, 30.2f), 1.1f, M_STEEL, 0);
  mell(m, 8.8f, 0.0f, 30.4f, 1.6f, 1.6f, 1.6f, M_RADAR_GREEN, 0);
  mell(m, 0.0f, 0.0f, 36.8f, 1.3f, 1.3f, 1.3f, M_RADAR_GREEN, 0);
  mfinish(m); return m;
}

static Model *build_tank_trap(void) {
  Model *m = mnew(-12, 12, -12, 12, 0, 18);
  // Iconic X-welded Czech hedgehog steel anti-tank obstacle (3 crossing heavy steel girders)
  mcap(m, v3(-9.5f, -6.5f, 1.2f), v3( 9.5f,  6.5f, 15.2f), 1.55f, M_NAVY_GRAY, 0);
  mcap(m, v3( 9.5f, -6.5f, 1.2f), v3(-9.5f,  6.5f, 15.2f), 1.55f, M_NAVY_GRAY, 0);
  mcap(m, v3( 0.0f,  9.5f, 1.2f), v3( 0.0f, -9.5f, 15.2f), 1.55f, M_STEEL, 0);
  // Welded center gusset & hazard warning tips
  mell(m, 0.0f, 0.0f, 8.2f, 2.8f, 2.8f, 2.8f, M_RUST_RED, 0);
  mell(m,  9.2f,  6.3f, 15.0f, 1.6f, 1.6f, 1.6f, M_HAZARD, 1);
  mell(m, -9.2f,  6.3f, 15.0f, 1.6f, 1.6f, 1.6f, M_HAZARD, 1);
  mell(m,  0.0f, -9.2f, 15.0f, 1.6f, 1.6f, 1.6f, M_HAZARD, 1);
  mfinish(m); return m;
}

static void props_models_build(void) {
  for (int i = 0; i < 3; i++) T_poplar[i] = build_poplar(1234u + i * 7919u);
  for (int i = 0; i < 2; i++) T_pine[i]   = build_street_tree(4421u + i * 3313u);
  T_palm = build_palm();
  T_snowpine = build_snow_pine();

  P_hay = mnew(-17, 17, -17, 17, 0, 23);
  mell(P_hay, 0, 0, 4, 14.5f, 14.5f, 16, M_STRAW, 0);
  for (int k = 0; k < 3; k++) mbox(P_hay, -17, 17, -17, 17, 4.0f + k * 5.0f, 5.0f + k * 5.0f, M_STRAWD, 1);
  mell(P_hay, 0, 0, 19.5f, 5, 5, 2.6f, M_STRAWD, 0);
  for (int k = 0; k < 120; k++) {
    float a = rnd01(hash32(k * 31 + 5)) * TAU, z = rnd01(hash32(k * 17 + 9)) * 18.0f;
    mell(P_hay, cosf(a) * 13.5f, sinf(a) * 13.5f, z, 1.6f, 1.6f, 1.1f, (k & 3) ? M_STRAWD : M_WHITE, 1);
  }
  mfinish(P_hay);

  P_scare = build_scarecrow(1);
  P_scare_nohat = build_scarecrow(0);
  P_tractor = build_tractor(0); P_tractorB = build_tractor(1);

  P_pole = mnew(-9, 9, -2, 2, 0, 76);
  mbox(P_pole, -1.3f, 1.3f, -1.3f, 1.3f, 0, 72, M_POLE, 0);
  mbox(P_pole, -8, 8, -0.8f, 0.8f, 64, 66, M_WOOD, 0);
  mbox(P_pole, -7.6f, -6, -0.8f, 0.8f, 66, 68.5f, M_WHITE, 0);
  mbox(P_pole,  6, 7.6f, -0.8f, 0.8f, 66, 68.5f, M_WHITE, 0);
  mbox(P_pole, -0.8f, 0.8f, -0.8f, 0.8f, 72, 74, M_WHITE, 0);
  mbox(P_pole, -2, 2, -2, 2, 8, 9.5f, M_TDARK, 1);
  mfinish(P_pole);

  // Urban streetlight pole
  P_lamp = mnew(-3, 14, -3, 3, 0, 58);
  mbox(P_lamp, -1.3f, 1.3f, -1.3f, 1.3f, 0, 55, M_CONCD, 0);
  mbox(P_lamp, -1.8f, 1.8f, -1.8f, 1.8f, 0, 6, M_TDARK, 0);
  mbox(P_lamp, -1.0f, 11.0f, -1.0f, 1.0f, 53.5f, 55.5f, M_CONCD, 0);
  mbox(P_lamp, 7.5f, 12.5f, -1.8f, 1.8f, 52.0f, 54.0f, M_LAMP_GLOW, 0);
  mfinish(P_lamp);
  // v7 Hong Kong Shipping Containers (corrugated steel ribs) & Overhead Street Neon Archway!
  static const int cMats[3] = {M_CONTAINER_RED, M_CONTAINER_ORG, M_COBALT};
  for (int k = 0; k < 3; k++) {
    Model *cm = mnew(-20, 20, -10, 10, 0, 19);
    mbox(cm, -19, 19, -9, 9, 0, 18, cMats[k], 0);
    for (int x = -16; x <= 16; x += 4) mbox(cm, (float)x, (float)(x + 1.2f), -9.6f, 9.6f, 1, 17, M_DARK, 1);
    mbox(cm, 18.2f, 19.4f, -8, 8, 2, 16, M_WHITE, 1);
    mfinish(cm);
    P_container[k] = cm;
  }
  P_hk_arch = mnew(-44, 44, -6, 6, 0, 62);
  mbox(P_hk_arch, -42, -38, -3, 3, 0, 52, M_CHARCOAL, 0);
  mbox(P_hk_arch,  38,  42, -3, 3, 0, 52, M_CHARCOAL, 0);
  mbox(P_hk_arch, -38,  38, -4.5f, 4.5f, 42, 56, M_SIGN_BG, 0);
  mbox(P_hk_arch, -35, -12, -5.2f, 5.2f, 44, 54, M_HK_NEON_RED, 0);
  mbox(P_hk_arch, -10,  12, -5.2f, 5.2f, 44, 54, M_HK_NEON_JADE, 0);
  mbox(P_hk_arch,  14,  35, -5.2f, 5.2f, 44, 54, M_HK_NEON_GOLD, 0);
  mbox(P_hk_arch, -38,  38, -4.8f, 4.8f, 56, 58, M_HK_NEON_BLUE, 0);
  mfinish(P_hk_arch);

  P_car[0] = build_sedan(M_CAR_BLUE, 0);
  P_car[1] = build_sedan(M_CAR_YELLOW, 0);
  P_car[2] = build_sedan(M_CAR_WHITE, 0);
  P_carB   = build_sedan(M_DARK, 1);

  P_barricade = mnew(-11, 11, -4, 4, 0, 10);
  mbox(P_barricade, -10, 10, -3.2f, 3.2f, 0, 8, M_CONC2, 0);
  mplane(P_barricade, -10, 10, 1, 4, 4, 9, v3(0, 2.5f, 6), vnorm(v3(0, 1, 0.5f)), 0, 2);
  mplane(P_barricade, -10, 10, -4, -1, 4, 9, v3(0, -2.5f, 6), vnorm(v3(0, -1, 0.5f)), 0, 2);
  mbox(P_barricade, -9, -5, -4, 4, 5, 8.2f, M_HAZARD, 1);
  mbox(P_barricade,  5,  9, -4, 4, 5, 8.2f, M_HAZARD, 1);
  mfinish(P_barricade);

  // Central Park stone fountain centerpiece
  P_fountain = mnew(-16, 16, -16, 16, 0, 26);
  mcyl(P_fountain, 0, 0, 0, 4, 14.0f, M_CONC1, 0);
  mcyl(P_fountain, 0, 0, 4, 15, 4.0f, M_CONC2, 0);
  mcyl(P_fountain, 0, 0, 13, 16, 9.0f, M_CONC1, 0);
  mcyl(P_fountain, 0, 0, 16, 23, 2.2f, M_CONC2, 0);
  mell(P_fountain, 0, 0, 23.5f, 3.0f, 3.0f, 2.5f, M_BGLASS_LIT, 0);
  mfinish(P_fountain);

  // School / Civic Flagpole with billowing national banner
  P_flagpole = mnew(-4, 22, -4, 4, 0, 74);
  mbox(P_flagpole, -4, 4, -4, 4, 0, 6, M_CONC1, 0);
  mcap(P_flagpole, v3(0, 0, 6), v3(0, 0, 71), 1.0f, M_CHROME, 0);
  mell(P_flagpole, 0, 0, 72.2f, 1.8f, 1.8f, 1.8f, M_GOLD, 0);
  mbox(P_flagpole, 1, 20, -1, 1, 56, 69, M_COBALT, 0);
  mbox(P_flagpole, 1, 20, -1.1f, 1.1f, 56, 61, M_GOLD, 0);
  mbox(P_flagpole, 3, 9, -1.2f, 1.2f, 62, 67, M_RED, 0);
  mfinish(P_flagpole);

  // School Soccer Goalpost Frame
  P_goal = mnew(-16, 16, -6, 6, 0, 16);
  mcap(P_goal, v3(-14, 0, 0), v3(-14, 0, 14), 1.0f, M_WHITE, 0);
  mcap(P_goal, v3( 14, 0, 0), v3( 14, 0, 14), 1.0f, M_WHITE, 0);
  mcap(P_goal, v3(-14, 0, 14), v3(14, 0, 14), 1.0f, M_WHITE, 0);
  mcap(P_goal, v3(-14, 0, 14), v3(-14, -5, 0), 0.8f, M_CONC1, 0);
  mcap(P_goal, v3( 14, 0, 14), v3( 14, -5, 0), 0.8f, M_CONC1, 0);
  mfinish(P_goal);

  // Red Alert Gold & Ruby Ore Crystal Clusters
  P_ore_gold = build_ore_cluster(M_ORE_GOLD, 90211u);
  P_ore_ruby = build_ore_cluster(M_ORE_RUBY, 44771u);

  // Modern Military Battlefield Fortification Props
  P_sandbag    = build_sandbag();
  P_howitzer   = build_howitzer();
  P_radar_dish = build_radar_dish();
  P_tank_trap  = build_tank_trap();
}

// ---------------------------------------------------------------- Active world props
typedef struct { float x, y, sc; int var, style; float bx, by, vx, vy; } TreeProp;
#define MAX_TREES 320
static TreeProp trees[MAX_TREES];
static int nTrees;

typedef struct { V3 p; float yaw; int kind, var, burnt, alive; float hp; } StaticProp;
enum {
  PROP_HAY = 0, PROP_SCARE, PROP_TRACTOR, PROP_POLE, PROP_LAMP, PROP_CAR,
  PROP_BARRICADE, PROP_FOUNTAIN, PROP_FLAGPOLE, PROP_GOAL, PROP_ORE_GOLD, PROP_ORE_RUBY,
  PROP_SANDBAG, PROP_HOWITZER, PROP_RADAR_DISH, PROP_TANK_TRAP,
  PROP_CONTAINER, PROP_HK_ARCH
};
#define MAX_PROPS 680
static StaticProp props[MAX_PROPS];
static int nProps;
static float scareBend[2], scareVel[2];
static int scareHat = 1;

static void add_tree(float x, float y, float sc, int style, int var) {
  if (nTrees >= MAX_TREES) return;
  TreeProp *tr = &trees[nTrees++];
  memset(tr, 0, sizeof *tr);
  tr->x = x; tr->y = y; tr->sc = sc; tr->style = style; tr->var = var;
}
static void add_prop(int kind, float x, float y, float yaw, int var) {
  if (nProps >= MAX_PROPS) return;
  StaticProp *p = &props[nProps++];
  memset(p, 0, sizeof *p);
  p->kind = kind; p->p = v3(x, y, 0); p->yaw = yaw; p->var = var; p->alive = 1;
  p->hp = (kind == PROP_TRACTOR || kind == PROP_CAR) ? 45.0f :
          (kind == PROP_HOWITZER) ? 75.0f :
          (kind == PROP_BARRICADE || kind == PROP_SANDBAG || kind == PROP_TANK_TRAP) ? 60.0f :
          (kind == PROP_RADAR_DISH) ? 50.0f : 30.0f;
  if (kind == PROP_HAY) stamp(cutg, x, y, 15.0f, 1.0f, 0);
}

static void draw_wire(V3 a, V3 b) {
  int n = 64; float c[3]; hexlin(0x23252b, c);
  for (int i = 0; i < n; i++) {
    float t0 = i / (float)n, t1 = (i + 1) / (float)n;
    V3 p = v3(lerpf(a.x, b.x, t0), lerpf(a.y, b.y, t0), lerpf(a.z, b.z, t0) - 9.0f * 4.0f * t0 * (1.0f - t0));
    V3 q = v3(lerpf(a.x, b.x, t1), lerpf(a.y, b.y, t1), lerpf(a.z, b.z, t1) - 9.0f * 4.0f * t1 * (1.0f - t1));
    int sx, sy, qx, qy; float d, qd;
    proj(p.x, p.y, p.z, &sx, &sy, &d); proj(q.x, q.y, q.z, &qx, &qy, &qd);
    int m = abs(qx - sx) > abs(qy - sy) ? abs(qx - sx) : abs(qy - sy);
    if (m < 1) m = 1;
    if (m > 120) continue;
    for (int k = 0; k < m; k++) put(sx + (qx - sx) * k / m, sy + (qy - sy) * k / m, d, c[0], c[1], c[2], 0, O_FX);
  }
}

static void props_update_sim(float t, int *scareHatJustBlew, V3 *hatPos, V3 *hatVel) {
  *scareHatJustBlew = 0;
  for (int i = 0; i < nTrees; i++) {
    TreeProp *tr = &trees[i];
    if (tr->x < camX - 240.0f || tr->x > camX + W + 240.0f) continue;
    float g = wind_gust(tr->x, tr->y, t), ax, ay;
    field_vel(tr->x, tr->y, &ax, &ay);
    float tx = WDX * (2.0f + 9.0f * g) + ax * 0.10f + 1.5f * sinf(t * 2.3f + i);
    float ty = WDY * (2.0f + 9.0f * g) + ay * 0.10f;
    tr->vx += (30.0f * (tx - tr->bx) - 3.2f * tr->vx) * DT;
    tr->vy += (30.0f * (ty - tr->by) - 3.2f * tr->vy) * DT;
    tr->bx += tr->vx * DT; tr->by += tr->vy * DT;
  }
  for (int i = 0; i < nProps; i++) {
    StaticProp *p = &props[i];
    if (!p->alive) continue;
    if (p->kind == PROP_SCARE) {
      float g = wind_gust(p->p.x, p->p.y, t), ax, ay;
      field_vel(p->p.x, p->p.y, &ax, &ay);
      float tx = WDX * 2.5f * g + ax * 0.09f, ty = WDY * 2.5f * g + ay * 0.09f;
      scareVel[0] += (60.0f * (tx - scareBend[0]) - 4.0f * scareVel[0]) * DT;
      scareVel[1] += (60.0f * (ty - scareBend[1]) - 4.0f * scareVel[1]) * DT;
      scareBend[0] += scareVel[0] * DT; scareBend[1] += scareVel[1] * DT;
      if (scareHat && sqrtf(ax * ax + ay * ay) > 70.0f) {
        scareHat = 0;
        *scareHatJustBlew = 1;
        *hatPos = vadd(p->p, v3(0, 0, 26));
        *hatVel = v3(ax * 0.9f, ay * 0.9f, 80.0f);
      }
    } else if (p->kind == PROP_LAMP && nightFactor > 0.1f) {
      float lx = p->p.x + cosf(p->yaw) * 10.0f, ly = p->p.y + sinf(p->yaw) * 10.0f;
      float k = nightFactor * 1.15f;
      add_light(v3(lx, ly, 46.0f), 1.35f * k, 0.98f * k, 0.45f * k, 118.0f);
    } else if (p->kind == PROP_FOUNTAIN) {
      // Fountain gently ripples park pond
      if ((frameN & 7) == 0) stamp_ripple(p->p.x, p->p.y, 18.0f, 0.55f);
    } else if (p->kind == PROP_ORE_GOLD || p->kind == PROP_ORE_RUBY) {
      if (p->p.x >= camX - 180.0f && p->p.x <= camX + W + 180.0f &&
          p->p.y >= camY / SY - 140.0f && p->p.y <= (camY + H) / SY + 180.0f) {
        float wave = 0.5f + 0.5f * sinf(t * 4.2f + i * 2.37f);
        float glint = (wave > 0.88f) ? (wave - 0.88f) * 8.33f : 0.0f;
        if (glint > 0.15f || (nightFactor > 0.15f && (i & 3) == 0)) {
          float k = 0.36f * nightFactor * (0.6f + 0.4f * wave) + 0.45f * glint;
          if (p->kind == PROP_ORE_GOLD)
            add_light(v3(p->p.x, p->p.y, 11.0f), 1.15f * k, 0.88f * k, 0.18f * k, 52.0f);
          else
            add_light(v3(p->p.x, p->p.y, 11.0f), 1.25f * k, 0.22f * k, 0.48f * k, 56.0f);
        }
      }
    } else if (p->kind == PROP_RADAR_DISH && nightFactor > 0.1f) {
      if (p->p.x >= camX - 180.0f && p->p.x <= camX + W + 180.0f &&
          p->p.y >= camY / SY - 140.0f && p->p.y <= (camY + H) / SY + 180.0f) {
        float blink = 0.55f + 0.45f * sinf(t * 6.5f + i * 1.9f);
        float k = nightFactor * blink;
        add_light(v3(p->p.x, p->p.y, 18.0f), 0.20f * k, 1.35f * k, 0.40f * k, 64.0f);
      }
    }
  }
}

static void props_draw_all(int shadowOnly, float t) {
  flashAmt = 0.0f; mscale = 1.0f;
  for (int i = 0; i < nTrees; i++) {
    TreeProp *tr = &trees[i];
    if (tr->x < camX - 240.0f || tr->x > camX + W + 120.0f ||
        tr->y < camY / SY - 180.0f || tr->y > (camY + H) / SY + 220.0f) continue;
    mscale = tr->sc * 0.50f;
    shear[0] = tr->bx; shear[1] = tr->by;
    shear[2] = (tr->style == 0 ? 120.0f : (tr->style == 2 ? 78.0f : (tr->style == 3 ? 90.0f : 72.0f))) * tr->sc * 0.50f;
    cloudNow = cloud_shade(tr->x, tr->y, t);
    Model *tm = (tr->style == 0) ? T_poplar[tr->var % 3] :
                (tr->style == 1) ? T_pine[tr->var % 2] :
                (tr->style == 2) ? T_palm : T_snowpine;
    draw_model(tm, xf(rotZ(i * 1.7f), v3(tr->x, tr->y, 0)), O_TREE, shadowOnly);
  }
  mscale = 1.0f; shear[2] = 0.0f;

  int lastPoleIdx = -1;
  for (int i = 0; i < nProps; i++) {
    const StaticProp *p = &props[i];
    if (!p->alive) continue;
    if (p->kind != PROP_POLE && (p->p.x < camX - 180.0f || p->p.x > camX + W + 180.0f ||
        p->p.y < camY / SY - 140.0f || p->p.y > (camY + H) / SY + 180.0f)) continue;
    cloudNow = cloud_shade(p->p.x, p->p.y, t);
    mscale = 0.50f;
    switch (p->kind) {
      case PROP_HAY:
        draw_model(P_hay, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_SCARE:
        shear[0] = scareBend[0]; shear[1] = scareBend[1]; shear[2] = 26.0f;
        draw_model(scareHat ? P_scare : P_scare_nohat, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        shear[2] = 0.0f;
        break;
      case PROP_TRACTOR:
        draw_model(p->burnt ? P_tractorB : P_tractor,
                   xf(m3mul(rotZ(p->yaw), rotX(p->burnt ? 0.16f : 0.0f)), p->p), O_PROP, shadowOnly);
        break;
      case PROP_POLE:
        draw_model(P_pole, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        if (!shadowOnly && lastPoleIdx >= 0) {
          V3 a = props[lastPoleIdx].p, b = p->p;
          if (hypotf(b.x - a.x, b.y - a.y) < 330.0f) {
            float ox = cosf(p->yaw) * 6.8f, oy = sinf(p->yaw) * 6.8f;
            draw_wire(v3(a.x + ox, a.y + oy, 34.5f), v3(b.x + ox, b.y + oy, 34.5f));
            draw_wire(v3(a.x - ox, a.y - oy, 34.5f), v3(b.x - ox, b.y - oy, 34.5f));
            draw_wire(v3(a.x, a.y, 37.0f), v3(b.x, b.y, 37.0f));
          }
        }
        lastPoleIdx = i;
        break;
      case PROP_LAMP:
        draw_model(P_lamp, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_CAR:
        draw_model(p->burnt ? P_carB : P_car[p->var % 3],
                   xf(m3mul(rotZ(p->yaw), rotX(p->burnt ? 0.14f : 0.0f)), p->p), O_PROP, shadowOnly);
        break;
      case PROP_BARRICADE:
        draw_model(P_barricade, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_FOUNTAIN:
        draw_model(P_fountain, xf(m3id(), p->p), O_PROP, shadowOnly);
        break;
      case PROP_FLAGPOLE:
        shear[0] = WDX * (2.5f + 2.5f * sinf(t * 4.5f + i));
        shear[1] = WDY * (2.5f + 2.5f * sinf(t * 4.5f + i));
        shear[2] = 72.0f;
        draw_model(P_flagpole, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        shear[2] = 0.0f;
        break;
      case PROP_GOAL:
        draw_model(P_goal, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_ORE_GOLD:
        mscale = 0.58f;
        draw_model(P_ore_gold, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_ORE_RUBY:
        mscale = 0.58f;
        draw_model(P_ore_ruby, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_SANDBAG:
        mscale = 0.56f;
        draw_model(P_sandbag, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_HOWITZER:
        mscale = 0.56f;
        draw_model(P_howitzer, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_RADAR_DISH:
        mscale = 0.56f;
        draw_model(P_radar_dish, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_TANK_TRAP:
        mscale = 0.56f;
        draw_model(P_tank_trap, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_CONTAINER:
        mscale = 0.72f;
        draw_model(P_container[p->var % 3], xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
      case PROP_HK_ARCH:
        mscale = 0.85f;
        draw_model(P_hk_arch, xf(rotZ(p->yaw), p->p), O_PROP, shadowOnly);
        break;
    }
  }
  mscale = 1.0f;
  cloudNow = 1.0f;
}

#endif // MODELS_PROPS_H
