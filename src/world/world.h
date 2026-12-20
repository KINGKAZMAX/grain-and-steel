// Multi-biome World Engine: Nature (Golden Wheat, Corn, Creek, Wildflowers), Transition (Highway Bridge,
// Suburbs), and City (Asphalt Avenues, Crosswalks, Sidewalks, Plazas, Central Park & Fountain).
// Includes 240Hz spring wind field, permanent lodging/burn/blood/cut/heat grids, 2D water ripples,
// drifting Bayer-stippled cloud shadows, and lock-free striped multi-threaded blade rasterization.
#ifndef WORLD_WORLD_H
#define WORLD_WORLD_H

#include "../engine/core.h"
#include "../engine/jobs.h"

#define WX 8192
#define WYD 6144
#define G 8
#define GW (WX / G)
#define GH (WYD / G)

static float bX[GH][GW], bY[GH][GW], vXg[GH][GW], vYg[GH][GW]; // elastic bend + velocity
static float fX[GH][GW], fY[GH][GW];                           // permanent plastic lodging, |f| <= 1
static float burn[GH][GW], blood[GH][GW], cutg[GH][GW], heat[GH][GW];
static float wRip[GH][GW], wRipV[GH][GW];                      // 2D water ripple height & velocity

typedef enum {
  MAP_HARVEST  = 0, // Op 1: Eastern Commonwealth — Vast Golden Wheat Frontier, Village & Twin Creeks
  MAP_CROSSING = 1, // Op 2: Nordic Iron Empire — Wheat Valley -> 3 River Bridges -> Town School & Suburbs
  MAP_SKYLINE  = 2, // Op 3: Neo-Pacific Metroplex — Dense Destructible Neon City + Central Park
  MAP_OASIS    = 3, // Op 4: Sunsea Coalition — Golden Desert Dunes, Oasis Lake & Sandstone Bastions
  MAP_FOUNDRY  = 4, // Op 5: Red Foundry Republic — Winter Snow Steppe, Frosted Wheat & Steel Mills
  MAP_GRAND    = 5, // Op 6: Starfield Grand Corridor — Seamless City + School Campus + Countryside Village!
  MAP_HONGKONG = 6, // Op 7: Hong Kong Victoria Harbour — Pacific Rim Neon Monsoon, Shatterdome & Kaiju Breach!
  MAP_COUNT    = 7
} MapId;

static MapId curMap = MAP_GRAND;

enum {
  T_WHEAT = 0,
  T_VERGE,
  T_ROAD,
  T_CORN,
  T_FARVERGE,
  T_WATER,
  T_BRIDGE,
  T_ASPHALT,
  T_SIDEWALK,
  T_PLAZA,
  T_PARK_GRASS,
  T_DIRT_PAD,
  T_SAND,
  T_SNOW,
  T_TRACK,
  T_SOCCER
};

// ---------------------------------------------------------------- map layouts
#define RX0 0.0f
#define RY0 440.0f
static const float RC = 0.98163f, RS = 0.19081f; // ~11 deg oblique rural road

static inline void layout(float x, float y, float *u, float *v) {
  float dx = x - RX0, dy = y - RY0;
  *u = dx * RC + dy * RS;
  *v = -dx * RS + dy * RC;
}
static inline void unlayout(float u, float v, float *x, float *y) {
  *x = RX0 + u * RC - v * RS;
  *y = RY0 + u * RS + v * RC;
}

// River center Y for Crossing map (8192x6144 continent-scale river valley)
static inline float crossing_river_y(float x) {
  return 2960.0f + 130.0f * sinf(x * 0.0014f + 0.5f) + 46.0f * sinf(x * 0.004f);
}

// Creek center X for Harvest map (8192x6144 vast eastern plains)
static inline float harvest_creek_x(float y) {
  return 4960.0f + 260.0f * sinf(y * 0.0015f + 0.3f) - (y - 2800.0f) * 0.22f;
}

// Gently curved Victoria Harbour shoreline Y bounds for MAP_HONGKONG
static inline void hk_harbour_bounds(float x, float *yNorth, float *ySouth) {
  float waveN = 68.0f * sinf(x * 0.0014f + 0.4f) + 26.0f * sinf(x * 0.0038f);
  float waveS = 74.0f * sinf(x * 0.0012f - 0.5f) + 28.0f * cosf(x * 0.0032f);
  *yNorth = 2280.0f + waveN;
  *ySouth = 3920.0f + waveS;
}

static inline int world_gtype(float x, float y) {
  if (curMap == MAP_HONGKONG) {
    // HONG KONG — VICTORIA HARBOUR & PACIFIC RIM MONSOON BATTLEFIELD (8192x6144):
    // North (y < yN): Kowloon / Mong Kok Neon Canyon + Kai Tak Container Terminal + Shatterdome Jaeger Hangar!
    // Center (yN..yS): Deep Storm-Tossed Victoria Harbour w/ Glowing Pacific Breach at (4096, 3090) & 3 Crossings!
    // South (y > yS): Central Waterfront Skyscrapers (Bank of China) + Causeway Bay + Victoria Peak Ridge!
    float yN, yS;
    hk_harbour_bounds(x, &yN, &yS);
    int onBridgeC = fabsf(x - 4096.0f) < 46.0f; // Grand Cross-Harbour Cable-Stayed / Tsing Ma Bridge!
    int onBridgeW = fabsf(x - 2120.0f) < 34.0f; // West Harbour Pier Causeway
    int onBridgeE = fabsf(x - 6180.0f) < 34.0f; // East Breakwater Causeway

    if (y > yN && y < yS) {
      if (onBridgeC || onBridgeW || onBridgeE) return T_BRIDGE;
      return T_WATER;
    }
    // Cross-Harbour Arterial Avenues & Waterfront Promenades
    int onV = onBridgeC || onBridgeW || onBridgeE || fabsf(x - 3180.0f) < 30.0f || fabsf(x - 5120.0f) < 30.0f;
    int onHN = fabsf(y - 980.0f) < 30.0f || fabsf(y - 1580.0f) < 32.0f || fabsf(y - 2160.0f) < 30.0f;
    int onHS = fabsf(y - 4340.0f) < 32.0f || fabsf(y - 5040.0f) < 30.0f;
    if (onV || (y <= yN && onHN) || (y >= yS && onHS)) return T_ASPHALT;

    // Shatterdome Jaeger Hangar & Kai Tak Container Terminal Concrete Apron (North Shore!)
    if (y <= yN && y > 1620.0f && x > 2680.0f && x < 5560.0f) return T_PLAZA;
    // Victoria Peak lush emerald mountain ridge in SW Hong Kong Island!
    if (y > 4720.0f && x < 2360.0f) return T_PARK_GRASS;
    // East Kowloon Hills green border
    if (y < 760.0f && (x < 1640.0f || x > 6540.0f)) return T_PARK_GRASS;
    // Central Harbourfront Promenade & Kowloon Seawall
    if ((y > yN - 96.0f && y <= yN) || (y >= yS && y < yS + 140.0f)) return T_SIDEWALK;
    // Dense concrete urban blocks everywhere else on Kowloon & Hong Kong Island
    return ((((int)x / 180 + (int)y / 180) & 1) == 0) ? T_PLAZA : T_SIDEWALK;
  }
  if (curMap == MAP_GRAND) {
    // MASSIVE 8192x6144 6-DISTRICT CONTINENTAL GRAND CORRIDOR:
    // NW: Industrial Docks & Canal | NE: Downtown Metropolis + Central Park | Center-West: Grand University Campus (2 Tracks!)
    // Center-South: Endless Golden Wheat Village & Creek | SE: Frontier Desert Oasis | Far West: Pine Valley!
    float creekY = 4860.0f + 115.0f * sinf(x * 0.0016f + 0.6f);
    float canalY = 1240.0f + 54.0f * sinf(x * 0.0018f);
    int onV0 = fabsf(x - 1680.0f) < 26.0f;
    int onV1 = fabsf(x - 3680.0f) < 34.0f; // Grand Central N-S Boulevard!
    int onV2 = fabsf(x - 4920.0f) < 32.0f;
    int onV3 = fabsf(x - 6160.0f) < 30.0f;
    int onV4 = fabsf(x - 7320.0f) < 26.0f;
    int onH0 = fabsf(y -  720.0f) < 28.0f;
    int onH1 = fabsf(y - 2180.0f) < 32.0f; // North Campus / Downtown Boulevard
    int onH2 = fabsf(y - 3560.0f) < 34.0f; // South Campus / Village Avenue!
    int onH3 = fabsf(y - 4420.0f) < 26.0f; // Frontier Southern Highway

    // Northern Industrial Canal (west of x=3680)
    if (x < 3720.0f && fabsf(y - canalY) < 62.0f) {
      if (onV0 || onV1 || fabsf(x - 2680.0f) < 26.0f) return T_BRIDGE;
      return T_WATER;
    }
    // Southern Countryside Creek (entire east-west span)
    if (fabsf(y - creekY) < 58.0f) {
      if (onV0 || onV1 || onV2 || onV3) return T_BRIDGE;
      return T_WATER;
    }
    // Continental Highway & Metropolis Avenue Grid
    if (onV1 || onH1 || onH2) return T_ASPHALT;
    if ((onV2 || onV3 || onV4 || onH0) && y < 3620.0f) return T_ASPHALT;
    if (onV0 && y < 3620.0f) return T_ASPHALT;
    if (onH3 && x > 3640.0f) return T_ASPHALT;
    if ((onV0 || onV2) && y >= 3560.0f) return T_ROAD;
    if (fabsf(y - 4180.0f - 36.0f * sinf(x * 0.0028f)) < 15.0f && x < 4900.0f) return T_ROAD;

    // GRAND UNIVERSITY & SCHOOL CAMPUS (Center-West: x=1730..3620, y=2230..3510)
    // Grounded Red Alert Allied Command Base Concrete Apron Pads (framing School & Crossroads cleanly!)
    if ((x > 3115.0f && x < 3628.0f && y > 3205.0f && y < 3505.0f) ||
        (x > 3732.0f && x < 3808.0f && y > 3245.0f && y < 3500.0f) ||
        (x > 3180.0f && x < 3278.0f && y > 3620.0f && y < 3710.0f)) return T_PLAZA;
    if (x > 1730.0f && x < 3620.0f && y > 2230.0f && y < 3510.0f) {
      // Olympic Red Clay Running Track + Chalk-Lined Soccer Pitch (x=2980, y=2920)
      float tx = (x - 2980.0f) / 230.0f, ty = (y - 2920.0f) / 145.0f;
      float td = tx * tx + ty * ty;
      if (td < 0.62f) return T_SOCCER;
      if (td < 1.00f) return T_TRACK;
      // Campus academic quad & courtyard
      if (x > 1840.0f && x < 2620.0f && y > 2340.0f && y < 3420.0f) return T_PLAZA;
      return T_PARK_GRASS;
    }

    // METROPOLIS CENTRAL PARK (East: x=3760..4840, y=2260..3480)
    if (x > 3760.0f && x < 4840.0f && y > 2260.0f && y < 3480.0f) {
      float pdx = (x - 4300.0f) / 160.0f, pdy = (y - 2870.0f) / 110.0f;
      float pd2 = pdx * pdx + pdy * pdy;
      if (pd2 < 1.0f) return T_WATER;
      if (pd2 < 1.24f || fabsf(x - 4300.0f) < 12.0f || fabsf(y - 2870.0f) < 12.0f) return T_PLAZA;
      return T_PARK_GRASS;
    }

    // SOUTHEAST FRONTIER DESERT & OASIS OUTPOST (x > 5020, y > 3620)
    if (x > 5020.0f && y > 3620.0f) {
      float odx = (x - 6350.0f) / 290.0f, ody = (y - 4720.0f) / 195.0f;
      float od2 = odx * odx + ody * ody + (vnoise(x / 60.0f, y / 60.0f) - 0.5f) * 0.25f;
      if (od2 < 0.70f) return T_WATER;
      if (od2 < 1.35f) return T_PARK_GRASS;
      if (od2 < 2.00f) return T_WHEAT;
      if (x > 5400.0f && x < 6000.0f && y > 3820.0f && y < 4280.0f) return T_PLAZA;
      return T_SAND;
    }

    // NORTHERN INDUSTRIAL ZONE & EASTERN METROPOLIS BLOCKS
    if (y < 2180.0f || (x > 3680.0f && y < 3560.0f)) {
      if (fabsf(x - 3680.0f) < 46.0f || fabsf(x - 4920.0f) < 44.0f || fabsf(x - 6160.0f) < 42.0f ||
          fabsf(y -  720.0f) < 40.0f || fabsf(y - 2180.0f) < 46.0f || fabsf(y - 3560.0f) < 46.0f)
        return T_SIDEWALK;
      if (x < 680.0f || x > 7680.0f || y < 280.0f) return T_WHEAT;
      return T_PLAZA;
    }

    // COUNTRYSIDE VILLAGE, FARMS & ENDLESS GOLDEN WHEAT (South & West)
    if (x > 2100.0f && x < 3450.0f && y > 3720.0f && y < 4380.0f) return T_DIRT_PAD;
    if (x > 3880.0f && x < 4740.0f && y > 3740.0f && y < 4320.0f) return T_DIRT_PAD;
    if (fabsf(y - creekY) < 82.0f) return T_VERGE;
    if (x < 1560.0f && y > 3700.0f) return T_CORN;
    return T_WHEAT;
  }

  // Scaled 8192x6144 Continental Layouts for Maps 0..4 (2x world span of v3!)
  float sx = x * 0.5f, sy = y * 0.5f;
  if (curMap == MAP_HARVEST) {
    float cx = harvest_creek_x(y);
    float cd = fabsf(x - cx);
    float u, v; layout(sx, sy, &u, &v);
    float vv = v - 7.0f * sinf(u * 0.008f) - 420.0f;
    float trackY = 4080.0f + 80.0f * sinf(x * 0.0022f);
    int onTrack = fabsf(y - trackY) < 18.0f;
    if ((fabsf(vv) < 14.0f || onTrack) && cd < 56.0f) return T_BRIDGE;
    if (cd < 46.0f + 7.0f * sinf(y * 0.015f)) return T_WATER;
    if (cd < 74.0f && fabsf(vv) >= 12.0f && !onTrack) return T_VERGE;
    if (sx > 920.0f && sx < 1420.0f && sy > 1020.0f && sy < 1260.0f && fabsf(vv) > 14.0f) return T_DIRT_PAD;
    if (x > 3300.0f && x < 3580.0f && y > 3290.0f && y < 3480.0f) return T_PLAZA; // Allied forward base apron!
    if (onTrack) return T_ROAD;
    float e = (vnoise(u * 0.11f, 3.3f) - 0.5f) * 5.0f;
    if (fabsf(vv) < 13.0f) return T_ROAD;
    if (vv < -45.0f + e) return T_CORN;
    if (vv < 0.0f) return T_FARVERGE;
    if (vv < 30.0f + e) return T_VERGE;
    return T_WHEAT;
  }

  if (curMap == MAP_CROSSING) {
    float ry = crossing_river_y(x);
    float rd = y - ry;
    int onMainHwy  = fabsf(x - 4096.0f) < 42.0f;
    int onWestRoad = fabsf(x - 2240.0f) < 28.0f;
    int onEastRoad = fabsf(x - 5952.0f) < 28.0f;
    if (fabsf(rd) < 110.0f) {
      if (onMainHwy || onWestRoad || onEastRoad) return T_BRIDGE;
      return T_WATER;
    }
    if (rd < -110.0f) {
      if (fabsf(y - 2160.0f) < 32.0f || fabsf(y - 1240.0f) < 30.0f) return T_ASPHALT;
      if (onMainHwy || onWestRoad || onEastRoad) return T_ASPHALT;
      if (fabsf(y - 2160.0f) < 46.0f || fabsf(y - 1240.0f) < 44.0f ||
          fabsf(x - 4096.0f) < 56.0f || fabsf(x - 2240.0f) < 40.0f || fabsf(x - 5952.0f) < 40.0f)
        return T_SIDEWALK;
      float tx = (x - 3120.0f) / 210.0f, ty = (y - 1700.0f) / 135.0f;
      if (tx * tx + ty * ty < 0.62f) return T_SOCCER;
      if (tx * tx + ty * ty < 1.00f) return T_TRACK;
      if (rd > -260.0f) return T_PARK_GRASS;
      if (x > 2480.0f && x < 5720.0f && y > 1320.0f && y < 2080.0f) return T_PLAZA;
      return T_PARK_GRASS;
    }
    if (onMainHwy) return T_ASPHALT;
    if (fabsf(x - 4096.0f) < 56.0f) return T_VERGE;
    if (onWestRoad || onEastRoad) return T_ROAD;
    if (fabsf(y - 4200.0f - 44.0f * sinf(x * 0.0025f)) < 18.0f) return T_ROAD;
    if (rd < 160.0f) return T_VERGE;
    if (x < 1920.0f && y > 4360.0f) return T_CORN;
    return T_WHEAT;
  }

  if (curMap == MAP_SKYLINE) {
    int inPark = (x >= 3320.0f && x <= 4872.0f && y >= 2360.0f && y <= 3780.0f);
    if (inPark) {
      float pdx = (x - 4096.0f) / 230.0f, pdy = (y - 3072.0f) / 155.0f;
      float pd2 = pdx * pdx + pdy * pdy;
      if (pd2 < 1.0f) return T_WATER;
      if (pd2 < 1.24f || fabsf(x - 4096.0f) < 16.0f || fabsf(y - 3072.0f) < 16.0f) return T_PLAZA;
      return T_PARK_GRASS;
    }
    float vx = minf(minf(fabsf(x - 1360.0f), fabsf(x - 3160.0f)),
                    minf(fabsf(x - 5032.0f), fabsf(x - 6832.0f)));
    float hy = minf(minf(fabsf(y - 1160.0f), fabsf(y - 2200.0f)),
                    minf(fabsf(y - 3940.0f), fabsf(y - 4980.0f)));
    if (vx < 36.0f || hy < 34.0f) return T_ASPHALT;
    if (vx < 50.0f || hy < 48.0f) return T_SIDEWALK;
    if (x < 680.0f || x > 7512.0f || y < 480.0f || y > 5664.0f) return T_WHEAT;
    return T_PLAZA;
  }

  if (curMap == MAP_OASIS) {
    float odx = (x - 4096.0f) / 480.0f, ody = (y - 3072.0f) / 330.0f;
    float onoise = (vnoise(x / 72.0f, y / 72.0f) - 0.5f) * 0.28f;
    float od2 = odx * odx + ody * ody + onoise;
    int onHwyH = fabsf(y - 3072.0f) < 34.0f;
    int onHwyV = fabsf(x - 4096.0f) < 34.0f;
    if (od2 < 0.72f) { if (onHwyH || onHwyV) return T_BRIDGE; return T_WATER; }
    if (onHwyH || onHwyV) return T_ASPHALT;
    if (od2 < 1.35f) return T_PARK_GRASS;
    if (od2 < 2.20f) return T_WHEAT;
    if ((x > 2000.0f && x < 3120.0f && y > 1440.0f && y < 2280.0f) ||
        (x > 5060.0f && x < 6180.0f && y > 1440.0f && y < 2280.0f) ||
        (x > 5060.0f && x < 6180.0f && y > 3860.0f && y < 4700.0f)) return T_PLAZA;
    return T_SAND;
  }

  // MAP_FOUNDRY (8192x6144 Snow Steppe & Heavy Steel Mills)
  {
    float canalY = 3072.0f + 68.0f * sinf(x * 0.0018f);
    float cd = fabsf(y - canalY);
    int onRoadW = fabsf(x - 2720.0f) < 34.0f;
    int onRoadC = fabsf(x - 4096.0f) < 38.0f;
    int onRoadE = fabsf(x - 5472.0f) < 34.0f;
    if (cd < 92.0f) { if (onRoadW || onRoadC || onRoadE) return T_BRIDGE; return T_WATER; }
    if (onRoadW || onRoadC || onRoadE || fabsf(y - 1920.0f) < 32.0f || fabsf(y - 4220.0f) < 32.0f) return T_ASPHALT;
    if (y > 1200.0f && y < 2780.0f && x > 1800.0f && x < 6380.0f) return T_PLAZA;
    if (y > 3300.0f && y < 5160.0f && (x < 2560.0f || (x > 2920.0f && x < 3880.0f) || (x > 4300.0f && x < 5280.0f))) return T_WHEAT;
    return T_SNOW;
  }
}

// ---------------------------------------------------------------- wind & cloud shadows
static const float WDX = 0.9063f, WDY = 0.4226f;
static float windAmp = 1.0f;

static inline float wind_gust(float x, float y, float t) {
  float a = x * WDX + y * WDY, c = -x * WDY + y * WDX;
  return 0.56f * vnoise((a - 62.0f * t) / 125.0f, c / 310.0f + 7.0f)
       + 0.37f * vnoise((a - 90.0f * t) / 50.0f,  c / 135.0f + 3.1f + t * 0.04f)
       + 0.07f * vnoise((a - 84.0f * t) / 24.0f,  c / 48.0f  + t * 0.07f);
}

// Continuous drifting cumulus cloud shadows sweeping across both wheat fields & skyscrapers!
static inline float cloud_shade_eval(float x, float y, float t) {
  float a = x * WDX + y * WDY - 44.0f * t;
  float c = -x * WDY + y * WDX - 8.0f * t;
  float n = fbm(a / 340.0f + 4.1f, c / 250.0f + 1.7f, 3);
  return 1.0f - sstep(0.51f, 0.59f, n);
}

// Fast cached viewport cloud grid (eliminates ~175,000 fbm calls/frame with 100% visual fidelity!)
#ifdef __EMSCRIPTEN__
#define CGW 64
#define CGH 48
#else
#define CGW 128
#define CGH 96
#endif
static float cloudGrid[CGH][CGW];
static float cgX0, cgY0, cgInvStepX, cgInvStepY;

typedef struct { float t, sx, sy; } CloudGridCtx;
static void cloud_grid_rows(int j0, int j1, int wid, void *ctx) {
  (void)wid;
  CloudGridCtx *c = (CloudGridCtx *)ctx;
  for (int j = j0; j < j1; j++) {
    float wy = cgY0 + j * c->sy;
    for (int i = 0; i < CGW; i++) {
      float wx = cgX0 + i * c->sx;
      cloudGrid[j][i] = cloud_shade_eval(wx, wy, c->t);
    }
  }
}
static void cloud_grid_update(float t) {
  float spanX = W + 240.0f, spanY = (H / SY) + 260.0f;
  cgX0 = camX - 120.0f;
  cgY0 = camY / SY - 120.0f;
  float stepX = spanX / (CGW - 1), stepY = spanY / (CGH - 1);
  cgInvStepX = 1.0f / stepX; cgInvStepY = 1.0f / stepY;
  CloudGridCtx ctx = {t, stepX, stepY};
  jobs_parallel_for(CGH, cloud_grid_rows, &ctx);
}

static inline float cloud_shade(float x, float y, float t) {
  float fx = (x - cgX0) * cgInvStepX;
  float fy = (y - cgY0) * cgInvStepY;
  int i = (int)fx, j = (int)fy;
  if (i < 0 || j < 0 || i >= CGW - 1 || j >= CGH - 1) return cloud_shade_eval(x, y, t);
  fx -= i; fy -= j;
  return (cloudGrid[j][i] * (1.0f - fx) + cloudGrid[j][i + 1] * fx) * (1.0f - fy)
       + (cloudGrid[j + 1][i] * (1.0f - fx) + cloudGrid[j + 1][i + 1] * fx) * fy;
}

static inline float sun_at(float shadow, float cloud, int sx, int sy) {
  return stip_vis(shadow, sx, sy) * lerpf(cloudDim, 1.0f, stip_vis(cloud, sx, sy));
}

// ---------------------------------------------------------------- air sources (jets, shock rings) & pushers
typedef struct { int type; float x, y, r0, v, swirl, R, w; } Src;
enum { S_JET = 0, S_RING = 1 };
#define MAXS 48
static Src srcs[MAXS];
static int nsrc;

typedef struct { float x, y, rad, k; } Pusher;
#define MAXP 96
static Pusher pushers[MAXP];
static int npush;

static inline void add_jet(float x, float y, float r0, float v, float swirl) {
  if (nsrc < MAXS) { Src s = {S_JET, x, y, r0, v, swirl, 0, 0}; srcs[nsrc++] = s; }
}
static inline void add_ring(float x, float y, float R, float w, float v) {
  if (nsrc < MAXS) { Src s = {S_RING, x, y, 0, v, 0, R, w}; srcs[nsrc++] = s; }
}
static inline void add_pusher(float x, float y, float rad, float k) {
  if (npush < MAXP) { Pusher p = {x, y, rad, k}; pushers[npush++] = p; }
}

static inline void field_vel(float x, float y, float *ox, float *oy) {
  float vx = 0.0f, vy = 0.0f;
  for (int i = 0; i < nsrc; i++) {
    const Src *s = &srcs[i];
    float dx = x - s->x, dy = y - s->y;
    float r2 = dx * dx + dy * dy;
    if (s->type == S_JET) {
      float maxr = s->r0 * 4.0f;
      if (r2 > maxr * maxr) continue;
      float r = sqrtf(r2) + 1e-3f;
      float q = r / s->r0;
      float m = s->v * q * expf((1.0f - q * q) * 0.5f);
      float invr = m / r;
      vx += invr * (dx - s->swirl * dy);
      vy += invr * (dy + s->swirl * dx);
    } else {
      float maxr = s->R + 3.0f * s->w;
      if (r2 > maxr * maxr) continue;
      float r = sqrtf(r2) + 1e-3f;
      float q = (r - s->R) / s->w;
      if (q > 3.0f || q < -3.0f) continue;
      float m = s->v * expf(-q * q) / r;
      vx += m * dx; vy += m * dy;
    }
  }
  *ox = vx; *oy = vy;
}

// ---------------------------------------------------------------- stamps on state grids
static void stamp(float (*grid)[GW], float x, float y, float rad, float amt, int additive) {
  int i0 = (int)((x - rad) / G), i1 = (int)((x + rad) / G) + 1;
  int j0 = (int)((y - rad) / G), j1 = (int)((y + rad) / G) + 1;
  if (i0 < 0) i0 = 0; if (j0 < 0) j0 = 0;
  if (i1 >= GW) i1 = GW - 1; if (j1 >= GH) j1 = GH - 1;
  float invR = 1.0f / maxf(rad, 0.5f);
  for (int j = j0; j <= j1; j++) for (int i = i0; i <= i1; i++) {
    float dx = (i + 0.5f) * G - x, dy = (j + 0.5f) * G - y;
    float r = sqrtf(dx * dx + dy * dy) * invR;
    if (r >= 1.0f) continue;
    float a = amt * (1.0f - r * r) * (0.75f + 0.5f * rnd01(hash2(i * 7 + 3, j * 13 + 1)));
    if (additive) grid[j][i] = minf(1.0f, grid[j][i] + a);
    else if (a > grid[j][i]) grid[j][i] = minf(1.0f, a);
  }
}

static void stamp_flat(float x, float y, float rad, float amt, float dirx, float diry) {
  int i0 = (int)((x - rad) / G), i1 = (int)((x + rad) / G) + 1;
  int j0 = (int)((y - rad) / G), j1 = (int)((y + rad) / G) + 1;
  if (i0 < 0) i0 = 0; if (j0 < 0) j0 = 0;
  if (i1 >= GW) i1 = GW - 1; if (j1 >= GH) j1 = GH - 1;
  float invR = 1.0f / maxf(rad, 0.5f);
  for (int j = j0; j <= j1; j++) for (int i = i0; i <= i1; i++) {
    float dx = (i + 0.5f) * G - x, dy = (j + 0.5f) * G - y;
    float rr = sqrtf(dx * dx + dy * dy), r = rr * invR;
    if (r >= 1.0f) continue;
    float omr2 = 1.0f - r * r;
    float a = amt * omr2 * omr2 * (0.55f + 0.9f * vnoise((i + 0.5f) * G / 9.0f, (j + 0.5f) * G / 9.0f));
    if (a > amt) a = amt;
    float nx = dirx, ny = diry;
    if (dirx == 0.0f && diry == 0.0f) { nx = dx / (rr + 0.01f); ny = dy / (rr + 0.01f); }
    float cur = sqrtf(fX[j][i] * fX[j][i] + fY[j][i] * fY[j][i]);
    if (a > cur) { fX[j][i] = nx * a; fY[j][i] = ny * a; }
  }
}

static void stamp_ripple(float x, float y, float rad, float strength) {
  int i0 = (int)((x - rad) / G), i1 = (int)((x + rad) / G) + 1;
  int j0 = (int)((y - rad) / G), j1 = (int)((y + rad) / G) + 1;
  if (i0 < 1) i0 = 1; if (j0 < 1) j0 = 1;
  if (i1 > GW - 2) i1 = GW - 2; if (j1 > GH - 2) j1 = GH - 2;
  float invR = 1.0f / maxf(rad, 1.0f);
  for (int j = j0; j <= j1; j++) for (int i = i0; i <= i1; i++) {
    float dx = (i + 0.5f) * G - x, dy = (j + 0.5f) * G - y;
    float r = sqrtf(dx * dx + dy * dy) * invR;
    if (r >= 1.0f) continue;
    float w = cosf(r * PI * 0.5f);
    wRipV[j][i] += strength * w * w;
  }
}

static void world_clear_grids(void) {
  memset(bX, 0, sizeof bX); memset(bY, 0, sizeof bY);
  memset(vXg, 0, sizeof vXg); memset(vYg, 0, sizeof vYg);
  memset(fX, 0, sizeof fX); memset(fY, 0, sizeof fY);
  memset(burn, 0, sizeof burn); memset(blood, 0, sizeof blood);
  memset(cutg, 0, sizeof cutg); memset(heat, 0, sizeof heat);
  memset(wRip, 0, sizeof wRip); memset(wRipV, 0, sizeof wRipV);
}

// ---------------------------------------------------------------- parallel 240Hz spring + water ripple update
typedef struct { int i0, i1, j0, j1; float t; } FieldUpdCtx;

static void field_update_rows(int rowStart, int rowEnd, int wid, void *ctx) {
  (void)wid;
  FieldUpdCtx *u = (FieldUpdCtx *)ctx;
  int j0 = u->j0 + rowStart, j1 = u->j0 + rowEnd;
  int i0 = u->i0, i1 = u->i1;
  float t = u->t;
  const float om = 10.5f, om2 = om * om, twoZom = 2.0f * 0.30f * om;
#ifdef __EMSCRIPTEN__
  const int subN = 2; const float h = DT * 0.5f;
#else
  const int subN = 4; const float h = DT * 0.25f;
#endif

  for (int j = j0; j < j1; j++) {
    float y = (j + 0.5f) * G;
    for (int i = i0; i <= i1; i++) {
      float x = (i + 0.5f) * G;
      float g = wind_gust(x, y, t);
      float gs = g * g * (3.0f - 2.0f * g);
      float mw = (0.02f + 0.42f * gs * sqrtf(gs)) * windAmp; // fast ~pow(gs, 1.5)
      float lat = (vnoise(x / 37.0f + t * 0.21f, y / 37.0f - t * 0.13f) - 0.5f) * 0.45f;
      float tx = (WDX - WDY * lat) * mw, ty = (WDY + WDX * lat) * mw;
      float ax, ay; field_vel(x, y, &ax, &ay);
      float sp = sqrtf(ax * ax + ay * ay);
      tx += ax * (1.0f / 85.0f); ty += ay * (1.0f / 85.0f);
      for (int p = 0; p < npush; p++) {
        float dx = x - pushers[p].x, dy = y - pushers[p].y;
        float R = pushers[p].rad, r2 = dx * dx + dy * dy;
        if (r2 < R * R) {
          float r = sqrtf(r2) + 0.01f, k = pushers[p].k * (1.0f - r / R) / r;
          tx += dx * k; ty += dy * k;
        }
      }
      float tm = sqrtf(tx * tx + ty * ty);
      if (tm > 0.97f) { float s = 0.97f / tm; tx *= s; ty *= s; }

      // High-velocity thruster downwash or blast permanently lodges crop (threshold > 128)
      if (sp > 128.0f) {
        float a = minf(1.0f, (sp - 128.0f) / 120.0f) * 2.6f * DT;
        float cur = sqrtf(fX[j][i] * fX[j][i] + fY[j][i] * fY[j][i]);
        float nx = fX[j][i] + ax / sp * a, ny = fY[j][i] + ay / sp * a;
        float nm = sqrtf(nx * nx + ny * ny);
        if (nm > 1.0f) { nx /= nm; ny /= nm; nm = 1.0f; }
        if (nm > cur) { fX[j][i] = nx; fY[j][i] = ny; }
      }
      float b0 = bX[j][i], b1 = bY[j][i], v0 = vXg[j][i], v1 = vYg[j][i];
      for (int s = 0; s < subN; s++) {
        v0 += (om2 * (tx - b0) - twoZom * v0) * h;
        v1 += (om2 * (ty - b1) - twoZom * v1) * h;
        b0 += v0 * h; b1 += v1 * h;
      }
      bX[j][i] = b0; bY[j][i] = b1; vXg[j][i] = v0; vYg[j][i] = v1;
      if (heat[j][i] > 0.0f) heat[j][i] = maxf(0.0f, heat[j][i] - DT * 0.16f);

      // Thruster downwash / shock rings excite zero-mean propagating ripples in water
      if (sp > 40.0f) {
        wRipV[j][i] += sinf(t * 24.0f - (x * 0.22f + y * 0.22f)) * minf(0.8f, (sp - 40.0f) / 180.0f) * 4.5f * DT;
      }
    }
  }
}

static void water_wave_rows(int rowStart, int rowEnd, int wid, void *ctx) {
  (void)wid;
  FieldUpdCtx *u = (FieldUpdCtx *)ctx;
  int j0 = u->j0 + rowStart, j1 = u->j0 + rowEnd;
  int i0 = u->i0, i1 = u->i1;
  for (int j = j0; j < j1; j++) {
    for (int i = i0; i <= i1; i++) {
      float lap = (wRip[j][i - 1] + wRip[j][i + 1] + wRip[j - 1][i] + wRip[j + 1][i]) * 0.25f - wRip[j][i];
      wRipV[j][i] = (wRipV[j][i] + lap * 120.0f * DT) * 0.945f;
    }
  }
}
static void water_integrate_rows(int rowStart, int rowEnd, int wid, void *ctx) {
  (void)wid;
  FieldUpdCtx *u = (FieldUpdCtx *)ctx;
  int j0 = u->j0 + rowStart, j1 = u->j0 + rowEnd;
  int i0 = u->i0, i1 = u->i1;
  for (int j = j0; j < j1; j++) {
    for (int i = i0; i <= i1; i++) {
      wRip[j][i] = clampf(wRip[j][i] + wRipV[j][i] * DT, -1.5f, 1.5f);
    }
  }
}

static void field_update(float t) {
  cloud_grid_update(t);
  FieldUpdCtx ctx;
  ctx.i0 = (int)((camX - 72.0f) / G);
  ctx.i1 = (int)((camX + W + 72.0f) / G);
  ctx.j0 = (int)((camY / SY - 56.0f) / G);
  ctx.j1 = (int)(((camY + H) / SY + 68.0f) / G);
  if (ctx.i0 < 1) ctx.i0 = 1;
  if (ctx.j0 < 1) ctx.j0 = 1;
  if (ctx.i1 > GW - 2) ctx.i1 = GW - 2;
  if (ctx.j1 > GH - 2) ctx.j1 = GH - 2;
  ctx.t = t;
  int nrows = ctx.j1 - ctx.j0 + 1;
  if (nrows <= 0) return;
  jobs_parallel_for(nrows, field_update_rows, &ctx);
  jobs_parallel_for(nrows, water_wave_rows, &ctx);
  jobs_parallel_for(nrows, water_integrate_rows, &ctx);
}

static inline float gsamp(float (*g)[GW], float x, float y) {
  float gx = x * (1.0f / G) - 0.5f, gy = y * (1.0f / G) - 0.5f;
  int i = (int)floorf(gx), j = (int)floorf(gy);
  if (i < 0 || j < 0 || i >= GW - 1 || j >= GH - 1) return 0.0f;
  float fx = gx - i, fy = gy - j;
  return (g[j][i] * (1.0f - fx) + g[j][i + 1] * fx) * (1.0f - fy)
       + (g[j + 1][i] * (1.0f - fx) + g[j + 1][i + 1] * fx) * fy;
}
static inline float gnear(float (*g)[GW], float x, float y) {
  int i = (int)(x * (1.0f / G)), j = (int)(y * (1.0f / G));
  if ((unsigned)i >= GW || (unsigned)j >= GH) return 0.0f;
  return g[j][i];
}

// ---------------------------------------------------------------- palette
static float C_ROOT[3], C_STEM[3], C_TOP[3], C_EAR[3], C_EARHI[3], C_SHEEN[3], C_BLOOD[3], C_CHAR[3], C_ASH[3];
static float C_SOIL[3], C_SOILD[3], C_ROAD[3], C_ROADD[3], C_RUT[3], C_CORN1[3], C_CORN2[3], C_CORN3[3], C_TASSEL[3];
static float C_WEED1[3], C_WEED2[3], C_FOX[3], C_FLW[4][3];
static float C_UNDER[3], C_TRAM[3];
static float TONE_G[5][3], TONE_U[4][3], TONE_PARK[4][3];
// City & Water palette
static float C_ASPH[3], C_ASPHD[3], C_LINEW[3], C_LINEY[3], C_WALK1[3], C_WALK2[3], C_PLAZA1[3], C_PLAZA2[3];
static float C_BRIDGE1[3], C_BRIDGE2[3], C_WATER1[3], C_WATER2[3], C_FOAM[3], C_PARK_SOIL[3];
static float C_SAND1[3], C_SAND2[3], C_SAND_DUNE[3], C_SNOW1[3], C_SNOW2[3], C_SNOW_SH[3];
static float C_TRACK1[3], C_TRACK2[3], C_PITCH1[3], C_PITCH2[3];

static void field_init(void) {
  hexlin(0x1c3a1a, C_ROOT); hexlin(0x5a7420, C_STEM); hexlin(0xc98a16, C_TOP);
  hexlin(0xf2b52c, C_EAR);  hexlin(0xffe27a, C_EARHI); hexlin(0xfff6b8, C_SHEEN);
  hexlin(0x9c0a0e, C_BLOOD); hexlin(0x17120f, C_CHAR); hexlin(0x6b655e, C_ASH);
  hexlin(0x4a3524, C_SOIL); hexlin(0x2a1d17, C_SOILD); hexlin(0xc9a26b, C_ROAD);
  hexlin(0xa9814f, C_ROADD); hexlin(0x7d5c3a, C_RUT);
  hexlin(0x1c4f2a, C_CORN1); hexlin(0x2f8a34, C_CORN2); hexlin(0x86c93c, C_CORN3); hexlin(0xe8d58a, C_TASSEL);
  hexlin(0x3d8f33, C_WEED1); hexlin(0x9ccc3a, C_WEED2); hexlin(0xd5e08a, C_FOX);
  hexlin(0x8a6c1c, C_UNDER); hexlin(0x8a6a40, C_TRAM);
  {
    uint32_t g[5] = {0xa8641a, 0xd08e1c, 0xeeb22a, 0xfbd04c, 0xffec96};
    uint32_t u[4] = {0x55691c, 0x80902a, 0xacb33a, 0xd2d25a};
    uint32_t pk[4] = {0x245e28, 0x357d30, 0x52a33a, 0x82c44a};
    for (int k = 0; k < 5; k++) hexlin(g[k], TONE_G[k]);
    for (int k = 0; k < 4; k++) { hexlin(u[k], TONE_U[k]); hexlin(pk[k], TONE_PARK[k]); }
  }
  hexlin(0xffffff, C_FLW[0]); hexlin(0xffd23a, C_FLW[1]); hexlin(0xb69cf0, C_FLW[2]); hexlin(0xff8fb0, C_FLW[3]);
  // Urban & Water
  hexlin(0x3b3f47, C_ASPH);   hexlin(0x2d3038, C_ASPHD);
  hexlin(0xdadce0, C_LINEW);  hexlin(0xe8b434, C_LINEY);
  hexlin(0x9b9fa4, C_WALK1);  hexlin(0x82868c, C_WALK2);
  hexlin(0x8d8b84, C_PLAZA1); hexlin(0x74726b, C_PLAZA2);
  hexlin(0x7c7e82, C_BRIDGE1); hexlin(0x63666c, C_BRIDGE2);
  hexlin(0x1f5c78, C_WATER1); hexlin(0x3686a2, C_WATER2); hexlin(0xdaf4ff, C_FOAM);
  hexlin(0x284d22, C_PARK_SOIL);
  // Desert Dunes, Winter Snow & School Track/Soccer Pitch palettes
  hexlin(0xe2b76e, C_SAND1);  hexlin(0xc79248, C_SAND2);  hexlin(0xf2d194, C_SAND_DUNE);
  hexlin(0xe8f0f6, C_SNOW1);  hexlin(0xc4d4e2, C_SNOW2);  hexlin(0xa2b8cc, C_SNOW_SH);
  hexlin(0xb64a36, C_TRACK1); hexlin(0x943828, C_TRACK2);
  hexlin(0x3a8f3e, C_PITCH1); hexlin(0x2e7a34, C_PITCH2);
}

// ---------------------------------------------------------------- fast LUT-accelerated curved blade
typedef struct {
  float hgt, bx, by, bright, sunVis, sheen, headFrac;
  const float *c0, *c1, *c2, *c3;
  float blood, burnv; int wide; float spec, cloud;
} Blade;

static void draw_blade_clipped(float rx, float ry, const Blade *B, int minx, int maxx) {
  float beta = sqrtf(B->bx * B->bx + B->by * B->by);
  float dx = 0.0f, dy = 0.0f;
  if (beta > 1e-4f) { dx = B->bx / beta; dy = B->by / beta; }
  if (beta > 0.985f) beta = 0.985f;
  float hh = B->hgt, zt = hh * sqrtf(1.0f - beta * beta), hz = hh * beta;
  int n = (int)(hh * (SZ + beta * 0.9f)) + 2;
  float inv = 1.0f / n;
  float db = beta - 0.50f;
  float crest = B->sheen * expf(-db * db * (1.0f / 0.034f));
  float dl[3];
  V3 Tm = vnorm(v3(dx * hz, dy * hz, zt));
  dyn_light(rx + dx * hz * 0.6f, ry + dy * hz * 0.6f, zt * 0.7f, &Tm, dl);
  float lodgeOcc = sstep(0.55f, 0.95f, beta) * 0.8f;
  float hf = 1.0f - B->headFrac;
  float invHead = 1.0f / (B->headFrac * 0.4f + 1e-5f);

  for (int s = 0; s <= n; s++) {
    float t = s * inv;
    int li = (int)(t * BLADE_LUT_N);
    if (li > BLADE_LUT_N) li = BLADE_LUT_N;
    float th = lut_t17[li], tz = lut_t085[li];
    float px = rx + dx * hz * th, py = ry + dy * hz * th, pz = zt * tz;
    int sx = (int)floorf(px - camX);
    if (sx < minx - 1 || sx >= maxx) continue;
    int sy = (int)floorf(py * SY - pz * SZ - camY);
    if ((unsigned)sy >= H) continue;
    float d = py * CY + pz * CZ;
    if (sx >= minx && d <= zb[sy][sx]) continue;

    float dh = 1.7f * hz * lut_dt07[li], dz = 0.85f * zt * lut_dt_m15[li];
    float il = 1.0f / sqrtf(dh * dh + dz * dz + 1e-6f);
    float tx = dx * dh * il, ty = dy * dh * il, tzz = dz * il;
    float tl = tx * SUN.x + ty * SUN.y + tzz * SUN.z;
    float kk2 = maxf(0.0f, 1.0f - tl * tl), kk = sqrtf(kk2);
    float thh = tx * HALFV.x + ty * HALFV.y + tzz * HALFV.z;
    float sp = pow20_fast(maxf(0.0f, 1.0f - thh * thh)) * B->spec;

    const float *ca, *cb; float f;
    if (t < 0.30f) { ca = B->c0; cb = B->c1; f = t * (1.0f / 0.30f); }
    else if (t < 0.52f) { ca = B->c1; cb = B->c2; f = (t - 0.30f) * (1.0f / 0.22f); }
    else if (t < hf) { ca = cb = B->c2; f = 0.0f; }
    else { ca = B->c2; cb = B->c3; f = minf(1.0f, (t - hf) * invHead); }

    int clampSx = sx < minx ? minx : sx;
    float vis = sun_at(B->sunVis, B->cloud, clampSx, sy);
    float occ = lerpf(0.50f + 0.50f * t, 0.70f, lodgeOcc);
    float direct = vis * (0.30f + 0.85f * kk * sqrtf(kk)) * occ * (1.0f / 0.70f);
    float amb = 0.55f + 0.45f * t;
    float sheenTerm = vis * (sp + crest * t * t) * (1.0f - B->burnv);
    float c[3];
    for (int k = 0; k < 3; k++) {
      float a = (ca[k] + (cb[k] - ca[k]) * f) * B->bright;
      if (B->burnv > 0.0f) a = lerpf(a, C_CHAR[k], minf(1.0f, B->burnv * 1.25f));
      if (B->blood > 0.0f && t > 0.3f) a = lerpf(a, C_BLOOD[k], minf(1.0f, B->blood));
      c[k] = a * (sunCol[k] * direct + skyCol[k] * amb + dl[k]) + sunCol[k] * sheenTerm * C_SHEEN[k];
    }
    put_clipped(sx, sy, minx, maxx, d, c[0], c[1], c[2], 0.0f, O_VEG);
    if (B->wide && t >= hf - 0.05f) put_clipped(sx + 1, sy, minx, maxx, d, c[0], c[1], c[2], 0.0f, O_VEG);
  }
}

static inline void bend_at(float rx, float ry, float jit, float stiff, float *bx, float *by) {
  float ex = gsamp(bX, rx, ry) * jit * stiff, ey = gsamp(bY, rx, ry) * jit * stiff;
  float px = gsamp(fX, rx, ry), py = gsamp(fY, rx, ry), pm = sqrtf(px * px + py * py);
  float k = 1.0f - 0.75f * minf(1.0f, pm);
  float x = ex * k + px * 0.975f, y = ey * k + py * 0.975f, m = sqrtf(x * x + y * y);
  if (m > 0.98f) { float s = 0.98f / m; x *= s; y *= s; }
  *bx = x; *by = y;
}

// ---------------------------------------------------------------- lock-free striped parallel foliage drawing
#define CSW 2.0f
typedef struct { float t; } DrawFieldsCtx;

static void draw_fields_strip(int minx, int maxx, int wid, void *ctx) {
  (void)wid;
  float t = ((DrawFieldsCtx *)ctx)->t;
  float x0 = camX + minx - 16.0f, x1 = camX + maxx + 16.0f;
  float y0 = camY / SY - 6.0f, y1 = (camY + H) / SY + 26.0f;
#ifdef __EMSCRIPTEN__
  float csw = (g_quality == 0) ? 3.8f : (g_quality == 1 ? 3.0f : 2.4f);
#else
  float csw = 2.5f;
#endif
  int i0 = (int)floorf(x0 / csw), i1 = (int)ceilf(x1 / csw);
  int j0 = (int)floorf(y0 / csw), j1 = (int)ceilf(y1 / csw);

  float cr0[3], cs[3], ct3[3], ce[3];
  for (int j = j0; j <= j1; j++) for (int i = i0; i <= i1; i++) {
    uint32_t h = hash2(i, j);
    float r1 = rnd01(h), r2 = rnd01(h * 2654435761u + 77);
    float rx = (i + r1) * csw, ry = (j + r2) * csw;
    if (rx < 2.0f || ry < 2.0f || rx > WX - 3.0f || ry > WYD - 3.0f) continue;

    int ty = world_gtype(rx, ry);
    if (ty == T_ASPHALT || ty == T_SIDEWALK || ty == T_PLAZA || ty == T_WATER || ty == T_BRIDGE || ty == T_DIRT_PAD || ty == T_CORN || ty == T_TRACK || ty == T_SOCCER)
      continue;
    if (ty == T_SAND) {
      // Sparse wind-swept golden desert dune scrub tufts!
      float r3 = rnd01(h * 40503u + 991);
      if (r3 > 0.085f) continue;
      Blade B = {4.2f + 2.5f * r1, 0, 0, 0.92f, 1, 0.25f, 0.30f, C_SOIL, C_STEM, TONE_G[1], TONE_G[3], 0, 0, 0, 0.2f, 1};
      bend_at(rx, ry, 0.9f, 0.7f, &B.bx, &B.by);
      B.sunVis = sm_get(rx, ry, 2.0f); B.cloud = cloud_shade(rx, ry, t);
      draw_blade_clipped(rx, ry, &B, minx, maxx);
      continue;
    }
    if (ty == T_SNOW) {
      // Sparse frosted steppe grass poking through snowdrifts
      float r3 = rnd01(h * 40503u + 991);
      if (r3 > 0.065f) continue;
      Blade B = {4.0f + 2.4f * r1, 0, 0, 0.90f, 1, 0.20f, 0.35f, C_SOIL, C_STEM, TONE_U[1], C_SNOW1, 0, 0, 0, 0.15f, 1};
      bend_at(rx, ry, 0.9f, 0.65f, &B.bx, &B.by);
      B.sunVis = sm_get(rx, ry, 2.0f); B.cloud = cloud_shade(rx, ry, t);
      draw_blade_clipped(rx, ry, &B, minx, maxx);
      continue;
    }

    float r3 = rnd01(h * 40503u + 991), r4 = rnd01(h * 9781u + 5);
    float u = rx, v = ry;
    if (curMap == MAP_HARVEST) layout(rx, ry, &u, &v);

    if (ty == T_ROAD) {
      if (curMap == MAP_HARVEST) {
        float vv = v - 6.0f * sinf(u * 0.011f);
        if (fabsf(vv) > 2.6f || r3 > 0.40f) continue;
      } else {
        if (r3 > 0.08f) continue;
      }
      Blade B = {2.5f + 2.0f * r4, 0, 0, 0.9f, 1, 0, 0.3f, C_ROOT, C_WEED1, C_WEED1, C_WEED2, 0, 0, 0, 0, 1};
      bend_at(rx, ry, 1.0f, 0.6f, &B.bx, &B.by);
      B.sunVis = sm_get(rx, ry, 2.0f); B.cloud = cloud_shade(rx, ry, t);
      draw_blade_clipped(rx, ry, &B, minx, maxx);
      continue;
    }

    Blade B; memset(&B, 0, sizeof B);
    float jit = 0.78f + 0.44f * r3;
    float bu = gnear(burn, rx, ry), bl = gnear(blood, rx, ry), ct = gnear(cutg, rx, ry);
    B.burnv = bu > r4 * 0.6f ? bu : bu * 0.5f;
    B.blood = bl > 0.04f + r4 * 0.75f ? minf(1.0f, 0.55f + bl) : 0.0f;

    if (ty == T_WHEAT) {
      float hh = 5.8f + 2.4f * r3; // crisp Red Alert 2 miniature golden wheat ocean!
      if (curMap == MAP_HARVEST) {
        float tl = fmodf(u + 4000.0f, 172.0f);
        float tr = minf(fabsf(tl - 20.0f), fabsf(tl - 39.0f));
        if (tr < 1.7f) continue;
        float edge = sstep(26.0f, 36.0f, v - 6.0f * sinf(u * 0.011f));
        if (r4 > 0.45f + 0.55f * edge) continue;
      } else {
        float tl = fmodf(rx + 4000.0f, 180.0f);
        float tr = minf(fabsf(tl - 20.0f), fabsf(tl - 38.0f));
        if (curMap == MAP_CROSSING && tr < 1.6f) continue;
      }
      float patch = fbm(rx / 95.0f + 3.0f, ry / 70.0f + 1.0f, 2);
      float ripe = 0.45f + 0.55f * sstep(0.22f, 0.46f, patch + (r1 - 0.5f) * 0.18f);
      float cl = 0.58f * vnoise(u / 4.2f + 31.0f, v / 11.0f + 7.0f)
               + 0.42f * vnoise(u / 13.0f + 3.0f, v / 30.0f + 11.0f) + (r2 - 0.5f) * 0.20f;
      cl = clampf(floorf(sstep(0.22f, 0.78f, cl) * 4.0f) * (1.0f / 3.0f), 0.0f, 1.0f);
      B.bright = 0.97f + 0.06f * (r2 - 0.5f);
      int ki = (int)(cl * 3.0f + 0.5f);
      int hi = (r3 > 0.84f && ki >= 2);
      int kl = ki > 0 ? ki - 1 : 0;
      for (int k = 0; k < 3; k++) {
        float tone = lerpf(TONE_U[ki][k], TONE_G[ki][k], ripe);
        ct3[k] = tone;
        ce[k] = hi ? TONE_G[4][k] : lerpf(tone, TONE_G[ki + 1][k], ripe);
        cs[k] = lerpf(TONE_U[kl][k], TONE_G[kl][k], ripe * 0.8f) * (ki > 0 ? 0.92f : 0.74f);
        cr0[k] = lerpf(C_STEM[k], cs[k], 0.6f) * 0.8f;
      }
      B.c0 = cr0; B.c1 = cs; B.c2 = ct3; B.c3 = ce;
      B.hgt = hh * (1.0f - 0.8f * ct) * (1.0f - 0.55f * bu);
      B.headFrac = 0.24f; B.sheen = 0.85f; B.spec = 0.30f; B.wide = r3 < 0.22f;
      bend_at(rx, ry, jit, 1.0f, &B.bx, &B.by);
      float fl = 0.013f * sinf(t * (3.2f + 2.6f * r1) + r2 * 40.0f);
      B.bx += WDX * fl - WDY * fl * 0.6f; B.by += WDY * fl + WDX * fl * 0.6f;
    } else if (ty == T_PARK_GRASS) {
      // Lush urban park emerald lawn with subtle wildflowers
      if (r4 > 0.78f) continue;
      float cl = vnoise(rx / 7.0f + 2.0f, ry / 7.0f + 5.0f);
      int ki = (int)clampf(floorf(cl * 4.0f), 0.0f, 3.0f);
      int isFlw = (r3 < 0.055f);
      B.bright = 0.88f + 0.22f * r2;
      B.c0 = C_ROOT; B.c1 = TONE_PARK[ki > 0 ? ki - 1 : 0];
      B.c2 = TONE_PARK[ki];
      B.c3 = isFlw ? C_FLW[(h >> 5) & 3] : TONE_PARK[ki < 3 ? ki + 1 : 3];
      B.hgt = (isFlw ? 6.2f : 4.8f) + 2.2f * r1;
      B.headFrac = isFlw ? 0.28f : 0.30f; B.sheen = 0.40f; B.spec = 0.22f; B.wide = isFlw;
      B.hgt *= (1.0f - 0.8f * ct) * (1.0f - 0.6f * bu);
      bend_at(rx, ry, jit, 0.72f, &B.bx, &B.by);
    } else {
      // Verge / riverbank: weeds, foxtail, reeds, wildflowers
      if (curMap == MAP_HARVEST) {
        float vv = v - 6.0f * sinf(u * 0.011f);
        if (ty == T_VERGE && vv < 16.0f && vv > 0.0f && r4 > 0.52f) continue;
        if (ty == T_FARVERGE && vv > -16.0f && r4 > 0.52f) continue;
      }
      int kind = r3 < 0.11f ? 2 : r3 < 0.32f ? 1 : 0;
      float cl = floorf(vnoise(rx / 5.0f + 3.0f, ry / 5.0f + 9.0f) * 3.0f) * 0.5f;
      B.bright = 0.72f + 0.4f * cl;
      B.c0 = C_ROOT; B.c1 = C_WEED1; B.c2 = cl > 0.4f ? C_WEED2 : C_WEED1; B.c3 = C_WEED2;
      B.hgt = (kind == 1 ? 9.0f : kind == 2 ? 6.2f : 4.2f) + 2.6f * r1;
      B.headFrac = 0.30f; B.sheen = 0.35f; B.spec = 0.25f;
      if (kind == 1) { B.c3 = C_FOX; B.wide = 1; B.headFrac = 0.34f; }
      if (kind == 2) { B.c3 = C_FLW[(h >> 5) & 3]; B.wide = 1; B.headFrac = 0.26f; }
      B.hgt *= (1.0f - 0.8f * ct) * (1.0f - 0.6f * bu);
      bend_at(rx, ry, jit, 0.82f, &B.bx, &B.by);
    }
    float bm = sqrtf(B.bx * B.bx + B.by * B.by);
    B.sunVis = sm_get(rx + B.bx * B.hgt * 0.5f, ry + B.by * B.hgt * 0.5f,
                      B.hgt * 0.7f * sqrtf(maxf(0.05f, 1.0f - bm * bm)));
    B.cloud = cloud_shade(rx, ry, t);
    if (B.hgt > 0.8f) draw_blade_clipped(rx, ry, &B, minx, maxx);
  }

  // ---- Corn stalks (Harvest, Crossing & Grand Corridor village patch)
  if (curMap == MAP_HARVEST || curMap == MAP_CROSSING || curMap == MAP_GRAND) {
    const float ROW = 7.0f, STEP = 3.5f;
    float cx0 = x0 - 20.0f, cx1 = x1 + 20.0f, cy0 = y0 - 10.0f, cy1 = y1 + 48.0f;
    for (int r = (int)floorf(cy0 / ROW); r <= (int)ceilf(cy1 / ROW); r++) {
      for (int m = (int)floorf(cx0 / STEP); m <= (int)ceilf(cx1 / STEP); m++) {
        uint32_t h = hash2(m * 3 + 11, r * 5 + 7);
        float r1 = rnd01(h), r2 = rnd01(h * 2654435761u + 5), r3 = rnd01(h * 40503u + 17);
        float rx = (m + 0.25f + 0.5f * r1) * STEP, ry = (r + 0.35f + 0.3f * r2) * ROW;
        if (rx < 2.0f || ry < 2.0f || rx > WX - 3.0f || ry > WYD - 3.0f) continue;
        if (world_gtype(rx, ry) != T_CORN) continue;
        float bu = gnear(burn, rx, ry), ct = gnear(cutg, rx, ry);
        float hgt = (16.5f + 4.2f * r3) * (1.0f - 0.6f * bu) * (1.0f - 0.75f * ct);
        if (hgt < 3.0f) continue;
        float bx, by; bend_at(rx, ry, 0.8f + 0.4f * r1, 0.42f, &bx, &by);
        float sv0 = sm_get(rx, ry, hgt * 0.8f), cld = cloud_shade(rx, ry, t);
        float sv = sv0 * lerpf(cloudDim, 1.0f, cld);
        float cl = floorf(vnoise(rx / 6.0f + 13.0f, ry / 6.0f + 2.0f) * 3.0f) * 0.5f;
        Blade S = {hgt, bx, by, 0.75f + 0.35f * cl, sv0, 0.15f, 0.13f,
                   C_ROOT, C_CORN1, C_CORN2, C_TASSEL, 0, bu, 1, 0.2f, cld};
        draw_blade_clipped(rx, ry, &S, minx, maxx);
        // Arching corn leaves
        float bm = sqrtf(bx * bx + by * by), zt = hgt * sqrtf(maxf(0.05f, 1.0f - bm * bm));
        for (int lf = 0; lf < 5; lf++) {
          float lr = rnd01(hash32(h + lf * 977u)), at = 0.32f + 0.12f * lf, ang = lr * TAU + lf * 2.4f;
          int li = (int)(at * BLADE_LUT_N); if (li > BLADE_LUT_N) li = BLADE_LUT_N;
          float ax = rx + bx * hgt * lut_t17[li], ay = ry + by * hgt * lut_t17[li], az = zt * lut_t085[li];
          float len = 8.0f + 3.5f * lr, sway = 0.12f * sinf(t * 3.1f + lr * 30.0f) * (0.4f + bm * 3.0f);
          float ldx = cosf(ang + sway), ldy = sinf(ang + sway);
          const float *lc = (lf + (h & 3)) % 3 == 0 ? C_CORN3 : (lf & 1) ? C_CORN2 : C_CORN1;
          int nn = (int)len + 2;
          for (int s = 0; s <= nn; s++) {
            float q = s / (float)nn, hx = len * q, hz2 = len * (0.55f * q - 0.95f * q * q);
            float px = ax + ldx * hx + bx * 4.0f * q, py = ay + ldy * hx + by * 4.0f * q, pz = az + hz2;
            if (pz < 0.5f) break;
            int sx = (int)floorf(px - camX), sy = (int)floorf(py * SY - pz * SZ - camY);
            if (sx < minx || sx >= maxx || (unsigned)sy >= H) continue;
            float d = py * CY + pz * CZ;
            if (d <= zb[sy][sx]) continue;
            float tzn = 0.55f - 1.9f * q, il = 1.0f / sqrtf(1.0f + tzn * tzn);
            float tl = (ldx * SUN.x + ldy * SUN.y) * il + tzn * il * SUN.z;
            float kk = sqrtf(maxf(0.0f, 1.0f - tl * tl));
            float li2 = sv * (0.35f + 0.8f * kk) * (0.45f + 0.55f * at), am = 0.35f + 0.5f * at;
            float br = (0.78f + 0.3f * cl) * (1.0f - 0.85f * bu);
            float cr = lc[0] * br * (sunCol[0] * li2 + skyCol[0] * am);
            float cg = lc[1] * br * (sunCol[1] * li2 + skyCol[1] * am);
            float cb = lc[2] * br * (sunCol[2] * li2 + skyCol[2] * am);
            put_clipped(sx, sy, minx, maxx, d, cr, cg, cb, 0.0f, O_VEG);
            if (q < 0.6f) put_clipped(sx, sy + 1, minx, maxx, d - 0.01f, cr * 0.8f, cg * 0.8f, cb * 0.8f, 0.0f, O_VEG);
          }
        }
      }
    }
  }
}

static void draw_fields(float t) {
  DrawFieldsCtx ctx = {t};
  jobs_parallel_for(W, draw_fields_strip, &ctx);
}

// ---------------------------------------------------------------- parallel ground, roads, city streets & rivers
static void draw_ground_rows(int y0, int y1, int wid, void *ctx) {
  (void)wid;
  float t = ((DrawFieldsCtx *)ctx)->t;
  for (int sy = y0; sy < y1; sy++) {
    float y = (sy + camY + 0.5f) / SY;
    float d = y * CY;
    for (int sx = 0; sx < W; sx++) {
      float x = sx + camX + 0.5f;
      int ty = world_gtype(x, y);
      float n1 = vnoise(x / 3.1f, y / 3.1f);
      float n2 = vnoise(x / 11.0f + 5.0f, y / 9.0f + 2.0f);
      float n = floorf((0.6f * n1 + 0.4f * n2) * 4.0f) * (1.0f / 3.0f);
      float c[3], open = 1.0f, e = 0.0f;
      uint8_t cls = O_GROUND;

      if (ty == T_WATER) {
        cls = O_WATER;
        // Animated water currents + crisp concentric downwash & blast ripple rings (a la BeyondTheBoxCN!)
        float rip = gsamp(wRip, x, y);
        float rxp = gsamp(wRip, x + 2.0f, y) - gsamp(wRip, x - 2.0f, y);
        float ryp = gsamp(wRip, x, y + 2.0f) - gsamp(wRip, x, y - 2.0f);
        float concFoam = 0.0f;
        for (int si = 0; si < nsrc; si++) {
          const Src *sr = &srcs[si];
          float sdx = x - sr->x, sdy = y - sr->y;
          float rr = sqrtf(sdx * sdx + sdy * sdy);
          if (sr->type == S_JET) {
            float maxR = sr->r0 * 2.8f;
            if (rr < maxR) {
              float env = (1.0f - rr / maxR) * minf(1.0f, sr->v / 170.0f);
              float ring = sinf(rr * 0.58f - t * 15.0f);
              float crest = sstep(0.62f, 0.92f, ring) * env;
              concFoam = maxf(concFoam, crest);
              rip += ring * 0.25f * env;
            }
          } else {
            float q = fabsf(rr - sr->R) / maxf(sr->w * 0.65f, 3.0f);
            if (q < 2.2f) {
              float crest = expf(-q * q) * minf(1.0f, sr->v / 180.0f);
              concFoam = maxf(concFoam, crest);
              rip += crest * 0.5f;
            }
          }
        }
        float flow = vnoise(x / 14.0f - t * 0.9f, y / 10.0f + t * 0.4f);
        float wave = 0.5f + 0.5f * sinf((x * 0.16f + y * 0.24f) - t * 3.4f + flow * 4.0f);
        float blend = clampf(0.30f + 0.45f * wave + rip * 0.35f, 0.0f, 1.0f);
        if (curMap == MAP_HONGKONG) {
          // Deep stormy obsidian-teal Victoria Harbour water!
          float hkW1[3] = {0.015f, 0.065f, 0.11f}, hkW2[3] = {0.03f, 0.14f, 0.20f};
          for (int q = 0; q < 3; q++) c[q] = lerpf(hkW1[q], hkW2[q], blend);
          // Shoreline breaking white seafoam + fine neon city reflection ripples near seawalls!
          float yN, yS; hk_harbour_bounds(x, &yN, &yS);
          float dShore = minf(fabsf(y - yN), fabsf(y - yS));
          if (dShore < 20.0f) {
            float sh = sstep(20.0f, 3.0f, dShore) * (0.55f + 0.45f * sinf(x * 0.16f + t * 5.2f + flow * 3.0f));
            concFoam = maxf(concFoam, sh * 0.85f);
          }
          if (dShore < 150.0f && nightFactor > 0.3f) {
            float band = vnoise(x / 18.0f, 1.3f) * 5.0f;
            int bi = ((int)floorf(band)) & 3;
            static const float wr[4][3] = {{0.08f,0.92f,0.62f},{0.95f,0.20f,0.45f},{0.18f,0.75f,1.0f},{1.0f,0.76f,0.20f}};
            float streak = sstep(0.58f, 0.90f, sinf(y * 0.45f + flow * 5.0f - t * 3.8f)) * sstep(150.0f, 18.0f, dShore);
            float rk = streak * nightFactor * 0.28f;
            c[0] += wr[bi][0] * rk; c[1] += wr[bi][1] * rk; c[2] += wr[bi][2] * rk;
          }
          // Narrow blazing Pacific Rim Oceanic Breach Fissure at (4096, 3090)!
          float bdx = (x - 4096.0f) / 145.0f, bdy = (y - 3090.0f) / 48.0f;
          float bcrack = fabsf(bdy + 0.20f * sinf(bdx * 5.5f)) + maxf(0.0f, fabsf(bdx) - 1.0f) * 2.5f;
          if (bcrack < 0.68f) {
            float pulse = 0.72f + 0.28f * sinf(t * 4.6f + bdx * 3.0f);
            float gGlow = sstep(0.68f, 0.05f, bcrack) * pulse;
            c[0] += 0.14f * gGlow; c[1] += 1.55f * gGlow; c[2] += 1.95f * gGlow;
            e = maxf(e, gGlow * 1.25f);
          }
        } else {
          for (int q = 0; q < 3; q++) c[q] = lerpf(C_WATER1[q], C_WATER2[q], blend);
        }
        // Thin crisp foam crests + subtle wave glints (never solid white wash)
        float slope = sqrtf(rxp * rxp + ryp * ryp);
        float waveFoam = sstep(0.24f, 0.52f, slope * 1.4f + maxf(0.0f, rip - 0.18f));
        float foam = clampf(maxf(concFoam * 0.85f, waveFoam * 0.72f), 0.0f, 0.92f);
        float glint = (wave > 0.88f && n1 > 0.62f) ? 0.50f : 0.0f;
        for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_FOAM[q], clampf(foam + glint, 0.0f, 0.92f));
        float sv = sun_at(sm_get(x, y, 0.0f), cloud_shade(x, y, t), sx, sy);
        float dl[3]; dyn_light(x, y, 1.5f, NULL, dl);
        for (int q = 0; q < 3; q++) {
          float specW = sv * (glint * 0.9f + foam * 0.28f) * sunCol[q];
          c[q] = c[q] * (sunCol[q] * sv * SUN.z * 0.98f + skyCol[q] * 1.05f + dl[q] * 1.15f) + specW;
        }
        zb[sy][sx] = d; fb[sy][sx][0] = c[0]; fb[sy][sx][1] = c[1]; fb[sy][sx][2] = c[2];
        em[sy][sx] = e; ob[sy][sx] = cls;
        continue;
      }

      if (ty == T_ASPHALT || ty == T_BRIDGE) {
        int isBridge = (ty == T_BRIDGE);
        for (int q = 0; q < 3; q++) {
          c[q] = isBridge ? lerpf(C_BRIDGE2[q], C_BRIDGE1[q], n) : lerpf(C_ASPHD[q], C_ASPH[q], n);
        }
        if (curMap == MAP_HARVEST && isBridge) {
          // Rural wooden plank bridge
          float plank = fmodf(x + 1000.0f, 5.0f);
          float seam = (plank < 0.8f) ? 0.65f : 1.0f;
          for (int q = 0; q < 3; q++) c[q] = lerpf(C_RUT[q], C_ROAD[q], 0.45f + 0.3f * n) * seam;
        } else {
          // Crisp road markings: dashed white lanes, double yellow centerlines, crosswalks!
          int markW = 0, markY = 0;
          if (curMap == MAP_GRAND) {
            float vx = minf(minf(fabsf(x - 1680.0f), fabsf(x - 3680.0f)),
                            minf(fabsf(x - 4920.0f), minf(fabsf(x - 6160.0f), fabsf(x - 7320.0f))));
            float hy = minf(minf(fabsf(y - 720.0f), fabsf(y - 2180.0f)),
                            minf(fabsf(y - 3560.0f), fabsf(y - 4420.0f)));
            int inInter = (vx < 36.0f && hy < 36.0f);
            if (!inInter) {
              if (vx < 34.0f) {
                if (vx < 1.2f) markY = 1;
                if (fabsf(vx - 15.5f) < 1.0f && ((int)y & 31) < 14) markW = 1;
                if (hy >= 36.0f && hy < 50.0f && (((int)x) & 7) < 4) markW = 1;
              }
              if (hy < 34.0f) {
                if (hy < 1.2f) markY = 1;
                if (fabsf(hy - 15.5f) < 1.0f && ((int)x & 31) < 14) markW = 1;
                if (vx >= 36.0f && vx < 50.0f && (((int)y) & 7) < 4) markW = 1;
              }
            }
          } else if (curMap == MAP_CROSSING) {
            if (fabsf(x - 4096.0f) < 42.0f) {
              if (fabsf(x - 4096.0f) < 1.2f || (fabsf(fabsf(x - 4096.0f) - 2.6f) < 0.8f)) markY = 1;
              if ((fabsf(fabsf(x - 4096.0f) - 18.0f) < 1.1f) && ((int)y & 31) < 15) markW = 1;
              if (isBridge && fabsf(fabsf(x - 4096.0f) - 39.5f) < 2.2f) {
                for (int q = 0; q < 3; q++) c[q] = C_WALK1[q];
              }
            }
            if (fabsf(y - 2160.0f) < 32.0f || fabsf(y - 1240.0f) < 30.0f) {
              float cy = fabsf(y - 2160.0f) < 32.0f ? 2160.0f : 1240.0f;
              if (fabsf(y - cy) < 1.2f && fabsf(x - 4096.0f) > 48.0f) markY = 1;
            }
          } else if (curMap == MAP_SKYLINE) {
            float vx = minf(minf(fabsf(x - 1360.0f), fabsf(x - 3160.0f)),
                            minf(fabsf(x - 5032.0f), fabsf(x - 6832.0f)));
            float hy = minf(minf(fabsf(y - 1160.0f), fabsf(y - 2200.0f)),
                            minf(fabsf(y - 3940.0f), fabsf(y - 4980.0f)));
            int inInter = (vx < 38.0f && hy < 36.0f);
            if (!inInter) {
              if (vx < 36.0f) {
                if (vx < 1.1f) markY = 1;
                if (fabsf(vx - 16.0f) < 1.0f && ((int)y & 31) < 14) markW = 1;
                if (hy >= 36.0f && hy < 50.0f && (((int)x) & 7) < 4) markW = 1;
              }
              if (hy < 34.0f) {
                if (hy < 1.1f) markY = 1;
                if (fabsf(hy - 15.0f) < 1.0f && ((int)x & 31) < 14) markW = 1;
                if (vx >= 38.0f && vx < 52.0f && (((int)y) & 7) < 4) markW = 1;
              }
            }
          } else if (curMap == MAP_HONGKONG) {
            float vx = minf(minf(fabsf(x - 2120.0f), fabsf(x - 3180.0f)),
                            minf(fabsf(x - 4096.0f), minf(fabsf(x - 5120.0f), fabsf(x - 6180.0f))));
            float hy = minf(minf(fabsf(y - 980.0f), fabsf(y - 1580.0f)),
                            minf(fabsf(y - 2160.0f), minf(fabsf(y - 4340.0f), fabsf(y - 5040.0f))));
            if (isBridge) {
              if (fabsf(x - 4096.0f) < 46.0f) {
                if (fabsf(fabsf(x - 4096.0f) - 43.0f) < 2.2f) for (int q = 0; q < 3; q++) c[q] = C_LINEY[q];
                if (fabsf(x - 4096.0f) < 1.6f) markY = 1;
                if (fabsf(fabsf(x - 4096.0f) - 21.0f) < 1.1f && ((int)y & 31) < 15) markW = 1;
              } else if (vx < 1.5f) markY = 1;
            } else if (!(vx < 36.0f && hy < 34.0f)) {
              if (vx < 34.0f) {
                if (vx < 1.2f) markY = 1;
                if (fabsf(vx - 15.0f) < 1.0f && ((int)y & 31) < 14) markW = 1;
                if (hy >= 34.0f && hy < 48.0f && (((int)x) & 7) < 4) markW = 1;
              }
              if (hy < 32.0f) {
                if (hy < 1.2f) markY = 1;
                if (fabsf(hy - 14.0f) < 1.0f && ((int)x & 31) < 14) markW = 1;
                if (vx >= 36.0f && vx < 50.0f && (((int)y) & 7) < 4) markW = 1;
              }
            }
          } else if (curMap == MAP_OASIS || curMap == MAP_FOUNDRY) {
            if (fabsf(x - 4096.0f) < 38.0f && fabsf(x - 4096.0f) < 1.2f) markY = 1;
            if (fabsf(y - 3072.0f) < 34.0f && fabsf(y - 3072.0f) < 1.2f) markY = 1;
          }
          if (markW) for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_LINEW[q], 0.82f);
          if (markY) for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_LINEY[q], 0.88f);
        }
      } else if (ty == T_TRACK) {
        float cxT = (curMap == MAP_GRAND) ? 2980.0f : 3120.0f;
        float cyT = (curMap == MAP_GRAND) ? 2920.0f : 1700.0f;
        float rxT = (curMap == MAP_GRAND) ? 230.0f  : 210.0f;
        float ryT = (curMap == MAP_GRAND) ? 145.0f  : 135.0f;
        float tr = sqrtf(((x - cxT) / rxT) * ((x - cxT) / rxT) + ((y - cyT) / ryT) * ((y - cyT) / ryT));
        for (int q = 0; q < 3; q++) c[q] = lerpf(C_TRACK2[q], C_TRACK1[q], n);
        float lane = fmodf(tr * 16.0f, 1.0f);
        if (lane < 0.08f || tr > 0.975f || tr < 0.795f) {
          for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_LINEW[q], 0.78f);
        }
      } else if (ty == T_SOCCER) {
        float cxT = (curMap == MAP_GRAND) ? 2980.0f : 3120.0f;
        float cyT = (curMap == MAP_GRAND) ? 2920.0f : 1700.0f;
        int stripe = (((int)x) / 24) & 1;
        for (int q = 0; q < 3; q++) c[q] = lerpf(stripe ? C_PITCH1[q] : C_PITCH2[q], C_PITCH1[q], n * 0.3f);
        float dx = fabsf(x - cxT), dy = fabsf(y - cyT);
        float cr = sqrtf(dx * dx + dy * dy);
        if (dx < 1.4f || fabsf(cr - 32.0f) < 1.4f ||
            (fabsf(dx - 115.0f) < 1.5f && dy < 68.0f) || (fabsf(dy - 68.0f) < 1.5f && dx < 115.0f)) {
          for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_LINEW[q], 0.88f);
        }
      } else if (ty == T_SAND) {
        // Golden desert dunes with wind-carved ripple bands!
        float dune = 0.5f + 0.5f * sinf((x * 0.045f + y * 0.07f) + n2 * 3.8f);
        float rip = 0.5f + 0.5f * sinf((x * 0.35f + y * 0.18f) + n1 * 1.4f);
        float qd = floorf(dune * 4.0f) * 0.25f;
        for (int q = 0; q < 3; q++) {
          float base = lerpf(C_SAND2[q], C_SAND1[q], qd);
          c[q] = lerpf(base, C_SAND_DUNE[q], (rip > 0.72f ? 0.35f : 0.0f));
        }
      } else if (ty == T_SNOW) {
        // Frosted winter snowdrifts with icy blue wind-shadows!
        float drift = floorf(vnoise(x / 34.0f, y / 22.0f) * 4.0f) * 0.25f;
        for (int q = 0; q < 3; q++) {
          float base = lerpf(C_SNOW_SH[q], C_SNOW2[q], drift);
          c[q] = lerpf(base, C_SNOW1[q], n);
        }
      } else if (ty == T_SIDEWALK || ty == T_PLAZA) {
        int gx = ((int)x) & 15, gy = ((int)y) & 15;
        float tileEdge = (gx == 0 || gy == 0) ? 0.80f : 1.0f;
        const float *a = (ty == T_SIDEWALK) ? C_WALK2 : C_PLAZA2;
        const float *b = (ty == T_SIDEWALK) ? C_WALK1 : C_PLAZA1;
        for (int q = 0; q < 3; q++) c[q] = lerpf(a[q], b[q], n) * tileEdge;
      } else if (ty == T_ROAD || ty == T_DIRT_PAD) {
        float k = 0.0f, mid = 0.0f;
        if (curMap == MAP_HARVEST && ty == T_ROAD) {
          float u, v; layout(x, y, &u, &v);
          float vv = v - 6.0f * sinf(u * 0.011f);
          float rut = minf(fabsf(vv - 6.5f), fabsf(vv + 6.5f));
          k = sstep(3.4f, 1.2f, rut) * (0.6f + 0.4f * vnoise(u / 14.0f, 1.7f));
          mid = sstep(3.2f, 0.5f, fabsf(vv)) * 0.5f;
        }
        for (int q = 0; q < 3; q++) {
          c[q] = lerpf(lerpf(C_ROADD[q], C_ROAD[q], n), C_RUT[q], k);
          c[q] = lerpf(c[q], C_WEED1[q] * 0.8f, mid * n1);
        }
        if (rnd01(hash2((int)x, (int)y)) > 0.985f) { c[0] *= 1.35f; c[1] *= 1.35f; c[2] *= 1.35f; }
      } else {
        for (int q = 0; q < 3; q++) c[q] = lerpf(C_SOILD[q], C_SOIL[q], n);
        if (ty == T_VERGE || ty == T_FARVERGE)
          for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_WEED1[q] * 0.55f, 0.6f);
        else if (ty == T_PARK_GRASS)
          for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_PARK_SOIL[q], 0.82f);

        float fxv = gnear(fX, x, y), fyv = gnear(fY, x, y), fm = sqrtf(fxv * fxv + fyv * fyv);
        float ex = maxf(maxf(fm * 0.8f, gnear(burn, x, y)), gnear(cutg, x, y));
        if (ty == T_WHEAT) {
          float u = x, v = y;
          if (curMap == MAP_HARVEST) layout(x, y, &u, &v);
          float tl = fmodf(u + 4000.0f, curMap == MAP_HARVEST ? 172.0f : 180.0f);
          float tr = minf(fabsf(tl - 20.0f), fabsf(tl - 39.0f));
          if ((curMap == MAP_HARVEST || curMap == MAP_CROSSING) && tr < 1.7f) {
            for (int q = 0; q < 3; q++) c[q] = lerpf(C_TRAM[q], C_SOIL[q], n);
            open = 0.75f;
          } else {
            for (int q = 0; q < 3; q++) c[q] = lerpf(lerpf(C_UNDER[q] * 0.8f, C_UNDER[q], n), c[q], ex * 0.7f);
            open = lerpf(0.80f, 1.0f, ex);
          }
        } else if (ty == T_CORN) {
          open = lerpf(0.30f, 1.0f, ex);
        } else {
          open = 0.85f;
        }
      }

      // Battle scars: scorch craters, ash, persistent blood pools, glowing embers
      float bu = gnear(burn, x, y), bl = gnear(blood, x, y);
      if (bu > 0.02f) {
        float a = minf(1.0f, bu * 1.4f);
        for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], n1 > 0.72f ? C_ASH[q] : C_CHAR[q], a);
      }
      if (bl > 0.05f) {
        float a = minf(0.92f, bl * 1.3f);
        for (int q = 0; q < 3; q++) c[q] = lerpf(c[q], C_BLOOD[q] * 0.75f, a);
      }

      float sv = sun_at(sm_get(x, y, 0.0f), cloud_shade(x, y, t), sx, sy);
      float dl[3]; dyn_light(x, y, 1.0f, NULL, dl);
      float ht = gnear(heat, x, y);
      float li = sv * SUN.z * open;
      float wetSheen = 0.0f;
      if (wetFactor > 0.05f && (ty == T_ASPHALT || ty == T_BRIDGE || ty == T_PLAZA || ty == T_SIDEWALK || ty == T_TRACK)) {
        // Darkened slick wet road surface + refined puddle reflections!
        float puddle = sstep(0.48f, 0.80f, n2) * wetFactor;
        float dkMul = (curMap == MAP_HONGKONG && nightFactor > 0.3f) ? 0.56f : 0.70f;
        for (int q = 0; q < 3; q++) c[q] *= lerpf(1.0f, dkMul, wetFactor);
        wetSheen = puddle * ((curMap == MAP_HONGKONG) ? 0.18f : 0.26f) * (0.75f + 0.25f * sinf(t * 7.0f + n1 * 18.0f));
        if (curMap == MAP_HONGKONG && nightFactor > 0.30f && puddle > 0.25f) {
          // Ultra-fine rain-streaked HK neon puddle glint (NO blotchy camo wash, NO ground bloom!)
          int bi = ((int)floorf(vnoise(x / 18.0f, y / 18.0f) * 4.0f)) & 3;
          static const float hkRef[4][3] = {
            {0.08f, 0.85f, 0.56f}, {0.92f, 0.18f, 0.44f},
            {0.12f, 0.68f, 0.98f}, {0.98f, 0.72f, 0.18f}
          };
          float dither = (stip(sx, sy) < 0.5f) ? 1.0f : 0.35f;
          float streak = sstep(0.55f, 0.92f, sinf(y * 0.55f + n1 * 8.0f - t * 2.5f));
          float rk = puddle * streak * dither * nightFactor * 0.16f;
          c[0] += hkRef[bi][0] * rk; c[1] += hkRef[bi][1] * rk; c[2] += hkRef[bi][2] * rk;
        }
      }
      for (int q = 0; q < 3; q++) {
        c[q] = c[q] * (sunCol[q] * li + skyCol[q] * (0.35f + 0.65f * open) + dl[q] * (1.0f + wetSheen * 1.4f))
             + skyCol[q] * wetSheen * 1.35f;
      }
      if (ht > 0.05f && n1 > 0.55f) {
        float g = ht * (0.6f + 0.4f * sinf(t * 9.0f + x * 1.3f + y * 0.7f));
        c[0] += 2.4f * g; c[1] += 0.75f * g; c[2] += 0.08f * g; e = g;
      }
      zb[sy][sx] = d;
      fb[sy][sx][0] = c[0]; fb[sy][sx][1] = c[1]; fb[sy][sx][2] = c[2];
      em[sy][sx] = e; ob[sy][sx] = cls;
    }
  }
}

static void draw_ground(float t) {
  DrawFieldsCtx ctx = {t};
  jobs_parallel_for(H, draw_ground_rows, &ctx);
}

#endif // WORLD_WORLD_H
