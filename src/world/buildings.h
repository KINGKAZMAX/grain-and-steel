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
  BSTYLE_TESLA = 10,    // Soviet Tesla Coil: dark armored conical base, 3 copper/cyan induction rings, electric sphere!
  BSTYLE_PRISM = 11,    // Allied Prism Tower: sleek ivory & royal-cobalt tapered pedestal, glowing crystal prism & floating crown!
  BSTYLE_CONYARD = 12,  // Red Alert Construction Yard: yellow-black hazard apron, assembly bay, command deck & gantry crane!
  BSTYLE_ORE_REF = 13,  // Red Alert Ore Refinery: industrial hopper, twin golden ore silos, amber furnace pipes & unloading bay!
  BSTYLE_BARRACKS = 14, // Red Alert Barracks: fortified concrete bunker hall, corrugated roof, sandbag entrance, crimson/blue flag banner & warm doorway!
  BSTYLE_WARFACT = 15,  // Red Alert War Factory: colossal steel assembly hangar with hazard bay roll-up door, twin exhaust stacks & roof skylight!
  BSTYLE_SAM_SITE = 16, // Modern Patriot / SAM Air-Defense Battery: octagon pad, rotating radar box, quad tilted missile canisters w/ red warhead caps!
  BSTYLE_HELIPAD = 17,  // Modern Tactical Helipad: wide concrete apron with painted yellow 'H' inside circle, corner amber lights & air-control mini-tower!
  BSTYLE_CHRONO = 18,      // Iconic Red Alert Chronosphere superweapon: metallic ring platform, 4 arched bronze/chrome coils & pulsing Chrono-Blue sphere!
  BSTYLE_HK_NEON = 19,     // Hong Kong Kowloon neon tenement tower: protruding multi-color neon signs, AC boxes & bamboo scaffolding!
  BSTYLE_HK_BOC = 20,      // Iconic Central triangular glass prism skyscraper w/ glowing diagonal X-bracing trusses & twin spire masts!
  BSTYLE_SHATTERDOME = 21, // Pacific Rim Hong Kong Shatterdome Jaeger Hangar: ribbed steel dome, hazard blast doors & plasma launch bay!
  BSTYLE_HK_CRANE = 22,    // Towering Victoria Harbour crimson/white container gantry crane reaching out over the seawall!
  BSTYLE_COUNT = 23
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
  int allied;       // 0 = neutral/enemy, 1 = player-constructed allied base structure
  float x, y;       // world center
  float hx, hy, h;  // collision half-extents and height
  float hp, maxHp;
  float collapseT;  // 0..1 animation progress during collapse
  float tiltDirX, tiltDirY;
  float flash;
  int neonMat;      // M_NEON_CYAN, M_NEON_PINK, M_NEON_AMBER, M_FURNACE, or 0
  float fireCD, chargeK;
} Building;

#define MAX_BLDGS 280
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

static Model *build_bldg_tesla(int damaged) {
  Model *m = mnew(-18, 18, -18, 18, 0, 88);
  // Heavy dark octagonal armored bunker pad with Soviet red accent rim
  mbox(m, -16, 16, -16, 16, 0, 8, M_CONCD, 0);
  mbox(m, -14, 14, -17, 17, 0, 7, M_E_DARK, 0);
  mbox(m, -17, 17, -14, 14, 0, 7, M_E_DARK, 0);
  mbox(m, -16.5f, 16.5f, -11, 11, 4.5f, 7.2f, M_RUST_RED, 1);
  mbox(m, -11, 11, -16.5f, 16.5f, 4.5f, 7.2f, M_RUST_RED, 1);
  // Tapered armored conical pedestal + 4 heavy angled buttresses
  mcyl(m, 0, 0, 7, 18, 13.0f, M_E_DARK, 0);
  mcyl(m, 0, 0, 18, 25, 10.6f, M_CHARCOAL, 0);
  mcyl(m, 0, 0, 22.5f, 25.5f, 11.2f, M_RUST_RED, 0);
  mcyl(m, 0, 0, 25, 31, 8.2f, M_E_DARK, 0);
  for (int sx = -1; sx <= 1; sx += 2) for (int sy = -1; sy <= 1; sy += 2)
    mcap(m, v3(sx * 13.5f, sy * 13.5f, 5.0f), v3(sx * 6.5f, sy * 6.5f, 29.0f), 2.1f, M_E_ARMOR, 0);
  // Central HV steel core mast
  mcyl(m, 0, 0, 30, 68, 3.8f, M_GUN, 0);
  // 3 unmistakable glowing copper/cyan induction rings
  mcyl(m, 0, 0, 33.5f, 37.5f, 12.8f, M_COPPER, 0);
  mcyl(m, 0, 0, 36.8f, 39.2f, 12.0f, M_TESLA_ARC, 0);
  mcyl(m, 0, 0, 36.8f, 39.4f, 7.6f, M_GUN, 0);
  mcyl(m, 0, 0, 46.5f, 50.0f, 10.8f, M_COPPER, 0);
  mcyl(m, 0, 0, 49.4f, 51.8f, 10.1f, M_TESLA_ARC, 0);
  mcyl(m, 0, 0, 49.4f, 52.0f, 6.2f, M_GUN, 0);
  mcyl(m, 0, 0, 58.0f, 61.2f, 8.8f, M_COPPER, 0);
  mcyl(m, 0, 0, 60.6f, 62.8f, 8.2f, M_TESLA_ARC, 0);
  mcyl(m, 0, 0, 60.6f, 63.0f, 4.9f, M_GUN, 0);
  // Vertical copper coil bus bars connecting the induction rings
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(s * 5.6f, 0, 31), v3(s * 4.4f, 0, 61), 0.9f, M_COPPER, 0);
    mcap(m, v3(0, s * 5.6f, 31), v3(0, s * 4.4f, 61), 0.9f, M_COPPER, 0);
  }
  // Crowned electric chrome/tesla sphere with glowing cyan arc belt & electrodes
  mell(m, 0, 0, 72.5f, 7.8f, 7.8f, 7.8f, M_CHROME, 0);
  mcyl(m, 0, 0, 71.4f, 73.6f, 8.4f, M_TESLA_ARC, 0);
  mell(m, 0, 0, 72.5f, 7.6f, 7.6f, 7.6f, M_CHROME, 1);
  // Preserve glowing outer ring lip on the sphere equator
  for (int k = 0; k < 8; k++) {
    float a = k * (TAU / 8.0f);
    mell(m, cosf(a) * 8.2f, sinf(a) * 8.2f, 72.5f, 1.4f, 1.4f, 1.2f, M_TESLA_ARC, 0);
  }
  mcap(m, v3(0, 0, 79.0f), v3(0, 0, 84.5f), 1.4f, M_STEEL, 0);
  mell(m, 0, 0, 85.0f, 2.2f, 2.2f, 2.2f, M_TESLA_ARC, 0);
  if (damaged) {
    mell(m, 8, 7, 46, 9, 9, 11, 0, 2);
    mell(m, 8, 7, 46, 12, 12, 14, M_DARK, 1);
    mcap(m, v3(4, 4, 34), v3(10, 9, 50), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_prism(int damaged) {
  Model *m = mnew(-17, 17, -17, 17, 0, 86);
  // Sleek stepped ivory & royal-cobalt armored plinth
  mbox(m, -14, 14, -14, 14, 0, 6, M_IVORY, 0);
  mbox(m, -11, 11, -15.5f, 15.5f, 0, 5, M_ROYAL, 0);
  mbox(m, -15.5f, 15.5f, -11, 11, 0, 5, M_ROYAL, 0);
  mcyl(m, 0, 0, 5, 11, 12.2f, M_STEEL, 0);
  mcyl(m, 0, 0, 7, 9.2f, 12.7f, M_PRISM_CRYSTAL, 0);
  // Tapered ivory pedestal with cobalt collar rings
  mcyl(m, 0, 0, 11, 24, 10.0f, M_IVORY, 0);
  mcyl(m, 0, 0, 22, 25, 10.6f, M_ROYAL, 0);
  mcyl(m, 0, 0, 24, 38, 7.6f, M_IVORY, 0);
  mcyl(m, 0, 0, 36, 39, 8.2f, M_ROYAL, 0);
  mcyl(m, 0, 0, 38, 52, 5.4f, M_IVORY, 0);
  // 4 sleek royal-cobalt angled buttress fins
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(s * 12.0f, 0, 6), v3(s * 5.2f, 0, 48), 1.9f, M_ROYAL, 0);
    mcap(m, v3(0, s * 12.0f, 6), v3(0, s * 5.2f, 48), 1.9f, M_ROYAL, 0);
  }
  // Chrome reflector collar & 4 cradling prism prongs
  mcyl(m, 0, 0, 50, 54.5f, 7.6f, M_ROYAL, 0);
  mcyl(m, 0, 0, 54, 56.2f, 8.9f, M_CHROME, 0);
  for (int s = -1; s <= 1; s += 2) {
    mcap(m, v3(s * 6.5f, 0, 54), v3(s * 10.8f, 0, 63.5f), 1.2f, M_STEEL, 0);
    mcap(m, v3(0, s * 6.5f, 54), v3(0, s * 10.8f, 63.5f), 1.2f, M_STEEL, 0);
    mell(m, s * 10.8f, 0, 64.0f, 1.3f, 1.3f, 1.3f, M_CYAN, 0);
    mell(m, 0, s * 10.8f, 64.0f, 1.3f, 1.3f, 1.3f, M_CYAN, 0);
  }
  // Glowing octahedral crystal prism reflector (z=57..72)
  for (int z = 57; z <= 71; z++) {
    int r = 7 - abs(z - 64);
    for (int y = -r; y <= r; y++) for (int x = -r; x <= r; x++) {
      if (abs(x) + abs(y) <= r + 1) {
        uint8_t *p = mat_at(m, x, y, z);
        if (p) *p = (uint8_t)M_PRISM_CRYSTAL;
      }
    }
  }
  // Thin cobalt/chrome stabilizer band clamping equator
  mbox(m, -8.2f, 8.2f, -2.0f, 2.0f, 63.2f, 64.8f, M_ROYAL, 1);
  mbox(m, -2.0f, 2.0f, -8.2f, 8.2f, 63.2f, 64.8f, M_ROYAL, 1);
  // Floating crystal crown separated by clear air gap (z=75..84)!
  for (int z = 76; z <= 84; z++) {
    int r = 4 - abs(z - 80);
    for (int y = -r; y <= r; y++) for (int x = -r; x <= r; x++) {
      if (abs(x) + abs(y) <= r) {
        uint8_t *p = mat_at(m, x, y, z);
        if (p) *p = (uint8_t)M_PRISM_CRYSTAL;
      }
    }
  }
  for (int s = -1; s <= 1; s += 2) {
    mell(m, s * 5.6f, 0, 80.0f, 1.0f, 1.0f, 1.0f, M_GOLD, 0);
    mell(m, 0, s * 5.6f, 80.0f, 1.0f, 1.0f, 1.0f, M_GOLD, 0);
  }
  if (damaged) {
    mell(m, 7, 6, 36, 9, 8, 11, 0, 2);
    mell(m, 7, 6, 36, 12, 11, 14, M_DARK, 1);
    mcap(m, v3(4, 3, 24), v3(9, 8, 42), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_conyard(int damaged) {
  Model *m = mnew(-36, 36, -28, 28, 0, 68);
  // Wide reinforced concrete foundation + unmistakable yellow-black hazard apron!
  mbox(m, -35, 35, -27, 27, 0, 4.0f, M_CONCD, 0);
  for (int x = -35; x < 35; x += 5) {
    int hm = (((x + 35) / 5) & 1) ? M_DARK : M_HAZARD;
    mbox(m, (float)x, (float)(x + 5),  22.5f,  27.0f, 0.0f, 4.3f, hm, 0);
    mbox(m, (float)x, (float)(x + 5), -27.0f, -22.5f, 0.0f, 4.3f, hm, 0);
  }
  for (int y = -22; y < 22; y += 5) {
    int hm = (((y + 22) / 5) & 1) ? M_HAZARD : M_DARK;
    mbox(m, -35.0f, -30.5f, (float)y, (float)(y + 5), 0.0f, 4.3f, hm, 0);
    mbox(m,  30.5f,  35.0f, (float)y, (float)(y + 5), 0.0f, 4.3f, hm, 0);
  }
  // Central recessed assembly bay (left/center)
  mbox(m, -28, 6, -16, 18, 4.0f, 12.5f, M_CONC2, 0);
  mbox(m, -24, 2, -12, 14, 5.2f, 13.0f, 0, 2);
  mbox(m, -24, 2, -12, 14, 4.0f, 5.4f, M_E_DARK, 0);
  // Partially assembled steel ribs & glowing cyan welding floor lights
  for (int bx = -19; bx <= -3; bx += 8) {
    mbox(m, (float)bx, (float)(bx + 2.4f), -9, 10, 5.4f, 10.2f, M_STEEL, 0);
  }
  mbox(m, -20, -2, -2, 2, 5.4f, 7.6f, M_NEON_CYAN, 0);
  mbox(m, -28.5f, 6.5f, 14.5f, 18.5f, 11.0f, 13.0f, M_HAZARD, 1);
  // Right/rear fortified command deck with glowing blue visor & Red Alert red accents!
  mbox(m, 6, 29, -20, 12, 4.0f, 24.0f, M_CONC1, 0);
  mbox(m, 6, 29, -20, 12, 4.0f, 8.5f, M_CONCD, 0);
  mbox(m, 8, 27, -18, 10, 24.0f, 34.0f, M_ARMORL, 0);
  mbox(m, 7.5f, 27.5f, -18.5f, 10.5f, 33.0f, 36.0f, M_ROOF, 0);
  // Bold red command wing stripes & beacon
  mbox(m, 26.8f, 29.6f, -19, 11, 10.0f, 22.0f, M_RED, 0);
  mbox(m, 7.4f, 27.6f, -18.6f, -15.5f, 26.0f, 32.0f, M_RED, 0);
  // Glowing blue tactical command deck visor windows
  mbox(m, 10, 25, 9.2f, 11.2f, 25.5f, 30.8f, M_NEON_CYAN, 0);
  mbox(m, 11, 24, 11.2f, 12.6f, 13.0f, 19.0f, M_BGLASS_LIT, 0);
  mbox(m, 15, 22, 11.5f, 12.6f, 4.0f, 11.0f, M_E_DARK, 0);
  // Roof red warning dome + twin comm antennas
  mell(m, 22.5f, -11.0f, 37.8f, 2.5f, 2.5f, 2.2f, M_NEON_PINK, 0);
  mcap(m, v3(17, -15, 35), v3(17, -15, 53), 0.9f, M_STEEL, 0);
  mcap(m, v3(23, -15, 35), v3(23, -15, 48), 0.8f, M_STEEL, 0);
  // Front-right yellow transformer crate
  mbox(m, 16, 26, 15, 21, 4.0f, 11.5f, M_HAZARD, 0);
  mbox(m, 17, 25, 16, 20, 6.0f, 9.5f, M_E_DARK, 1);
  // Iconic angled steel gantry crane sweeping over assembly bay!
  mbox(m, -28, -16, -21, -11, 4.0f, 17.5f, M_E_DARK, 0);
  mbox(m, -30, -21, -22, -13, 15.0f, 24.5f, M_HAZARD, 0); // crane cab & counterweight
  mbox(m, -28.5f, -21.5f, -13.5f, -12.4f, 18.0f, 22.5f, M_BGLASS, 0);
  V3 b0L = v3(-23.0f, -16.5f, 17.0f), b1L = v3(-3.0f, 2.0f, 61.5f);
  V3 b0R = v3(-18.5f, -12.5f, 17.0f), b1R = v3( 0.5f, 5.5f, 61.5f);
  mcap(m, b0L, b1L, 1.5f, M_STEEL, 0);
  mcap(m, b0R, b1R, 1.5f, M_STEEL, 0);
  for (int k = 1; k <= 5; k++) {
    float f = k / 6.0f;
    V3 pL = vlerp(b0L, b1L, f), pR = vlerp(b0R, b1R, f);
    mcap(m, pL, pR, 1.0f, (k & 1) ? M_HAZARD : M_STEEL, 0);
  }
  // Crane tip pulley + hanging steel cable + yellow-black hook block centered over assembly bay!
  mcap(m, b1L, b1R, 1.8f, M_HAZARD, 0);
  mcap(m, v3(-1.2f, 3.8f, 60.5f), v3(-1.2f, 3.8f, 30.0f), 0.8f, M_DARK, 0);
  mbox(m, -4.0f, 1.6f, 1.0f, 6.6f, 25.0f, 30.5f, M_HAZARD, 0);
  mbox(m, -4.2f, 1.8f, 0.8f, 6.8f, 26.8f, 28.4f, M_DARK, 1);
  if (damaged) {
    mell(m, 20, 8, 26, 13, 12, 13, 0, 2);
    mell(m, 20, 8, 26, 16, 15, 16, M_DARK, 1);
    mcap(m, v3(14, 6, 18), v3(23, 11, 34), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_ore_ref(int damaged) {
  Model *m = mnew(-32, 32, -26, 26, 0, 66);
  // Industrial steel foundation pad
  mbox(m, -31, 31, -25, 25, 0, 4.0f, M_CONCD, 0);
  // Front-right unloading bay apron with yellow-black hazard striping
  for (int x = -3; x < 25; x += 4) {
    int hm = (((x + 3) / 4) & 1) ? M_DARK : M_HAZARD;
    mbox(m, (float)x, (float)(x + 4), 20.5f, 24.5f, 0.0f, 4.3f, hm, 0);
  }
  mbox(m, -3.5f, 0.0f, 8.0f, 22.0f, 4.0f, 19.5f, M_CONC2, 0);
  mbox(m, 21.5f, 25.0f, 8.0f, 22.0f, 4.0f, 19.5f, M_CONC2, 0);
  mbox(m, -3.5f, 25.0f, 8.0f, 22.0f, 18.0f, 22.0f, M_HAZARD, 0);
  mbox(m, 0.0f, 21.5f, 8.0f, 22.0f, 4.0f, 18.0f, M_E_DARK, 0); // recessed dump chute
  // Golden ore pile spilling inside the unloading bay!
  mell(m, 10.8f, 14.5f, 6.2f, 7.6f, 5.8f, 4.6f, M_ORE_GOLD, 0);
  mell(m, 13.5f, 12.5f, 9.0f, 3.0f, 2.5f, 2.6f, M_GOLD, 0);
  // Main industrial steel crusher hall
  mbox(m, -4, 26, -20, 12, 4.0f, 30.0f, M_STEEL, 0);
  mbox(m, -4.5f, 26.5f, -20.5f, 12.5f, 4.0f, 9.5f, M_CONCD, 0);
  mbox(m, -4.6f, 26.6f, -20.6f, 12.6f, 18.0f, 22.5f, M_RUST_RED, 1);
  // Glowing amber furnace grate windows on east wall
  mbox(m, 25.2f, 26.8f, -13.0f, -2.0f, 10.5f, 17.0f, M_FURNACE, 0);
  for (int gy = -11; gy <= -3; gy += 3)
    mbox(m, 25.8f, 27.1f, (float)gy, (float)(gy + 1.0f), 10.5f, 17.0f, M_DARK, 0);
  // Sloped open-top steel hopper rim overflowing with golden ore!
  mbox(m, 1, 21, -15, 5, 30.0f, 36.0f, M_CONCD, 0);
  mbox(m, -1.5f, 23.5f, -17.5f, 7.5f, 35.5f, 42.5f, M_E_DARK, 0);
  mbox(m, 1.5f, 20.5f, -14.5f, 4.5f, 36.5f, 43.2f, 0, 2);
  mell(m, 11.0f, -5.0f, 38.0f, 8.8f, 8.6f, 5.8f, M_ORE_GOLD, 0);
  mell(m, 13.8f, -3.0f, 42.2f, 2.5f, 2.2f, 2.2f, M_ORE_RUBY, 0);
  mell(m, 7.5f, -7.2f, 42.0f, 2.8f, 2.4f, 2.0f, M_GOLD, 0);
  // Twin gleaming golden ore silos with dark containment bands & domed gold caps!
  for (int s = -1; s <= 1; s += 2) {
    float sy = s * 10.0f;
    mcyl(m, -18.0f, sy, 4.0f, 10.0f, 9.2f, M_CONCD, 0);
    mcyl(m, -18.0f, sy, 10.0f, 42.0f, 8.2f, M_ORE_GOLD, 0);
    mcyl(m, -18.0f, sy, 18.0f, 20.5f, 8.7f, M_E_DARK, 0);
    mcyl(m, -18.0f, sy, 30.0f, 32.5f, 8.7f, M_E_DARK, 0);
    mcyl(m, -18.0f, sy, 40.0f, 42.5f, 8.7f, M_SILO_METAL, 0);
    mell(m, -18.0f, sy, 42.0f, 8.3f, 8.3f, 7.4f, M_GOLD, 0);
    // Steel buttress spine facing +y / -y
    mbox(m, -19.2f, -16.8f, sy - 9.0f, sy + 9.0f, 10.0f, 40.0f, M_SILO_METAL, 1);
  }
  // Glowing amber/gold furnace pipes bridging the twin silos into the crusher hopper!
  mcap(m, v3(-12.0f, -10.0f, 26.0f), v3(0.5f, -8.0f, 34.0f), 2.4f, M_COPPER, 0);
  mcap(m, v3(-12.0f,  10.0f, 26.0f), v3(0.5f,  4.0f, 34.0f), 2.4f, M_COPPER, 0);
  mell(m, -5.8f, -9.0f, 30.0f, 3.0f, 3.0f, 3.0f, M_NEON_AMBER, 0);
  mell(m, -5.8f,  7.0f, 30.0f, 3.0f, 3.0f, 3.0f, M_NEON_AMBER, 0);
  // Industrial smelter exhaust smokestack with glowing amber rim
  mcyl(m, 18.5f, -15.0f, 28.0f, 61.0f, 4.3f, M_CHARCOAL, 0);
  mcyl(m, 18.5f, -15.0f, 51.0f, 54.5f, 4.7f, M_HAZARD, 0);
  mcyl(m, 18.5f, -15.0f, 60.0f, 62.5f, 4.1f, M_FURNACE, 0);
  if (damaged) {
    mell(m, 12, 2, 34, 11, 10, 11, 0, 2);
    mell(m, 12, 2, 34, 14, 13, 14, M_DARK, 1);
    mcap(m, v3(8, -2, 24), v3(16, 6, 40), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_barracks(int damaged) {
  Model *m = mnew(-28, 28, -22, 22, 0, 56);
  // Concrete foundation pad
  mbox(m, -27, 27, -21, 21, 0, 4.0f, M_CONCD, 0);
  // Fortified concrete bunker hall + heavy armored lower skirt
  mbox(m, -24, 24, -15, 14, 4.0f, 26.0f, M_CONC2, 0);
  mbox(m, -25, 25, -16, 15, 4.0f, 10.0f, M_CONCD, 0);
  for (int rx = -20; rx <= 20; rx += 10) {
    mbox(m, (float)rx - 1.5f, (float)rx + 1.5f, -16.2f, 15.2f, 4.0f, 27.0f, M_CONC1, 0);
  }
  // Corrugated steel roof + ventilation hood
  mbox(m, -25.5f, 25.5f, -16.5f, 15.5f, 26.0f, 29.8f, M_ROOF, 0);
  for (int rx = -24; rx <= 22; rx += 3) {
    mbox(m, (float)rx, (float)rx + 1.5f, -15.5f, 14.5f, 29.8f, 31.8f, M_NAVY_GRAY, 0);
  }
  mbox(m, -15, -5, -7, 5, 31.0f, 36.0f, M_STEEL, 0);
  mbox(m, -13, -7, -5, 3, 35.5f, 37.5f, M_NAVY_DARK, 0);
  // Warm barracks doorway & flanking lit slit windows
  mbox(m, -7.5f, 7.5f, 13.0f, 16.5f, 4.0f, 19.5f, M_CONCD, 0);
  mbox(m, -4.5f, 4.5f, 14.2f, 16.8f, 4.0f, 16.2f, M_BGLASS_WARM, 0);
  mbox(m, -9.5f, 9.5f, 14.5f, 19.5f, 17.5f, 20.0f, M_STEEL, 0);
  mbox(m, -19.5f, -12.5f, 13.5f, 15.2f, 13.0f, 17.0f, M_BGLASS_WARM, 0);
  mbox(m,  12.5f,  19.5f, 13.5f, 15.2f, 13.0f, 17.0f, M_BGLASS_WARM, 0);
  // Bold crimson & royal-blue wall banner + rooftop flagpole!
  mbox(m, -19.5f, -11.5f, 14.8f, 16.2f, 19.5f, 25.0f, M_CRIMSON, 0);
  mbox(m, -15.5f, -11.5f, 15.0f, 16.3f, 19.5f, 25.0f, M_ROYAL, 0);
  mcap(m, v3(15.0f, 6.0f, 30.0f), v3(15.0f, 6.0f, 52.5f), 0.9f, M_CHROME, 0);
  mell(m, 15.0f, 6.0f, 53.5f, 1.5f, 1.5f, 1.5f, M_GOLD, 0);
  mbox(m, 16.0f, 26.5f, 5.2f, 6.8f, 40.5f, 51.0f, M_CRIMSON, 0);
  mbox(m, 16.0f, 26.5f, 5.1f, 6.9f, 40.5f, 45.5f, M_ROYAL, 0);
  mbox(m, 16.0f, 26.5f, 5.0f, 7.0f, 45.0f, 46.5f, M_GOLD, 0);
  // Sandbag fortification walls guarding the barracks entrance
  for (int side = -1; side <= 1; side += 2) {
    for (int row = 0; row < 3; row++) {
      float zc = 4.2f + row * 1.6f;
      for (int k = 0; k < 4; k++) {
        float bx = side * (7.2f + k * 4.2f + (row & 1) * 1.1f);
        float by = 18.2f - k * 0.4f;
        int sm = ((k + row) & 1) ? M_SANDBAG : M_KHAKI;
        mell(m, bx, by, zc, 2.5f, 1.6f, 1.2f, sm, 0);
      }
    }
  }
  if (damaged) {
    mell(m, -14, 10, 22, 11, 10, 11, 0, 2);
    mell(m, -14, 10, 22, 14, 13, 14, M_DARK, 1);
    mcap(m, v3(-18, 6, 14), v3(-10, 13, 28), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_warfact(int damaged) {
  Model *m = mnew(-36, 36, -28, 28, 0, 62);
  // Wide reinforced concrete foundation + front rollout hazard apron
  mbox(m, -35, 35, -27, 27, 0, 4.0f, M_CONCD, 0);
  for (int x = -22; x < 22; x += 4) {
    int hm = (((x + 22) / 4) & 1) ? M_DARK : M_HAZARD;
    mbox(m, (float)x, (float)(x + 4), 20.5f, 26.5f, 0.0f, 4.3f, hm, 0);
  }
  // Colossal steel vehicle assembly hangar body + heavy armored ribs
  mbox(m, -31, 31, -22, 18, 4.0f, 34.0f, M_NAVY_GRAY, 0);
  mbox(m, -32, 32, -23, 19, 4.0f, 9.5f, M_NAVY_DARK, 0);
  for (int rx = -28; rx <= 28; rx += 14) {
    mbox(m, (float)rx - 2.0f, (float)rx + 2.0f, -23.0f, 19.0f, 4.0f, 35.0f, M_NAVY_DARK, 0);
  }
  mbox(m, -31.5f, 31.5f, -22.5f, 18.5f, 25.0f, 28.5f, M_STEEL, 1);
  // Stepped sloped hangar roof + glowing skylight bay
  mbox(m, -30, 30, -21, 17, 34.0f, 39.5f, M_E_DARK, 0);
  mbox(m, -28, 28, -16, 12, 38.5f, 42.5f, M_NAVY_DARK, 0);
  mbox(m, -18, 18, -7, 5, 41.5f, 44.5f, M_STEEL, 0);
  mbox(m, -16, 16, -5.5f, 3.5f, 42.2f, 44.8f, M_BGLASS_LIT, 0);
  for (int mx = -12; mx <= 12; mx += 6) {
    mbox(m, (float)mx - 0.6f, (float)mx + 0.6f, -6.0f, 4.0f, 43.0f, 45.0f, M_E_DARK, 0);
  }
  // Giant yellow-black hazard bay roll-up door + lit interior assembly bay!
  mbox(m, -20.5f, 20.5f, 15.5f, 19.8f, 4.0f, 29.5f, M_E_DARK, 0);
  mbox(m, -16.5f, 16.5f, 13.0f, 19.9f, 4.0f, 13.0f, 0, 2); // recessed open vehicle exit bay
  mbox(m, -16.5f, 16.5f, 10.5f, 14.5f, 4.0f, 14.0f, M_E_DARK, 0);
  mbox(m, -11.0f, 11.0f, 12.0f, 14.8f, 10.5f, 13.5f, M_NEON_AMBER, 0); // interior bay floodlight
  // Corrugated roll-up shutter above open doorway (z=13..25)
  mbox(m, -16.5f, 16.5f, 16.2f, 18.6f, 13.0f, 25.0f, M_STEEL, 0);
  for (int z = 14; z <= 24; z += 3) {
    mbox(m, -16.5f, 16.5f, 17.6f, 19.0f, (float)z, (float)z + 1.1f, M_NAVY_DARK, 0);
  }
  // Bold yellow-black hazard lintel beam over the bay door + side warning beacons
  for (int x = -18; x < 18; x += 4) {
    int hm = (((x + 18) / 4) & 1) ? M_HAZARD : M_DARK;
    mbox(m, (float)x, (float)(x + 4), 17.2f, 20.2f, 25.0f, 29.0f, hm, 0);
  }
  mell(m, -19.0f, 19.5f, 27.5f, 1.5f, 1.5f, 1.5f, M_E_VISOR, 0);
  mell(m,  19.0f, 19.5f, 27.5f, 1.5f, 1.5f, 1.5f, M_E_VISOR, 0);
  // Twin industrial exhaust stacks at the rear
  for (int sx = -1; sx <= 1; sx += 2) {
    float px = sx * 21.0f;
    mcyl(m, px, -15.0f, 34.0f, 58.0f, 4.0f, M_CHARCOAL, 0);
    mcyl(m, px, -15.0f, 48.0f, 51.5f, 4.4f, M_HAZARD, 0);
    mcyl(m, px, -15.0f, 55.0f, 58.5f, 2.5f, 0, 2);
  }
  if (damaged) {
    mell(m, 16, 10, 32, 13, 12, 13, 0, 2);
    mell(m, 16, 10, 32, 16, 15, 16, M_DARK, 1);
    mcap(m, v3(10, 6, 22), v3(20, 14, 38), 1.0f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_sam_site(int damaged) {
  Model *m = mnew(-22, 22, -22, 22, 0, 56);
  // Armored octagon concrete pad
  mbox(m, -18, 18, -12, 12, 0, 6.0f, M_CONCD, 0);
  mbox(m, -12, 12, -18, 18, 0, 6.0f, M_CONCD, 0);
  mcyl(m, 0, 0, 0, 6.0f, 18.2f, M_CONCD, 0);
  mcyl(m, 0, 0, 4.8f, 7.2f, 16.0f, M_CONC2, 0);
  mbox(m, -17.5f, 17.5f, -3.0f, 3.0f, 4.5f, 6.4f, M_HAZARD, 1);
  mbox(m, -3.0f, 3.0f, -17.5f, 17.5f, 4.5f, 6.4f, M_HAZARD, 1);
  // Turntable & olive/navy armored base
  mcyl(m, 0, 0, 7.0f, 12.5f, 11.2f, M_OLIVE_DRAB, 0);
  mbox(m, -10.5f, 10.5f, -9.5f, 9.5f, 11.5f, 17.0f, M_NAVY_DARK, 0);
  // Rotating radar box on left side with green radar screen & top tracking mast
  mbox(m, -12.5f, -3.5f, -7.5f, 4.5f, 17.0f, 27.5f, M_OLIVE_DRAB, 0);
  mbox(m, -11.5f, -4.5f, 3.6f, 5.0f, 19.0f, 25.0f, M_RADAR_GREEN, 0);
  mcap(m, v3(-8.0f, -2.0f, 27.5f), v3(-8.0f, -2.0f, 35.0f), 1.1f, M_STEEL, 0);
  mbox(m, -10.5f, -5.5f, -1.0f, 3.5f, 31.5f, 36.5f, M_NAVY_GRAY, 0);
  mell(m, -8.0f, -2.0f, 37.8f, 1.5f, 1.5f, 1.5f, M_RADAR_GREEN, 0);
  // Elevation cradle on right/center
  mbox(m, 1.0f, 11.0f, -7.0f, 6.0f, 16.5f, 23.5f, M_NAVY_GRAY, 0);
  // Quad tilted M_SAM_WHITE missile launch canisters with red warhead caps!
  for (int row = 0; row < 2; row++) {
    for (int col = 0; col < 2; col++) {
      float cx = 2.0f + col * 6.8f;
      float y0 = -8.5f - row * 2.2f, z0 = 18.5f + row * 6.2f;
      float y1 = 10.5f - row * 2.2f, z1 = 37.5f + row * 6.2f;
      V3 p0 = v3(cx, y0, z0), p1 = v3(cx, y1, z1);
      V3 pMid0 = vlerp(p0, p1, 0.35f), pMid1 = vlerp(p0, p1, 0.50f);
      V3 pCap0 = vlerp(p0, p1, 0.80f), pTip = vlerp(p0, p1, 1.04f);
      mcap(m, p0, p1, 2.5f, M_SAM_WHITE, 0);
      mcap(m, pMid0, pMid1, 2.75f, M_OLIVE_DRAB, 0);
      mcap(m, pCap0, pTip, 2.2f, M_RED, 0);
      mell(m, p0.x, p0.y, p0.z, 1.8f, 1.8f, 1.8f, M_E_DARK, 0);
    }
  }
  if (damaged) {
    mell(m, 8, 6, 30, 10, 10, 11, 0, 2);
    mell(m, 8, 6, 30, 13, 13, 14, M_DARK, 1);
    mcap(m, v3(4, 2, 18), v3(11, 8, 32), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_helipad(int damaged) {
  Model *m = mnew(-32, 32, -28, 28, 0, 44);
  // Wide raised concrete apron
  mbox(m, -31, 31, -27, 27, 0, 4.0f, M_CONCD, 0);
  mbox(m, -29, 29, -25, 25, 4.0f, 6.2f, M_CONC2, 0);
  // Hazard striping along front and back edges
  for (int x = -28; x < 18; x += 4) {
    int hm = (((x + 28) / 4) & 1) ? M_HAZARD : M_DARK;
    mbox(m, (float)x, (float)(x + 4),  22.5f,  25.0f, 4.2f, 6.4f, hm, 0);
    mbox(m, (float)x, (float)(x + 4), -25.0f, -22.5f, 4.2f, 6.4f, hm, 0);
  }
  // Crisp dark inner tarmac circle + painted yellow circle & 'H' centered at (-4, 0)
  mcyl(m, -4.0f, 0.0f, 5.2f, 6.5f, 18.2f, M_HELIPAD_YEL, 0);
  mcyl(m, -4.0f, 0.0f, 5.2f, 6.6f, 15.2f, M_CONCD, 0);
  mbox(m, -11.5f, -8.0f, -9.5f, 9.5f, 5.5f, 6.7f, M_HELIPAD_YEL, 0);
  mbox(m,   0.0f,  3.5f, -9.5f, 9.5f, 5.5f, 6.7f, M_HELIPAD_YEL, 0);
  mbox(m, -11.5f,  3.5f, -2.0f, 2.0f, 5.5f, 6.7f, M_HELIPAD_YEL, 0);
  // Corner blinking amber beacon bollards around the landing pad
  float lx[2] = {-27.0f, 17.5f}, ly[2] = {-23.0f, 23.0f};
  for (int ix = 0; ix < 2; ix++) for (int iy = 0; iy < 2; iy++) {
    mbox(m, lx[ix] - 1.5f, lx[ix] + 1.5f, ly[iy] - 1.5f, ly[iy] + 1.5f, 6.0f, 9.0f, M_NAVY_DARK, 0);
    mell(m, lx[ix], ly[iy], 10.2f, 1.4f, 1.4f, 1.4f, M_AMBER, 0);
  }
  // Side air-control mini-tower on east apron (x=20..30)
  mbox(m, 20.0f, 30.0f, -15.0f, 15.0f, 6.0f, 18.5f, M_NAVY_GRAY, 0);
  mbox(m, 20.0f, 30.5f, -15.5f, 15.5f, 6.0f, 9.5f, M_CONCD, 0);
  mbox(m, 20.5f, 24.5f, -12.0f, -6.0f, 8.0f, 14.5f, M_RED, 0); // fuel pump cabinet
  // Elevated glass-wrapped ATC control cab
  mbox(m, 19.0f, 30.0f, -9.0f, 9.0f, 18.5f, 29.0f, M_BGLASS_LIT, 0);
  mbox(m, 18.5f, 30.5f, -9.5f, 9.5f, 18.5f, 21.0f, M_NAVY_DARK, 0);
  mbox(m, 18.5f, 30.5f, -9.5f, 9.5f, 28.0f, 31.2f, M_NAVY_DARK, 0);
  // Roof comms antenna & beacon
  mcap(m, v3(24.5f, -4.0f, 31.0f), v3(24.5f, -4.0f, 41.5f), 0.8f, M_STEEL, 0);
  mbox(m, 22.0f, 27.0f, 2.0f, 6.0f, 31.0f, 34.5f, M_STEEL, 0);
  mell(m, 24.5f, -4.0f, 42.2f, 1.4f, 1.4f, 1.4f, M_AMBER, 0);
  if (damaged) {
    mell(m, 19, 6, 20, 11, 11, 12, 0, 2);
    mell(m, 19, 6, 20, 14, 14, 15, M_DARK, 1);
    mcap(m, v3(14, 3, 10), v3(23, 10, 24), 0.9f, M_REBAR, 0);
  }
  mfinish(m); return m;
}

static Model *build_bldg_chrono(int damaged) {
  Model *m = mnew(-28, 28, -28, 28, 0, 78);
  // Heavy octagonal foundation & raised circular metallic ring platform
  mbox(m, -25, 25, -17, 17, 0, 7.0f, M_NAVY_DARK, 0);
  mbox(m, -17, 17, -25, 25, 0, 7.0f, M_NAVY_DARK, 0);
  mcyl(m, 0, 0, 0, 8.5f, 25.5f, M_NAVY_GRAY, 0);
  mcyl(m, 0, 0, 8.5f, 13.0f, 23.0f, M_CHROME, 0);
  mcyl(m, 0, 0, 10.0f, 13.4f, 20.5f, M_ROYAL, 0);
  // Recessed glowing Chrono-Blue vortex floor + central chrome emitter core
  mcyl(m, 0, 0, 10.5f, 14.0f, 14.5f, M_CHRONO_BLUE, 0);
  mcyl(m, 0, 0, 12.0f, 22.0f, 6.8f, M_CHROME, 0);
  mcyl(m, 0, 0, 16.0f, 19.0f, 7.4f, M_CHRONO_BLUE, 0);
  // 4 monumental arched bronze & chrome coils converging onto the energy sphere!
  for (int k = 0; k < 4; k++) {
    float a = (k + 0.5f) * (TAU / 4.0f);
    float ca = cosf(a), sa = sinf(a);
    V3 p0 = v3(ca * 20.5f, sa * 20.5f, 11.0f);
    V3 p1 = v3(ca * 23.5f, sa * 23.5f, 28.0f);
    V3 p2 = v3(ca * 19.5f, sa * 19.5f, 46.0f);
    V3 p3 = v3(ca * 11.5f, sa * 11.5f, 56.5f);
    mcap(m, p0, p1, 2.7f, M_COPPER, 0);
    mcap(m, p1, p2, 2.3f, M_BRASS, 0);
    mcap(m, p2, p3, 1.9f, M_CHROME, 0);
    mell(m, p1.x, p1.y, p1.z, 3.0f, 3.0f, 2.4f, M_CHROME, 0);
    mell(m, p2.x, p2.y, p2.z, 2.4f, 2.4f, 2.0f, M_CHRONO_BLUE, 0);
    mell(m, p3.x, p3.y, p3.z, 2.2f, 2.2f, 2.2f, M_CHRONO_BLUE, 0);
    // Energy arc conduits linking coil tip to central sphere
    mcap(m, p3, v3(ca * 5.0f, sa * 5.0f, 50.5f), 0.9f, M_CHRONO_BLUE, 0);
  }
  // Blinding pulsing M_CHRONO_BLUE energy sphere + equatorial stabilizer ring + crown spire
  mell(m, 0, 0, 50.0f, 10.2f, 10.2f, 10.2f, M_CHRONO_BLUE, 0);
  mcyl(m, 0, 0, 48.8f, 51.2f, 11.5f, M_CHROME, 0);
  mell(m, 0, 0, 50.0f, 10.0f, 10.0f, 10.0f, M_CHRONO_BLUE, 1);
  mcap(m, v3(0, 0, 59.5f), v3(0, 0, 72.0f), 1.4f, M_CHROME, 0);
  mell(m, 0, 0, 73.5f, 2.4f, 2.4f, 2.4f, M_CHRONO_BLUE, 0);
  if (damaged) {
    mell(m, 14, 12, 34, 12, 12, 14, 0, 2);
    mell(m, 14, 12, 34, 15, 15, 17, M_DARK, 1);
    mcap(m, v3(10, 8, 18), v3(16, 14, 38), 1.0f, M_REBAR, 0);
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

  B_intact[BSTYLE_TESLA]     = build_bldg_tesla(0);
  B_damaged[BSTYLE_TESLA]    = build_bldg_tesla(1);
  B_rubble[BSTYLE_TESLA]     = build_bldg_rubble(16, 16, M_CHARCOAL);

  B_intact[BSTYLE_PRISM]     = build_bldg_prism(0);
  B_damaged[BSTYLE_PRISM]    = build_bldg_prism(1);
  B_rubble[BSTYLE_PRISM]     = build_bldg_rubble(15, 15, M_IVORY);

  B_intact[BSTYLE_CONYARD]   = build_bldg_conyard(0);
  B_damaged[BSTYLE_CONYARD]  = build_bldg_conyard(1);
  B_rubble[BSTYLE_CONYARD]   = build_bldg_rubble(32, 24, M_CONC2);

  B_intact[BSTYLE_ORE_REF]   = build_bldg_ore_ref(0);
  B_damaged[BSTYLE_ORE_REF]  = build_bldg_ore_ref(1);
  B_rubble[BSTYLE_ORE_REF]   = build_bldg_rubble(28, 22, M_STEEL);

  B_intact[BSTYLE_BARRACKS]  = build_bldg_barracks(0);
  B_damaged[BSTYLE_BARRACKS] = build_bldg_barracks(1);
  B_rubble[BSTYLE_BARRACKS]  = build_bldg_rubble(24, 18, M_CONC2);

  B_intact[BSTYLE_WARFACT]   = build_bldg_warfact(0);
  B_damaged[BSTYLE_WARFACT]  = build_bldg_warfact(1);
  B_rubble[BSTYLE_WARFACT]   = build_bldg_rubble(32, 24, M_NAVY_GRAY);

  B_intact[BSTYLE_SAM_SITE]  = build_bldg_sam_site(0);
  B_damaged[BSTYLE_SAM_SITE] = build_bldg_sam_site(1);
  B_rubble[BSTYLE_SAM_SITE]  = build_bldg_rubble(18, 18, M_OLIVE_DRAB);

  B_intact[BSTYLE_HELIPAD]   = build_bldg_helipad(0);
  B_damaged[BSTYLE_HELIPAD]  = build_bldg_helipad(1);
  B_rubble[BSTYLE_HELIPAD]   = build_bldg_rubble(28, 24, M_CONC1);

  B_intact[BSTYLE_CHRONO]    = build_bldg_chrono(0);
  B_damaged[BSTYLE_CHRONO]   = build_bldg_chrono(1);
  B_rubble[BSTYLE_CHRONO]    = build_bldg_rubble(24, 24, M_NAVY_DARK);

  // ---- v7 Hong Kong & Pacific Rim Landmark Builders!
  static const int hkNeons[5] = {M_HK_NEON_RED, M_HK_NEON_JADE, M_HK_NEON_GOLD, M_HK_NEON_BLUE, M_HK_NEON_MAG};
  for (int dmg = 0; dmg < 2; dmg++) {
    // 19: Kowloon Neon High-Rise + Bamboo Scaffolding + Shopfront Awning + Protruding Multi-Color Neon Signs
    Model *m = mnew(-26, 26, -22, 22, 0, 108);
    mbox(m, -18, 18, -14, 14, 0, 96, M_CONCD, 0);
    // Glowing ground-floor Hong Kong street arcade shopfronts!
    mbox(m, -17, 17, 13.8f, 16.5f, 0, 6.5f, M_HK_NEON_GOLD, 0);
    mbox(m, -14, 14, 14.2f, 16.8f, 6.2f, 7.6f, M_HK_NEON_RED, 0);
    // Warm/cool apartment grid & protruding AC condenser boxes
    for (int f = 0; f < 8; f++) {
      float z0 = 8.0f + f * 10.5f;
      for (int bx = -14; bx <= 10; bx += 6) {
        int h = ((f * 13 + bx * 5) & 7);
        int gm = (h == 0 || h == 3) ? M_BGLASS_WARM : (h == 5 ? M_BGLASS_LIT : M_HK_GLASS_DARK);
        mbox(m, (float)bx, (float)(bx + 4.2f), 13.6f, 14.8f, z0, z0 + 6.0f, gm, 0);
        mbox(m, (float)bx, (float)(bx + 4.2f), -14.8f, -13.6f, z0, z0 + 6.0f, gm, 0);
        if (h & 1) mbox(m, (float)(bx + 1.0f), (float)(bx + 3.4f), 14.4f, 15.6f, z0 - 1.0f, z0 + 1.2f, M_CONC2, 0);
      }
    }
    // Iconic Hong Kong bamboo scaffolding patch on east flank
    for (int bz = 4; bz <= 56; bz += 10) mbox(m, 17.8f, 19.6f, -11.0f, 11.0f, (float)bz, (float)(bz + 1.0f), M_BAMBOO, 0);
    for (int by = -10; by <= 10; by += 6) mbox(m, 18.2f, 19.4f, (float)by, (float)(by + 1.0f), 2.0f, 58.0f, M_BAMBOO, 0);
    // 5 crisp framed Hong Kong neon signboards with dark metal backs & steel brackets!
    mbox(m, -25.8f, -17.5f, 4.4f, 6.2f, 22.0f, 58.0f, M_SIGN_BG, 0);
    mbox(m, -25.2f, -18.2f, 5.2f, 6.6f, 24.0f, 56.0f, hkNeons[0], 0); // vertical crimson sign!
    mbox(m, -25.2f, -17.5f, -7.2f, -5.0f, 40.0f, 72.0f, M_SIGN_BG, 0);
    mbox(m, -24.6f, -18.4f, -6.4f, -4.6f, 42.0f, 70.0f, hkNeons[1], 0); // vertical jade sign!
    mbox(m, -14.2f, 12.2f, 14.8f, 18.8f, 15.5f, 22.8f, M_SIGN_BG, 0);
    mbox(m, -13.0f, 11.0f, 16.4f, 19.4f, 16.8f, 21.5f, hkNeons[2], 0); // horizontal gold arcade banner!
    mbox(m, 17.5f, 25.4f, 3.0f, 5.2f, 34.0f, 70.0f, M_SIGN_BG, 0);
    mbox(m, 18.4f, 24.6f, 4.0f, 5.8f, 36.0f, 68.0f, hkNeons[3], 0); // vertical electric blue sign!
    mbox(m, -10.4f, 10.4f, 14.8f, 18.2f, 64.0f, 72.4f, M_SIGN_BG, 0);
    mbox(m, -9.2f, 9.2f, 16.2f, 18.8f, 65.5f, 70.8f, hkNeons[4], 0); // horizontal magenta signboard!
    // Rooftop water tank + steel antenna + red aviation blinker
    mbox(m, -14, -5, -10, -2, 96, 103, M_CONC2, 0);
    mcap(m, v3(8, 0, 96), v3(8, 0, 106), 0.9f, M_STEEL, 0);
    mell(m, 8, 0, 106.5f, 1.5f, 1.5f, 1.5f, M_HK_NEON_RED, 0);
    if (dmg) { mell(m, -8, 12, 52, 12, 12, 14, 0, 2); mell(m, -8, 12, 52, 15, 14, 16, M_DARK, 1); }
    mfinish(m);
    if (dmg == 0) B_intact[BSTYLE_HK_NEON] = m; else B_damaged[BSTYLE_HK_NEON] = m;
  }
  B_rubble[BSTYLE_HK_NEON] = build_bldg_rubble(20, 16, M_CONCD);

  for (int dmg = 0; dmg < 2; dmg++) {
    // 20: Iconic Bank of China / Central Prism Skyscraper (stepped triangular glass tower + luminous X-trusses!)
    Model *m = mnew(-24, 24, -22, 22, 0, 148);
    mbox(m, -21, 21, -19, 19, 0, 56, M_HK_GLASS_DARK, 0);
    mbox(m, -21, 0, -19, 19, 56, 86, M_HK_GLASS_DARK, 0);
    mbox(m, 0, 21, -19, 0, 56, 102, M_HK_GLASS_DARK, 0);
    mbox(m, -19, 0, -19, 0, 86, 122, M_HK_GLASS_DARK, 0);
    // Crisp silver-blue diagonal X-bracing steel trusses across every triangular glass facet!
    for (int z = 6; z <= 48; z += 18) {
      mcap(m, v3(-21, 19.2f, (float)z), v3(21, 19.2f, (float)(z + 18)), 1.05f, M_HK_STEEL_BLUE, 0);
      mcap(m, v3(21, 19.2f, (float)z), v3(-21, 19.2f, (float)(z + 18)), 1.05f, M_HK_STEEL_BLUE, 0);
      mcap(m, v3(21.2f, -19, (float)z), v3(21.2f, 19, (float)(z + 18)), 1.05f, M_HK_STEEL_BLUE, 0);
      mcap(m, v3(21.2f, 19, (float)z), v3(21.2f, -19, (float)(z + 18)), 1.05f, M_HK_STEEL_BLUE, 0);
    }
    // Crisp horizontal floor dividers + thin corner LED accent strips
    for (int z = 18; z <= 108; z += 18) {
      mbox(m, -21.3f, 21.3f, -19.3f, 19.3f, (float)z, (float)(z + 1.0f), M_HK_STEEL_BLUE, 1);
    }
    // Subtle cyan architectural edge frames & twin crown spires!
    mcap(m, v3(-21, 19.2f, 0), v3(-21, 19.2f, 86), 0.72f, M_HK_NEON_BLUE, 0);
    mcap(m, v3(21.2f, -19, 0), v3(21.2f, -19, 102), 0.72f, M_HK_NEON_BLUE, 0);
    mcap(m, v3(-19.2f, -19.2f, 0), v3(-19.2f, -19.2f, 122), 0.78f, M_HK_NEON_BLUE, 0);
    mcap(m, v3(-10, -10, 122), v3(-10, -10, 146), 1.1f, M_CHROME, 0);
    mcap(m, v3(10, -10, 102), v3(10, -10, 134), 1.0f, M_CHROME, 0);
    mell(m, -10, -10, 146.5f, 1.8f, 1.8f, 1.8f, M_HK_NEON_RED, 0);
    if (dmg) { mell(m, 10, 10, 44, 14, 14, 16, 0, 2); mell(m, 10, 10, 44, 17, 17, 19, M_DARK, 1); }
    mfinish(m);
    if (dmg == 0) B_intact[BSTYLE_HK_BOC] = m; else B_damaged[BSTYLE_HK_BOC] = m;
  }
  B_rubble[BSTYLE_HK_BOC] = build_bldg_rubble(24, 22, M_HK_STEEL_BLUE);

  for (int dmg = 0; dmg < 2; dmg++) {
    // 21: Pacific Rim Hong Kong Shatterdome Jaeger Hangar!
    Model *m = mnew(-44, 44, -30, 30, 0, 74);
    mbox(m, -42, 42, -26, 26, 0, 38, M_NAVY_DARK, 0);
    // Massive arched armored hangar dome ribs
    mell(m, 0, 0, 32, 40.0f, 24.0f, 28.0f, M_NAVY_GRAY, 0);
    for (int rx = -30; rx <= 30; rx += 12) {
      mbox(m, (float)(rx - 2), (float)(rx + 2), -27.5f, 27.5f, 0, 62.0f - fabsf((float)rx) * 0.45f, M_CHARCOAL, 0);
    }
    // Giant hazard-striped blast bay opening south toward Victoria Harbour + warm plasma bay glow!
    mbox(m, -18, 18, 22.0f, 27.2f, 0, 32, M_DARK, 0);
    mbox(m, -14, 14, 23.0f, 26.8f, 2, 26, M_JAEGER_PLASMA, 1);
    mbox(m, -21, -17, 25.0f, 28.0f, 0, 34, M_HAZARD, 0);
    mbox(m, 17, 21, 25.0f, 28.0f, 0, 34, M_HAZARD, 0);
    mbox(m, -21, 21, 25.0f, 28.0f, 32, 36, M_HAZARD, 0);
    // Control bridge tower & amber rooftop warning beacons
    mbox(m, -12, 12, -16, -2, 54, 68, M_STEEL, 0);
    mbox(m, -10, 10, -1, 0.5f, 59, 64, M_HK_NEON_BLUE, 0);
    mell(m, -32, 22, 42, 2.5f, 2.5f, 2.5f, M_HK_NEON_GOLD, 0);
    mell(m, 32, 22, 42, 2.5f, 2.5f, 2.5f, M_HK_NEON_GOLD, 0);
    if (dmg) { mell(m, 22, 8, 42, 16, 16, 18, 0, 2); mell(m, 22, 8, 42, 19, 19, 21, M_DARK, 1); }
    mfinish(m);
    if (dmg == 0) B_intact[BSTYLE_SHATTERDOME] = m; else B_damaged[BSTYLE_SHATTERDOME] = m;
  }
  B_rubble[BSTYLE_SHATTERDOME] = build_bldg_rubble(42, 26, M_NAVY_DARK);

  for (int dmg = 0; dmg < 2; dmg++) {
    // 22: Towering Victoria Harbour Container Gantry Crane reaching out over the water!
    Model *m = mnew(-16, 16, -34, 42, 0, 86);
    for (int sx = -11; sx <= 11; sx += 22) {
      mcap(m, v3((float)sx, -16, 0), v3((float)sx, -4, 62), 2.1f, M_TRED, 0);
      mcap(m, v3((float)sx, 14, 0), v3((float)sx, 4, 62), 2.1f, M_TRED, 0);
      mcap(m, v3((float)sx, -12, 24), v3((float)sx, 11, 24), 1.6f, M_WHITE, 0);
      mcap(m, v3((float)sx, -7, 46), v3((float)sx, 7, 46), 1.6f, M_WHITE, 0);
    }
    // Cross deck & massive outstretched steel boom over Victoria Harbour (+Y)
    mbox(m, -12, 12, -30, 40, 52, 57, M_TRED, 0);
    mbox(m, -5, 5, 16, 28, 45, 52, M_WHITE, 0); // operator cab
    mbox(m, -4, 4, 18, 26, 47, 51, M_GLASS, 0);
    mcap(m, v3(0, 0, 82), v3(0, 38, 56), 1.3f, M_STEEL, 0);
    mcap(m, v3(0, 0, 82), v3(0, -28, 56), 1.3f, M_STEEL, 0);
    mell(m, 0, 0, 84, 2.0f, 2.0f, 2.0f, M_HK_NEON_GOLD, 0);
    if (dmg) { mell(m, 4, 14, 34, 10, 12, 12, 0, 2); mell(m, 4, 14, 34, 13, 15, 15, M_DARK, 1); }
    mfinish(m);
    if (dmg == 0) B_intact[BSTYLE_HK_CRANE] = m; else B_damaged[BSTYLE_HK_CRANE] = m;
  }
  B_rubble[BSTYLE_HK_CRANE] = build_bldg_rubble(16, 20, M_TRED);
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
    case BSTYLE_TESLA:     return 0.68f;
    case BSTYLE_PRISM:     return 0.68f;
    case BSTYLE_CONYARD:   return 0.72f;
    case BSTYLE_ORE_REF:   return 0.68f;
    case BSTYLE_BARRACKS:  return 0.66f;
    case BSTYLE_WARFACT:   return 0.72f;
    case BSTYLE_SAM_SITE:  return 0.62f;
    case BSTYLE_HELIPAD:   return 0.72f;
    case BSTYLE_CHRONO:    return 0.72f;
    case BSTYLE_HK_NEON:   return 0.90f;
    case BSTYLE_HK_BOC:    return 0.96f;
    case BSTYLE_SHATTERDOME: return 0.92f;
    case BSTYLE_HK_CRANE:  return 0.94f;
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
    case BSTYLE_TESLA:     b->hx = 17 * sc; b->hy = 17 * sc; b->h =  84 * sc; b->maxHp = 210; b->neonMat = M_TESLA_ARC; break;
    case BSTYLE_PRISM:     b->hx = 16 * sc; b->hy = 16 * sc; b->h =  82 * sc; b->maxHp = 195; b->neonMat = M_PRISM_CRYSTAL; break;
    case BSTYLE_CONYARD:   b->hx = 35 * sc; b->hy = 27 * sc; b->h =  64 * sc; b->maxHp = 380; b->neonMat = M_NEON_CYAN; break;
    case BSTYLE_ORE_REF:   b->hx = 31 * sc; b->hy = 25 * sc; b->h =  62 * sc; b->maxHp = 260; b->neonMat = M_ORE_GOLD; break;
    case BSTYLE_BARRACKS:  b->hx = 27 * sc; b->hy = 21 * sc; b->h =  54 * sc; b->maxHp = 220; b->neonMat = M_BGLASS_WARM; break;
    case BSTYLE_WARFACT:   b->hx = 35 * sc; b->hy = 27 * sc; b->h =  58 * sc; b->maxHp = 340; b->neonMat = M_NEON_AMBER; break;
    case BSTYLE_SAM_SITE:  b->hx = 19 * sc; b->hy = 19 * sc; b->h =  46 * sc; b->maxHp = 200; b->neonMat = M_RADAR_GREEN; break;
    case BSTYLE_HELIPAD:   b->hx = 31 * sc; b->hy = 27 * sc; b->h =  42 * sc; b->maxHp = 220; b->neonMat = M_NEON_AMBER; break;
    case BSTYLE_CHRONO:    b->hx = 26 * sc; b->hy = 26 * sc; b->h =  74 * sc; b->maxHp = 320; b->neonMat = M_CHRONO_BLUE; break;
    case BSTYLE_HK_NEON:   b->hx = 22 * sc; b->hy = 18 * sc; b->h = 104 * sc; b->maxHp = 270; b->neonMat = M_HK_NEON_MAG; break;
    case BSTYLE_HK_BOC:    b->hx = 23 * sc; b->hy = 21 * sc; b->h = 144 * sc; b->maxHp = 480; b->neonMat = M_HK_NEON_BLUE; break;
    case BSTYLE_SHATTERDOME: b->hx = 44 * sc; b->hy = 28 * sc; b->h = 70 * sc; b->maxHp = 650; b->neonMat = M_JAEGER_PLASMA; break;
    case BSTYLE_HK_CRANE:  b->hx = 16 * sc; b->hy = 24 * sc; b->h =  82 * sc; b->maxHp = 260; b->neonMat = M_HK_NEON_GOLD; break;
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
    if (!shadowOnly && b->state != BSTATE_RUBBLE && b->state != BSTATE_COLLAPSING &&
        b->x >= camX - 240.0f && b->x <= camX + W + 240.0f &&
        b->y >= camY / SY - 200.0f && b->y <= (camY + H) / SY + 260.0f) {
      if (b->style == BSTYLE_TESLA) {
        float ch = clampf(b->chargeK, 0.0f, 1.5f);
        float pulse = 0.55f + 0.45f * sinf(t * (7.0f + ch * 14.0f) + i * 1.7f);
        float k = pulse * (0.28f + 0.42f * nightFactor + 1.45f * ch);
        add_light(v3(b->x, b->y, b->h * 0.90f), 0.35f * k, 1.05f * k, 1.55f * k, 68.0f + 58.0f * ch);
      } else if (b->style == BSTYLE_PRISM) {
        float ch = clampf(b->chargeK, 0.0f, 1.5f);
        float pulse = 0.60f + 0.40f * sinf(t * (6.2f + ch * 13.0f) + i * 2.1f);
        float k = pulse * (0.28f + 0.42f * nightFactor + 1.50f * ch);
        add_light(v3(b->x, b->y, b->h * 0.88f), 1.45f * k, 1.32f * k, 0.78f * k, 68.0f + 60.0f * ch);
      } else if (b->style == BSTYLE_ORE_REF) {
        float shimmer = 0.78f + 0.22f * sinf(t * 4.8f + i * 1.3f);
        float k = (0.30f + 0.55f * nightFactor) * shimmer;
        add_light(v3(b->x + b->hx * 0.28f, b->y + b->hy * 0.45f, 18.0f), 1.35f * k, 0.95f * k, 0.22f * k, 82.0f);
      } else if (b->style == BSTYLE_CHRONO) {
        float ch = clampf(b->chargeK, 0.0f, 1.5f);
        float pulse = 0.62f + 0.38f * sinf(t * (7.5f + ch * 12.0f) + i * 1.9f);
        float k = pulse * (0.55f + 0.55f * nightFactor + 1.25f * ch);
        add_light(v3(b->x, b->y, b->h * 0.68f), 0.25f * k, 0.95f * k, 1.75f * k, 96.0f + 56.0f * ch);
      } else if (nightFactor > 0.1f && b->neonMat) {
        if (b->style == BSTYLE_TOWER) {
          add_light(v3(b->x, b->y + b->hy + 10.0f, 104.0f), 0.35f * nightFactor, 1.1f * nightFactor, 1.35f * nightFactor, 110.0f);
        } else if (b->style == BSTYLE_APARTMENT || b->style == BSTYLE_SCHOOL || b->style == BSTYLE_COTTAGE || b->style == BSTYLE_BARRACKS) {
          add_light(v3(b->x, b->y + b->hy + 6.0f, 14.0f), 1.15f * nightFactor, 0.80f * nightFactor, 0.28f * nightFactor, b->style == BSTYLE_SCHOOL ? 105.0f : 78.0f);
        } else if (b->style == BSTYLE_FOUNDRY) {
          float pulse = 0.8f + 0.2f * sinf(t * 9.0f + i);
          add_light(v3(b->x, b->y + b->hy + 8.0f, 18.0f), 1.5f * pulse, 0.65f * pulse, 0.20f * pulse, 105.0f);
        } else if (b->style == BSTYLE_RADAR) {
          float blink = 0.5f + 0.5f * sinf(t * 7.5f + i);
          add_light(v3(b->x, b->y, 82.0f), 1.6f * blink, 0.25f * blink, 0.15f * blink, 75.0f);
        } else if (b->style == BSTYLE_CONYARD) {
          float blink = 0.6f + 0.4f * sinf(t * 5.0f + i);
          add_light(v3(b->x + b->hx * 0.3f, b->y + b->hy * 0.45f, 22.0f), 0.32f * nightFactor * blink, 1.05f * nightFactor * blink, 1.35f * nightFactor * blink, 96.0f);
        } else if (b->style == BSTYLE_WARFACT) {
          add_light(v3(b->x, b->y + b->hy + 4.0f, 14.0f), 1.35f * nightFactor, 0.88f * nightFactor, 0.28f * nightFactor, 100.0f);
        } else if (b->style == BSTYLE_SAM_SITE) {
          float blink = 0.50f + 0.50f * sinf(t * 8.0f + i * 1.7f);
          float k = nightFactor * blink;
          add_light(v3(b->x, b->y, b->h * 0.65f), 0.25f * k, 1.45f * k, 0.45f * k, 80.0f);
        } else if (b->style == BSTYLE_HELIPAD) {
          float blink = 0.55f + 0.45f * sinf(t * 6.0f + i * 1.3f);
          float k = nightFactor * blink;
          add_light(v3(b->x + b->hx * 0.65f, b->y, 24.0f), 1.45f * k, 0.92f * k, 0.22f * k, 94.0f);
        } else if (b->style == BSTYLE_HK_NEON) {
          int ci = i % 5;
          static const float hkLC[5][3] = {{1.55f,0.22f,0.34f},{0.18f,1.50f,0.86f},{1.55f,1.18f,0.24f},{0.22f,1.08f,1.60f},{1.48f,0.28f,1.55f}};
          float k = nightFactor * (0.85f + 0.15f * sinf(t * 5.2f + i));
          add_light(v3(b->x, b->y + b->hy + 8.0f, 34.0f), hkLC[ci][0] * k, hkLC[ci][1] * k, hkLC[ci][2] * k, 128.0f);
        } else if (b->style == BSTYLE_HK_BOC) {
          float k = nightFactor * 1.05f;
          add_light(v3(b->x, b->y + b->hy + 12.0f, 88.0f), 0.35f * k, 1.05f * k, 1.55f * k, 155.0f);
        } else if (b->style == BSTYLE_SHATTERDOME) {
          float k = 0.65f + 0.55f * nightFactor;
          add_light(v3(b->x, b->y + b->hy + 14.0f, 26.0f), 1.55f * k, 0.95f * k, 0.25f * k, 160.0f);
        } else if (b->style == BSTYLE_HK_CRANE) {
          float blink = 0.55f + 0.45f * sinf(t * 4.5f + i);
          add_light(v3(b->x, b->y, b->h), 1.55f * blink, 1.15f * blink, 0.25f * blink, 96.0f);
        }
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
