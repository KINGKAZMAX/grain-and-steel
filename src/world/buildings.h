// Multi-story destructible voxel city buildings, rural barns/silos, radar command towers,
// neon billboards, progressive damage, tilting/sinking collapse physics, and permanent rubble!
#ifndef WORLD_BUILDINGS_H
#define WORLD_BUILDINGS_H

#include "../models/materials.h"
#include "world.h"

typedef enum {
  BSTYLE_TOWER = 0,     // Neo-Pacific glass-and-concrete skyscraper with neon rooftop billboard
  BSTYLE_APARTMENT = 1, // Mid-rise concrete apartment block with lit windows & rooftop AC
  BSTYLE_WAREHOUSE = 2, // Nordic industrial brick warehouse / checkpoint depot
  BSTYLE_RADAR = 3,     // High-value military radar/comm tower (mission target!)
  BSTYLE_BARN = 4,      // Eastern rural red timber barn
  BSTYLE_SILO = 5,      // Cylindrical metallic grain / refinery silo
  BSTYLE_SANDFORT = 6,  // Sunsea Coalition sandstone fortress with copper dome
  BSTYLE_FOUNDRY = 7,   // Red Foundry brutalist steel mill with twin smokestacks & furnace glow
  BSTYLE_SCHOOL = 8,    // Two-story cream-stucco School Hall with terracotta roof & central clock tower!
  BSTYLE_COTTAGE = 9,   // Countryside village farmhouse with red pitched roof & smoking chimney!
  BSTYLE_COUNT = 10
} BldgStyle;

enum { BSTATE_INTACT = 0, BSTATE_DAMAGED, BSTATE_COLLAPSING, BSTATE_RUBBLE };

static Model *B_intact[BSTYLE_COUNT];
static Model *B_damaged[BSTYLE_COUNT];
static Model *B_rubble[BSTYLE_COUNT];

typedef struct {
  int active;
  BldgStyle style;
  int state;
  int isObjective;  // 1 = high-value enemy command/radar target
  float x, y;       // world center
  float hx, hy, h;  // collision half-extents and height
  float hp, maxHp;
  float collapseT;  // 0..1 animation progress during collapse
  float tiltDirX, tiltDirY;
  float flash;
  int neonMat;      // M_NEON_CYAN, M_NEON_PINK, M_NEON_AMBER, M_FURNACE, or 0
} Building;

#define MAX_BLDGS 160
static Building bldgs[MAX_BLDGS];
static int nBldgs;

static Model *build_bldg_tower(int damaged) {
  // Crisp architectural voxel skyscraper (38x32x84 @ 1.88x scale -> ~72x60x158px, 45% fewer voxels & ultra-sharp!)
  Model *m = mnew(-19, 19, -16, 16, 0, 92);
  mbox(m, -18, 18, -15, 15, 0, 76, M_CONC2, 0);
  for (int f = 0; f < 6; f++) {
    float z0 = 10.0f + f * 10.5f, z1 = z0 + 6.5f;
    for (int bx = -14; bx <= 10; bx += 7) {
      int lit = ((f * 7 + bx * 3) & 7);
      int wm = (lit == 0 || lit == 3) ? M_BGLASS_WARM : (lit == 1 || lit == 5) ? M_BGLASS_LIT : M_BGLASS;
      mbox(m, (float)bx, (float)(bx + 5), 13.8f, 15.4f, z0, z1, wm, 1);
      mbox(m, (float)bx, (float)(bx + 5), -15.4f, -13.8f, z0, z1, wm, 1);
    }
    for (int by = -11; by <= 7; by += 7) {
      int lit = ((f * 5 + by * 7) & 7);
      int wm = (lit == 1 || lit == 4) ? M_BGLASS_WARM : (lit == 2) ? M_BGLASS_LIT : M_BGLASS;
      mbox(m, 16.8f, 18.4f, (float)by, (float)(by + 5), z0, z1, wm, 1);
      mbox(m, -18.4f, -16.8f, (float)by, (float)(by + 5), z0, z1, wm, 1);
    }
    mbox(m, -18.5f, 18.5f, -15.5f, 15.5f, z0 - 1.6f, z0, M_CONC1, 0);
  }
  mbox(m, -17, 17, -14, 14, 0, 8, M_CONCD, 1);
  mbox(m, -6, 6, 13, 15.6f, 0, 7, M_BGLASS_WARM, 1);
  // Glowing mid-level & rooftop neon signs!
  mbox(m, -13, 13, 14.6f, 16.0f, 20, 24.5f, M_SIGN_BG, 0);
  mbox(m, -11, 11, 15.4f, 16.4f, 21.0f, 23.5f, M_NEON_CYAN, 0);
  mbox(m, 17.6f, 19.0f, -9, 9, 36, 40.5f, M_SIGN_BG, 0);
  mbox(m, 18.2f, 19.3f, -7, 7, 37.0f, 39.5f, M_NEON_PINK, 0);
  // Roof parapet, penthouse, neon billboard & antenna
  mbox(m, -18.5f, 18.5f, -15.5f, 15.5f, 75, 78, M_CONC1, 0);
  mbox(m, -16, 16, -13, 13, 76, 78.5f, M_ROOF, 0);
  mbox(m, -10, -1, -7, 3, 78, 84, M_CONCD, 0);
  mbox(m, -11, 11, 12, 14.8f, 78, 86, M_SIGN_BG, 0);
  mbox(m, -9.5f, 9.5f, 14.2f, 15.4f, 79.5f, 84.5f, M_NEON_CYAN, 0);
  mbox(m, -7.5f, 7.5f, 14.5f, 15.8f, 81.2f, 82.8f, M_NEON_PINK, 0);
  mcap(m, v3(9, -6, 78), v3(9, -6, 91), 0.9f, M_STEEL, 0);
  if (damaged) {
    mell(m, 12, 10, 66, 11, 11, 14, 0, 2);
    mell(m, -10, 11, 40, 8, 7, 9, 0, 2);
    mell(m, 12, 10, 66, 13, 13, 16, M_DARK, 1);
    mell(m, -10, 11, 40, 10, 9, 11, M_DARK, 1);
    mcap(m, v3(6, 7, 56), v3(12, 10, 68), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_apartment(int damaged) {
  Model *m = mnew(-25, 25, -20, 20, 0, 74);
  mbox(m, -23, 23, -18, 18, 0, 62, M_CONC1, 0);
  // Warm apartment windows + concrete balconies
  for (int f = 0; f < 4; f++) {
    float z0 = 10.0f + f * 12.5f, z1 = z0 + 6.5f;
    for (int bx = -18; bx <= 13; bx += 10) {
      int wm = ((f + bx) & 3) == 0 ? M_BGLASS_WARM : (((f * 3 + bx) & 3) == 1 ? M_BGLASS_LIT : M_BGLASS);
      mbox(m, (float)bx, (float)(bx + 6), 16.5f, 18.6f, z0, z1, wm, 1);
      mbox(m, (float)bx, (float)(bx + 6), -18.6f, -16.5f, z0, z1, wm, 1);
      // Balcony lip
      mbox(m, (float)(bx - 1), (float)(bx + 7), 18.0f, 19.6f, z0 - 2.0f, z0, M_CONC2, 0);
    }
    for (int by = -12; by <= 8; by += 10) {
      int wm = ((f + by) & 2) ? M_BGLASS_WARM : M_BGLASS;
      mbox(m, 21.5f, 23.6f, (float)by, (float)(by + 6), z0, z1, wm, 1);
      mbox(m, -23.6f, -21.5f, (float)by, (float)(by + 6), z0, z1, wm, 1);
    }
  }
  mbox(m, -23.5f, 23.5f, -18.5f, 18.5f, 61, 65, M_CONC2, 0);
  mbox(m, -20, 20, -15, 15, 62, 65.5f, M_ROOF, 0);
  mbox(m, -12, 0, -6, 6, 65, 71, M_CONCD, 0);
  mbox(m, 8, 16, 4, 12, 65, 70, M_STEEL, 0);
  // Small amber storefront neon sign on ground floor
  mbox(m, -10, 10, 17.5f, 19.2f, 6, 9, M_NEON_AMBER, 0);
  if (damaged) {
    mell(m, -15, 12, 54, 13, 12, 15, 0, 2);
    mell(m, -15, 12, 54, 16, 15, 18, M_DARK, 1);
    mell(m, 14, 14, 28, 9, 8, 9, 0, 2);
    mcap(m, v3(-12, 10, 42), v3(-18, 14, 56), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_warehouse(int damaged) {
  Model *m = mnew(-28, 28, -20, 20, 0, 46);
  mbox(m, -26, 26, -18, 18, 0, 32, M_BRICK, 0);
  // Concrete foundation + corner pilasters
  mbox(m, -26.5f, 26.5f, -18.5f, 18.5f, 0, 5, M_CONCD, 0);
  mbox(m, -26.5f, -22, -18.5f, 18.5f, 0, 33, M_BRICKD, 1);
  mbox(m,  22, 26.5f, -18.5f, 18.5f, 0, 33, M_BRICKD, 1);
  // Rolling steel bay doors
  mbox(m, -14, -2, 16.5f, 18.5f, 0, 18, M_CONCD, 0);
  mbox(m,  4,  16, 16.5f, 18.5f, 0, 18, M_CONCD, 0);
  for (int z = 3; z < 17; z += 3) {
    mbox(m, -14, -2, 17.8f, 18.8f, (float)z, (float)(z + 1), M_DARK, 1);
    mbox(m,   4, 16, 17.8f, 18.8f, (float)z, (float)(z + 1), M_DARK, 1);
  }
  // Upper industrial clerestory windows
  for (int x = -20; x <= 14; x += 8) {
    mbox(m, (float)x, (float)(x + 5), 17, 18.8f, 22, 27, M_BGLASS_WARM, 1);
  }
  // Sloped corrugated roof
  mbox(m, -27, 27, -19, 19, 32, 41, M_ROOF, 0);
  mplane(m, -28, 28, 0, 20, 32, 43, v3(0, 19, 32), vnorm(v3(0, 0.55f, 1)), 0, 2);
  mplane(m, -28, 28, -20, 0, 32, 43, v3(0, -19, 32), vnorm(v3(0, -0.55f, 1)), 0, 2);
  if (damaged) {
    mell(m, 10, 8, 34, 14, 12, 12, 0, 2);
    mell(m, 10, 8, 34, 17, 15, 15, M_DARK, 1);
    mcap(m, v3(4, 6, 24), v3(14, 10, 38), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_radar(int damaged) {
  Model *m = mnew(-20, 20, -20, 20, 0, 84);
  // Reinforced bunker base
  mbox(m, -18, 18, -18, 18, 0, 26, M_CONCD, 0);
  mbox(m, -19, 19, -19, 19, 0, 6, M_E_DARK, 0);
  mbox(m, -18.5f, 18.5f, -18.5f, 18.5f, 18, 21, M_HAZARD, 1);
  // Steel lattice mast + rotating dish + blinking red beacon!
  mbox(m, -6, 6, -6, 6, 26, 56, M_STEEL, 0);
  mbox(m, -4, 4, -4, 4, 28, 54, 0, 2); // hollow lattice look
  mbox(m, -10, 10, -10, 10, 54, 58, M_E_ARMOR, 0);
  mell(m, 4, 0, 68, 5.5f, 13.0f, 11.0f, M_WHITE, 0);
  mell(m, 7, 0, 68, 4.5f, 11.0f, 9.5f, 0, 2); // concave radar dish!
  mcap(m, v3(2, 0, 68), v3(12, 0, 68), 1.4f, M_RED, 0);
  mell(m, 0, 0, 80, 2.6f, 2.6f, 2.6f, M_E_VISOR, 0); // glowing red target beacon!
  if (damaged) {
    mell(m, 6, 6, 58, 11, 11, 12, 0, 2);
    mell(m, 6, 6, 58, 14, 14, 15, M_DARK, 1);
  }
  mfinish(m); return m;
}

static Model *build_bldg_barn(int damaged) {
  Model *m = mnew(-26, 26, -18, 18, 0, 46);
  mbox(m, -24, 24, -16, 16, 0, 26, M_BARN_RED, 0);
  // White trim & cross-braced barn doors
  mbox(m, -24.5f, -22.5f, -16.5f, 16.5f, 0, 26, M_WHITE, 1);
  mbox(m,  22.5f,  24.5f, -16.5f, 16.5f, 0, 26, M_WHITE, 1);
  mbox(m, -9, 9, 15, 17, 0, 17, M_WOODD, 0);
  mbox(m, -9, 9, 16.2f, 17.4f, 0, 1.5f, M_WHITE, 0);
  mbox(m, -9, 9, 16.2f, 17.4f, 15.5f, 17.0f, M_WHITE, 0);
  mbox(m, -1, 1, 16.2f, 17.4f, 0, 17.0f, M_WHITE, 0);
  // Pitched barn roof
  mbox(m, -26, 26, -18, 18, 26, 44, M_WOODD, 0);
  mplane(m, -27, 27, 0, 19, 26, 45, v3(0, 18, 26), vnorm(v3(0, 0.95f, 1)), 0, 2);
  mplane(m, -27, 27, -19, 0, 26, 45, v3(0, -18, 26), vnorm(v3(0, -0.95f, 1)), 0, 2);
  if (damaged) {
    mell(m, -10, 6, 30, 13, 12, 13, 0, 2);
    mell(m, -10, 6, 30, 16, 15, 16, M_DARK, 1);
  }
  mfinish(m); return m;
}

static Model *build_bldg_silo(int damaged) {
  Model *m = mnew(-16, 16, -16, 16, 0, 64);
  mcyl(m, 0, 0, 0, 48, 13.0f, M_SILO_METAL, 0);
  for (int z = 10; z < 46; z += 12) mcyl(m, 0, 0, (float)z, (float)(z + 1.4f), 13.5f, M_CONCD, 0);
  mell(m, 0, 0, 48, 13.2f, 13.2f, 12.0f, M_STEEL, 0);
  if (damaged) {
    mell(m, 7, 7, 42, 9, 9, 11, 0, 2);
    mell(m, 7, 7, 42, 12, 12, 14, M_DARK, 1);
  }
  mfinish(m); return m;
}

static Model *build_bldg_rubble(float hx, float hy, int matMain) {
  int ix = (int)ceilf(hx) + 4, iy = (int)ceilf(hy) + 4;
  Model *m = mnew(-ix, ix, -iy, iy, 0, 18);
  uint32_t st = (uint32_t)(hx * 71 + hy * 131 + matMain * 17);
  #define RND() (st = st * 1664525u + 1013904223u, (st >> 8) * (1.0f / 16777216.0f))
  for (int k = 0; k < 28; k++) {
    float ox = (RND() - 0.5f) * hx * 1.5f, oy = (RND() - 0.5f) * hy * 1.5f;
    float r = 4.0f + RND() * 7.5f, rz = 2.5f + RND() * 7.0f;
    int mt = (k % 4 == 0) ? M_DARK : (k % 3 == 0 ? M_RUBBLE : matMain);
    mell(m, ox, oy, 1.0f, r, r * 0.9f, rz, mt, 0);
  }
  for (int k = 0; k < 6; k++) {
    float ox = (RND() - 0.5f) * hx, oy = (RND() - 0.5f) * hy;
    float dx = (RND() - 0.5f) * 8.0f, dy = (RND() - 0.5f) * 8.0f, dz = 9.0f + RND() * 7.0f;
    mcap(m, v3(ox, oy, 2), v3(ox + dx, oy + dy, dz), 0.9f, M_REBAR, 0);
  }
  #undef RND
  mfinish(m); return m;
}

static Model *build_bldg_sandfort(int damaged) {
  Model *m = mnew(-24, 24, -20, 20, 0, 58);
  // Stepped sandstone bastion with corner turrets, cobalt banner, and gleaming copper dome!
  mbox(m, -22, 22, -18, 18, 0, 32, M_SANDSTONE, 0);
  mbox(m, -23, 23, -19, 19, 0, 6, M_SANDSTONED, 0);
  // Battlement crenelations along roof rim
  for (int x = -22; x <= 18; x += 6) {
    mbox(m, (float)x, (float)(x + 3.5f), 16.5f, 18.8f, 32, 36, M_SANDSTONE, 0);
    mbox(m, (float)x, (float)(x + 3.5f), -18.8f, -16.5f, 32, 36, M_SANDSTONE, 0);
  }
  // Arched dark desert slits + glowing warm doorway + cobalt royal stripe
  mbox(m, -6, 6, 16.5f, 19.0f, 0, 14, M_DARK, 0);
  mbox(m, -4, 4, 17.5f, 19.2f, 2, 12, M_BGLASS_WARM, 0);
  mbox(m, -22.5f, 22.5f, -18.5f, 18.5f, 22, 25.5f, M_COBALT, 1);
  // Copper central dome & corner towers
  mell(m, 0, 0, 34, 13.0f, 12.0f, 17.0f, M_COPPER, 0);
  mcap(m, v3(0, 0, 48), v3(0, 0, 56), 1.2f, M_GOLD, 0);
  for (int sx = -1; sx <= 1; sx += 2) for (int sy = -1; sy <= 1; sy += 2) {
    mcyl(m, sx * 19.0f, sy * 15.0f, 0, 38, 4.6f, M_SANDSTONED, 0);
    mell(m, sx * 19.0f, sy * 15.0f, 38, 4.8f, 4.8f, 4.2f, M_COPPER, 0);
  }
  if (damaged) {
    mell(m, 12, 10, 34, 13, 12, 14, 0, 2);
    mell(m, 12, 10, 34, 16, 15, 17, M_DARK, 1);
  }
  mfinish(m); return m;
}

static Model *build_bldg_foundry(int damaged) {
  Model *m = mnew(-26, 26, -20, 20, 0, 82);
  // Brutalist Red Foundry dieselpunk steel mill with snow-dusted roof, twin smokestacks & glowing blast furnace!
  mbox(m, -24, 24, -18, 18, 0, 38, M_CHARCOAL, 0);
  mbox(m, -24.5f, 24.5f, -18.5f, 18.5f, 0, 7, M_CONCD, 0);
  mbox(m, -24.6f, 24.6f, -18.6f, 18.6f, 24, 29, M_RUST_RED, 1);
  // Snow-capped sawtooth industrial roof
  mbox(m, -25, 25, -19, 19, 38, 42.5f, M_SNOW_ROOF, 0);
  // Glowing molten blast furnace bays facing +y!
  for (int bx = -16; bx <= 10; bx += 13) {
    mbox(m, (float)bx, (float)(bx + 7), 16.5f, 19.2f, 5, 18, M_FURNACE, 0);
    mbox(m, (float)(bx + 2), (float)(bx + 5), 18.0f, 19.5f, 5, 18, M_DARK, 0); // iron blast bars
  }
  // Twin giant smokestacks with red hazard bands
  mcyl(m, -13, -7, 38, 78, 4.8f, M_CONCD, 0);
  mcyl(m,  13, -7, 38, 74, 4.8f, M_CONCD, 0);
  mcyl(m, -13, -7, 66, 71, 5.1f, M_RUST_RED, 1);
  mcyl(m,  13, -7, 62, 67, 5.1f, M_RUST_RED, 1);
  if (damaged) {
    mell(m, -12, 6, 44, 14, 13, 16, 0, 2);
    mell(m, -12, 6, 44, 17, 16, 19, M_DARK, 1);
    mcap(m, v3(-10, 4, 30), v3(-16, 10, 46), 1.1f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_school(int damaged) {
  Model *m = mnew(-34, 34, -18, 18, 0, 68);
  // Warm cream neoclassical school building + red brick foundation + terracotta pitched roof
  mbox(m, -32, 32, -14, 14, 0, 32, M_STUCCO, 0);
  mbox(m, -32.6f, 32.6f, -14.6f, 14.6f, 0, 6, M_BRICK, 0);
  // Pitched terracotta roof over left & right classroom wings
  for (int z = 0; z < 11; z++) {
    float inset = z * 1.15f;
    mbox(m, -33 + inset * 0.4f, 33 - inset * 0.4f, -15.5f + inset, 15.5f - inset, 32 + z, 33.2f + z, M_TILE_ROOF, 0);
  }
  // Tall sunlit classroom windows (2 stories, front & back)
  for (int x = -28; x <= 22; x += 8) {
    if (x >= -6 && x <= 4) continue; // central portico
    for (int floor = 0; floor < 2; floor++) {
      float z0 = 9.0f + floor * 11.0f;
      int wmat = ((x + floor * 3) & 1) ? M_BGLASS_WARM : M_BGLASS;
      mbox(m, (float)x, (float)(x + 5), 12.8f, 14.6f, z0, z0 + 7.0f, wmat, 0);
      mbox(m, (float)x, (float)(x + 5), -14.6f, -12.8f, z0, z0 + 7.0f, wmat, 0);
    }
  }
  // Grand arched school portico + front entrance steps + blue campus banner
  mbox(m, -9, 9, 12, 17.5f, 0, 17, M_STUCCO, 0);
  mbox(m, -5, 5, 16.0f, 17.8f, 1, 11, M_WOODD, 0);
  mbox(m, -9.4f, 9.4f, 15.5f, 17.9f, 13.5f, 16.2f, M_COBALT, 0);
  // Central Clock Tower rising above roof + glowing round clock dial + copper bell spire!
  mbox(m, -8, 8, -8, 8, 32, 54, M_STUCCO, 0);
  mbox(m, -8.5f, 8.5f, -8.5f, 8.5f, 41, 43, M_BRICK, 0);
  mell(m, 0, 8.2f, 48.0f, 4.2f, 1.4f, 4.2f, M_CLOCK_FACE, 0);
  mbox(m, -0.6f, 0.6f, 8.6f, 9.6f, 48.0f, 51.0f, M_DARK, 0); // clock minute hand
  mbox(m, 0.0f, 2.8f, 8.6f, 9.6f, 47.4f, 48.6f, M_DARK, 0);  // clock hour hand
  for (int z = 0; z < 11; z++) {
    float r = 9.2f - z * 0.82f;
    mbox(m, -r, r, -r, r, 54 + z, 55.2f + z, M_TILE_ROOF, 0);
  }
  mcap(m, v3(0, 0, 62), v3(0, 0, 67), 0.9f, M_GOLD, 0);
  if (damaged) {
    mell(m, 18, 8, 28, 12, 10, 12, 0, 2);
    mell(m, 18, 8, 28, 15, 13, 15, M_DARK, 1);
    mcap(m, v3(14, 6, 20), v3(22, 12, 34), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_cottage(int damaged) {
  Model *m = mnew(-20, 20, -16, 16, 0, 38);
  // Warm countryside stucco cottage with timber trim, pitched red roof, porch & stone chimney
  mbox(m, -16, 16, -12, 12, 0, 18, M_STUCCO, 0);
  mbox(m, -16.5f, 16.5f, -12.5f, 12.5f, 0, 4, M_CONCD, 0);
  // Timber corner beams
  for (int sx = -1; sx <= 1; sx += 2) for (int sy = -1; sy <= 1; sy += 2)
    mbox(m, sx * 15.2f - 1.2f, sx * 15.2f + 1.2f, sy * 11.2f - 1.2f, sy * 11.2f + 1.2f, 4, 18, M_WOODD, 0);
  // Pitched terracotta roof
  for (int z = 0; z < 12; z++) {
    float inset = z * 1.05f;
    mbox(m, -17.5f, 17.5f, -13.5f + inset, 13.5f - inset, 18 + z, 19.2f + z, M_TILE_ROOF, 0);
  }
  // Brick chimney
  mbox(m, 7, 12, -5, 0, 20, 36, M_BRICK, 0);
  mbox(m, 6.5f, 12.5f, -5.5f, 0.5f, 35, 37, M_BRICKD, 0);
  // Warm glowing village windows & wooden door
  mbox(m, -11, -5, 11.2f, 12.6f, 7, 13.5f, M_BGLASS_WARM, 0);
  mbox(m,   5, 11, 11.2f, 12.6f, 7, 13.5f, M_BGLASS_WARM, 0);
  mbox(m, -2.5f, 2.5f, 11.4f, 12.6f, 1, 11, M_WOOD, 0);
  mbox(m, -4.5f, 4.5f, 12.0f, 15.5f, 11, 13, M_WOODD, 0); // cozy porch awning
  if (damaged) {
    mell(m, -8, 6, 20, 10, 9, 10, 0, 2);
    mell(m, -8, 6, 20, 12, 11, 12, M_DARK, 1);
  }
  mfinish(m); return m;
}

static void buildings_models_build(void) {
  B_intact[BSTYLE_TOWER]     = build_bldg_tower(0);
  B_damaged[BSTYLE_TOWER]    = build_bldg_tower(1);
  B_rubble[BSTYLE_TOWER]     = build_bldg_rubble(18, 15, M_CONC2);

  B_intact[BSTYLE_APARTMENT] = build_bldg_apartment(0);
  B_damaged[BSTYLE_APARTMENT]= build_bldg_apartment(1);
  B_rubble[BSTYLE_APARTMENT] = build_bldg_rubble(23, 18, M_CONC1);

  B_intact[BSTYLE_WAREHOUSE] = build_bldg_warehouse(0);
  B_damaged[BSTYLE_WAREHOUSE]= build_bldg_warehouse(1);
  B_rubble[BSTYLE_WAREHOUSE] = build_bldg_rubble(26, 18, M_BRICK);

  B_intact[BSTYLE_RADAR]     = build_bldg_radar(0);
  B_damaged[BSTYLE_RADAR]    = build_bldg_radar(1);
  B_rubble[BSTYLE_RADAR]     = build_bldg_rubble(18, 18, M_CONCD);

  B_intact[BSTYLE_BARN]      = build_bldg_barn(0);
  B_damaged[BSTYLE_BARN]     = build_bldg_barn(1);
  B_rubble[BSTYLE_BARN]      = build_bldg_rubble(24, 16, M_WOODD);

  B_intact[BSTYLE_SILO]      = build_bldg_silo(0);
  B_damaged[BSTYLE_SILO]     = build_bldg_silo(1);
  B_rubble[BSTYLE_SILO]      = build_bldg_rubble(13, 13, M_SILO_METAL);

  B_intact[BSTYLE_SANDFORT]  = build_bldg_sandfort(0);
  B_damaged[BSTYLE_SANDFORT] = build_bldg_sandfort(1);
  B_rubble[BSTYLE_SANDFORT]  = build_bldg_rubble(22, 18, M_SANDSTONE);

  B_intact[BSTYLE_FOUNDRY]   = build_bldg_foundry(0);
  B_damaged[BSTYLE_FOUNDRY]  = build_bldg_foundry(1);
  B_rubble[BSTYLE_FOUNDRY]   = build_bldg_rubble(24, 18, M_CHARCOAL);

  B_intact[BSTYLE_SCHOOL]    = build_bldg_school(0);
  B_damaged[BSTYLE_SCHOOL]   = build_bldg_school(1);
  B_rubble[BSTYLE_SCHOOL]    = build_bldg_rubble(30, 15, M_STUCCO);

  B_intact[BSTYLE_COTTAGE]   = build_bldg_cottage(0);
  B_damaged[BSTYLE_COTTAGE]  = build_bldg_cottage(1);
  B_rubble[BSTYLE_COTTAGE]   = build_bldg_rubble(16, 12, M_STUCCO);
}

static void buildings_clear(void) {
  memset(bldgs, 0, sizeof bldgs);
  nBldgs = 0;
}

static float bldg_scale_for(BldgStyle style) {
  // True Red Alert 2 panoramic diorama scale so whole multi-block cities, campuses & villages breathe in one wide view!
  switch (style) {
    case BSTYLE_TOWER:     return 0.90f;
    case BSTYLE_APARTMENT: return 0.62f;
    case BSTYLE_WAREHOUSE: return 0.60f;
    case BSTYLE_RADAR:     return 0.64f;
    case BSTYLE_BARN:      return 0.58f;
    case BSTYLE_SILO:      return 0.56f;
    case BSTYLE_SANDFORT:  return 0.64f;
    case BSTYLE_FOUNDRY:   return 0.68f;
    case BSTYLE_SCHOOL:    return 0.66f;
    case BSTYLE_COTTAGE:   return 0.56f;
    default: return 0.58f;
  }
}

static int add_building(BldgStyle style, float x, float y, int isObj) {
  if (nBldgs >= MAX_BLDGS) return -1;
  Building *b = &bldgs[nBldgs];
  memset(b, 0, sizeof *b);
  b->active = 1; b->style = style; b->state = BSTATE_INTACT;
  b->isObjective = isObj;
  b->x = x; b->y = y;
  float sc = bldg_scale_for(style);
  switch (style) {
    case BSTYLE_TOWER:     b->hx = 19 * sc; b->hy = 16 * sc; b->h = 86 * sc; b->maxHp = 260; b->neonMat = M_NEON_CYAN; break;
    case BSTYLE_APARTMENT: b->hx = 24 * sc; b->hy = 19 * sc; b->h =  66 * sc; b->maxHp = 190; b->neonMat = M_NEON_AMBER; break;
    case BSTYLE_WAREHOUSE: b->hx = 27 * sc; b->hy = 19 * sc; b->h =  42 * sc; b->maxHp = 160; b->neonMat = 0; break;
    case BSTYLE_RADAR:     b->hx = 19 * sc; b->hy = 19 * sc; b->h =  80 * sc; b->maxHp = 210; b->neonMat = M_E_VISOR; break;
    case BSTYLE_BARN:      b->hx = 25 * sc; b->hy = 17 * sc; b->h =  44 * sc; b->maxHp = 140; b->neonMat = 0; break;
    case BSTYLE_SILO:      b->hx = 14 * sc; b->hy = 14 * sc; b->h =  60 * sc; b->maxHp = 130; b->neonMat = 0; break;
    case BSTYLE_SANDFORT:  b->hx = 23 * sc; b->hy = 19 * sc; b->h =  54 * sc; b->maxHp = 240; b->neonMat = M_NEON_AMBER; break;
    case BSTYLE_FOUNDRY:   b->hx = 25 * sc; b->hy = 19 * sc; b->h =  78 * sc; b->maxHp = 270; b->neonMat = M_FURNACE; break;
    case BSTYLE_SCHOOL:    b->hx = 33 * sc; b->hy = 16 * sc; b->h =  64 * sc; b->maxHp = 240; b->neonMat = M_BGLASS_WARM; break;
    case BSTYLE_COTTAGE:   b->hx = 17 * sc; b->hy = 13 * sc; b->h =  34 * sc; b->maxHp = 110; b->neonMat = M_BGLASS_WARM; break;
    default: break;
  }
  b->hp = b->maxHp;
  stamp(cutg, x, y, maxf(b->hx, b->hy) + 6.0f, 1.0f, 0);
  return nBldgs++;
}

// Push circle (e.g. ground mech/tank/infantry) outside solid intact/damaged buildings
static void bldg_collide_circle(float *px, float *py, float rad) {
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (!b->active || b->state == BSTATE_RUBBLE) continue;
    float cx = clampf(*px, b->x - b->hx, b->x + b->hx);
    float cy = clampf(*py, b->y - b->hy, b->y + b->hy);
    float dx = *px - cx, dy = *py - cy;
    float d2 = dx * dx + dy * dy;
    if (d2 < rad * rad) {
      if (d2 > 1e-4f) {
        float d = sqrtf(d2);
        *px = cx + dx / d * rad;
        *py = cy + dy / d * rad;
      } else {
        float ex = (b->hx + rad) - fabsf(*px - b->x);
        float ey = (b->hy + rad) - fabsf(*py - b->y);
        if (ex < ey) *px = (*px < b->x) ? (b->x - b->hx - rad) : (b->x + b->hx + rad);
        else         *py = (*py < b->y) ? (b->y - b->hy - rad) : (b->y + b->hy + rad);
      }
    }
  }
}

// Check if 3D point hits a standing building (returns index or -1)
static int bldg_hit_point(V3 p) {
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (!b->active || b->state == BSTATE_RUBBLE || b->state == BSTATE_COLLAPSING) continue;
    if (p.z < b->h && fabsf(p.x - b->x) <= b->hx && fabsf(p.y - b->y) <= b->hy) return i;
  }
  return -1;
}

static void buildings_draw_all(int shadowOnly, float t) {
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (!b->active) continue;
    if (!shadowOnly && b->state != BSTATE_RUBBLE && nightFactor > 0.1f && b->neonMat) {
      if (b->style == BSTYLE_TOWER) {
        add_light(v3(b->x, b->y + b->hy + 10.0f, 104.0f), 0.35f * nightFactor, 1.1f * nightFactor, 1.35f * nightFactor, 110.0f);
      } else if (b->style == BSTYLE_APARTMENT || b->style == BSTYLE_SCHOOL || b->style == BSTYLE_COTTAGE) {
        add_light(v3(b->x, b->y + b->hy + 6.0f, 14.0f), 1.15f * nightFactor, 0.80f * nightFactor, 0.28f * nightFactor, b->style == BSTYLE_SCHOOL ? 105.0f : 78.0f);
      } else if (b->style == BSTYLE_FOUNDRY) {
        float pulse = 0.8f + 0.2f * sinf(t * 9.0f + i);
        add_light(v3(b->x, b->y + b->hy + 8.0f, 18.0f), 1.5f * pulse, 0.65f * pulse, 0.20f * pulse, 105.0f);
      } else if (b->style == BSTYLE_RADAR) {
        float blink = 0.5f + 0.5f * sinf(t * 7.5f + i);
        add_light(v3(b->x, b->y, 82.0f), 1.6f * blink, 0.25f * blink, 0.15f * blink, 75.0f);
      }
    }
    cloudNow = cloud_shade(b->x, b->y, t);
    flashAmt = b->flash;
    mscale = bldg_scale_for(b->style);
    if (b->state == BSTATE_RUBBLE) {
      draw_model_aligned(B_rubble[b->style], v3(b->x, b->y, 0.0f), O_PROP, shadowOnly);
    } else if (b->state == BSTATE_COLLAPSING) {
      float k = clampf(b->collapseT, 0.0f, 1.0f);
      float sink = k * k * b->h * 0.92f;
      float shakeX = sinf(t * 55.0f + i) * 2.2f * (1.0f - k);
      float shakeY = cosf(t * 48.0f + i) * 2.2f * (1.0f - k);
      shear[0] = b->tiltDirX * k * 24.0f;
      shear[1] = b->tiltDirY * k * 24.0f;
      shear[2] = b->h;
      clipZMin = 0.0f;
      draw_model_aligned(B_damaged[b->style], v3(b->x + shakeX, b->y + shakeY, -sink), O_BLDG, shadowOnly);
      clipZMin = -1e9f;
      shear[2] = 0.0f;
      if (k > 0.35f) draw_model_aligned(B_rubble[b->style], v3(b->x, b->y, 0.0f), O_PROP, shadowOnly);
    } else {
      Model *bm = (b->state == BSTATE_DAMAGED) ? B_damaged[b->style] : B_intact[b->style];
      draw_model_aligned(bm, v3(b->x, b->y, 0.0f), O_BLDG, shadowOnly);
    }
    mscale = 1.0f;
    flashAmt = 0.0f;
  }
  cloudNow = 1.0f;
}

#endif // WORLD_BUILDINGS_H
