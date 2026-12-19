// Core Game Loop — EPOCH 2089: GRAIN & STEEL (6 Nations, 3072x2304 Mega-Maps, 6 Playable National Mechs,
// 3 Distinct National Bosses, Destructible Architecture, Multi-Nation Procedural BGM, Bilingual ZH-TW / EN).
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "../engine/core.h"
#include "../engine/jobs.h"
#include "../engine/vox.h"
#include "../engine/post.h"
#include "../world/world.h"
#include "../world/buildings.h"
#include "../models/materials.h"
#include "../models/mechs.h"
#include "../models/units.h"
#include "../models/props.h"
#include "../fx/fx.h"
#include "../audio/synth.h"
#include "i18n.h"

typedef enum {
  GS_TITLE = 0,
  GS_PLAYING,
  GS_PAUSED,
  GS_VICTORY,
  GS_DEFEAT
} GameState;

typedef struct {
  float moveX, moveY;     // -1..+1 analog (supports both WASD and mobile touch joystick!)
  int firePrimary;
  int fireSecondary;
  int jumpHold;
  int dashPress;
  int pdPress;            // point-defense / heat vent
  float mouseSX, mouseSY; // aim cursor in canvas coords
} PlayerInput;

// ---- Entities
#define MAX_SOL 56
static Soldier soldiers[MAX_SOL];

typedef struct {
  int alive, burnt, kind; // 0 = APC, 1 = Main Battle Tank
  float x, y, yaw, turYaw, speed, hp, maxHp;
  float fireCD, flash, smokeT;
} Vehicle;
#define MAX_VEH 14
static Vehicle vehicles[MAX_VEH];

typedef struct {
  int alive;
  ChassisType ch;
  float x, y, vx, vy, alt, vz;
  float yaw, torsoYaw, walkPhase, wingK, recoil, flash, pitchS, rollS;
  float hp, maxHp;
  float fireCD, missileCD, burstLeft, aiTimer, strafeDir, smokeT;
  float thr[8];
  MechXf mx;
  int isBoss; // 0=normal, 1=COLOSSUS-OMEGA, 2=PHARAOH-TITAN, 3=TSAR-VULCAN
} EnemyMech;
#define MAX_EMECH 8
static EnemyMech emechs[MAX_EMECH];

typedef struct {
  int alive;
  float x, y, z, age;
  int kind; // 0 = repair nanite crate
} Pickup;
#define MAX_PICKUP 16
static Pickup pickups[MAX_PICKUP];

// ---- Player Mech State
typedef struct {
  ChassisType ch;
  float x, y, vx, vy, alt, vz;
  float yaw, torsoYaw, walkPhase, lastFootHalf;
  float crouchK, airK, wingK, pitchS, rollS, recoil, flash;
  float hp, maxHp;
  float energy, maxEnergy;
  float heat;
  int overheated;
  float fireCD, missileCD, missileSalvoCD, pdCD, dashCD, dashTimer;
  float dashDX, dashDY;
  int missileSalvoLeft;
  float thr[8];
  MechPose pose;
  MechXf mx;
  int wasAir;
  float maxAirAlt;
  V3 aimWorld;
  int lockType, lockIdx; // 0=none, 1=soldier, 2=vehicle, 3=emech, 4=building
} PlayerMech;

typedef struct {
  GameState state;
  int mission;       // 0=Eastern, 1=Nordic, 2=Pacific, 3=Sunsea, 4=Foundry, 5=Sandbox
  int wave;
  int maxWaves;
  int sandboxMode;
  int autoPilot;
  int hideHud;
  int showRadar;
  int titleSel;
  int pauseSel;

  float missionT;
  float waveDelay;
  float combatLevel;
  float camFX, camFY, camVX, camVY;
  float shakeX, shakeY;

  int score, killsInf, killsVeh, killsMech, bldgsCollapsed, rpgsIntercepted;
  StrId toastId;
  char toastCustom[128];
  float toastTimer;
  float slowMoTimer;
} GameCtx;

static PlayerMech g_pl;
static GameCtx g_game;

// ---------------------------------------------------------------- Helpers
static void play_sfx_3d(SfxKind kind, float wx, float wy, float baseGain, float pitch) {
  float cx = camX + W * 0.5f, cy = (camY + H * 0.5f) / SY;
  float dx = wx - cx, dy = wy - cy;
  float dist = sqrtf(dx * dx + dy * dy);
  float att = 1.0f / (1.0f + (dist * dist) / (360.0f * 360.0f));
  float pan = clampf(dx / 250.0f, -0.95f, 0.95f);
  synth_play(kind, baseGain * att, pan, pitch);
}

static void game_toast_id(StrId id, float dur) {
  g_game.toastId = id;
  g_game.toastCustom[0] = '\0';
  g_game.toastTimer = dur;
}

static void spawn_pickup(float x, float y) {
  for (int i = 0; i < MAX_PICKUP; i++) if (!pickups[i].alive) {
    pickups[i].alive = 1; pickups[i].x = x; pickups[i].y = y; pickups[i].z = 12.0f; pickups[i].age = 0.0f;
    return;
  }
}

static void spawn_soldier(float x, float y, int kind, float patrolX, float patrolY) {
  for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state == H_WAIT || soldiers[i].state == H_GONE) {
    Soldier *s = &soldiers[i];
    memset(s, 0, sizeof *s);
    s->id = i; s->kind = kind; s->state = H_WALK;
    s->pos = v3(x, y, 0); s->speed = 26.0f + (i % 4) * 2.2f;
    s->hp = kind ? 32.0f : 22.0f;
    s->loaded = 1; s->patrolX = patrolX; s->patrolY = patrolY;
    s->fireT = 0.6f + frand() * 0.9f;
    return;
  }
}

static void spawn_squad(float x, float y, int count, int hasRpg, float px, float py) {
  for (int i = 0; i < count; i++) {
    float a = i * (TAU / maxf(1.0f, (float)count));
    float ox = cosf(a) * (16.0f + frand() * 16.0f);
    float oy = sinf(a) * (16.0f + frand() * 16.0f);
    spawn_soldier(clampf(x + ox, 80, WX - 80), clampf(y + oy, 80, WYD - 80), (hasRpg && i == 0) ? 1 : 0, px, py);
  }
}

static void spawn_vehicle(int kind, float x, float y, float yaw) {
  for (int i = 0; i < MAX_VEH; i++) if (!vehicles[i].alive && !vehicles[i].burnt) {
    Vehicle *v = &vehicles[i];
    memset(v, 0, sizeof *v);
    v->alive = 1; v->kind = kind; v->x = x; v->y = y; v->yaw = yaw; v->turYaw = yaw;
    v->speed = kind ? 30.0f : 48.0f;
    v->maxHp = kind ? 220.0f : 120.0f;
    v->hp = v->maxHp;
    v->fireCD = 1.2f + frand();
    return;
  }
}

static void spawn_emech(ChassisType ch, float x, float y, int bossTag) {
  for (int i = 0; i < MAX_EMECH; i++) if (!emechs[i].alive) {
    EnemyMech *e = &emechs[i];
    memset(e, 0, sizeof *e);
    e->alive = 1; e->ch = ch; e->x = x; e->y = y; e->isBoss = bossTag;
    e->maxHp = bossTag ? (1050.0f + bossTag * 180.0f)
             : (ch == CHASSIS_E_BRUISER ? 360.0f : (ch == CHASSIS_E_SNIPER ? 240.0f : 200.0f));
    e->hp = e->maxHp;
    e->strafeDir = frand() < 0.5f ? -1.0f : 1.0f;
    e->fireCD = 1.0f + frand();
    e->missileCD = 3.2f + frand() * 2.0f;
    return;
  }
}

// ---------------------------------------------------------------- 6 Playable National Mechs
static void player_set_chassis(ChassisType ch) {
  if ((int)ch < 0 || (int)ch >= 6) ch = CHASSIS_VANGUARD;
  float hpFrac = g_pl.maxHp > 0 ? clampf(g_pl.hp / g_pl.maxHp, 0.25f, 1.0f) : 1.0f;
  g_pl.ch = ch;
  switch (ch) {
    case CHASSIS_VANGUARD: g_pl.maxHp = 440.0f; g_pl.maxEnergy = 105.0f; break;
    case CHASSIS_ANVIL:    g_pl.maxHp = 640.0f; g_pl.maxEnergy =  92.0f; break;
    case CHASSIS_KESTREL:  g_pl.maxHp = 350.0f; g_pl.maxEnergy = 148.0f; break;
    case CHASSIS_SOLARIS:  g_pl.maxHp = 390.0f; g_pl.maxEnergy = 118.0f; break;
    case CHASSIS_PALADIN:  g_pl.maxHp = 720.0f; g_pl.maxEnergy = 104.0f; break;
    case CHASSIS_KILN:     g_pl.maxHp = 590.0f; g_pl.maxEnergy =  98.0f; break;
    default:               g_pl.maxHp = 440.0f; g_pl.maxEnergy = 105.0f; break;
  }
  g_pl.hp = g_pl.maxHp * hpFrac;
  g_pl.energy = g_pl.maxEnergy;
}

static float player_move_speed(ChassisType ch) {
  switch (ch) {
    case CHASSIS_KESTREL: return 134.0f;
    case CHASSIS_SOLARIS: return 114.0f;
    case CHASSIS_VANGUARD:return 108.0f;
    case CHASSIS_PALADIN: return  94.0f;
    case CHASSIS_KILN:    return  90.0f;
    case CHASSIS_ANVIL:   return  86.0f;
    default:              return 106.0f;
  }
}

// ---------------------------------------------------------------- 5 Massive 3072x2304 National Maps!
static void populate_map_environment(MapId map) {
  nTrees = 0; nProps = 0; scareHat = 1;
  scareBend[0] = scareBend[1] = scareVel[0] = scareVel[1] = 0.0f;
  buildings_clear();

  if (map == MAP_HARVEST) {
    // Eastern Commonwealth: Vast Golden Wheat Frontier, Farm Village, Barns, Silos, Poplars, Twin Bridges!
    add_building(BSTYLE_BARN, 700, 825, 0);
    add_building(BSTYLE_SILO, 765, 815, 0);
    add_building(BSTYLE_BARN, 2320, 1080, 0);
    add_building(BSTYLE_SILO, 2380, 1070, 0);
    add_building(BSTYLE_WAREHOUSE, 2240, 1490, 0);
    for (int i = 0; i < 42; i++) {
      float u = 90.0f + i * 70.0f + (rnd01(hash32(i * 13 + 1)) - 0.5f) * 20.0f;
      float v = 216.0f + (rnd01(hash32(i * 29 + 7)) - 0.5f) * 8.0f + 7.0f * sinf(u * 0.009f);
      float tx, ty; unlayout(u, v, &tx, &ty);
      if (tx > 70 && tx < WX - 70 && ty > 70 && ty < WYD - 70 && world_gtype(tx, ty) != T_WATER) {
        add_tree(tx, ty, 0.98f + 0.25f * rnd01(hash32(i * 71 + 3)), 0, i % 3);
      }
    }
    for (int i = 0; i < 14; i++) {
      float ty = 200.0f + i * 142.0f;
      float tx = harvest_creek_x(ty) + ((i & 1) ? 52.0f : -52.0f);
      if (tx > 80 && tx < WX - 80 && world_gtype(tx, ty) != T_ROAD && world_gtype(tx, ty) != T_BRIDGE)
        add_tree(tx, ty, 0.95f + 0.2f * (i & 1), 1, i % 2);
    }
    for (int i = 0; i < 10; i++) {
      float u = 160.0f + i * 275.0f, px, py;
      unlayout(u, 261.0f + 7.0f * sinf(u * 0.009f), &px, &py);
      if (px > 60 && px < WX - 60 && py > 60 && py < WYD - 60 && world_gtype(px, py) != T_WATER)
        add_prop(PROP_POLE, px, py, 1.763f, 0);
    }
    add_prop(PROP_HAY, 1180, 1180, 0.2f, 0);
    add_prop(PROP_HAY, 1210, 1200, 1.1f, 0);
    add_prop(PROP_HAY, 1680, 1340, 0.6f, 0);
    add_prop(PROP_HAY, 1520, 1490, 0.9f, 0);
    add_prop(PROP_SCARE, 1380, 1270, 1.2f, 0);
    float tu = 1480.0f, trx, try_; unlayout(tu, 242.0f + 7.0f * sinf(tu * 0.009f), &trx, &try_);
    add_prop(PROP_TRACTOR, trx, try_, PI + 0.192f, 0);
    add_prop(PROP_TRACTOR, 1820, 1525, 0.15f, 0);
  } else if (map == MAP_CROSSING) {
    // Nordic Iron Empire: 3 River Bridges + Fortified North Suburbs + 2 Radar Towers!
    add_building(BSTYLE_RADAR,     1160, 620, 1);
    add_building(BSTYLE_RADAR,     1910, 620, 1);
    add_building(BSTYLE_TOWER,     1380, 320, 0);
    add_building(BSTYLE_TOWER,     1690, 320, 0);
    add_building(BSTYLE_APARTMENT,  990, 620, 0);
    add_building(BSTYLE_APARTMENT, 2080, 620, 0);
    add_building(BSTYLE_WAREHOUSE, 1260, 740, 0);
    add_building(BSTYLE_WAREHOUSE, 1810, 740, 0);
    add_building(BSTYLE_FOUNDRY,    680, 620, 0);
    add_building(BSTYLE_FOUNDRY,   2390, 620, 0);
    // South bank farms
    add_building(BSTYLE_BARN,      1180, 1520, 0);
    add_building(BSTYLE_SILO,      1245, 1510, 0);
    add_prop(PROP_HAY, 1360, 1560, 0.5f, 0);
    add_prop(PROP_HAY, 1740, 1540, 1.3f, 0);
    add_prop(PROP_SCARE, 1435, 1460, 0.9f, 0);
    add_prop(PROP_TRACTOR, 1340, 1610, 0.1f, 0);
    for (int i = 0; i < 8; i++) {
      float y = 340.0f + i * 195.0f;
      if (fabsf(y - crossing_river_y(1536.0f)) > 75.0f) {
        add_prop(PROP_LAMP, 1488.0f, y, 0.0f, 0);
        add_prop(PROP_LAMP, 1584.0f, y, PI, 0);
      }
    }
    for (int i = 0; i < 10; i++) {
      float x = 520.0f + i * 225.0f;
      if (fabsf(x - 1536.0f) > 75.0f) add_prop(PROP_LAMP, x, 780.0f, 1.57f, 0);
    }
    add_prop(PROP_BARRICADE, 1514, 960, 0.0f, 0);
    add_prop(PROP_BARRICADE, 1558, 960, 0.0f, 0);
    add_prop(PROP_CAR, 1518, 1110, -1.52f, 0);
    add_prop(PROP_CAR, 1558, 740, 1.65f, 1);
    add_prop(PROP_CAR, 1320, 825, 0.12f, 2);
    for (int i = 0; i < 24; i++) {
      float x = 320.0f + i * 106.0f;
      if (fabsf(x - 1536.0f) < 75.0f || fabsf(x - 840.0f) < 46.0f || fabsf(x - 2230.0f) < 46.0f) continue;
      float ry = crossing_river_y(x);
      add_tree(x, ry - 98.0f, 0.95f + 0.18f * (i & 1), 3, 0); // Nordic frosted pines on north bank!
      add_tree(x + 28.0f, ry + 96.0f, 1.0f + 0.2f * ((i + 1) & 1), 0, i % 3);
    }
  } else if (map == MAP_SKYLINE) {
    // Neo-Pacific Metroplex: 22 Destructible City Buildings + 3 Radar Command Towers + Central Park!
    add_building(BSTYLE_RADAR,      855,  635, 1);
    add_building(BSTYLE_RADAR,     2215,  635, 1);
    add_building(BSTYLE_RADAR,     2215, 1665, 1);

    // Dense inner skyscraper ring framing Central Park
    add_building(BSTYLE_TOWER,      855,  990, 0);
    add_building(BSTYLE_APARTMENT,  855, 1290, 0);
    add_building(BSTYLE_TOWER,     2215,  990, 0);
    add_building(BSTYLE_APARTMENT, 2215, 1290, 0);
    add_building(BSTYLE_TOWER,     1380,  635, 0);
    add_building(BSTYLE_APARTMENT, 1690,  635, 0);
    add_building(BSTYLE_APARTMENT, 1380, 1665, 0);
    add_building(BSTYLE_TOWER,     1690, 1665, 0);
    add_building(BSTYLE_WAREHOUSE,  855, 1665, 0);
    // Outer metropolitan skyline blocks
    add_building(BSTYLE_TOWER,     1030,  990, 0);
    add_building(BSTYLE_TOWER,     2040, 1290, 0);
    add_building(BSTYLE_TOWER,      390,  990, 0);
    add_building(BSTYLE_APARTMENT,  390, 1290, 0);
    add_building(BSTYLE_TOWER,     2680,  990, 0);
    add_building(BSTYLE_APARTMENT, 2680, 1290, 0);
    add_building(BSTYLE_TOWER,     1380,  310, 0);
    add_building(BSTYLE_TOWER,     1690,  310, 0);
    add_building(BSTYLE_APARTMENT, 1380, 1985, 0);
    add_building(BSTYLE_TOWER,     1690, 1985, 0);

    add_prop(PROP_FOUNTAIN, 1536, 1150, 0.0f, 0);
    static const float ptx[16] = {1300,1360,1420,1470, 1600,1660,1720,1775, 1310,1390,1680,1765, 1450,1620,1340,1730};
    static const float pty[16] = { 945, 975, 950, 985,  980, 950, 975, 945, 1350,1330,1330,1350, 1310,1310,1150,1150};
    for (int i = 0; i < 16; i++) add_tree(ptx[i], pty[i], 0.95f + 0.22f * (i & 1), (i & 1), i % 3);

    float lx[4] = {1146, 1234, 1838, 1926};
    float ly[4] = { 785,  875, 1425, 1515};
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
      add_prop(PROP_LAMP, lx[i], ly[j], (i & 1) ? PI : 0.0f, 0);

    add_prop(PROP_CAR, 1175, 1060, 1.57f, 0);
    add_prop(PROP_CAR, 1205, 1230, -1.57f, 1);
    add_prop(PROP_CAR, 1868, 1080, 1.57f, 2);
    add_prop(PROP_CAR, 1898, 1240, -1.57f, 0);
    add_prop(PROP_CAR, 1420, 815, 0.05f, 1);
    add_prop(PROP_CAR, 1640, 1485, 3.10f, 2);
    add_prop(PROP_BARRICADE, 1190, 960, 0.0f, 0);
    add_prop(PROP_BARRICADE, 1882, 1340, 0.0f, 0);
    add_prop(PROP_BARRICADE, 1536, 830, 1.57f, 0);
  } else if (map == MAP_OASIS) {
    // Sunsea Desert Coalition: Turquoise Oasis Lake, Palm Groves, Sandstone Bastions, Refinery Silos & 3 Radars!
    add_building(BSTYLE_RADAR,     970,  700, 1);
    add_building(BSTYLE_RADAR,    2100,  700, 1);
    add_building(BSTYLE_RADAR,    2100, 1600, 1);

    add_building(BSTYLE_SANDFORT,  840,  700, 0);
    add_building(BSTYLE_SANDFORT, 1100,  700, 0);
    add_building(BSTYLE_SANDFORT, 1970,  700, 0);
    add_building(BSTYLE_SANDFORT, 2230,  700, 0);
    add_building(BSTYLE_SANDFORT, 1970, 1600, 0);
    add_building(BSTYLE_SANDFORT, 2230, 1600, 0);
    add_building(BSTYLE_SANDFORT, 1340,  890, 0);
    add_building(BSTYLE_SANDFORT, 1730,  890, 0);
    // Oil refinery storage silos
    add_building(BSTYLE_SILO,      920, 1560, 0);
    add_building(BSTYLE_SILO,      985, 1560, 0);
    add_building(BSTYLE_SILO,     1050, 1560, 0);
    add_building(BSTYLE_WAREHOUSE, 985, 1660, 0);

    // Lush Date Palm Grove encircling the Oasis Lake!
    for (int i = 0; i < 28; i++) {
      float a = i * (TAU / 28.0f);
      float px = 1536.0f + cosf(a) * (245.0f + (i % 3) * 32.0f);
      float py = 1150.0f + sinf(a) * (165.0f + (i % 3) * 24.0f);
      if (fabsf(px - 1536.0f) < 42.0f || fabsf(py - 1150.0f) < 42.0f) continue;
      add_tree(px, py, 0.95f + 0.25f * (i & 1), 2, 0); // Desert Palm!
    }
    for (int i = 0; i < 8; i++) {
      add_prop(PROP_LAMP, 1495.0f, 640.0f + i * 150.0f, 0.0f, 0);
      add_prop(PROP_LAMP, 1577.0f, 640.0f + i * 150.0f, PI, 0);
    }
    add_prop(PROP_BARRICADE, 1518, 920, 0.0f, 0);
    add_prop(PROP_BARRICADE, 1554, 920, 0.0f, 0);
    add_prop(PROP_CAR, 1518, 1280, -1.57f, 1);
    add_prop(PROP_CAR, 1340, 1140, 0.1f, 2);
  } else {
    // MAP_FOUNDRY: Red Foundry Republic — Snow Steppe, Frosted Winter Wheat, Slate Canal & Heavy Steel Mills!
    add_building(BSTYLE_RADAR,    1024,  580, 1);
    add_building(BSTYLE_RADAR,    1536,  520, 1);
    add_building(BSTYLE_RADAR,    2048,  580, 1);

    add_building(BSTYLE_FOUNDRY,   840,  860, 0);
    add_building(BSTYLE_FOUNDRY,  1260,  860, 0);
    add_building(BSTYLE_FOUNDRY,  1810,  860, 0);
    add_building(BSTYLE_FOUNDRY,  2230,  860, 0);
    add_building(BSTYLE_FOUNDRY,  1260,  580, 0);
    add_building(BSTYLE_FOUNDRY,  1810,  580, 0);
    add_building(BSTYLE_SILO,     1440,  860, 0);
    add_building(BSTYLE_SILO,     1630,  860, 0);
    add_building(BSTYLE_WAREHOUSE, 840,  580, 0);
    add_building(BSTYLE_WAREHOUSE,2230,  580, 0);
    // Frosted Pine forests lining the snow plains!
    for (int i = 0; i < 36; i++) {
      float rx = 240.0f + rnd01(hash32(i * 97 + 13)) * (WX - 480.0f);
      float ry = (i < 18) ? (1250.0f + rnd01(hash32(i * 53 + 7)) * 750.0f)
                          : (180.0f  + rnd01(hash32(i * 67 + 19)) * 240.0f);
      int ty = world_gtype(rx, ry);
      if (ty == T_SNOW) add_tree(rx, ry, 0.95f + 0.28f * (i & 1), 3, 0);
    }
    for (int i = 0; i < 10; i++) {
      float x = 760.0f + i * 172.0f;
      if (fabsf(x - 1536.0f) > 55.0f) add_prop(PROP_LAMP, x, 755.0f, 1.57f, 0);
    }
    add_prop(PROP_BARRICADE, 1516, 1020, 0.0f, 0);
    add_prop(PROP_BARRICADE, 1556, 1020, 0.0f, 0);
    add_prop(PROP_CAR, 1520, 1340, -1.57f, 0);
    add_prop(PROP_TRACTOR, 1280, 1480, 0.3f, 0);
  }
}

static void spawn_mission_wave(int mission, int wave) {
  if (mission == 0) { // Eastern Commonwealth (Wheat Frontier)
    if (wave == 1) {
      spawn_squad(1620, 1050, 6, 1, 1420, 1180);
      spawn_squad(1760, 1220, 5, 1, 1500, 1240);
      spawn_vehicle(0, 1780, 1120, PI);
      game_toast_id(STR_TOAST_OP1_W1, 3.6f);
    } else if (wave == 2) {
      spawn_squad(1920, 960, 6, 1, 1500, 1160);
      spawn_vehicle(1, 2060, 1080, PI);
      spawn_vehicle(0, 1980, 1380, 2.7f);
      spawn_emech(CHASSIS_E_SCOUT, 2080, 1200, 0);
      game_toast_id(STR_TOAST_OP1_W2, 3.6f);
    } else {
      spawn_squad(2040, 1120, 6, 1, 1480, 1180);
      spawn_emech(CHASSIS_E_SCOUT, 2120, 1020, 0);
      spawn_emech(CHASSIS_E_SNIPER, 2180, 1260, 0);
      spawn_emech(CHASSIS_E_BRUISER, 2160, 1140, 0);
      game_toast_id(STR_TOAST_OP1_W3, 4.0f);
    }
  } else if (mission == 1) { // Nordic Iron Empire (Frost Bridge)
    if (wave == 1) {
      spawn_squad(1536, 940, 6, 1, 1536, 1120);
      spawn_squad(1180, 720, 6, 1, 1320, 820);
      spawn_squad(1890, 720, 6, 1, 1750, 820);
      spawn_vehicle(0, 1536, 820, 1.57f);
      spawn_vehicle(1, 1220, 820, 0.2f);
      spawn_vehicle(1, 1850, 820, 2.9f);
      game_toast_id(STR_TOAST_OP2_W1, 4.2f);
    } else {
      spawn_squad(1536, 480, 6, 1, 1536, 820);
      spawn_emech(CHASSIS_E_SCOUT, 1200, 480, 0);
      spawn_emech(CHASSIS_E_SNIPER, 1536, 420, 0);
      spawn_emech(CHASSIS_E_BRUISER, 1860, 480, 0);
      game_toast_id(STR_TOAST_OP2_W2, 4.0f);
    }
  } else if (mission == 2) { // Neo-Pacific Metroplex (Iron Skyline + Boss COLOSSUS-OMEGA)
    if (wave == 1) {
      spawn_squad(1190, 810, 6, 1, 1350, 960);
      spawn_squad(1882, 830, 6, 1, 1720, 960);
      spawn_squad(1882, 1470, 5, 1, 1720, 1340);
      spawn_vehicle(0, 1190, 830, 0.0f);
      spawn_vehicle(1, 1882, 1470, PI);
      spawn_emech(CHASSIS_E_SCOUT, 980, 830, 0);
      spawn_emech(CHASSIS_E_BRUISER, 2060, 830, 0);
      game_toast_id(STR_TOAST_OP3_W1, 4.2f);
    } else {
      spawn_squad(1536, 760, 6, 1, 1536, 1080);
      spawn_emech(CHASSIS_E_SCOUT, 1190, 1150, 0);
      spawn_emech(CHASSIS_E_BOSS, 1882, 830, 1); // COLOSSUS-OMEGA!
      game_toast_id(STR_TOAST_OP3_W2, 5.0f);
      play_sfx_3d(SFX_POWERUP, 1882, 830, 1.15f, 0.65f);
    }
  } else if (mission == 3) { // Sunsea Coalition (Oasis Siege + Boss PHARAOH-TITAN)
    if (wave == 1) {
      spawn_squad(1536, 910, 6, 1, 1536, 1150);
      spawn_squad(1060, 820, 6, 1, 1280, 1000);
      spawn_squad(2020, 820, 6, 1, 1820, 1000);
      spawn_vehicle(0, 1536, 860, 1.57f);
      spawn_vehicle(1, 1940, 1150, PI);
      spawn_emech(CHASSIS_E_SNIPER, 1160, 740, 0);
      spawn_emech(CHASSIS_E_SCOUT, 1980, 1440, 0);
      game_toast_id(STR_TOAST_OP4_W1, 4.2f);
    } else {
      spawn_squad(1536, 760, 6, 1, 1536, 1100);
      spawn_emech(CHASSIS_E_SNIPER, 1260, 1150, 0);
      spawn_emech(CHASSIS_BOSS_PHARAOH, 1860, 1150, 2); // PHARAOH-TITAN!
      game_toast_id(STR_TOAST_OP4_W2, 5.0f);
      play_sfx_3d(SFX_POWERUP, 1860, 1150, 1.15f, 0.60f);
    }
  } else if (mission == 4) { // Red Foundry Republic (Winter Foundry + Ultimate Boss TSAR-VULCAN)
    if (wave == 1) {
      spawn_squad(1536, 1000, 6, 1, 1536, 1220);
      spawn_squad(1024, 960, 6, 1, 1150, 1180);
      spawn_squad(2048, 960, 6, 1, 1920, 1180);
      spawn_vehicle(1, 1536, 720, 1.57f);
      spawn_vehicle(1, 1024, 720, 0.4f);
      spawn_emech(CHASSIS_E_BRUISER, 1240, 720, 0);
      spawn_emech(CHASSIS_E_BRUISER, 1840, 720, 0);
      game_toast_id(STR_TOAST_OP5_W1, 4.2f);
    } else {
      spawn_squad(1536, 680, 6, 1, 1536, 1050);
      spawn_emech(CHASSIS_E_SNIPER, 1024, 720, 0);
      spawn_emech(CHASSIS_BOSS_VULCAN, 1536, 720, 3); // TSAR-VULCAN!
      game_toast_id(STR_TOAST_OP5_W2, 5.2f);
      play_sfx_3d(SFX_POWERUP, 1536, 720, 1.2f, 0.55f);
    }
  } else { // SANDBOX
    float ang = frand() * TAU;
    float sx = clampf(g_pl.x + cosf(ang) * 290.0f, 160, WX - 160);
    float sy = clampf(g_pl.y + sinf(ang) * 250.0f, 160, WYD - 160);
    spawn_squad(sx, sy, 6, 1, g_pl.x, g_pl.y);
    spawn_vehicle((wave & 1), clampf(sx + 60, 160, WX - 160), sy, ang + PI);
    int bossMode = (wave % 3 == 0);
    ChassisType ech = bossMode ? (ChassisType)(CHASSIS_E_BOSS + ((wave / 3) % 3))
                               : ((wave & 1) ? CHASSIS_E_BRUISER : CHASSIS_E_SCOUT);
    spawn_emech(ech, clampf(sx - 60, 160, WX - 160), clampf(sy + 40, 160, WYD - 160), bossMode ? (1 + ((wave / 3) % 3)) : 0);
    game_toast_id(STR_TOAST_SANDBOX, 3.5f);
  }
}

static void game_start_mission(int mission, ChassisType ch, TimeOfDay todOverride, int useOverride) {
  g_game.mission = mission;
  g_game.sandboxMode = (mission == 5);
  g_game.state = GS_PLAYING;
  g_game.wave = 1;
  g_game.maxWaves = (mission == 0) ? 3 : (mission == 5 ? 99 : 2);
  g_game.missionT = 0.0f;
  g_game.waveDelay = 0.0f;
  g_game.score = 0; g_game.killsInf = 0; g_game.killsVeh = 0; g_game.killsMech = 0;
  g_game.bldgsCollapsed = 0; g_game.rpgsIntercepted = 0;
  g_game.slowMoTimer = 0.0f;

  MapId map = (mission >= 0 && mission < MAP_COUNT) ? (MapId)mission : MAP_SKYLINE;
  TimeOfDay defaultTod = (map == MAP_HARVEST || map == MAP_OASIS) ? TOD_DAY
                       : ((map == MAP_CROSSING || map == MAP_FOUNDRY) ? TOD_DUSK : TOD_NIGHT);
  TimeOfDay tod = useOverride ? todOverride : defaultTod;
  curMap = map;
  core_set_tod(tod);
  mats_update_tod();
  synth_set_bgm_theme((BgmTheme)map);
  world_clear_grids();
  fx_clear_all();
  memset(soldiers, 0, sizeof soldiers);
  memset(vehicles, 0, sizeof vehicles);
  memset(emechs, 0, sizeof emechs);
  memset(pickups, 0, sizeof pickups);
  populate_map_environment(map);

  memset(&g_pl, 0, sizeof g_pl);
  g_pl.hp = 1.0f; g_pl.maxHp = 1.0f;
  player_set_chassis(ch);
  g_pl.hp = g_pl.maxHp;

  if (map == MAP_HARVEST)       { g_pl.x = 1320.0f; g_pl.y = 1260.0f; g_pl.yaw = -0.35f; }
  else if (map == MAP_CROSSING) { g_pl.x = 1536.0f; g_pl.y = 1460.0f; g_pl.yaw = -1.57f; }
  else if (map == MAP_SKYLINE)  { g_pl.x = 1536.0f; g_pl.y = 1280.0f; g_pl.yaw = -1.57f; }
  else if (map == MAP_OASIS)    { g_pl.x = 1536.0f; g_pl.y = 1480.0f; g_pl.yaw = -1.57f; }
  else                          { g_pl.x = 1536.0f; g_pl.y = 1440.0f; g_pl.yaw = -1.57f; }

  g_game.camFX = g_pl.x; g_game.camFY = g_pl.y; g_game.camVX = 0; g_game.camVY = 0;
  camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
  camXi = (int)camX; camYi = (int)camY;
  stamp_flat(g_pl.x, g_pl.y, 26.0f, 0.9f, 0, 0);

  for (int i = 0; i < 24; i++) { simT += DT; nsrc = npush = nlights = 0; field_update(simT); }

  spawn_mission_wave(mission, 1);
  synth_play(SFX_POWERUP, 0.65f, 0.0f, 1.0f);
}

static void game_init_title(void) {
  g_game.state = GS_TITLE;
  g_game.titleSel = 0;
  g_game.showRadar = 1;
  g_game.hideHud = 0;
  g_game.autoPilot = 0;
  curMap = MAP_HARVEST;
  core_set_tod(TOD_DAY);
  mats_update_tod();
  synth_set_bgm_theme(BGM_EASTERN);
  world_clear_grids();
  fx_clear_all();
  memset(soldiers, 0, sizeof soldiers);
  memset(vehicles, 0, sizeof vehicles);
  memset(emechs, 0, sizeof emechs);
  memset(pickups, 0, sizeof pickups);
  populate_map_environment(MAP_HARVEST);
  memset(&g_pl, 0, sizeof g_pl);
  player_set_chassis(CHASSIS_VANGUARD);
  g_pl.hp = g_pl.maxHp;
  g_pl.x = 1380.0f; g_pl.y = 1220.0f; g_pl.yaw = -0.35f;
  g_game.camFX = 1410.0f; g_game.camFY = 1195.0f;
  camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
  camXi = (int)camX; camYi = (int)camY;
  stamp_flat(g_pl.x, g_pl.y, 28.0f, 0.9f, 0, 0);
  spawn_squad(1620, 1140, 4, 0, 1480, 1190);
  for (int i = 0; i < 30; i++) { simT += DT; nsrc = npush = nlights = 0; field_update(simT); }
}

// ---------------------------------------------------------------- Damage & Destruction
static void damage_building(int bi, float dmg, float hitX, float hitY) {
  if (bi < 0 || bi >= nBldgs) return;
  Building *b = &bldgs[bi];
  if (!b->active || b->state == BSTATE_RUBBLE || b->state == BSTATE_COLLAPSING) return;
  b->hp -= dmg; b->flash = 0.55f;
  if (b->state == BSTATE_INTACT && b->hp <= b->maxHp * 0.55f) {
    b->state = BSTATE_DAMAGED;
    fx_debris(hitX, hitY, b->h * 0.5f, 18, 80.0f, 0x8a8e94);
    add_gfire(b->x + frands() * b->hx * 0.5f, b->y + frands() * b->hy * 0.5f, 10.0f, 14.0f, 0.95f);
  }
  if (b->hp <= 0.0f) {
    b->hp = 0.0f; b->state = BSTATE_COLLAPSING; b->collapseT = 0.0f;
    float dx = b->x - hitX, dy = b->y - hitY, l = hypotf(dx, dy) + 1.0f;
    b->tiltDirX = dx / l; b->tiltDirY = dy / l;
    fx_building_collapse_burst(b->x, b->y, b->hx, b->hy, b->h);
    play_sfx_3d(SFX_COLLAPSE, b->x, b->y, 1.05f, 1.0f);
    g_game.bldgsCollapsed++;
    g_game.score += b->isObjective ? 600 : 150;
    if (b->isObjective) {
      game_toast_id(STR_TOAST_RADAR_DOWN, 3.2f);
      play_sfx_3d(SFX_EXPLOSION, b->x, b->y, 1.0f, 0.8f);
    }
  }
}

static void kill_soldier_shot(Soldier *s, V3 dir, float power) {
  if (s->state == H_DEAD || s->state == H_HIT || s->state == H_FLY || s->state == H_GONE) return;
  float hd = atan2f(dir.y, dir.x), rel = hd - s->yaw;
  s->state = H_HIT; s->stateT = 0.0f; s->flash = 1.0f;
  s->fallTo = cosf(rel) > 0.0f ? 1.52f : -1.52f;
  s->vel = v3(dir.x * 46.0f * power, dir.y * 46.0f * power, 0.0f);
  s->poseA = 0.3f + frand() * 0.9f; s->poseB = 0.2f + frand() * 0.8f;
  fx_blood(vadd(s->pos, v3(0, 0, 15)), dir, (int)(22 * power), 92.0f);
  play_sfx_3d(SFX_KILL, s->pos.x, s->pos.y, 0.45f, 1.0f);
  g_game.killsInf++; g_game.score += 50;
}

static void blast_soldier(Soldier *s, float bx, float by, float power) {
  if (s->state == H_GONE || s->state == H_WAIT) return;
  int wasAlive = (s->state != H_DEAD && s->state != H_HIT && s->state != H_FLY);
  float dx = s->pos.x - bx, dy = s->pos.y - by, d = hypotf(dx, dy) + 1.0f;
  s->state = H_FLY; s->stateT = 0.0f; s->flash = 1.0f;
  s->vel = v3(dx / d * 120.0f * power, dy / d * 120.0f * power, 145.0f * power);
  s->spin = (frand() < 0.5f ? -1.0f : 1.0f) * (7.0f + frand() * 5.0f);
  s->yaw = atan2f(dy, dx); s->poseA = 0.6f + frand() * 0.8f; s->poseB = 0.4f + frand() * 0.8f; s->pos.z = 3.0f;
  fx_blood(vadd(s->pos, v3(0, 0, 10)), v3(dx / d, dy / d, 0.4f), 16, 110.0f);
  if (wasAlive) { g_game.killsInf++; g_game.score += 60; }
}

static void damage_vehicle(Vehicle *v, float dmg) {
  if (!v->alive) return;
  v->hp -= dmg; v->flash = 0.7f;
  if (v->hp <= 0.0f) {
    v->alive = 0; v->burnt = 1;
    fx_explosion(v->x, v->y, 6.0f, 1.2f);
    add_gfire(v->x, v->y, 12.0f, 16.0f, 1.25f);
    play_sfx_3d(SFX_EXPLOSION, v->x, v->y, 0.95f, 0.95f);
    g_game.killsVeh++; g_game.score += v->kind ? 350 : 200;
    if (v->kind) spawn_pickup(v->x + 12, v->y);
  }
}

static void damage_emech(EnemyMech *e, float dmg) {
  if (!e->alive) return;
  e->hp -= dmg; e->flash = 0.65f;
  if (e->hp <= 0.0f) {
    e->alive = 0;
    float sz = e->isBoss ? 2.1f : 1.45f;
    fx_explosion(e->x, e->y, e->alt + 24.0f, sz);
    fx_explosion(e->x + frands() * 24, e->y + frands() * 24, 6.0f, sz * 0.75f);
    flashK = minf(0.28f, flashK + 0.24f);
    play_sfx_3d(SFX_EXPLOSION, e->x, e->y, 1.25f, e->isBoss ? 0.68f : 0.85f);
    spawn_pickup(e->x, e->y);
    g_game.killsMech++;
    g_game.score += e->isBoss ? 2500 : 500;
    if (e->isBoss) {
      game_toast_id(STR_TOAST_BOSS_DOWN, 4.5f);
      g_game.slowMoTimer = 1.2f;
    }
  }
}

static void damage_player(float dmg, V3 hitPos, V3 fromDir) {
  if (g_game.state != GS_PLAYING || g_pl.hp <= 0.0f) return;
  if (g_pl.ch == CHASSIS_PALADIN) dmg *= 0.72f; // Europa Aegis heavy shield passive reduction!
  if (g_pl.dashTimer > 0.05f) dmg *= 0.35f;
  g_pl.hp -= dmg;
  g_pl.flash = maxf(g_pl.flash, 0.25f);
  fx_sparks(hitPos, vmul(fromDir, -1.0f), 6, 95.0f);
  add_light(hitPos, 1.8f, 1.2f, 0.5f, 22.0f);
  play_sfx_3d(SFX_PING, hitPos.x, hitPos.y, 0.45f, 1.0f);
  if (dmg >= 14.0f) shakeAmp = maxf(shakeAmp, 2.8f);
  if (g_pl.hp <= 0.0f) {
    g_pl.hp = 0.0f;
    fx_explosion(g_pl.x, g_pl.y, g_pl.alt + 20.0f, 1.8f);
    play_sfx_3d(SFX_EXPLOSION, g_pl.x, g_pl.y, 1.3f, 0.72f);
    g_game.state = GS_DEFEAT;
    g_game.slowMoTimer = 1.5f;
  }
}

static void apply_splash_damage(float x, float y, float z, float rad, float maxDmg, int fromPlayer) {
  for (int i = 0; i < MAX_SOL; i++) {
    Soldier *s = &soldiers[i];
    if (s->state == H_WAIT || s->state == H_GONE) continue;
    float d = hypotf(s->pos.x - x, s->pos.y - y);
    if (d < rad) blast_soldier(s, x, y, 0.8f + 0.55f * (1.0f - d / rad));
  }
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) {
    float d = hypotf(vehicles[i].x - x, vehicles[i].y - y);
    if (d < rad + 18.0f) damage_vehicle(&vehicles[i], maxDmg * (1.0f - 0.55f * d / (rad + 18.0f)));
  }
  if (fromPlayer) {
    for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
      float d = hypotf(emechs[i].x - x, emechs[i].y - y);
      if (d < rad + 26.0f) damage_emech(&emechs[i], maxDmg * (1.0f - 0.5f * d / (rad + 26.0f)));
    }
  } else {
    float d = hypotf(g_pl.x - x, g_pl.y - y);
    if (d < rad + 22.0f && fabsf(g_pl.alt - z) < 55.0f) {
      damage_player(maxDmg * 0.45f * (1.0f - 0.5f * d / (rad + 22.0f)), g_pl.mx.chest, vnorm(vsub(v3(g_pl.x, g_pl.y, 10), v3(x, y, 10))));
    }
  }
  for (int i = 0; i < nBldgs; i++) {
    Building *b = &bldgs[i];
    if (!b->active || b->state == BSTATE_RUBBLE || b->state == BSTATE_COLLAPSING) continue;
    float dx = maxf(0.0f, fabsf(x - b->x) - b->hx);
    float dy = maxf(0.0f, fabsf(y - b->y) - b->hy);
    float d = hypotf(dx, dy);
    if (d < rad) damage_building(i, maxDmg * 1.15f * (1.0f - 0.5f * d / rad), x, y);
  }
  for (int i = 0; i < nProps; i++) {
    StaticProp *p = &props[i];
    if (!p->alive || p->burnt) continue;
    if ((p->kind == PROP_TRACTOR || p->kind == PROP_CAR) && hypotf(p->p.x - x, p->p.y - y) < rad + 10.0f) {
      p->burnt = 1; add_gfire(p->p.x, p->p.y, 10.0f, 14.0f, 1.15f); stamp(burn, p->p.x, p->p.y, 18.0f, 1.0f, 0);
    }
  }
}

// ---------------------------------------------------------------- 6 National Weapons!
static void fire_piercing_beam(V3 from, V3 dir, float range, float bldgDmg, float vehDmg, float mechDmg, uint32_t beamHex, int ignite) {
  V3 endP = vadd(from, vmul(dir, range));
  if (endP.z < 1.5f && dir.z < -0.01f) {
    float tHit = (1.5f - from.z) / dir.z;
    if (tHit > 0.0f && tHit < range) endP = vadd(from, vmul(dir, tHit));
  }
  float L = vlen(vsub(endP, from));
  for (float s = 12.0f; s <= L; s += 10.0f) {
    V3 q = vadd(from, vmul(dir, s));
    int bi = bldg_hit_point(q);
    if (bi >= 0) {
      damage_building(bi, bldgDmg, q.x, q.y);
      fx_sparks(q, vmul(dir, -1.0f), 14, 130.0f);
      fx_debris(q.x, q.y, q.z, 12, 95.0f, 0x8a8e94);
      if (ignite) add_gfire(q.x, q.y, 9.0f, 7.0f, 0.85f);
      endP = q; break;
    }
    for (int i = 0; i < MAX_SOL; i++) {
      Soldier *so = &soldiers[i];
      if (so->state == H_WAIT || so->state == H_GONE || so->state == H_DEAD) continue;
      if (hypotf(so->pos.x - q.x, so->pos.y - q.y) < 16.0f) kill_soldier_shot(so, dir, 1.8f);
    }
    for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive && hypotf(vehicles[i].x - q.x, vehicles[i].y - q.y) < 22.0f) {
      damage_vehicle(&vehicles[i], vehDmg); fx_sparks(q, vmul(dir, -1), 10, 120);
    }
    for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive && hypotf(emechs[i].x - q.x, emechs[i].y - q.y) < 28.0f) {
      damage_emech(&emechs[i], mechDmg); fx_sparks(q, vmul(dir, -1), 14, 130);
    }
  }
  fx_rail_beam(from, endP, beamHex);
  if (endP.z <= 4.0f) {
    fx_impact_ground(endP.x, endP.y, 1.8f);
    stamp(heat, endP.x, endP.y, 9.0f, 0.95f, 0);
    if (ignite) add_gfire(endP.x, endP.y, 10.0f, 8.0f, 0.9f);
  }
}

static void player_fire_primary(void) {
  V3 from = g_pl.mx.muzzle;
  V3 to = g_pl.aimWorld;
  V3 dir = vnorm(vsub(to, from));
  float fx_ = cosf(g_pl.yaw), fy_ = sinf(g_pl.yaw);

  if (g_pl.ch == CHASSIS_ANVIL) {
    g_pl.fireCD = 0.45f; g_pl.heat = minf(100.0f, g_pl.heat + 15.0f); g_pl.recoil = 1.0f;
    shakeAmp = maxf(shakeAmp, 3.6f);
    fire_piercing_beam(from, dir, 470.0f, 85.0f, 98.0f, 110.0f, 0x55e8ff, 0);
    add_light(from, 1.5f, 3.2f, 4.0f, 80.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.08f, 11.5f);
    play_sfx_3d(SFX_RAILGUN, from.x, from.y, 0.90f, 1.0f);
  } else if (g_pl.ch == CHASSIS_SOLARIS) {
    // Sunsea Coalition Incendiary Thermal Plasma Sniper Lance!
    g_pl.fireCD = 0.52f; g_pl.heat = minf(100.0f, g_pl.heat + 17.0f); g_pl.recoil = 1.0f;
    shakeAmp = maxf(shakeAmp, 3.8f);
    fire_piercing_beam(from, dir, 560.0f, 75.0f, 115.0f, 138.0f, 0xff8c28, 1);
    add_light(from, 4.0f, 2.2f, 0.6f, 88.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.09f, 12.0f);
    play_sfx_3d(SFX_PLASMA_LANCE, from.x, from.y, 0.92f, 1.0f);
  } else if (g_pl.ch == CHASSIS_PALADIN) {
    // Europa Aegis Union 5-Pellet Heavy Rotary Flak Scatter-Cannon!
    g_pl.fireCD = 0.34f; g_pl.heat = minf(100.0f, g_pl.heat + 11.0f); g_pl.recoil = 1.0f;
    shakeAmp = maxf(shakeAmp, 2.8f);
    for (int p = -2; p <= 2; p++) {
      float ang = p * 0.062f + frands() * 0.018f;
      float c = cosf(ang), s = sinf(ang);
      V3 sd = vnorm(v3(dir.x * c - dir.y * s, dir.x * s + dir.y * c, dir.z + frands() * 0.015f));
      fire_tracer(TR_PULSE, 1, from, sd, 980.0f, 340.0f, 24.0f);
    }
    add_light(from, 1.4f, 3.2f, 2.2f, 68.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.06f, 10.5f);
    play_sfx_3d(SFX_FLAK, from.x, from.y, 0.85f, 1.0f);
  } else if (g_pl.ch == CHASSIS_KILN) {
    // Red Foundry Twin 40mm Explosive Howitzer (every round splashes!)
    g_pl.fireCD = 0.24f; g_pl.heat = minf(100.0f, g_pl.heat + 8.5f); g_pl.recoil = 1.0f;
    shakeAmp = maxf(shakeAmp, 2.2f);
    V3 spr = vnorm(vadd(dir, v3(frands() * 0.025f, frands() * 0.025f, frands() * 0.012f)));
    fire_tracer(TR_TANK_SHELL, 1, from, spr, 820.0f, 520.0f, 54.0f);
    add_light(from, 3.6f, 1.8f, 0.6f, 70.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.065f, 10.5f);
    play_sfx_3d(SFX_CANNON, from.x, from.y, 0.85f, 0.72f);
  } else if (g_pl.ch == CHASSIS_KESTREL) {
    g_pl.fireCD = 0.056f; g_pl.heat = minf(100.0f, g_pl.heat + 2.3f); g_pl.recoil = 0.7f;
    shakeAmp = maxf(shakeAmp, 0.7f);
    V3 spr = vnorm(vadd(dir, v3(frands() * 0.032f, frands() * 0.032f, frands() * 0.015f)));
    fire_tracer(TR_PULSE, 1, from, spr, 1120.0f, 520.0f, 20.0f);
    add_light(from, 0.6f, 2.4f, 3.2f, 56.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.045f, 7.5f);
    play_sfx_3d(SFX_PULSE, from.x, from.y, 0.55f, 1.0f);
  } else {
    g_pl.fireCD = 0.074f; g_pl.heat = minf(100.0f, g_pl.heat + 2.7f); g_pl.recoil = 0.95f;
    shakeAmp = maxf(shakeAmp, 1.0f);
    V3 spr = vnorm(vadd(dir, v3(frands() * 0.026f, frands() * 0.026f, frands() * 0.014f)));
    fire_tracer(TR_AUTOCANNON, 1, from, spr, 1080.0f, 540.0f, 27.0f);
    add_light(from, 3.0f, 2.3f, 1.0f, 62.0f);
    spawn_part(P_FLASH, vadd(from, vmul(dir, 3.0f)), dir, 0.05f, 9.0f);
    Part *sh = spawn_part(P_SHELL, vsub(from, vmul(dir, 26.0f)),
                          v3(frands() * 30.0f - fy_ * 50.0f, frands() * 30.0f + fx_ * 50.0f, 60.0f), 2.0f, 2.0f);
    pcol(sh, 0xe0b84a);
    play_sfx_3d(SFX_CANNON, from.x, from.y, 0.72f, 1.0f);
  }
  if (g_pl.heat >= 99.5f) {
    g_pl.overheated = 1;
    game_toast_id(STR_TOAST_OVERHEAT, 2.0f);
  }
}

static void player_launch_one_missile(int idxInSalvo) {
  float fx_ = cosf(g_pl.yaw), fy_ = sinf(g_pl.yaw);
  V3 pod = (CHASSIS_SPECS[g_pl.ch].dualPod && (idxInSalvo & 1)) ? g_pl.mx.podTipR : g_pl.mx.podTip;
  V3 tgt = g_pl.aimWorld;
  float spread = (g_pl.ch == CHASSIS_KILN) ? 44.0f : (g_pl.ch == CHASSIS_SOLARIS ? 28.0f : 14.0f);
  tgt.x += frands() * spread; tgt.y += frands() * spread;

  if (g_pl.ch == CHASSIS_ANVIL || g_pl.ch == CHASSIS_SOLARIS) {
    V3 diff = vsub(tgt, pod);
    float fltT = clampf(hypotf(diff.x, diff.y) / 270.0f, 0.50f, 1.50f);
    V3 v0 = v3(diff.x / fltT, diff.y / fltT, (tgt.z - pod.z) / fltT + 0.5f * 320.0f * fltT);
    float dmg = (g_pl.ch == CHASSIS_ANVIL) ? 145.0f : 105.0f;
    float spl = (g_pl.ch == CHASSIS_ANVIL) ? 82.0f : 68.0f;
    fire_rocket(RK_MORTAR, 1, pod, tgt, v0, fltT + 0.4f, dmg, spl, 0, -1);
  } else {
    V3 v0 = vadd(v3(g_pl.vx * 0.4f, g_pl.vy * 0.4f, 0),
                 v3(fx_ * 70.0f + frands() * 50.0f, fy_ * 70.0f + frands() * 50.0f, 175.0f + frand() * 45.0f));
    float dmg = (g_pl.ch == CHASSIS_KESTREL) ? 62.0f : (g_pl.ch == CHASSIS_KILN ? 88.0f : 92.0f);
    float spl = (g_pl.ch == CHASSIS_KESTREL) ? 48.0f : (g_pl.ch == CHASSIS_KILN ? 66.0f : 60.0f);
    fire_rocket(RK_HOMING, 1, pod, tgt, v0, 3.2f, dmg, spl, g_pl.lockType, g_pl.lockIdx);
  }
  fx_smoke(pod, v3(-fx_ * 25.0f, -fy_ * 25.0f, 22.0f), 0.75f, 4.0f, 0xd8d2c8);
  play_sfx_3d(SFX_MISSILE, pod.x, pod.y, 0.65f, 0.92f + idxInSalvo * 0.05f);
}

static void player_trigger_aegis_pulse(void) {
  // Europa Paladin-XII signature secondary: Aegis Emerald Shockwave + Armor Nano-Heal!
  g_pl.missileCD = 3.2f;
  g_pl.hp = minf(g_pl.maxHp, g_pl.hp + 48.0f);
  add_shock(g_pl.x, g_pl.y, 260.0f, 20.0f, 380.0f, 0.85f);
  add_flash(g_pl.mx.chest, 0.6f, 3.8f, 2.2f, 150.0f, 0.35f);
  apply_splash_damage(g_pl.x, g_pl.y, g_pl.alt + 12.0f, 115.0f, 105.0f, 1);
  // Also vaporizes nearby enemy rockets!
  for (int i = 0; i < MAXRK; i++) if (rockets[i].alive && !rockets[i].fromPlayer) {
    if (hypotf(rockets[i].p.x - g_pl.x, rockets[i].p.y - g_pl.y) < 160.0f) {
      rockets[i].alive = 0; g_game.rpgsIntercepted++;
      fx_sparks(rockets[i].p, v3(0, 0, 0.5f), 20, 120.0f);
    }
  }
  play_sfx_3d(SFX_AEGIS, g_pl.x, g_pl.y, 0.95f, 1.0f);
  shakeAmp = maxf(shakeAmp, 3.5f);
}

static void player_trigger_point_defense(void) {
  if (g_pl.pdCD > 0.0f) return;
  g_pl.pdCD = 3.2f;
  g_pl.heat = maxf(0.0f, g_pl.heat - 55.0f);
  g_pl.overheated = 0;
  for (int i = 0; i < 16; i++) {
    float a = i * (TAU / 16.0f);
    spawn_part(P_STEAM, vadd(g_pl.mx.chest, v3(cosf(a) * 8, sinf(a) * 8, 0)),
               v3(cosf(a) * 65.0f, sinf(a) * 65.0f, 24.0f + frand() * 20.0f), 0.7f + frand() * 0.5f, 4.0f);
  }
  int intercepted = 0;
  for (int i = 0; i < MAXRK; i++) if (rockets[i].alive && !rockets[i].fromPlayer) {
    if (hypotf(rockets[i].p.x - g_pl.x, rockets[i].p.y - g_pl.y) < 230.0f) {
      V3 rp = rockets[i].p; rockets[i].alive = 0; intercepted++;
      g_game.rpgsIntercepted++; g_game.score += 120;
      fx_rail_beam(g_pl.mx.chest, rp, 0xffd060);
      shakeAmp = maxf(shakeAmp, 4.0f); flashK = minf(0.25f, flashK + 0.18f);
      for (int k = 0; k < 22; k++) { float a = frand() * TAU, s = 65 * frand(); fx_fire(rp, v3(cosf(a) * s, sinf(a) * s, frands() * 55), 0.3f + frand() * 0.35f, 4.5f + frand() * 5.0f); }
      for (int k = 0; k < 14; k++) { float a = frand() * TAU, s = 35 * frand(); fx_smoke(rp, v3(cosf(a) * s, sinf(a) * s, 10 + frand() * 26), 1.3f + frand() * 1.4f, 4.5f + frand() * 4.5f, 0x564e48); }
      fx_sparks(rp, v3(0, 0, 0.3f), 32, 145.0f);
      add_shock(rp.x, rp.y, 190.0f, 18.0f, 160.0f, 0.7f);
      add_flash(rp, 3.8f, 2.8f, 1.3f, 130.0f, 0.28f);
      play_sfx_3d(SFX_AIRBURST, rp.x, rp.y, 0.9f, 1.0f);
    }
  }
  play_sfx_3d(SFX_DASH, g_pl.x, g_pl.y, 0.6f, 1.35f);
  if (intercepted > 0) game_toast_id(STR_TOAST_PD_INTERCEPT, 2.2f);
}

// ---------------------------------------------------------------- Auto-Pilot Cinema AI
static PlayerInput compute_autopilot_input(void) {
  PlayerInput in; memset(&in, 0, sizeof in);
  float bestD = 1e9f; V3 tgt = v3(g_pl.x + 120.0f, g_pl.y, 12.0f); int hasTgt = 0;
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    float d = hypotf(emechs[i].x - g_pl.x, emechs[i].y - g_pl.y);
    if (d < bestD) { bestD = d; tgt = v3(emechs[i].x, emechs[i].y, emechs[i].alt + 24.0f); hasTgt = 1; }
  }
  if (!hasTgt) for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) {
    float d = hypotf(vehicles[i].x - g_pl.x, vehicles[i].y - g_pl.y);
    if (d < bestD) { bestD = d; tgt = v3(vehicles[i].x, vehicles[i].y, 12.0f); hasTgt = 1; }
  }
  if (!hasTgt) for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && bldgs[i].isObjective && bldgs[i].state < BSTATE_COLLAPSING) {
    float d = hypotf(bldgs[i].x - g_pl.x, bldgs[i].y - g_pl.y);
    if (d < bestD) { bestD = d; tgt = v3(bldgs[i].x, bldgs[i].y, 35.0f); hasTgt = 1; }
  }
  if (!hasTgt) for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) {
    float d = hypotf(soldiers[i].pos.x - g_pl.x, soldiers[i].pos.y - g_pl.y);
    if (d < bestD) { bestD = d; tgt = vadd(soldiers[i].pos, v3(0, 0, 10)); hasTgt = 1; }
  }
  int sx, sy; float dd; proj(tgt.x, tgt.y, tgt.z, &sx, &sy, &dd);
  in.mouseSX = clampf((float)sx, 10.0f, W - 10.0f);
  in.mouseSY = clampf((float)sy, 10.0f, H - 10.0f);
  if (hasTgt) {
    float dx = tgt.x - g_pl.x, dy = tgt.y - g_pl.y;
    if (bestD > 195.0f) { in.moveX = dx > 20 ? 1.0f : (dx < -20 ? -1.0f : 0.0f); in.moveY = dy > 20 ? 1.0f : (dy < -20 ? -1.0f : 0.0f); }
    else if (bestD < 105.0f) { in.moveX = dx > 0 ? -1.0f : 1.0f; in.moveY = dy > 0 ? -1.0f : 1.0f; }
    else { in.moveX = sinf(simT * 0.7f); in.moveY = cosf(simT * 0.5f); }
    if (bestD < 360.0f) in.firePrimary = 1;
    if (bestD < 380.0f && g_pl.missileCD <= 0.0f) in.fireSecondary = 1;
    float cyc = fmodf(simT, 9.0f);
    if (cyc > 2.0f && cyc < 5.2f && g_pl.energy > 28.0f) in.jumpHold = 1;
    for (int i = 0; i < MAXRK; i++) if (rockets[i].alive && !rockets[i].fromPlayer && hypotf(rockets[i].p.x - g_pl.x, rockets[i].p.y - g_pl.y) < 160.0f) in.pdPress = 1;
  }
  return in;
}

// ---------------------------------------------------------------- Main Simulation Step
static void game_step(PlayerInput in) {
  simT += DT; frameN++; nsrc = npush = nlights = 0;
  if (g_game.toastTimer > 0.0f) g_game.toastTimer = maxf(0.0f, g_game.toastTimer - DT);
  if (g_game.slowMoTimer > 0.0f) g_game.slowMoTimer = maxf(0.0f, g_game.slowMoTimer - DT);

  if (g_game.state == GS_TITLE) {
    g_pl.yaw = -0.35f + 0.14f * sinf(simT * 0.45f);
    mech_compute_pose(&g_pl.pose, g_pl.ch, g_pl.x, g_pl.y, 0, g_pl.yaw,
                      0.18f * sinf(simT * 0.7f), 0, 0, 0.12f, 0, 0, 0, 0.15f + 0.15f * sinf(simT * 0.6f), 0, 0, v3(0, 0, 0));
    mech_xf(&g_pl.pose, g_pl.ch, &g_pl.mx);
    for (int s = 0; s < 2; s++) add_pusher(g_pl.mx.sole[s].x, g_pl.mx.sole[s].y, 14, 0.9f);
    for (int i = 0; i < MAX_SOL; i++) {
      Soldier *s = &soldiers[i]; if (s->state != H_WALK) continue;
      s->anim += 22.0f * DT * 0.42f; s->yaw = PI + 0.35f * sinf(simT * 0.5f + i);
      s->pos.x += cosf(s->yaw) * 14.0f * DT; s->pos.y += sinf(s->yaw) * 14.0f * DT;
      if (s->pos.x < 1460.0f) s->pos.x = 1710.0f;
      add_pusher(s->pos.x, s->pos.y, 6.0f, 0.75f);
    }
    int dummy = 0; V3 hp, hv; props_update_sim(simT, &dummy, &hp, &hv);
    fx_update_particles(simT);
    g_game.camFX = 1435.0f + 48.0f * sinf(simT * 0.18f);
    g_game.camFY = 1195.0f + 24.0f * cosf(simT * 0.14f);
    camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
    camXi = (int)camX; camYi = (int)camY;
    field_update(simT);
    synth_set_bgm_theme(BGM_EASTERN);
    synth_set_env(0.0f, 0.85f, 0.0f, 0.0f, 0.18f);
    return;
  }

  if (g_game.state == GS_PAUSED) {
    synth_set_env(0.0f, 0.25f, curMap == MAP_SKYLINE ? 0.6f : 0.0f, 0.0f, 0.0f);
    return;
  }

  if (g_game.autoPilot && g_game.state == GS_PLAYING) in = compute_autopilot_input();

  int playing = (g_game.state == GS_PLAYING && g_pl.hp > 0.0f);
  float baseSpeed = player_move_speed(g_pl.ch);

  float wx, wy; screen_to_world(in.mouseSX, in.mouseSY, 14.0f, &wx, &wy);
  g_pl.aimWorld = v3(wx, wy, 12.0f);
  int prevLock = g_pl.lockIdx;
  g_pl.lockType = 0; g_pl.lockIdx = -1;
  float bestLockD = 44.0f;
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    float d = hypotf(emechs[i].x - wx, emechs[i].y - wy);
    if (d < bestLockD) { bestLockD = d; g_pl.lockType = 3; g_pl.lockIdx = i; g_pl.aimWorld = v3(emechs[i].x, emechs[i].y, emechs[i].alt + 24.0f); }
  }
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) {
    float d = hypotf(vehicles[i].x - wx, vehicles[i].y - wy);
    if (d < bestLockD) { bestLockD = d; g_pl.lockType = 2; g_pl.lockIdx = i; g_pl.aimWorld = v3(vehicles[i].x, vehicles[i].y, 12.0f); }
  }
  for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && bldgs[i].isObjective && bldgs[i].state < BSTATE_COLLAPSING) {
    float d = hypotf(bldgs[i].x - wx, bldgs[i].y - wy);
    if (d < bestLockD + 12.0f) { bestLockD = d; g_pl.lockType = 4; g_pl.lockIdx = i; g_pl.aimWorld = v3(bldgs[i].x, bldgs[i].y, 35.0f); }
  }
  for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) {
    float d = hypotf(soldiers[i].pos.x - wx, soldiers[i].pos.y - wy);
    if (d < bestLockD * 0.65f) { bestLockD = d; g_pl.lockType = 1; g_pl.lockIdx = i; g_pl.aimWorld = vadd(soldiers[i].pos, v3(0, 0, 11.0f)); }
  }
  if (playing && g_pl.lockIdx >= 0 && g_pl.lockIdx != prevLock && g_pl.lockType >= 2) synth_play(SFX_UI_LOCK, 0.28f, 0.0f, 1.0f);

  float thrAvg = 0.0f;
  if (playing) {
    g_game.missionT += DT;
    float mx = in.moveX, my = in.moveY;
    float ml = hypotf(mx, my);
    if (ml > 1.0f) { mx /= ml; my /= ml; }

    g_pl.dashCD = maxf(0.0f, g_pl.dashCD - DT);
    if (in.dashPress && g_pl.dashCD <= 0.0f && g_pl.energy >= 24.0f) {
      g_pl.energy -= 24.0f;
      g_pl.dashCD = (g_pl.ch == CHASSIS_KESTREL) ? 0.65f : 1.05f;
      g_pl.dashTimer = 0.24f;
      if (ml > 0.05f) { g_pl.dashDX = mx / ml; g_pl.dashDY = my / ml; }
      else { float a = atan2f(wy - g_pl.y, wx - g_pl.x); g_pl.dashDX = cosf(a); g_pl.dashDY = sinf(a); }
      play_sfx_3d(SFX_DASH, g_pl.x, g_pl.y, 0.85f, 1.0f);
      shakeAmp = maxf(shakeAmp, 2.0f);
    }
    if (g_pl.dashTimer > 0.0f) g_pl.dashTimer = maxf(0.0f, g_pl.dashTimer - DT);

    int boosting = (in.jumpHold && g_pl.energy > 3.0f);
    if (boosting) {
      float cost = (g_pl.ch == CHASSIS_KESTREL) ? 19.0f : 27.0f;
      g_pl.energy = maxf(0.0f, g_pl.energy - cost * DT);
      float targetAlt = (g_pl.ch == CHASSIS_KESTREL) ? 98.0f : 82.0f;
      g_pl.vz += ((targetAlt - g_pl.alt) * 10.0f - g_pl.vz * 4.5f) * DT;
      if (!g_pl.wasAir && g_pl.alt < 3.0f) {
        add_shock(g_pl.x, g_pl.y, 145.0f, 15.0f, 160.0f, 0.6f);
        play_sfx_3d(SFX_DASH, g_pl.x, g_pl.y, 0.8f, 0.72f);
      }
    } else {
      if (g_pl.alt > 0.0f) g_pl.vz -= 290.0f * DT;
      g_pl.energy = minf(g_pl.maxEnergy, g_pl.energy + 26.0f * DT);
    }
    g_pl.alt += g_pl.vz * DT;
    if (g_pl.alt > g_pl.maxAirAlt) g_pl.maxAirAlt = g_pl.alt;

    if (g_pl.alt <= 0.0f) {
      if (g_pl.wasAir && g_pl.maxAirAlt > 26.0f) {
        float powS = clampf(g_pl.maxAirAlt / 75.0f, 0.55f, 1.35f) * ((g_pl.ch == CHASSIS_ANVIL || g_pl.ch == CHASSIS_KILN) ? 1.35f : 1.0f);
        shakeAmp = maxf(shakeAmp, 6.5f * powS); flashK = minf(0.24f, flashK + 0.14f * powS);
        stamp_flat(g_pl.x, g_pl.y, 76.0f * powS, 1.0f, 0, 0);
        add_shock(g_pl.x, g_pl.y, 235.0f, 18.0f, 390.0f * powS, 0.9f);
        if (world_gtype(g_pl.x, g_pl.y) == T_WATER) {
          stamp_ripple(g_pl.x, g_pl.y, 48.0f * powS, 3.0f * powS);
          fx_water_spray(g_pl.x, g_pl.y, 2.0f, 0, 0, 40, 120.0f * powS);
        } else {
          fx_chaff(g_pl.x, g_pl.y, 5.0f, 0, 0, 180.0f, (int)(110 * powS), 26.0f);
          fx_debris(g_pl.x, g_pl.y, 2.0f, (int)(30 * powS), 110.0f, 0x4a3524);
          for (int k = 0; k < 18; k++) { float a = k * (TAU / 18.0f); fx_dust(g_pl.x + cosf(a) * 20, g_pl.y + sinf(a) * 20, 2, cosf(a) * 100, sinf(a) * 100, 1, 6.0f * powS); }
        }
        apply_splash_damage(g_pl.x, g_pl.y, 4.0f, 70.0f * powS, 98.0f * powS, 1);
        g_pl.crouchK = 0.85f;
        play_sfx_3d(SFX_LAND_STOMP, g_pl.x, g_pl.y, 1.05f, g_pl.ch == CHASSIS_ANVIL ? 0.82f : 1.0f);
      }
      g_pl.alt = 0.0f; g_pl.vz = 0.0f; g_pl.wasAir = 0; g_pl.maxAirAlt = 0.0f;
    } else g_pl.wasAir = 1;

    float airMult = g_pl.alt > 2.0f ? 1.38f : 1.0f;
    float tvx = mx * baseSpeed * airMult, tvy = my * baseSpeed * airMult;
    if (g_pl.dashTimer > 0.0f) { tvx = g_pl.dashDX * baseSpeed * 2.75f; tvy = g_pl.dashDY * baseSpeed * 2.75f; }
    float accel = g_pl.alt > 2.0f ? 6.5f : 11.0f;
    g_pl.vx += (tvx - g_pl.vx) * minf(1.0f, accel * DT);
    g_pl.vy += (tvy - g_pl.vy) * minf(1.0f, accel * DT);
    g_pl.x = clampf(g_pl.x + g_pl.vx * DT, 56.0f, WX - 56.0f);
    g_pl.y = clampf(g_pl.y + g_pl.vy * DT, 56.0f, WYD - 56.0f);
    if (g_pl.alt < 42.0f) bldg_collide_circle(&g_pl.x, &g_pl.y, 20.0f);

    float spd = hypotf(g_pl.vx, g_pl.vy);
    float aimYaw = atan2f(g_pl.aimWorld.y - g_pl.y, g_pl.aimWorld.x - g_pl.x);
    float wantLegYaw = spd > 18.0f ? atan2f(g_pl.vy, g_pl.vx) : aimYaw;
    g_pl.yaw = wrap_angle(g_pl.yaw + wrap_angle(wantLegYaw - g_pl.yaw) * minf(1.0f, 6.2f * DT));
    float relTorso = wrap_angle(aimYaw - g_pl.yaw);
    g_pl.torsoYaw += (clampf(relTorso, -1.35f, 1.35f) - g_pl.torsoYaw) * minf(1.0f, 12.0f * DT);
    if (fabsf(relTorso) > 1.25f) g_pl.yaw = wrap_angle(g_pl.yaw + wrap_angle(aimYaw - g_pl.yaw) * minf(1.0f, 5.0f * DT));

    g_pl.crouchK = maxf(0.0f, g_pl.crouchK - DT * 2.2f);
    g_pl.airK = sstep(2.0f, 26.0f, g_pl.alt);
    if (g_pl.alt < 2.0f && spd > 12.0f) {
      g_pl.walkPhase += spd * DT * 0.088f;
      int halfNow = (int)floorf(g_pl.walkPhase / PI);
      if (halfNow != (int)g_pl.lastFootHalf) {
        g_pl.lastFootHalf = (float)halfNow;
        V3 fp = g_pl.mx.sole[halfNow & 1];
        int gty = world_gtype(fp.x, fp.y);
        stamp_flat(fp.x, fp.y, 14.0f, 0.92f, g_pl.vx / (spd + 1), g_pl.vy / (spd + 1));
        if (gty == T_WATER) {
          stamp_ripple(fp.x, fp.y, 18.0f, 1.4f);
          fx_water_spray(fp.x, fp.y, 1.0f, g_pl.vx * 0.3f, g_pl.vy * 0.3f, 10, 48.0f);
          play_sfx_3d(SFX_FOOTSTEP_WATER, fp.x, fp.y, 0.72f, 1.0f);
        } else if (gty == T_ASPHALT || gty == T_SIDEWALK || gty == T_PLAZA || gty == T_BRIDGE) {
          fx_dust(fp.x, fp.y, 1.0f, 0, 0, 2, 3.0f);
          play_sfx_3d(SFX_FOOTSTEP_CONC, fp.x, fp.y, 0.65f, g_pl.ch == CHASSIS_ANVIL ? 0.82f : 1.0f);
        } else {
          fx_chaff(fp.x, fp.y, 2.0f, 0, 0, 55.0f, 8, 5.0f);
          fx_dust(fp.x, fp.y, 1.0f, 0, 0, 2, 3.5f);
          play_sfx_3d(SFX_FOOTSTEP_DIRT, fp.x, fp.y, 0.65f, g_pl.ch == CHASSIS_ANVIL ? 0.82f : 1.0f);
        }
        for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) {
          if (hypotf(soldiers[i].pos.x - fp.x, soldiers[i].pos.y - fp.y) < 18.0f) {
            fx_blood(vadd(soldiers[i].pos, v3(0, 0, 4)), v3(0, 0, 0.6f), 28, 105.0f);
            stamp(blood, soldiers[i].pos.x, soldiers[i].pos.y, 10.0f, 1.0f, 1);
            soldiers[i].state = H_GONE; g_game.killsInf++; g_game.score += 75;
            play_sfx_3d(SFX_KILL, fp.x, fp.y, 0.65f, 0.8f);
          }
        }
      }
    }

    float fx_ = cosf(g_pl.yaw), fy_ = sinf(g_pl.yaw);
    float vF = g_pl.vx * fx_ + g_pl.vy * fy_, vR = -g_pl.vx * fy_ + g_pl.vy * fx_;
    float wp = clampf(vF / 240.0f, -0.30f, 0.42f) * maxf(g_pl.airK, g_pl.dashTimer > 0 ? 0.9f : 0.0f);
    float wr = -clampf(vR / 240.0f, -0.40f, 0.40f) * maxf(g_pl.airK, g_pl.dashTimer > 0 ? 0.9f : 0.0f);
    g_pl.pitchS += (wp - g_pl.pitchS) * minf(1.0f, 8.0f * DT);
    g_pl.rollS  += (wr - g_pl.rollS)  * minf(1.0f, 8.0f * DT);
    float wantWing = (boosting || g_pl.alt > 8.0f || g_pl.dashTimer > 0.0f) ? 1.0f : 0.12f;
    g_pl.wingK += (wantWing - g_pl.wingK) * minf(1.0f, 6.0f * DT);

    mech_compute_pose(&g_pl.pose, g_pl.ch, g_pl.x, g_pl.y, g_pl.alt, g_pl.yaw, g_pl.torsoYaw,
                      g_pl.walkPhase, spd, g_pl.crouchK, g_pl.airK, g_pl.pitchS, g_pl.rollS,
                      g_pl.wingK, g_pl.recoil, 1, g_pl.aimWorld);
    mech_xf(&g_pl.pose, g_pl.ch, &g_pl.mx);

    float baseThr = boosting ? 1.0f : (g_pl.dashTimer > 0.0f ? 1.15f : (g_pl.alt > 4.0f ? 0.35f : 0.0f));
    float sideThr = (g_pl.dashTimer > 0.0f ? 1.1f : clampf(spd / 160.0f, 0.0f, 0.8f)) * (baseThr > 0.05f);
    float tgtThr[8] = {baseThr, baseThr, baseThr * 0.8f, baseThr * 0.8f, 0.25f * baseThr + sideThr, 0.25f * baseThr + sideThr, baseThr * 0.85f, baseThr * 0.85f};
    for (int i = 0; i < 8; i++) {
      g_pl.thr[i] += (tgtThr[i] - g_pl.thr[i]) * minf(1.0f, 12.0f * DT);
      thrAvg += g_pl.thr[i];
      if (g_pl.thr[i] > 0.05f && i < 4)
        add_light(vadd(g_pl.mx.noz[i], vmul(g_pl.mx.nozDir[i], 14.0f)), 0.26f * g_pl.thr[i], 0.55f * g_pl.thr[i], 0.95f * g_pl.thr[i], 56.0f);
    }
    thrAvg *= 0.125f;
    if (baseThr > 0.08f) {
      float V = 330.0f * baseThr * expf(-g_pl.alt / 82.0f), r0 = 22.0f + 0.28f * g_pl.alt;
      float ox = -fy_ * 14.0f, oy = fx_ * 14.0f;
      V3 g0 = v3(g_pl.x - fx_ * 8.0f + ox, g_pl.y - fy_ * 8.0f + oy, 0);
      V3 g1 = v3(g_pl.x - fx_ * 8.0f - ox, g_pl.y - fy_ * 8.0f - oy, 0);
      add_jet(g0.x, g0.y, r0, V,  0.55f); add_jet(g1.x, g1.y, r0, V, -0.55f);
      float em = V / 330.0f;
      int n = (int)(em * 9.0f + frand());
      for (int i = 0; i < n; i++) {
        float a = frand() * TAU, rr = r0 * (0.5f + frand() * 1.2f);
        V3 c = frand() < 0.5f ? g0 : g1;
        float px = c.x + cosf(a) * rr, py = c.y + sinf(a) * rr, vx, vy;
        field_vel(px, py, &vx, &vy);
        int gty = world_gtype(px, py);
        if (gty == T_WHEAT) fx_chaff(px, py, 5.0f, vx * 0.8f, vy * 0.8f, 60.0f + 80.0f * em, 1, 2.0f);
        else if (gty == T_WATER) fx_water_spray(px, py, 1.5f, vx * 0.5f, vy * 0.5f, 1, 45.0f * em);
        if (frand() < 0.16f * em) fx_dust(px, py, 3.0f, vx * 0.5f, vy * 0.5f, 1, 4.0f + 3.0f * em);
      }
      if (g_pl.alt < 26.0f && baseThr > 0.5f) { stamp(burn, g_pl.x, g_pl.y, 8.0f, 1.4f * DT * baseThr, 1); stamp(heat, g_pl.x, g_pl.y, 9.0f, 0.75f, 0); }
    }
    if (g_pl.alt < 3.0f) for (int s = 0; s < 2; s++) add_pusher(g_pl.mx.sole[s].x, g_pl.mx.sole[s].y, 15.0f, 0.9f);
    if (nightFactor > 0.25f) {
      float aimA = g_pl.yaw + g_pl.torsoYaw;
      add_light(v3(g_pl.x + cosf(aimA) * 78.0f, g_pl.y + sinf(aimA) * 78.0f, g_pl.alt + 20.0f),
                0.9f * nightFactor, 1.1f * nightFactor, 1.25f * nightFactor, 130.0f);
    }

    g_pl.fireCD = maxf(0.0f, g_pl.fireCD - DT);
    g_pl.missileCD = maxf(0.0f, g_pl.missileCD - DT);
    g_pl.missileSalvoCD = maxf(0.0f, g_pl.missileSalvoCD - DT);
    g_pl.pdCD = maxf(0.0f, g_pl.pdCD - DT);
    g_pl.recoil = maxf(0.0f, g_pl.recoil - DT * 9.0f);
    g_pl.flash = maxf(0.0f, g_pl.flash - DT * 5.0f);
    g_pl.heat = maxf(0.0f, g_pl.heat - (g_pl.overheated ? 26.0f : 19.0f) * DT);
    if (g_pl.overheated && g_pl.heat <= 28.0f) g_pl.overheated = 0;

    if (in.firePrimary && g_pl.fireCD <= 0.0f && !g_pl.overheated) player_fire_primary();
    if (in.fireSecondary && g_pl.missileCD <= 0.0f && g_pl.missileSalvoLeft <= 0) {
      if (g_pl.ch == CHASSIS_PALADIN) {
        player_trigger_aegis_pulse();
      } else {
        g_pl.missileSalvoLeft = (g_pl.ch == CHASSIS_KILN) ? 6 : (g_pl.ch == CHASSIS_KESTREL ? 5 : (g_pl.ch == CHASSIS_ANVIL ? 2 : 3));
        g_pl.missileCD = (g_pl.ch == CHASSIS_KILN) ? 3.2f : (g_pl.ch == CHASSIS_ANVIL ? 2.8f : 2.2f);
        g_pl.missileSalvoCD = 0.0f;
      }
    }
    if (g_pl.missileSalvoLeft > 0 && g_pl.missileSalvoCD <= 0.0f) {
      player_launch_one_missile(g_pl.missileSalvoLeft);
      g_pl.missileSalvoLeft--; g_pl.missileSalvoCD = 0.10f;
    }
    if (in.pdPress) player_trigger_point_defense();
  }

  // ---- Pickups
  for (int i = 0; i < MAX_PICKUP; i++) if (pickups[i].alive) {
    pickups[i].age += DT; pickups[i].z = 8.0f + 3.5f * sinf(pickups[i].age * 4.0f);
    add_light(v3(pickups[i].x, pickups[i].y, 12.0f), 0.3f, 1.5f, 0.7f, 38.0f);
    if (playing && hypotf(pickups[i].x - g_pl.x, pickups[i].y - g_pl.y) < 32.0f) {
      pickups[i].alive = 0;
      g_pl.hp = minf(g_pl.maxHp, g_pl.hp + g_pl.maxHp * 0.34f); g_pl.energy = g_pl.maxEnergy;
      game_toast_id(STR_TOAST_REPAIR, 2.0f);
      synth_play(SFX_POWERUP, 0.6f, 0.0f, 1.35f);
    }
  }

  // ---- Buildings collapse
  for (int i = 0; i < nBldgs; i++) {
    Building *b = &bldgs[i]; if (!b->active) continue;
    b->flash = maxf(0.0f, b->flash - DT * 6.0f);
    if (b->state == BSTATE_DAMAGED && frand() < 0.16f) {
      fx_smoke(v3(b->x + frands() * b->hx * 0.5f, b->y + frands() * b->hy * 0.5f, b->h * 0.65f),
               v3(WDX * 14, WDY * 14, 24.0f), 1.8f + frand(), 4.5f + frand() * 3.0f, 0x544e49);
    } else if (b->state == BSTATE_COLLAPSING) {
      b->collapseT += DT * 0.85f;
      if (frand() < 0.75f) fx_smoke(v3(b->x + frands() * b->hx, b->y + frands() * b->hy, 6 + frand() * 14), v3(frands() * 45, frands() * 45, 14 + frand() * 24), 1.6f + frand() * 1.4f, 6.5f + frand() * 5.0f, 0x9b968e);
      if (b->collapseT >= 1.0f) { b->state = BSTATE_RUBBLE; add_gfire(b->x, b->y, 12.0f, 14.0f, 1.0f); }
    }
  }

  // ---- Infantry AI
  int liveEnemies = 0;
  for (int i = 0; i < MAX_SOL; i++) {
    Soldier *s = &soldiers[i]; if (s->state == H_WAIT || s->state == H_GONE) continue;
    s->stateT += DT; s->flash = maxf(0.0f, s->flash - DT * 7.0f);
    float dPl = hypotf(g_pl.x - s->pos.x, g_pl.y - s->pos.y);
    if (s->state == H_WALK || s->state == H_RUN || s->state == H_AIM) {
      liveEnemies++;
      if (dPl < 62.0f && g_pl.alt < 35.0f) s->state = H_RUN;
      else if (dPl < 255.0f) s->state = H_AIM;
      else s->state = H_WALK;
    }
    switch (s->state) {
      case H_WALK: case H_RUN: {
        float tx = (s->state == H_RUN) ? (s->pos.x * 2.0f - g_pl.x) : g_pl.x;
        float ty = (s->state == H_RUN) ? (s->pos.y * 2.0f - g_pl.y) : g_pl.y;
        float dx = tx - s->pos.x, dy = ty - s->pos.y, d = hypotf(dx, dy) + 1.0f;
        float sp = s->speed * (s->state == H_RUN ? 1.85f : 1.0f);
        s->yaw = wrap_angle(s->yaw + wrap_angle(atan2f(dy, dx) - s->yaw) * minf(1.0f, 8.0f * DT));
        float nx = clampf(s->pos.x + dx / d * sp * DT, 40, WX - 40);
        float ny = clampf(s->pos.y + dy / d * sp * DT, 40, WYD - 40);
        if (world_gtype(nx, ny) != T_WATER) { s->pos.x = nx; s->pos.y = ny; }
        bldg_collide_circle(&s->pos.x, &s->pos.y, 7.0f);
        s->anim += sp * DT * 0.42f; s->lean = s->state == H_RUN ? 0.35f : 0.12f; s->aimP = 0.1f;
        add_pusher(s->pos.x, s->pos.y, 6.5f, 0.75f);
        if ((frameN + s->id * 3) % 4 == 0) stamp_flat(s->pos.x, s->pos.y, 3.2f, 0.34f, dx / d, dy / d);
      } break;
      case H_AIM: {
        float dx = g_pl.x - s->pos.x, dy = g_pl.y - s->pos.y, d = hypotf(dx, dy) + 1.0f;
        s->yaw = wrap_angle(s->yaw + wrap_angle(atan2f(dy, dx) - s->yaw) * minf(1.0f, 8.0f * DT));
        s->lean = 0.10f; s->aimP += (atan2f((g_pl.alt + 24.0f) - 14.0f, d) - s->aimP) * minf(1.0f, 8.0f * DT);
        add_pusher(s->pos.x, s->pos.y, 5.5f, 0.5f);
        if (playing) {
          s->fireT -= DT;
          if (s->fireT <= 0.0f) {
            if (s->kind == 0) {
              if (s->burst <= 0) s->burst = 3 + (int)(frand() * 3.0f);
              V3 to = vadd(g_pl.mx.chest, v3(frands() * 24, frands() * 24, frands() * 22));
              fire_tracer(TR_RIFLE, 0, s->muzzle, vsub(to, s->muzzle), 580.0f, 340.0f, 3.5f);
              add_light(s->muzzle, 2.0f, 1.5f, 0.6f, 24.0f);
              spawn_part(P_FLASH, s->muzzle, v3(cosf(s->yaw), sinf(s->yaw), s->aimP), 0.04f, 2.4f);
              play_sfx_3d(SFX_RIFLE, s->pos.x, s->pos.y, 0.36f, 1.0f);
              s->burst--; s->fireT = s->burst > 0 ? 0.10f : 0.95f + frand() * 0.9f;
            } else {
              V3 to = vadd(g_pl.mx.chest, v3(frands() * 16, frands() * 16, 0));
              fire_rocket(RK_RPG, 0, s->muzzle, to, vmul(vnorm(vsub(to, s->muzzle)), 230.0f), 2.4f, 32.0f, 44.0f, 0, -1);
              fx_dust(s->pos.x - cosf(s->yaw) * 8, s->pos.y - sinf(s->yaw) * 8, 10, -cosf(s->yaw) * 45, -sinf(s->yaw) * 45, 4, 4.0f);
              add_light(s->muzzle, 2.5f, 1.8f, 0.8f, 40.0f);
              play_sfx_3d(SFX_RPG, s->pos.x, s->pos.y, 0.72f, 1.0f);
              s->fireT = 3.8f + frand() * 1.8f;
            }
          }
        }
      } break;
      case H_HIT: {
        float k = minf(1.0f, s->stateT / 0.42f), e = k * k * (3.0f - 2.0f * k);
        s->fall = s->fallTo * e; s->lean = 0.0f;
        s->pos.x += s->vel.x * DT; s->pos.y += s->vel.y * DT; s->vel = vmul(s->vel, 1.0f - 5.0f * DT); s->pos.z = 1.2f * e;
        if (s->stateT < 0.3f && frand() < 0.45f) fx_blood(vadd(s->pos, v3(0, 0, 12 * (1 - e) + 2)), v3(frands(), frands(), 0.6f), 2, 45);
        if (k >= 1.0f) { s->state = H_DEAD; s->stateT = 0.0f; stamp_flat(s->pos.x, s->pos.y, 13.0f, 1.0f, 0, 0); }
      } break;
      case H_FLY: {
        s->pos = vadd(s->pos, vmul(s->vel, DT)); s->vel.z -= 300.0f * DT; s->fall += s->spin * DT; s->lean = 0.0f;
        if (frand() < 0.22f) fx_blood(vadd(s->pos, v3(0, 0, 4)), v3(frands(), frands(), 0.2f), 1, 30);
        if (s->pos.z <= 1.3f && s->vel.z < 0.0f) {
          s->pos.z = 1.3f; s->state = H_DEAD; s->stateT = 0.0f; s->fall = s->spin > 0 ? 1.52f : -1.52f;
          stamp_flat(s->pos.x, s->pos.y, 14.0f, 1.0f, 0, 0);
          fx_blood(vadd(s->pos, v3(0, 0, 3)), v3(s->vel.x * 0.01f, s->vel.y * 0.01f, 0.5f), 9, 55);
          fx_dust(s->pos.x, s->pos.y, 2, 0, 0, 3, 3.5f);
        }
      } break;
      case H_DEAD:
        if (s->stateT < 4.0f && (frameN & 3) == 0) {
          float r = 2.2f + s->stateT * 1.4f, off = s->fall > 0 ? 5.5f : -5.5f;
          stamp(blood, s->pos.x + cosf(s->yaw) * off + frands() * 2, s->pos.y + sinf(s->yaw) * off + frands() * 2, r, 0.22f, 1);
        }
        break;
    }
    if (s->state != H_WAIT && s->state != H_GONE) {
      Xf root, torso, head, leg[2], arm[2], gun;
      sol_xf(s, &root, &torso, &head, leg, arm, &gun);
      s->muzzle = xf_pt(gun, vmul(v3(s->kind ? 11.0f : 9.0f, 0, 0.6f), HS));
    }
  }

  // ---- Vehicles AI
  for (int i = 0; i < MAX_VEH; i++) {
    Vehicle *v = &vehicles[i]; if (!v->alive) continue;
    liveEnemies++; v->flash = maxf(0.0f, v->flash - DT * 6.0f);
    float dx = g_pl.x - v->x, dy = g_pl.y - v->y, dist = hypotf(dx, dy) + 1.0f;
    float aimA = atan2f(dy, dx);
    v->turYaw = wrap_angle(v->turYaw + wrap_angle(aimA - v->turYaw) * minf(1.0f, (v->kind ? 2.4f : 4.2f) * DT));
    if (dist > (v->kind ? 210.0f : 165.0f)) {
      v->yaw = wrap_angle(v->yaw + wrap_angle(aimA - v->yaw) * minf(1.0f, 1.8f * DT));
      float nx = clampf(v->x + cosf(v->yaw) * v->speed * DT, 60, WX - 60);
      float ny = clampf(v->y + sinf(v->yaw) * v->speed * DT, 60, WYD - 60);
      if (world_gtype(nx, ny) != T_WATER) { v->x = nx; v->y = ny; }
      bldg_collide_circle(&v->x, &v->y, 24.0f);
      stamp_flat(v->x, v->y, 18.0f, 0.85f, cosf(v->yaw), sinf(v->yaw));
    }
    add_pusher(v->x, v->y, 22.0f, 0.9f);
    if (v->hp < v->maxHp * 0.45f && frand() < 0.25f) fx_smoke(v3(v->x, v->y, 16.0f), v3(WDX * 12, WDY * 12, 24.0f), 1.4f, 4.0f, 0x4a443e);
    if (playing && dist < 360.0f) {
      v->fireCD -= DT;
      if (v->fireCD <= 0.0f) {
        V3 muz = v3(v->x + cosf(v->turYaw) * (v->kind ? 42.0f : 22.0f), v->y + sinf(v->turYaw) * (v->kind ? 42.0f : 22.0f), v->kind ? 19.0f : 20.0f);
        V3 dir = vnorm(vsub(vadd(g_pl.mx.chest, v3(frands() * 18, frands() * 18, 0)), muz));
        if (v->kind) {
          fire_tracer(TR_TANK_SHELL, 0, muz, dir, 660.0f, 440.0f, 28.0f);
          spawn_part(P_FLASH, muz, dir, 0.07f, 10.0f); add_light(muz, 3.2f, 2.2f, 0.9f, 70.0f);
          play_sfx_3d(SFX_CANNON, muz.x, muz.y, 0.85f, 0.70f); v->fireCD = 2.6f + frand() * 0.8f;
        } else {
          fire_tracer(TR_ENEMY_CANNON, 0, muz, dir, 720.0f, 380.0f, 8.5f);
          spawn_part(P_FLASH, muz, dir, 0.05f, 6.0f); play_sfx_3d(SFX_CANNON, muz.x, muz.y, 0.55f, 1.25f);
          v->fireCD = 0.42f + (frand() < 0.25f ? 1.1f : 0.0f);
        }
      }
    }
  }

  // ---- Enemy Mechs & 3 Distinct National Bosses!
  int bossActive = 0;
  for (int i = 0; i < MAX_EMECH; i++) {
    EnemyMech *e = &emechs[i]; if (!e->alive) continue;
    liveEnemies++; if (e->isBoss) bossActive = 1;
    e->flash = maxf(0.0f, e->flash - DT * 6.0f);
    e->recoil = maxf(0.0f, e->recoil - DT * 8.0f);
    e->aiTimer += DT;
    if (e->aiTimer > 3.5f) { e->aiTimer = 0.0f; e->strafeDir = -e->strafeDir; }

    float dx = g_pl.x - e->x, dy = g_pl.y - e->y, dist = hypotf(dx, dy) + 1.0f;
    float aimA = atan2f(dy, dx);
    float spd = e->isBoss ? 58.0f : (e->ch == CHASSIS_E_SCOUT ? 88.0f : (e->ch == CHASSIS_E_SNIPER ? 72.0f : 66.0f));
    float prefD = e->ch == CHASSIS_E_SNIPER ? 280.0f : (e->isBoss ? 195.0f : (e->ch == CHASSIS_E_SCOUT ? 155.0f : 210.0f));
    float mx = 0.0f, my = 0.0f;
    if (dist > prefD + 25.0f) { mx = dx / dist; my = dy / dist; }
    else if (dist < prefD - 40.0f) { mx = -dx / dist; my = -dy / dist; }
    mx += (-dy / dist) * e->strafeDir * 0.65f; my += (dx / dist) * e->strafeDir * 0.65f;
    float ml = hypotf(mx, my) + 1e-4f; mx /= ml; my /= ml;

    e->vx += (mx * spd - e->vx) * 5.0f * DT; e->vy += (my * spd - e->vy) * 5.0f * DT;
    e->x = clampf(e->x + e->vx * DT, 70, WX - 70); e->y = clampf(e->y + e->vy * DT, 70, WYD - 70);
    bldg_collide_circle(&e->x, &e->y, e->isBoss ? 30.0f : 20.0f);

    float moveSpd = hypotf(e->vx, e->vy);
    e->yaw = wrap_angle(e->yaw + wrap_angle(aimA - e->yaw) * minf(1.0f, 3.8f * DT));
    e->torsoYaw = clampf(wrap_angle(aimA - e->yaw), -0.9f, 0.9f);
    e->walkPhase += moveSpd * DT * 0.082f;
    if ((frameN + i * 7) % 10 == 0) stamp_flat(e->x, e->y, e->isBoss ? 24.0f : 16.0f, 0.85f, 0, 0);
    add_pusher(e->x, e->y, e->isBoss ? 26.0f : 18.0f, 0.95f);

    MechPose ep;
    mech_compute_pose(&ep, e->ch, e->x, e->y, e->alt, e->yaw, e->torsoYaw, e->walkPhase, moveSpd,
                      0.0f, 0.0f, 0.0f, 0.0f, e->isBoss ? 0.65f : 0.2f, e->recoil, 1, g_pl.mx.chest);
    mech_xf(&ep, e->ch, &e->mx);
    if (e->hp < e->maxHp * 0.45f && frand() < 0.28f) fx_smoke(e->mx.chest, v3(WDX * 14, WDY * 14, 28.0f), 1.4f, 4.5f, 0x453e38);

    if (playing && dist < 430.0f) {
      e->fireCD -= DT;
      if (e->fireCD <= 0.0f) {
        V3 dir = vnorm(vsub(vadd(g_pl.mx.chest, v3(frands() * 20, frands() * 20, frands() * 10)), e->mx.muzzle));
        int tk = (e->ch == CHASSIS_E_SNIPER || e->ch == CHASSIS_BOSS_PHARAOH) ? TR_TANK_SHELL : TR_ENEMY_CANNON;
        fire_tracer(tk, 0, e->mx.muzzle, dir, tk == TR_TANK_SHELL ? 960.0f : 820.0f, 480.0f, e->isBoss ? 17.0f : 10.5f);
        spawn_part(P_FLASH, e->mx.muzzle, dir, 0.05f, 8.0f); add_light(e->mx.muzzle, 3.0f, 1.4f, 0.6f, 52.0f);
        play_sfx_3d(SFX_CANNON, e->mx.muzzle.x, e->mx.muzzle.y, 0.65f, e->isBoss ? 0.68f : 0.92f);
        e->recoil = 0.9f; e->burstLeft += 1.0f;
        if (e->burstLeft >= (e->isBoss ? 5.0f : 3.0f)) { e->burstLeft = 0.0f; e->fireCD = e->isBoss ? 1.10f : 1.55f; }
        else e->fireCD = 0.14f;
      }
      e->missileCD -= DT;
      if (e->missileCD <= 0.0f && e->ch != CHASSIS_E_SCOUT) {
        int cnt = e->isBoss ? (2 + e->isBoss) : 1;
        for (int m = 0; m < cnt; m++) {
          V3 pod = (m & 1) ? e->mx.podTipR : e->mx.podTip;
          V3 v0 = v3(cosf(e->yaw) * 50 + frands() * 65, sinf(e->yaw) * 50 + frands() * 65, 165.0f + m * 22.0f);
          fire_rocket(RK_ENEMY_MISSILE, 0, pod, g_pl.mx.chest, v0, 3.2f, 24.0f, 48.0f, 0, -1);
        }
        play_sfx_3d(SFX_MISSILE, e->x, e->y, 0.72f, 0.80f);
        e->missileCD = e->isBoss ? 4.0f : 5.6f;
      }
    }
  }

  // ---- Projectiles
  for (int i = 0; i < MAXTR; i++) if (tracers[i].alive) {
    Tracer *tr = &tracers[i]; tr->prevP = tr->p;
    float step = tr->speed * DT;
    int sub = (int)ceilf(step / 10.0f); if (sub < 1) sub = 1;
    float ds = step / (float)sub;
    for (int s = 0; s < sub && tr->alive; s++) {
      tr->p = vadd(tr->p, vmul(tr->dir, ds)); tr->distLeft -= ds;
      if (tr->p.z <= 1.0f) {
        fx_impact_ground(tr->p.x, tr->p.y, tr->kind == TR_TANK_SHELL ? 1.6f : (tr->kind == TR_RIFLE ? 0.45f : 1.0f));
        if (tr->kind == TR_TANK_SHELL) {
          fx_explosion(tr->p.x, tr->p.y, 2.0f, 0.80f);
          apply_splash_damage(tr->p.x, tr->p.y, 2.0f, 44.0f, tr->fromPlayer ? 48.0f : 22.0f, tr->fromPlayer);
          play_sfx_3d(SFX_AIRBURST, tr->p.x, tr->p.y, 0.65f, 1.15f);
        }
        tr->alive = 0; break;
      }
      int bi = bldg_hit_point(tr->p);
      if (bi >= 0) {
        damage_building(bi, tr->damage * 0.70f, tr->p.x, tr->p.y);
        fx_sparks(tr->p, vmul(tr->dir, -1.0f), 4, 80.0f);
        fx_debris(tr->p.x, tr->p.y, tr->p.z, 4, 55.0f, 0x8a8e94);
        if (tr->kind == TR_TANK_SHELL) fx_explosion(tr->p.x, tr->p.y, tr->p.z, 0.72f);
        tr->alive = 0; break;
      }
      if (tr->fromPlayer) {
        for (int k = 0; k < MAX_SOL; k++) {
          Soldier *so = &soldiers[k];
          if (so->state < H_WALK || so->state > H_RUN) continue;
          if (hypotf(so->pos.x - tr->p.x, so->pos.y - tr->p.y) < 12.0f && tr->p.z < 24.0f) {
            kill_soldier_shot(so, tr->dir, 1.25f);
            if (tr->kind == TR_TANK_SHELL) { fx_explosion(tr->p.x, tr->p.y, 6.0f, 0.75f); apply_splash_damage(tr->p.x, tr->p.y, 6.0f, 44.0f, 45.0f, 1); }
            tr->alive = 0; break;
          }
        }
        if (!tr->alive) break;
        for (int k = 0; k < MAX_VEH; k++) if (vehicles[k].alive) {
          if (hypotf(vehicles[k].x - tr->p.x, vehicles[k].y - tr->p.y) < 20.0f && tr->p.z < 26.0f) {
            damage_vehicle(&vehicles[k], tr->damage); fx_sparks(tr->p, vmul(tr->dir, -1.0f), 6, 95.0f);
            if (tr->kind == TR_TANK_SHELL) fx_explosion(tr->p.x, tr->p.y, 8.0f, 0.72f);
            play_sfx_3d(SFX_PING, tr->p.x, tr->p.y, 0.35f, 1.1f); tr->alive = 0; break;
          }
        }
        if (!tr->alive) break;
        for (int k = 0; k < MAX_EMECH; k++) if (emechs[k].alive) {
          float hr = emechs[k].isBoss ? 32.0f : 22.0f;
          if (hypotf(emechs[k].x - tr->p.x, emechs[k].y - tr->p.y) < hr && fabsf(tr->p.z - (emechs[k].alt + 32.0f)) < 46.0f) {
            damage_emech(&emechs[k], tr->damage); fx_sparks(tr->p, vmul(tr->dir, -1.0f), 7, 105.0f);
            if (tr->kind == TR_TANK_SHELL) fx_explosion(tr->p.x, tr->p.y, tr->p.z, 0.72f);
            play_sfx_3d(SFX_PING, tr->p.x, tr->p.y, 0.38f, 0.92f); tr->alive = 0; break;
          }
        }
        if (!tr->alive) break;
        for (int k = 0; k < MAXRK; k++) if (rockets[k].alive && !rockets[k].fromPlayer) {
          if (vlen(vsub(rockets[k].p, tr->p)) < 16.0f) {
            V3 rp = rockets[k].p; rockets[k].alive = 0; tr->alive = 0;
            g_game.rpgsIntercepted++; g_game.score += 120;
            fx_explosion(rp.x, rp.y, rp.z, 0.72f); play_sfx_3d(SFX_AIRBURST, rp.x, rp.y, 0.85f, 1.0f); break;
          }
        }
      } else {
        if (playing && hypotf(g_pl.x - tr->p.x, g_pl.y - tr->p.y) < 22.0f && fabsf(tr->p.z - (g_pl.alt + 32.0f)) < 42.0f) {
          damage_player(tr->damage, tr->p, tr->dir); tr->alive = 0; break;
        }
      }
      if (tr->distLeft <= 0.0f) { tr->alive = 0; break; }
    }
  }

  // ---- Rockets & Missiles
  for (int i = 0; i < MAXRK; i++) if (rockets[i].alive) {
    Rocket *r = &rockets[i]; r->age += DT;
    if (r->kind == RK_HOMING || r->kind == RK_ENEMY_MISSILE) {
      if (r->kind == RK_ENEMY_MISSILE) r->to = g_pl.mx.chest;
      else if (r->targetType == 3 && r->targetIdx >= 0 && emechs[r->targetIdx].alive) r->to = v3(emechs[r->targetIdx].x, emechs[r->targetIdx].y, emechs[r->targetIdx].alt + 24.0f);
      else if (r->targetType == 2 && r->targetIdx >= 0 && vehicles[r->targetIdx].alive) r->to = v3(vehicles[r->targetIdx].x, vehicles[r->targetIdx].y, 12.0f);
      else if (r->targetType == 1 && r->targetIdx >= 0 && soldiers[r->targetIdx].state <= H_RUN) r->to = vadd(soldiers[r->targetIdx].pos, v3(0, 0, 10));
      float maxSpd = r->fromPlayer ? 420.0f : 275.0f;
      V3 want = vmul(vnorm(vsub(r->to, r->p)), maxSpd);
      float k = sstep(0.08f, 0.30f, r->age) * (r->fromPlayer ? 11.0f : 5.5f);
      r->v = vadd(r->v, vmul(vsub(want, r->v), minf(1.0f, k * DT)));
    } else if (r->kind == RK_MORTAR) r->v.z -= 320.0f * DT;
    r->p = vadd(r->p, vmul(r->v, DT));
    V3 bk = vnorm(r->v);
    fx_smoke(vsub(r->p, vmul(bk, 5.0f)), v3(frands() * 6, frands() * 6, 4 + frand() * 6), 0.65f + frand() * 0.6f, 1.6f + frand() * 1.4f, 0xd4cdc2);
    if (frand() < 0.6f) fx_fire(vsub(r->p, vmul(bk, 3.5f)), vmul(bk, -30.0f), 0.10f, 1.7f);
    add_light(r->p, 1.2f, 0.7f, 0.25f, 34.0f);
    int hit = (r->p.z <= 1.5f || r->age >= r->life || vlen(vsub(r->to, r->p)) < 11.0f);
    if (!hit && bldg_hit_point(r->p) >= 0) hit = 1;
    if (!hit && !r->fromPlayer && playing && hypotf(r->p.x - g_pl.x, r->p.y - g_pl.y) < 24.0f && fabsf(r->p.z - (g_pl.alt + 28.0f)) < 34.0f) hit = 1;
    if (hit) {
      r->alive = 0;
      float exSize = (r->kind == RK_MORTAR) ? 1.55f : (r->kind == RK_HOMING ? 1.15f : 0.95f);
      fx_explosion(r->p.x, r->p.y, maxf(2.0f, r->p.z), exSize);
      flashK = minf(0.28f, flashK + 0.18f * exSize);
      apply_splash_damage(r->p.x, r->p.y, r->p.z, r->splashRad, r->damage, r->fromPlayer);
      play_sfx_3d(SFX_EXPLOSION, r->p.x, r->p.y, 0.92f * minf(1.2f, exSize), 1.0f);
    }
  }

  // ---- Mission Objectives & Waves
  int objsLeft = 0;
  for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && bldgs[i].isObjective && bldgs[i].state < BSTATE_COLLAPSING) objsLeft++;
  if (playing) {
    if (g_game.sandboxMode) {
      if (liveEnemies == 0) { g_game.waveDelay += DT; if (g_game.waveDelay > 2.6f) { g_game.waveDelay = 0; g_game.wave++; spawn_mission_wave(5, g_game.wave); } }
    } else if (g_game.mission == 0) {
      if (liveEnemies == 0) {
        g_game.waveDelay += DT;
        if (g_game.waveDelay > 2.2f) {
          g_game.waveDelay = 0;
          if (g_game.wave < g_game.maxWaves) { g_game.wave++; spawn_mission_wave(0, g_game.wave); }
          else { g_game.state = GS_VICTORY; synth_play(SFX_VICTORY, 0.85f, 0.0f, 1.0f); }
        }
      }
    } else {
      if (g_game.wave == 1 && objsLeft == 0) { g_game.wave = 2; spawn_mission_wave(g_game.mission, 2); }
      else if (g_game.wave >= 2 && objsLeft == 0 && liveEnemies == 0) {
        g_game.waveDelay += DT;
        if (g_game.waveDelay > 1.8f) { g_game.state = GS_VICTORY; synth_play(SFX_VICTORY, 0.85f, 0.0f, 1.0f); }
      }
    }
  }

  // ---- Environment, Camera & Dynamic National / Boss BGM Theme!
  int hatBlew = 0; V3 hatP, hatV;
  props_update_sim(simT, &hatBlew, &hatP, &hatV);
  if (hatBlew) { Part *q = spawn_part(P_HAT, hatP, hatV, 6.0f, 3.0f); pcol(q, 0xd9b45a); }
  fx_update_particles(simT);

  float lookX = clampf((g_pl.aimWorld.x - g_pl.x) * 0.22f, -72.0f, 72.0f);
  float lookY = clampf((g_pl.aimWorld.y - g_pl.y) * 0.22f, -58.0f, 58.0f);
  float tx = clampf(g_pl.x + lookX, W * 0.5f + 12.0f, WX - W * 0.5f - 12.0f);
  float ty = clampf(g_pl.y + lookY - 0.65f * g_pl.alt, (H * 0.5f) / SY + 16.0f, WYD - (H * 0.5f) / SY - 16.0f);
  float om = 6.5f;
  g_game.camVX += (om * om * (tx - g_game.camFX) - 2.0f * om * g_game.camVX) * DT;
  g_game.camVY += (om * om * (ty - g_game.camFY) - 2.0f * om * g_game.camVY) * DT;
  g_game.camFX += g_game.camVX * DT; g_game.camFY += g_game.camVY * DT;

  g_game.shakeX = g_game.shakeY = 0.0f;
  if (shakeAmp > 0.3f) { g_game.shakeX = roundf(frands() * shakeAmp * 0.7f); g_game.shakeY = roundf(frands() * shakeAmp); }
  camX = floorf(g_game.camFX - W * 0.5f) + g_game.shakeX;
  camY = floorf(g_game.camFY * SY - H * 0.5f) + g_game.shakeY;
  camXi = (int)camX; camYi = (int)camY;
  flashK = maxf(0.0f, flashK - DT * 3.2f);
  field_update(simT);

  synth_set_bgm_theme(bossActive ? BGM_BOSS : (BgmTheme)curMap);
  float urbanMix = (curMap == MAP_SKYLINE) ? 0.78f : (curMap == MAP_FOUNDRY ? 0.55f : (curMap == MAP_CROSSING ? (g_pl.y < 1080.0f ? 0.60f : 0.15f) : 0.0f));
  float fireCnt = (float)fx_active_fire_count(g_game.camFX, g_game.camFY) * 0.35f;
  float targetComb = clampf((liveEnemies > 0 ? 0.48f : 0.12f) + (g_pl.fireCD > 0 || shakeAmp > 1.0f ? 0.48f : 0.0f) + (bossActive ? 0.4f : 0.0f), 0.0f, 1.0f);
  g_game.combatLevel += (targetComb - g_game.combatLevel) * minf(1.0f, 1.8f * DT);
  synth_set_env(thrAvg, 0.85f + 0.35f * windAmp, urbanMix, fireCnt, g_game.combatLevel);
}

// ---------------------------------------------------------------- Full Frame Render
static void game_render_world(void) {
  sm_clear();
  buildings_draw_all(1, simT);
  props_draw_all(1, simT);
  for (int i = 0; i < MAX_SOL; i++) sol_draw(&soldiers[i], 1);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive || vehicles[i].burnt) {
    const Vehicle *v = &vehicles[i];
    if (v->kind) {
      draw_model(v->burnt ? V_tank_wreck : V_tank_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 1);
      if (!v->burnt) draw_model(V_tank_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 14)), O_VEHICLE, 1);
    } else {
      draw_model(v->burnt ? V_apc_wreck : V_apc_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 1);
      if (!v->burnt) draw_model(V_apc_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 16)), O_VEHICLE, 1);
    }
  }
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) mech_draw(&emechs[i].mx, emechs[i].ch, 1);
  if (g_pl.hp > 0.0f) mech_draw(&g_pl.mx, g_pl.ch, 1);

  draw_ground(simT);
  draw_fields(simT);

  buildings_draw_all(0, simT);
  props_draw_all(0, simT);
  for (int i = 0; i < MAX_SOL; i++) sol_draw(&soldiers[i], 0);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive || vehicles[i].burnt) {
    const Vehicle *v = &vehicles[i];
    cloudNow = cloud_shade(v->x, v->y, simT); flashAmt = v->flash;
    if (v->kind) {
      draw_model(v->burnt ? V_tank_wreck : V_tank_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 0);
      if (!v->burnt) draw_model(V_tank_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 14)), O_VEHICLE, 0);
    } else {
      draw_model(v->burnt ? V_apc_wreck : V_apc_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 0);
      if (!v->burnt) draw_model(V_apc_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 16)), O_VEHICLE, 0);
    }
    flashAmt = 0.0f;
  }
  for (int i = 0; i < MAX_PICKUP; i++) if (pickups[i].alive) {
    static float pc[3] = {0.2f, 1.8f, 0.7f};
    draw_puff(v3(pickups[i].x, pickups[i].y, pickups[i].z), 4.2f, pc, 1.0f, 1.8f, 0.0f);
  }
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    cloudNow = cloud_shade(emechs[i].x, emechs[i].y, simT); flashAmt = emechs[i].flash;
    mech_draw(&emechs[i].mx, emechs[i].ch, 0); flashAmt = 0.0f;
  }
  if (g_pl.hp > 0.0f) {
    cloudNow = cloud_shade(g_pl.x, g_pl.y, simT); flashAmt = g_pl.flash;
    mech_draw(&g_pl.mx, g_pl.ch, 0); flashAmt = 0.0f;
    float ms = CHASSIS_SPECS[g_pl.ch].scale;
    int warmPlume = (g_pl.ch == CHASSIS_SOLARIS || g_pl.ch == CHASSIS_KILN);
    for (int i = 0; i < 8; i++)
      draw_plume(g_pl.mx.noz[i], g_pl.mx.nozDir[i], g_pl.thr[i], ms * (i >= 6 ? 0.8f : i >= 4 ? 0.9f : 1.15f), simT, i, warmPlume);
  }
  cloudNow = 1.0f;
  fx_draw_all();
  post_finish();
}

#endif // GAME_GAME_H
