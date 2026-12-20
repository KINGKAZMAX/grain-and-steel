// Core Game Loop — EPOCH 2089: GRAIN & STEEL (6 Nations, 8192x6144 Continental Mega-Maps, 6 Playable National Mechs,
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
  int transformPress;     // F key: real-time 18-part Jet Fighter / Siege Tank transformation!
  float mouseSX, mouseSY; // aim cursor in canvas coords
} PlayerInput;

// ---- Entities
#define MAX_SOL 72
static Soldier soldiers[MAX_SOL];

#define MAX_CIV 72
static Civilian civilians[MAX_CIV];

#define MAX_TRAFFIC 48
static TrafficVeh traffic[MAX_TRAFFIC];

typedef struct {
  int alive, burnt, kind; // 0 = APC, 1 = Main Battle Tank
  float x, y, yaw, turYaw, speed, hp, maxHp;
  float fireCD, flash, smokeT;
} Vehicle;
#define MAX_VEH 20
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
#define MAX_EMECH 12
static EnemyMech emechs[MAX_EMECH];

typedef struct {
  int alive;
  float x, y, z, age;
  int kind; // 0 = repair nanite crate
} Pickup;
#define MAX_PICKUP 20
static Pickup pickups[MAX_PICKUP];

// ---- Player Mech State
typedef struct {
  ChassisType ch;
  float x, y, vx, vy, alt, vz;
  float yaw, torsoYaw, walkPhase, lastFootHalf;
  float crouchK, airK, wingK, pitchS, rollS, recoil, flash;
  int altMode;            // 0 = Biped Mech, 1 = Transformed (Jet Fighter or Siege Tank!)
  float transformK;       // 0.0..1.0 smooth articulated transformation interpolation!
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

static void spawn_civilian(int kind, float x, float y) {
  for (int i = 0; i < MAX_CIV; i++) if (!civilians[i].active) {
    Civilian *c = &civilians[i];
    memset(c, 0, sizeof *c);
    c->active = 1; c->kind = kind;
    c->x = c->homeX = x; c->y = c->homeY = y;
    c->tgtX = x + frands() * 90.0f; c->tgtY = y + frands() * 90.0f;
    c->yaw = frand() * TAU;
    c->speed = 16.0f + frand() * 8.0f;
    c->umbrella = (frand() < 0.85f) ? (1 + (i & 1)) : 0;
    return;
  }
}

static void spawn_traffic(int kind, int var, int axis, float dir, float lane, float minP, float maxP, float startP) {
  for (int i = 0; i < MAX_TRAFFIC; i++) if (!traffic[i].active) {
    TrafficVeh *v = &traffic[i];
    memset(v, 0, sizeof *v);
    v->active = 1; v->kind = kind; v->var = var; v->axis = axis; v->dir = dir;
    v->lane = lane; v->minP = minP; v->maxP = maxP;
    v->x = axis ? lane : startP;
    v->y = axis ? startP : lane;
    v->yaw = axis ? (dir > 0 ? 1.5708f : -1.5708f) : (dir > 0 ? 0.0f : PI);
    v->maxSpeed = (kind == TVEH_SEDAN) ? 72.0f : (kind == TVEH_PICKUP ? 58.0f : (kind == TVEH_BUS ? 48.0f : 44.0f));
    v->speed = v->maxSpeed;
    v->hp = (kind == TVEH_BUS || kind == TVEH_TRUCK) ? 65.0f : 40.0f;
    return;
  }
}

static void player_radar_jump(float wx, float wy) {
  wx = clampf(wx, 120.0f, WX - 120.0f);
  wy = clampf(wy, 120.0f, WYD - 120.0f);
  g_pl.x = wx; g_pl.y = wy;
  bldg_collide_circle(&g_pl.x, &g_pl.y, 18.0f);
  g_pl.vx = 0.0f; g_pl.vy = 0.0f;
  g_pl.alt = maxf(g_pl.alt, 26.0f); g_pl.vz = 0.0f;
  g_game.camFX = g_pl.x; g_game.camFY = g_pl.y;
  g_game.camVX = 0.0f; g_game.camVY = 0.0f;
  fx_sparks(v3(g_pl.x, g_pl.y, g_pl.alt + 14.0f), v3(0, 0, 0.7f), 16, 85.0f);
  add_flash(v3(g_pl.x, g_pl.y, g_pl.alt + 16.0f), 0.7f, 2.2f, 3.6f, 110.0f, 0.22f);
  add_shock(g_pl.x, g_pl.y, 120.0f, 12.0f, 160.0f, 0.45f);
  play_sfx_3d(SFX_DASH, g_pl.x, g_pl.y, 0.80f, 1.25f);
  game_toast_id(STR_TOAST_RADAR_JUMP, 2.0f);
}

static void player_toggle_transform(void) {
  g_pl.altMode = !g_pl.altMode;
  int af = CHASSIS_SPECS[g_pl.ch].altForm;
  if (g_pl.altMode) {
    game_toast_id(af == 0 ? STR_TOAST_FORM_JET : STR_TOAST_FORM_TANK, 2.4f);
    play_sfx_3d(SFX_TRANSFORM, g_pl.x, g_pl.y, 0.90f, af == 0 ? 1.15f : 0.82f);
  } else {
    game_toast_id(STR_TOAST_FORM_MECH, 2.0f);
    play_sfx_3d(SFX_TRANSFORM, g_pl.x, g_pl.y, 0.85f, 1.0f);
  }
  fx_sparks(v3(g_pl.x, g_pl.y, g_pl.alt + 18.0f), v3(0, 0, 0.5f), 14, 75.0f);
  shakeAmp = maxf(shakeAmp, 2.2f);
}

static const MapId MISSION_TO_MAP[6] = {
  MAP_GRAND, MAP_HARVEST, MAP_CROSSING, MAP_SKYLINE, MAP_OASIS, MAP_FOUNDRY
};
static inline MapId map_for_mission(int m) {
  if (m < 0 || m >= 6) return MAP_GRAND;
  return MISSION_TO_MAP[m];
}
static inline int mission_for_map(MapId map) {
  for (int i = 0; i < 6; i++) if (MISSION_TO_MAP[i] == map) return i;
  return 0;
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
    case CHASSIS_KESTREL: return 176.0f;
    case CHASSIS_SOLARIS: return 152.0f;
    case CHASSIS_VANGUARD:return 144.0f;
    case CHASSIS_PALADIN: return 126.0f;
    case CHASSIS_KILN:    return 122.0f;
    case CHASSIS_ANVIL:   return 116.0f;
    default:              return 140.0f;
  }
}

// ---------------------------------------------------------------- 6 Massive 8192x6144 Living Continental Mega-Maps!
static void populate_map_environment(MapId map) {
  nTrees = 0; nProps = 0; scareHat = 1;
  scareBend[0] = scareBend[1] = scareVel[0] = scareVel[1] = 0.0f;
  buildings_clear();
  memset(civilians, 0, sizeof civilians);
  memset(traffic, 0, sizeof traffic);

  if (map == MAP_GRAND) {
    // STARFIELD GRAND CONTINENT (8192x6144): 6 Distinct Seamless Districts!
    // NW: Industrial Canal & Foundries | NE: Downtown Metropolis + Central Park | Center-West: Grand University Campus
    // Center-South: Endless Wheat Village & Creek | SE: Frontier Desert Oasis | Far West: Pine Valley!

    // --- Mission Radar Objectives across Industrial North, Downtown East & SE Frontier Oasis
    add_building(BSTYLE_RADAR,     4280, 1460, 1);
    add_building(BSTYLE_RADAR,     5580, 1460, 1);
    add_building(BSTYLE_RADAR,     5680, 4050, 1);

    // --- GRAND UNIVERSITY & SCHOOL CAMPUS (x=1730..3620, y=2230..3510)
    add_building(BSTYLE_SCHOOL,    2040, 2680, 0);
    add_building(BSTYLE_SCHOOL,    2040, 3120, 0);
    add_building(BSTYLE_SCHOOL,    2460, 2680, 0);
    add_building(BSTYLE_SCHOOL,    2460, 3120, 0);
    add_building(BSTYLE_SCHOOL,    3360, 3320, 0); // East Campus Gatehouse right by spawn crossroads!
    add_building(BSTYLE_SCHOOL,    3360, 2520, 0);
    add_prop(PROP_FLAGPOLE, 2580, 2920, 0.0f, 0);
    add_prop(PROP_FLAGPOLE, 3440, 3365, 0.0f, 0);
    add_prop(PROP_GOAL,     2808, 2920, 1.57f, 0);
    add_prop(PROP_GOAL,     3152, 2920, -1.57f, 0);
    add_prop(PROP_CAR,      3495, 3485, 0.0f, 1);
    add_prop(PROP_CAR,      2620, 3470, 0.0f, 0);

    // --- COUNTRYSIDE VILLAGE & FARMSTEADS (South y=3660..4520: Cottages w/ smoking chimneys, Barns, Silos!)
    add_building(BSTYLE_COTTAGE,   3320, 3760, 0);
    add_building(BSTYLE_COTTAGE,   3510, 3740, 0);
    add_building(BSTYLE_COTTAGE,   3120, 3810, 0);
    add_building(BSTYLE_COTTAGE,   2880, 3780, 0);
    add_building(BSTYLE_COTTAGE,   2620, 3820, 0);
    add_building(BSTYLE_COTTAGE,   2360, 3860, 0);
    add_building(BSTYLE_COTTAGE,   2480, 4120, 0);
    add_building(BSTYLE_COTTAGE,   2760, 4080, 0);
    add_building(BSTYLE_COTTAGE,   3040, 4110, 0);
    add_building(BSTYLE_COTTAGE,   3340, 4090, 0);
    add_building(BSTYLE_BARN,      4060, 3860, 0);
    add_building(BSTYLE_SILO,      4145, 3850, 0);
    add_building(BSTYLE_COTTAGE,   3920, 3980, 0);
    add_building(BSTYLE_COTTAGE,   4280, 3960, 0);
    add_building(BSTYLE_BARN,      4480, 3920, 0);
    add_building(BSTYLE_SILO,      4565, 3910, 0);
    add_building(BSTYLE_COTTAGE,   4180, 4210, 0);
    add_building(BSTYLE_COTTAGE,   4480, 4220, 0);
    // Far-West Rural Hamlet
    add_building(BSTYLE_BARN,      1240, 3860, 0);
    add_building(BSTYLE_SILO,      1325, 3850, 0);
    add_building(BSTYLE_COTTAGE,   1120, 4020, 0);
    add_building(BSTYLE_COTTAGE,   1380, 4040, 0);
    add_prop(PROP_HAY,     3790, 3760, 0.3f, 0);
    add_prop(PROP_HAY,     3825, 3788, 1.1f, 0);
    add_prop(PROP_HAY,     3850, 3920, 0.7f, 0);
    add_prop(PROP_SCARE,   3560, 3960, 1.0f, 0);
    add_prop(PROP_TRACTOR, 3990, 3920, 0.2f, 0);
    add_prop(PROP_HAY,     2220, 4260, 0.4f, 0);
    add_prop(PROP_SCARE,   2950, 4340, 1.2f, 0);

    // --- NW INDUSTRIAL DOCKS & STEEL FOUNDRIES (x=1760..3580, y=820..2080)
    add_building(BSTYLE_FOUNDRY,   2040,  940, 0);
    add_building(BSTYLE_FOUNDRY,   2420,  940, 0);
    add_building(BSTYLE_WAREHOUSE, 2940,  940, 0);
    add_building(BSTYLE_WAREHOUSE, 3340,  940, 0);
    add_building(BSTYLE_FOUNDRY,   2040, 1680, 0);
    add_building(BSTYLE_SILO,      2280, 1680, 0);
    add_building(BSTYLE_SILO,      2370, 1680, 0);
    add_building(BSTYLE_WAREHOUSE, 2860, 1680, 0);
    add_building(BSTYLE_APARTMENT, 3340, 1680, 0);
    add_building(BSTYLE_WAREHOUSE, 3340, 1940, 0);
    add_building(BSTYLE_FOUNDRY,   1220, 1680, 0);

    // --- MODERN DOWNTOWN METROPOLIS & CENTRAL PARK (x=3760..7260, y=380..3500)
    // Crossroads corner right across Grand Boulevard from spawn!
    add_building(BSTYLE_APARTMENT, 3845, 3380, 0);
    add_building(BSTYLE_TOWER,     3970, 3360, 0);
    add_building(BSTYLE_TOWER,     3860, 3160, 0);
    add_building(BSTYLE_COTTAGE,   3810, 3720, 0);
    // North Midtown blocks (y=880..2020)
    add_building(BSTYLE_TOWER,     3980, 1080, 0);
    add_building(BSTYLE_TOWER,     4280, 1080, 0);
    add_building(BSTYLE_APARTMENT, 4620, 1080, 0);
    add_building(BSTYLE_TOWER,     3980, 1840, 0);
    add_building(BSTYLE_APARTMENT, 4620, 1840, 0);
    add_building(BSTYLE_TOWER,     5240, 1080, 0);
    add_building(BSTYLE_TOWER,     5580, 1080, 0);
    add_building(BSTYLE_APARTMENT, 5880, 1080, 0);
    add_building(BSTYLE_TOWER,     5240, 1840, 0);
    add_building(BSTYLE_TOWER,     5880, 1840, 0);
    add_building(BSTYLE_TOWER,     6460, 1080, 0);
    add_building(BSTYLE_APARTMENT, 6840, 1080, 0);
    add_building(BSTYLE_TOWER,     6460, 1840, 0);
    add_building(BSTYLE_WAREHOUSE, 6840, 1840, 0);
    // Far-North Skyline Strip (y=460)
    add_building(BSTYLE_TOWER,     4060,  460, 0);
    add_building(BSTYLE_TOWER,     4540,  460, 0);
    add_building(BSTYLE_TOWER,     5320,  460, 0);
    add_building(BSTYLE_APARTMENT, 5820,  460, 0);
    add_building(BSTYLE_TOWER,     6580,  460, 0);
    // East Financial District (x=5100..7200, y=2420..3360)
    add_building(BSTYLE_TOWER,     5240, 2520, 0);
    add_building(BSTYLE_APARTMENT, 5580, 2520, 0);
    add_building(BSTYLE_TOWER,     5880, 2520, 0);
    add_building(BSTYLE_APARTMENT, 5240, 3180, 0);
    add_building(BSTYLE_TOWER,     5580, 3180, 0);
    add_building(BSTYLE_TOWER,     5880, 3180, 0);
    add_building(BSTYLE_TOWER,     6480, 2560, 0);
    add_building(BSTYLE_APARTMENT, 6860, 2560, 0);
    add_building(BSTYLE_TOWER,     6480, 3180, 0);
    add_building(BSTYLE_WAREHOUSE, 6860, 3180, 0);
    add_prop(PROP_FOUNTAIN, 4300, 2870, 0.0f, 0);

    // --- SE FRONTIER DESERT OASIS OUTPOST (x=5400..7000, y=3820..5200)
    add_building(BSTYLE_SANDFORT,  5480, 3920, 0);
    add_building(BSTYLE_SANDFORT,  5880, 3920, 0);
    add_building(BSTYLE_SANDFORT,  5480, 4220, 0);
    add_building(BSTYLE_SANDFORT,  5880, 4220, 0);
    add_building(BSTYLE_SILO,      5240, 4060, 0);
    add_building(BSTYLE_SILO,      5320, 4060, 0);

    // --- TREES across Campus, Central Park, Pine Valley, Creek & SE Desert Oasis!
    for (int i = 0; i < 18; i++) {
      add_tree(1820.0f + i * 98.0f, 2268.0f, 0.95f + 0.16f * (i & 1), 1, i % 2);
      add_tree(1820.0f + i * 98.0f, 3475.0f, 0.95f + 0.16f * ((i + 1) & 1), 1, (i + 1) % 2);
    }
    for (int i = 0; i < 20; i++) {
      float a = i * (TAU / 20.0f);
      add_tree(4300.0f + cosf(a) * 265.0f, 2870.0f + sinf(a) * 205.0f, 0.98f + 0.18f * (i & 1), i & 1, i % 3);
    }
    for (int i = 0; i < 34; i++) {
      float x = 520.0f + i * 205.0f;
      if (fabsf(x - 1680.0f) < 60.0f || fabsf(x - 3680.0f) < 70.0f || fabsf(x - 4920.0f) < 60.0f || fabsf(x - 6160.0f) < 60.0f) continue;
      float cy = 4860.0f + 115.0f * sinf(x * 0.0016f + 0.6f);
      int tkind = (x > 5100.0f) ? 2 : 0; // Desert palms along SE creek, oaks along countryside creek!
      add_tree(x, cy - 82.0f, 1.0f + 0.22f * (i & 1), tkind, i % 3);
      add_tree(x + 48.0f, cy + 84.0f, 0.95f + 0.22f * ((i + 1) & 1), tkind, (i + 1) % 3);
    }
    // SE Oasis Palm Ring
    for (int i = 0; i < 24; i++) {
      float a = i * (TAU / 24.0f);
      add_tree(6350.0f + cosf(a) * (310.0f + (i % 3) * 32.0f), 4720.0f + sinf(a) * (215.0f + (i % 3) * 24.0f), 0.95f + 0.24f * (i & 1), 2, 0);
    }
    // Far-West Pine & Oak Forest Valley
    for (int i = 0; i < 42; i++) {
      float rx = 280.0f + rnd01(hash32(i * 97 + 11)) * 1240.0f;
      float ry = 1480.0f + rnd01(hash32(i * 53 + 19)) * 2000.0f;
      add_tree(rx, ry, 0.92f + 0.28f * (i & 1), (i & 1) ? 3 : 0, i % 3);
    }

    // Streetlights along Grand Central Boulevard (x=3680) & Main East-West Avenues (y=2180, y=3560)
    for (int i = 0; i < 16; i++) {
      float y = 840.0f + i * 210.0f;
      if (fabsf(y - 2180.0f) > 55.0f && fabsf(y - 3560.0f) > 55.0f) {
        add_prop(PROP_LAMP, 3636.0f, y, 0.0f, 0);
        add_prop(PROP_LAMP, 3724.0f, y, PI, 0);
      }
    }
    for (int i = 0; i < 24; i++) {
      float x = 1820.0f + i * 225.0f;
      if (fabsf(x - 3680.0f) > 60.0f && fabsf(x - 4920.0f) > 60.0f && fabsf(x - 6160.0f) > 60.0f) {
        add_prop(PROP_LAMP, x, 2138.0f, 1.57f, 0);
        add_prop(PROP_LAMP, x, 3518.0f, 1.57f, 0);
      }
    }

    // --- LIVING HUMANS across School Campus, Downtown Metropolis & Countryside Villages!
    for (int i = 0; i < 20; i++)
      spawn_civilian(0, 2180.0f + (i % 5) * 310.0f, 2580.0f + (i / 5) * 230.0f); // Students!
    for (int i = 0; i < 24; i++)
      spawn_civilian(1, 3820.0f + (i % 6) * 480.0f, 1180.0f + (i / 6) * 620.0f); // City Commuters!
    for (int i = 0; i < 18; i++)
      spawn_civilian(2, 2400.0f + (i % 6) * 380.0f, 3740.0f + (i / 6) * 190.0f); // Village Farmers!

    // --- TWO-WAY MOVING ROAD TRAFFIC across the entire 8192x6144 Continental Grid!
    // South Campus / Village Avenue y=3560 (right next to spawn!)
    spawn_traffic(TVEH_BUS,    0, 0,  1.0f, 3574.0f, 800, 7200, 3260);
    spawn_traffic(TVEH_SEDAN,  0, 0,  1.0f, 3574.0f, 800, 7200, 3820);
    spawn_traffic(TVEH_PICKUP, 0, 0,  1.0f, 3574.0f, 800, 7200, 4880);
    spawn_traffic(TVEH_TRUCK,  0, 0,  1.0f, 3574.0f, 800, 7200, 6100);
    spawn_traffic(TVEH_BUS,    0, 0, -1.0f, 3546.0f, 800, 7200, 3620);
    spawn_traffic(TVEH_SEDAN,  1, 0, -1.0f, 3546.0f, 800, 7200, 2650);
    spawn_traffic(TVEH_TRUCK,  0, 0, -1.0f, 3546.0f, 800, 7200, 4520);
    spawn_traffic(TVEH_SEDAN,  2, 0, -1.0f, 3546.0f, 800, 7200, 5800);
    // North Campus / Downtown Boulevard y=2180
    spawn_traffic(TVEH_SEDAN,  0, 0,  1.0f, 2194.0f, 800, 7300, 2200);
    spawn_traffic(TVEH_TRUCK,  0, 0,  1.0f, 2194.0f, 800, 7300, 3800);
    spawn_traffic(TVEH_BUS,    0, 0,  1.0f, 2194.0f, 800, 7300, 5400);
    spawn_traffic(TVEH_BUS,    0, 0, -1.0f, 2166.0f, 800, 7300, 2900);
    spawn_traffic(TVEH_SEDAN,  2, 0, -1.0f, 2166.0f, 800, 7300, 4600);
    spawn_traffic(TVEH_SEDAN,  1, 0, -1.0f, 2166.0f, 800, 7300, 6400);
    // Grand Central N-S Boulevard x=3680 (connects Industrial -> Campus/Park -> Village Creek Bridge!)
    spawn_traffic(TVEH_BUS,    0, 1,  1.0f, 3666.0f, 380, 5600, 3180);
    spawn_traffic(TVEH_SEDAN,  0, 1,  1.0f, 3666.0f, 380, 5600, 1650);
    spawn_traffic(TVEH_PICKUP, 0, 1,  1.0f, 3666.0f, 380, 5600, 4300);
    spawn_traffic(TVEH_SEDAN,  1, 1, -1.0f, 3694.0f, 380, 5600, 3490);
    spawn_traffic(TVEH_TRUCK,  0, 1, -1.0f, 3694.0f, 380, 5600, 2380);
    spawn_traffic(TVEH_SEDAN,  2, 1, -1.0f, 3694.0f, 380, 5600, 4750);
    // East Metropolis Avenue x=4920 & x=6160
    spawn_traffic(TVEH_SEDAN,  0, 1,  1.0f, 4906.0f, 400, 3550, 1280);
    spawn_traffic(TVEH_BUS,    0, 1,  1.0f, 4906.0f, 400, 3550, 2680);
    spawn_traffic(TVEH_TRUCK,  0, 1, -1.0f, 4934.0f, 400, 3550, 1980);
    spawn_traffic(TVEH_SEDAN,  1, 1,  1.0f, 6146.0f, 400, 3550, 1480);
    spawn_traffic(TVEH_TRUCK,  0, 1, -1.0f, 6174.0f, 400, 3550, 2880);
    // Northern Highway y=720 & SE Desert Highway y=4420
    spawn_traffic(TVEH_TRUCK,  0, 0,  1.0f,  734.0f, 1200, 7200, 2600);
    spawn_traffic(TVEH_SEDAN,  1, 0, -1.0f,  706.0f, 1200, 7200, 5200);
    spawn_traffic(TVEH_TRUCK,  0, 0,  1.0f, 4434.0f, 3720, 7400, 4800);
    spawn_traffic(TVEH_PICKUP, 0, 0, -1.0f, 4406.0f, 3720, 7400, 6200);
  } else if (map == MAP_HARVEST) {
    // Eastern Commonwealth (8192x6144): Endless Golden Wheat Frontier, Farm Villages, Twin Barns & Creek!
    add_building(BSTYLE_BARN,     2040, 2160, 0);
    add_building(BSTYLE_SILO,     2130, 2150, 0);
    add_building(BSTYLE_COTTAGE,  2340, 2210, 0);
    add_building(BSTYLE_COTTAGE,  2560, 2260, 0);
    add_building(BSTYLE_COTTAGE,  2180, 2400, 0);
    add_building(BSTYLE_BARN,     6040, 2880, 0);
    add_building(BSTYLE_SILO,     6140, 2870, 0);
    add_building(BSTYLE_COTTAGE,  5760, 3040, 0);
    add_building(BSTYLE_WAREHOUSE,5880, 3920, 0);
    add_building(BSTYLE_COTTAGE,  3680, 3440, 0);
    add_building(BSTYLE_BARN,     3860, 3480, 0);
    for (int i = 0; i < 64; i++) {
      float u = 180.0f + i * 116.0f + (rnd01(hash32(i * 13 + 1)) - 0.5f) * 28.0f;
      float v = 396.0f + (rnd01(hash32(i * 29 + 7)) - 0.5f) * 8.0f + 7.0f * sinf(u * 0.008f);
      float tx, ty; unlayout(u, v, &tx, &ty); tx *= 2.0f; ty *= 2.0f;
      if (tx > 120 && tx < WX - 120 && ty > 120 && ty < WYD - 120 && world_gtype(tx, ty) != T_WATER)
        add_tree(tx, ty, 0.98f + 0.25f * rnd01(hash32(i * 71 + 3)), 0, i % 3);
    }
    for (int i = 0; i < 24; i++) {
      float ty = 420.0f + i * 225.0f;
      float tx = harvest_creek_x(ty) + ((i & 1) ? 88.0f : -88.0f);
      if (tx > 120 && tx < WX - 120 && world_gtype(tx, ty) != T_ROAD && world_gtype(tx, ty) != T_BRIDGE)
        add_tree(tx, ty, 0.95f + 0.22f * (i & 1), 1, i % 2);
    }
    for (int i = 0; i < 16; i++) {
      float u = 220.0f + i * 240.0f, px, py;
      unlayout(u, 444.0f + 7.0f * sinf(u * 0.008f), &px, &py); px *= 2.0f; py *= 2.0f;
      if (px > 120 && px < WX - 120 && py > 120 && py < WYD - 120 && world_gtype(px, py) != T_WATER)
        add_prop(PROP_POLE, px, py, 1.763f, 0);
    }
    add_prop(PROP_HAY, 3260, 3160, 0.2f, 0);
    add_prop(PROP_HAY, 3310, 3195, 1.1f, 0);
    add_prop(PROP_HAY, 4240, 3480, 0.6f, 0);
    add_prop(PROP_SCARE, 3620, 3280, 1.2f, 0);
    add_prop(PROP_TRACTOR, 3520, 3420, 0.15f, 0);
    for (int i = 0; i < 18; i++) spawn_civilian(2, 2240.0f + (i % 6) * 280.0f, 2260.0f + (i / 6) * 340.0f);
    spawn_traffic(TVEH_PICKUP, 0, 0,  1.0f, 4080.0f, 600, 7500, 2600);
    spawn_traffic(TVEH_PICKUP, 0, 0, -1.0f, 4080.0f, 600, 7500, 5200);
  } else if (map == MAP_CROSSING) {
    // Nordic Iron Empire (8192x6144): 3 River Bridges + Northern Town School & Suburbs + 2 Radar Towers!
    add_building(BSTYLE_RADAR,     3080, 1640, 1);
    add_building(BSTYLE_RADAR,     5120, 1640, 1);
    add_building(BSTYLE_SCHOOL,    2680, 1700, 0);
    add_building(BSTYLE_SCHOOL,    2680, 1460, 0);
    add_prop(PROP_FLAGPOLE,        2820, 1700, 0.0f, 0);
    add_prop(PROP_GOAL,            2965, 1700, 1.57f, 0);
    add_prop(PROP_GOAL,            3275, 1700, -1.57f, 0);
    add_building(BSTYLE_TOWER,     3680,  840, 0);
    add_building(BSTYLE_TOWER,     4520,  840, 0);
    add_building(BSTYLE_APARTMENT, 5520, 1640, 0);
    add_building(BSTYLE_WAREHOUSE, 3440, 1960, 0);
    add_building(BSTYLE_WAREHOUSE, 4760, 1960, 0);
    add_building(BSTYLE_FOUNDRY,   1840, 1640, 0);
    add_building(BSTYLE_FOUNDRY,   6320, 1640, 0);
    add_building(BSTYLE_BARN,      3120, 3960, 0);
    add_building(BSTYLE_COTTAGE,   3420, 3920, 0);
    add_building(BSTYLE_SILO,      3280, 3940, 0);
    add_building(BSTYLE_COTTAGE,   4480, 3920, 0);
    add_prop(PROP_HAY, 3640, 4080, 0.5f, 0);
    add_prop(PROP_SCARE, 3760, 3840, 0.9f, 0);
    for (int i = 0; i < 16; i++) {
      float y = 840.0f + i * 280.0f;
      if (fabsf(y - crossing_river_y(4096.0f)) > 140.0f) {
        add_prop(PROP_LAMP, 4036.0f, y, 0.0f, 0);
        add_prop(PROP_LAMP, 4156.0f, y, PI, 0);
      }
    }
    for (int i = 0; i < 42; i++) {
      float x = 520.0f + i * 172.0f;
      if (fabsf(x - 4096.0f) < 110.0f || fabsf(x - 2240.0f) < 75.0f || fabsf(x - 5952.0f) < 75.0f) continue;
      float ry = crossing_river_y(x);
      add_tree(x, ry - 160.0f, 0.95f + 0.18f * (i & 1), 3, 0);
      add_tree(x + 44.0f, ry + 165.0f, 1.0f + 0.2f * ((i + 1) & 1), 0, i % 3);
    }
    for (int i = 0; i < 18; i++) spawn_civilian(i < 9 ? 0 : 1, 2920.0f + (i % 6) * 320.0f, 1840.0f + (i / 6) * 180.0f);
    spawn_traffic(TVEH_BUS,   0, 1,  1.0f, 4076.0f, 720, 5200, 2360);
    spawn_traffic(TVEH_TRUCK, 0, 1, -1.0f, 4116.0f, 720, 5200, 3720);
    spawn_traffic(TVEH_SEDAN, 1, 0,  1.0f, 2174.0f, 1200, 6800, 3040);
    spawn_traffic(TVEH_SEDAN, 0, 0, -1.0f, 2146.0f, 1200, 6800, 5160);
  } else if (map == MAP_SKYLINE) {
    // Neo-Pacific Metroplex (8192x6144): Huge Cyberpunk Skyscraper Grid + Central Park + Heavy Traffic!
    add_building(BSTYLE_RADAR,     2280, 1680, 1);
    add_building(BSTYLE_RADAR,     5900, 1680, 1);
    add_building(BSTYLE_RADAR,     5900, 4440, 1);
    int gx[6] = {1840, 2680, 3680, 4520, 5520, 6360};
    int gy[4] = { 760, 1680, 4440, 5360};
    for (int j = 0; j < 4; j++) for (int i = 0; i < 6; i++) {
      if ((i == 1 && j == 1) || (i == 4 && j == 1) || (i == 4 && j == 2)) continue;
      BldgStyle st = ((i + j) % 3 == 0) ? BSTYLE_APARTMENT : BSTYLE_TOWER;
      if (i == 1 && j == 2) st = BSTYLE_SCHOOL;
      add_building(st, (float)gx[i], (float)gy[j], 0);
    }
    add_building(BSTYLE_TOWER,     2280, 2680, 0);
    add_building(BSTYLE_APARTMENT, 2280, 3440, 0);
    add_building(BSTYLE_TOWER,     5900, 2680, 0);
    add_building(BSTYLE_APARTMENT, 5900, 3440, 0);
    add_prop(PROP_FOUNTAIN, 4096, 3072, 0.0f, 0);
    for (int i = 0; i < 24; i++) {
      float a = i * (TAU / 24.0f);
      add_tree(4096.0f + cosf(a) * 340.0f, 3072.0f + sinf(a) * 260.0f, 0.95f + 0.22f * (i & 1), (i & 1), i % 3);
    }
    float lx[4] = {3112, 3208, 4984, 5080};
    float ly[4] = {2152, 2248, 3892, 3988};
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
      add_prop(PROP_LAMP, lx[i], ly[j], (i & 1) ? PI : 0.0f, 0);
    for (int i = 0; i < 24; i++) spawn_civilian(1, 3240.0f + (i % 6) * 360.0f, 2320.0f + (i / 6) * 420.0f);
    spawn_traffic(TVEH_SEDAN, 0, 1,  1.0f, 3144.0f, 600, 5500, 1920);
    spawn_traffic(TVEH_BUS,   0, 1, -1.0f, 3176.0f, 600, 5500, 3640);
    spawn_traffic(TVEH_SEDAN, 2, 1,  1.0f, 5016.0f, 600, 5500, 2560);
    spawn_traffic(TVEH_TRUCK, 0, 1, -1.0f, 5048.0f, 600, 5500, 4200);
    spawn_traffic(TVEH_SEDAN, 1, 0,  1.0f, 2216.0f, 800, 7200, 3560);
    spawn_traffic(TVEH_SEDAN, 0, 0, -1.0f, 2184.0f, 800, 7200, 5300);
    spawn_traffic(TVEH_BUS,   0, 0,  1.0f, 3956.0f, 800, 7200, 2900);
    spawn_traffic(TVEH_TRUCK, 0, 0, -1.0f, 3924.0f, 800, 7200, 5600);
  } else if (map == MAP_OASIS) {
    // Sunsea Desert Coalition (8192x6144): Huge Oasis Lake, Date Palms, Sandstone Fortresses & Desert Convoys!
    add_building(BSTYLE_RADAR,    2560, 1860, 1);
    add_building(BSTYLE_RADAR,    5620, 1860, 1);
    add_building(BSTYLE_RADAR,    5620, 4280, 1);
    add_building(BSTYLE_SANDFORT, 2240, 1860, 0);
    add_building(BSTYLE_SANDFORT, 2880, 1860, 0);
    add_building(BSTYLE_SANDFORT, 5300, 1860, 0);
    add_building(BSTYLE_SANDFORT, 5940, 1860, 0);
    add_building(BSTYLE_SANDFORT, 5300, 4280, 0);
    add_building(BSTYLE_SANDFORT, 5940, 4280, 0);
    add_building(BSTYLE_SANDFORT, 3560, 2360, 0);
    add_building(BSTYLE_SANDFORT, 4640, 2360, 0);
    add_building(BSTYLE_SILO,     2440, 4160, 0);
    add_building(BSTYLE_SILO,     2600, 4160, 0);
    add_building(BSTYLE_SILO,     2760, 4160, 0);
    add_building(BSTYLE_WAREHOUSE,2600, 4400, 0);
    for (int i = 0; i < 44; i++) {
      float a = i * (TAU / 44.0f);
      float px = 4096.0f + cosf(a) * (540.0f + (i % 3) * 60.0f);
      float py = 3072.0f + sinf(a) * (370.0f + (i % 3) * 45.0f);
      if (fabsf(px - 4096.0f) < 65.0f || fabsf(py - 3072.0f) < 65.0f) continue;
      add_tree(px, py, 0.95f + 0.25f * (i & 1), 2, 0);
    }
    for (int i = 0; i < 16; i++) {
      add_prop(PROP_LAMP, 4048.0f, 1240.0f + i * 240.0f, 0.0f, 0);
      add_prop(PROP_LAMP, 4144.0f, 1240.0f + i * 240.0f, PI, 0);
    }
    for (int i = 0; i < 16; i++) spawn_civilian(2, 3640.0f + (i % 8) * 140.0f, 3360.0f + (i / 8) * 180.0f);
    spawn_traffic(TVEH_TRUCK,  0, 1,  1.0f, 4080.0f, 700, 5400, 2360);
    spawn_traffic(TVEH_PICKUP, 0, 1, -1.0f, 4112.0f, 700, 5400, 3960);
    spawn_traffic(TVEH_TRUCK,  0, 0,  1.0f, 3088.0f, 800, 7200, 3080);
    spawn_traffic(TVEH_PICKUP, 0, 0, -1.0f, 3056.0f, 800, 7200, 5400);
  } else {
    // MAP_FOUNDRY: Red Foundry Republic (8192x6144) — Arctic Blizzard, Snow Pines, Giant Steel Mills & Supply Trucks!
    add_building(BSTYLE_RADAR,    2720, 1540, 1);
    add_building(BSTYLE_RADAR,    4096, 1380, 1);
    add_building(BSTYLE_RADAR,    5472, 1540, 1);
    add_building(BSTYLE_FOUNDRY,  2240, 2280, 0);
    add_building(BSTYLE_FOUNDRY,  3360, 2280, 0);
    add_building(BSTYLE_FOUNDRY,  4820, 2280, 0);
    add_building(BSTYLE_FOUNDRY,  5940, 2280, 0);
    add_building(BSTYLE_FOUNDRY,  3360, 1540, 0);
    add_building(BSTYLE_FOUNDRY,  4820, 1540, 0);
    add_building(BSTYLE_SILO,     3840, 2280, 0);
    add_building(BSTYLE_SILO,     4350, 2280, 0);
    add_building(BSTYLE_FOUNDRY,  3890, 2460, 0);
    add_building(BSTYLE_FOUNDRY,  4300, 2460, 0);
    add_building(BSTYLE_WAREHOUSE,2240, 1540, 0);
    add_building(BSTYLE_WAREHOUSE,5940, 1540, 0);
    add_building(BSTYLE_COTTAGE,  3240, 3880, 0);
    add_building(BSTYLE_COTTAGE,  3620, 3920, 0);
    add_building(BSTYLE_COTTAGE,  4560, 3900, 0);
    for (int i = 0; i < 68; i++) {
      float rx = 380.0f + rnd01(hash32(i * 97 + 13)) * (WX - 760.0f);
      float ry = (i < 38) ? (3320.0f + rnd01(hash32(i * 53 + 7)) * 2200.0f)
                          : (320.0f  + rnd01(hash32(i * 67 + 19)) * 780.0f);
      if (world_gtype(rx, ry) == T_SNOW) add_tree(rx, ry, 0.95f + 0.28f * (i & 1), 3, 0);
    }
    for (int i = 0; i < 18; i++) {
      float x = 1860.0f + i * 260.0f;
      if (fabsf(x - 4096.0f) > 70.0f) add_prop(PROP_LAMP, x, 1875.0f, 1.57f, 0);
    }
    for (int i = 0; i < 16; i++) spawn_civilian(1, 3160.0f + (i % 8) * 220.0f, 3780.0f + (i / 8) * 180.0f);
    spawn_traffic(TVEH_TRUCK, 0, 1,  1.0f, 4080.0f, 800, 5400, 2560);
    spawn_traffic(TVEH_BUS,   0, 1, -1.0f, 4112.0f, 800, 5400, 3920);
    spawn_traffic(TVEH_TRUCK, 0, 0,  1.0f, 1936.0f, 1600, 6400, 3200);
    spawn_traffic(TVEH_TRUCK, 0, 0, -1.0f, 1904.0f, 1600, 6400, 5100);
  }
}

static void spawn_mission_wave(int mission, int wave) {
  MapId map = map_for_mission(mission);
  if (map == MAP_GRAND) {
    if (wave == 1) {
      spawn_squad(3980, 3160, 6, 1, 3680, 3360);
      spawn_squad(4180, 3560, 6, 1, 3720, 3520);
      spawn_vehicle(0, 4060, 3560, PI);
      spawn_vehicle(1, 3680, 2940, 1.57f);
      spawn_emech(CHASSIS_E_SCOUT, 4160, 2980, 0);
      spawn_emech(CHASSIS_E_BRUISER, 4460, 2720, 0);
      game_toast_id(STR_TOAST_SANDBOX, 4.4f);
    } else {
      spawn_squad(4420, 2240, 6, 1, 3860, 2860);
      spawn_emech(CHASSIS_E_SNIPER, 4720, 2480, 0);
      int bIdx = ((wave - 2) % 3);
      spawn_emech((ChassisType)(CHASSIS_E_BOSS + bIdx), 4560, 2160, 1 + bIdx);
      game_toast_id(STR_TOAST_OP3_W2, 5.0f);
      play_sfx_3d(SFX_POWERUP, 4560, 2160, 1.15f, 0.65f);
    }
  } else if (map == MAP_HARVEST) {
    if (wave == 1) {
      spawn_squad(3920, 3120, 6, 1, 3560, 3300);
      spawn_squad(4180, 3440, 5, 1, 3680, 3360);
      spawn_vehicle(0, 4240, 3260, PI);
      game_toast_id(STR_TOAST_OP1_W1, 3.6f);
    } else if (wave == 2) {
      spawn_squad(4460, 2980, 6, 1, 3780, 3220);
      spawn_vehicle(1, 4680, 3140, PI);
      spawn_vehicle(0, 4560, 3580, 2.7f);
      spawn_emech(CHASSIS_E_SCOUT, 4620, 3320, 0);
      game_toast_id(STR_TOAST_OP1_W2, 3.6f);
    } else {
      spawn_squad(4720, 3180, 6, 1, 3820, 3300);
      spawn_emech(CHASSIS_E_SCOUT, 4780, 3040, 0);
      spawn_emech(CHASSIS_E_SNIPER, 4860, 3420, 0);
      spawn_emech(CHASSIS_E_BRUISER, 4820, 3220, 0);
      game_toast_id(STR_TOAST_OP1_W3, 4.0f);
    }
  } else if (map == MAP_CROSSING) {
    if (wave == 1) {
      spawn_squad(4096, 2520, 6, 1, 4096, 2960);
      spawn_squad(3280, 2180, 6, 1, 3520, 2400);
      spawn_squad(4920, 2180, 6, 1, 4680, 2400);
      spawn_vehicle(0, 4096, 2320, 1.57f);
      spawn_vehicle(1, 3420, 2160, 0.2f);
      spawn_vehicle(1, 4780, 2160, 2.9f);
      game_toast_id(STR_TOAST_OP2_W1, 4.2f);
    } else {
      spawn_squad(4096, 1380, 6, 1, 4096, 2160);
      spawn_emech(CHASSIS_E_SCOUT, 3300, 1380, 0);
      spawn_emech(CHASSIS_E_SNIPER, 4096, 1220, 0);
      spawn_emech(CHASSIS_E_BRUISER, 4880, 1380, 0);
      game_toast_id(STR_TOAST_OP2_W2, 4.0f);
    }
  } else if (map == MAP_SKYLINE) {
    if (wave == 1) {
      spawn_squad(3260, 2240, 6, 1, 3680, 2680);
      spawn_squad(4960, 2240, 6, 1, 4520, 2680);
      spawn_squad(4960, 3860, 5, 1, 4520, 3480);
      spawn_vehicle(0, 3160, 2200, 0.0f);
      spawn_vehicle(1, 5032, 3940, PI);
      spawn_emech(CHASSIS_E_SCOUT, 2860, 2200, 0);
      spawn_emech(CHASSIS_E_BRUISER, 5340, 2200, 0);
      game_toast_id(STR_TOAST_OP3_W1, 4.2f);
    } else {
      spawn_squad(4096, 2140, 6, 1, 4096, 2880);
      spawn_emech(CHASSIS_E_SCOUT, 3160, 3072, 0);
      spawn_emech(CHASSIS_E_BOSS, 5032, 2200, 1);
      game_toast_id(STR_TOAST_OP3_W2, 5.0f);
      play_sfx_3d(SFX_POWERUP, 5032, 2200, 1.15f, 0.65f);
    }
  } else if (map == MAP_OASIS) {
    if (wave == 1) {
      spawn_squad(4096, 2420, 6, 1, 4096, 3072);
      spawn_squad(2840, 2200, 6, 1, 3400, 2680);
      spawn_squad(5360, 2200, 6, 1, 4840, 2680);
      spawn_vehicle(0, 4096, 2280, 1.57f);
      spawn_vehicle(1, 5160, 3072, PI);
      spawn_emech(CHASSIS_E_SNIPER, 3080, 1960, 0);
      spawn_emech(CHASSIS_E_SCOUT, 5280, 3840, 0);
      game_toast_id(STR_TOAST_OP4_W1, 4.2f);
    } else {
      spawn_squad(4096, 2040, 6, 1, 4096, 2920);
      spawn_emech(CHASSIS_E_SNIPER, 3360, 3072, 0);
      spawn_emech(CHASSIS_BOSS_PHARAOH, 4960, 3072, 2);
      game_toast_id(STR_TOAST_OP4_W2, 5.0f);
      play_sfx_3d(SFX_POWERUP, 4960, 3072, 1.15f, 0.60f);
    }
  } else { // MAP_FOUNDRY
    if (wave == 1) {
      spawn_squad(4096, 2640, 6, 1, 4096, 3240);
      spawn_squad(2720, 2560, 6, 1, 3080, 3120);
      spawn_squad(5472, 2560, 6, 1, 5120, 3120);
      spawn_vehicle(1, 4096, 1920, 1.57f);
      spawn_vehicle(1, 2720, 1920, 0.4f);
      spawn_emech(CHASSIS_E_BRUISER, 3300, 1920, 0);
      spawn_emech(CHASSIS_E_BRUISER, 4900, 1920, 0);
      game_toast_id(STR_TOAST_OP5_W1, 4.2f);
    } else {
      spawn_squad(4096, 1800, 6, 1, 4096, 2800);
      spawn_emech(CHASSIS_E_SNIPER, 2720, 1920, 0);
      spawn_emech(CHASSIS_BOSS_VULCAN, 4096, 1920, 3);
      game_toast_id(STR_TOAST_OP5_W2, 5.2f);
      play_sfx_3d(SFX_POWERUP, 4096, 1920, 1.2f, 0.55f);
    }
  }
}

static void game_start_mission(int mission, ChassisType ch, TimeOfDay todOverride, int useOverride) {
  g_game.mission = mission;
  MapId map = map_for_mission(mission);
  g_game.sandboxMode = 0;
  g_game.state = GS_PLAYING;
  g_game.wave = 1;
  g_game.maxWaves = (map == MAP_HARVEST) ? 3 : 2;
  g_game.missionT = 0.0f;
  g_game.waveDelay = 0.0f;
  g_game.score = 0; g_game.killsInf = 0; g_game.killsVeh = 0; g_game.killsMech = 0;
  g_game.bldgsCollapsed = 0; g_game.rpgsIntercepted = 0;
  g_game.slowMoTimer = 0.0f;

  TimeOfDay defaultTod = (map == MAP_GRAND || map == MAP_HARVEST || map == MAP_OASIS) ? TOD_DAY
                       : ((map == MAP_CROSSING || map == MAP_FOUNDRY) ? TOD_DUSK : TOD_NIGHT);
  WeatherType defaultWth = (map == MAP_CROSSING) ? WTH_RAIN
                         : (map == MAP_SKYLINE)  ? WTH_STORM
                         : (map == MAP_FOUNDRY)  ? WTH_SNOW : WTH_CLEAR;
  TimeOfDay tod = useOverride ? todOverride : defaultTod;
  curMap = map;
  core_set_tod(tod);
  core_set_weather(defaultWth);
  mats_update_tod();
  synth_set_bgm_theme(map == MAP_GRAND ? BGM_EASTERN : (BgmTheme)map);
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

  if (map == MAP_GRAND)         { g_pl.x = 3540.0f; g_pl.y = 3455.0f; g_pl.yaw = -0.35f; }
  else if (map == MAP_HARVEST)  { g_pl.x = 3440.0f; g_pl.y = 3320.0f; g_pl.yaw = -0.35f; }
  else if (map == MAP_CROSSING) { g_pl.x = 4096.0f; g_pl.y = 3840.0f; g_pl.yaw = -1.57f; }
  else if (map == MAP_SKYLINE)  { g_pl.x = 4096.0f; g_pl.y = 3480.0f; g_pl.yaw = -1.57f; }
  else if (map == MAP_OASIS)    { g_pl.x = 4096.0f; g_pl.y = 3920.0f; g_pl.yaw = -1.57f; }
  else                          { g_pl.x = 4096.0f; g_pl.y = 3800.0f; g_pl.yaw = -1.57f; }

  g_game.camFX = g_pl.x; g_game.camFY = g_pl.y; g_game.camVX = 0; g_game.camVY = 0;
  camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
  camXi = (int)camX; camYi = (int)camY;
  stamp_flat(g_pl.x, g_pl.y, 18.0f, 0.9f, 0, 0);

  for (int i = 0; i < 20; i++) { simT += DT; nsrc = npush = nlights = 0; field_update(simT); }

  spawn_mission_wave(mission, 1);
  synth_play(SFX_POWERUP, 0.65f, 0.0f, 1.0f);
}

static void game_init_title(void) {
  g_game.state = GS_TITLE;
  g_game.titleSel = 0;
  g_game.showRadar = 1;
  g_game.hideHud = 0;
  g_game.autoPilot = 0;
  curMap = MAP_GRAND;
  core_set_tod(TOD_DAY);
  core_set_weather(WTH_CLEAR);
  mats_update_tod();
  synth_set_bgm_theme(BGM_EASTERN);
  world_clear_grids();
  fx_clear_all();
  memset(soldiers, 0, sizeof soldiers);
  memset(vehicles, 0, sizeof vehicles);
  memset(emechs, 0, sizeof emechs);
  memset(pickups, 0, sizeof pickups);
  populate_map_environment(MAP_GRAND);
  memset(&g_pl, 0, sizeof g_pl);
  player_set_chassis(CHASSIS_VANGUARD);
  g_pl.hp = g_pl.maxHp;
  g_pl.x = 3540.0f; g_pl.y = 3455.0f; g_pl.yaw = -0.35f;
  g_game.camFX = 3580.0f; g_game.camFY = 3485.0f;
  camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
  camXi = (int)camX; camYi = (int)camY;
  stamp_flat(g_pl.x, g_pl.y, 18.0f, 0.9f, 0, 0);
  for (int i = 0; i < 24; i++) { simT += DT; nsrc = npush = nlights = 0; field_update(simT); }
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
  if (g_pl.transformK > 0.5f && CHASSIS_SPECS[g_pl.ch].altForm == 1) dmg *= 0.55f; // Siege Tank mode -45% armor bonus!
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
    float cyc = fmodf(simT, 12.0f);
    if ((cyc > 4.0f && cyc < 4.04f && !g_pl.altMode) || (cyc > 9.5f && cyc < 9.54f && g_pl.altMode)) in.transformPress = 1;
    if (cyc > 2.0f && cyc < 5.2f && g_pl.energy > 28.0f && !g_pl.altMode) in.jumpHold = 1;
    for (int i = 0; i < MAXRK; i++) if (rockets[i].alive && !rockets[i].fromPlayer && hypotf(rockets[i].p.x - g_pl.x, rockets[i].p.y - g_pl.y) < 160.0f) in.pdPress = 1;
  }
  return in;
}

// ---- Dynamic Weather (Rain/Snow/Thunderstorm Lightning + Audio) & Living Humans/Traffic Simulation!
static void update_weather_and_living_world(int combatNear) {
  // 1) Dynamic Weather Wind, Lightning Flash & Delayed Rolling Thunderclap!
  if (curWeather == WTH_CLEAR) {
    windAmp = lerpf(windAmp, 1.0f, DT * 2.0f);
    stormFlashK = 0.0f;
    synth_set_weather(0.0f, 0.0f);
  } else if (curWeather == WTH_RAIN) {
    windAmp = lerpf(windAmp, 1.38f, DT * 2.0f);
    stormFlashK = 0.0f;
    synth_set_weather(0.82f, 0.0f);
  } else if (curWeather == WTH_SNOW) {
    windAmp = lerpf(windAmp, 1.28f, DT * 2.0f);
    stormFlashK = 0.0f;
    synth_set_weather(0.0f, 0.78f);
  } else { // WTH_STORM
    windAmp = lerpf(windAmp, 2.05f + 0.45f * sinf(simT * 1.3f), DT * 2.5f);
    synth_set_weather(1.25f, 0.25f);
    stormFlashK = maxf(0.0f, stormFlashK - DT * 2.9f);
    lightningTimer -= DT;
    if (lightningTimer <= 0.0f) {
      lightningTimer = 2.6f + frand() * 3.8f;
      stormFlashK = 0.95f;
      lightningSX = 40.0f + frand() * (W - 140.0f);
      lightningSY = 68.0f + frand() * (H - 110.0f);
      lightningSeed = hash32(lightningSeed + frameN * 131u + 17u);
      thunderDelay = 0.18f + frand() * 0.48f;
      float lwx, lwy; screen_to_world(lightningSX, lightningSY, 24.0f, &lwx, &lwy);
      add_flash(v3(lwx, lwy, 32.0f), 1.8f, 2.2f, 3.4f, 240.0f, 0.22f);
    }
    if (thunderDelay >= 0.0f) {
      thunderDelay -= DT;
      if (thunderDelay < 0.0f) {
        float pan = clampf((lightningSX / (float)W) * 2.0f - 1.0f, -0.85f, 0.85f);
        synth_play(SFX_THUNDER, 0.95f, pan, 0.85f + frand() * 0.30f);
        shakeAmp = maxf(shakeAmp, 2.6f);
      }
    }
  }

  // 2) Gentle village cottage hearth chimney smoke!
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (b->active && b->style == BSTYLE_COTTAGE && b->state == BSTATE_INTACT && ((frameN + i * 11) % 24 == 0)) {
      fx_smoke(v3(b->x + 7.0f, b->y - 2.0f, b->h + 2.0f),
               v3(WDX * 14.0f, WDY * 14.0f, 16.0f), 1.8f, 2.6f, 0xd8dce2);
    }
  }

  // 3) Living Civilians: Stroll around School/City/Village, raise umbrellas in rain, flee combat!
  for (int i = 0; i < MAX_CIV; i++) {
    Civilian *c = &civilians[i];
    if (!c->active) continue;
    float dPl = hypotf(c->x - g_pl.x, c->y - g_pl.y);
    int scared = (combatNear && (dPl < 130.0f || shakeAmp > 2.2f));
    if (scared) {
      c->panic = 1;
      float dx = c->x - g_pl.x, dy = c->y - g_pl.y, dl = hypotf(dx, dy) + 1.0f;
      c->tgtX = clampf(c->x + (dx / dl) * 180.0f, 90.0f, WX - 90.0f);
      c->tgtY = clampf(c->y + (dy / dl) * 180.0f, 90.0f, WYD - 90.0f);
    } else if (dPl > 260.0f) {
      c->panic = 0;
    }
    float dx = c->tgtX - c->x, dy = c->tgtY - c->y, dist = hypotf(dx, dy);
    if (dist < 10.0f) {
      c->waitT += DT;
      if (c->waitT > (c->panic ? 0.2f : 1.4f + frand() * 2.0f)) {
        c->waitT = 0.0f;
        c->tgtX = clampf(c->homeX + frands() * 140.0f, 90.0f, WX - 90.0f);
        c->tgtY = clampf(c->homeY + frands() * 140.0f, 90.0f, WYD - 90.0f);
      }
    } else {
      float spd = c->speed * (c->panic ? 2.15f : ((curWeather == WTH_RAIN || curWeather == WTH_STORM) ? 1.35f : 1.0f));
      float wantYaw = atan2f(dy, dx);
      c->yaw = wrap_angle(c->yaw + wrap_angle(wantYaw - c->yaw) * minf(1.0f, 7.0f * DT));
      c->x = clampf(c->x + cosf(c->yaw) * spd * DT, 60.0f, WX - 60.0f);
      c->y = clampf(c->y + sinf(c->yaw) * spd * DT, 60.0f, WYD - 60.0f);
      bldg_collide_circle(&c->x, &c->y, 5.5f);
      c->anim += spd * DT * 0.42f;
    }
  }

  // 4) Two-Way Road-Following Civilian Traffic (School Buses, Taxis, Sedans, Trucks, Pickups!)
  for (int i = 0; i < MAX_TRAFFIC; i++) {
    TrafficVeh *v = &traffic[i];
    if (!v->active || v->burnt) continue;
    v->flash = maxf(0.0f, v->flash - DT * 6.0f);
    v->hornCD = maxf(0.0f, v->hornCD - DT);
    // Check if player mech or another vehicle ahead blocks the lane
    float blocked = 0.0f;
    float fx = cosf(v->yaw), fy = sinf(v->yaw);
    float dpx = g_pl.x - v->x, dpy = g_pl.y - v->y;
    float projPl = dpx * fx + dpy * fy, perpPl = fabsf(-dpx * fy + dpy * fx);
    if (g_pl.alt < 16.0f && projPl > 6.0f && projPl < 56.0f && perpPl < 22.0f) {
      blocked = 1.0f;
      if (v->hornCD <= 0.0f && g_game.state == GS_PLAYING) {
        play_sfx_3d(SFX_HORN, v->x, v->y, 0.42f, (v->kind == TVEH_BUS || v->kind == TVEH_TRUCK) ? 0.72f : 1.05f);
        v->hornCD = 3.5f + frand() * 2.5f;
      }
    }
    for (int j = 0; j < MAX_TRAFFIC && !blocked; j++) if (j != i && traffic[j].active) {
      float ox = traffic[j].x - v->x, oy = traffic[j].y - v->y;
      float pr = ox * fx + oy * fy, pp = fabsf(-ox * fy + oy * fx);
      if (pr > 4.0f && pr < 46.0f && pp < 16.0f) blocked = 1.0f;
    }
    float tgtSpd = blocked ? 0.0f : v->maxSpeed;
    v->speed += (tgtSpd - v->speed) * minf(1.0f, 5.5f * DT);
    if (v->axis == 0) {
      v->x += v->dir * v->speed * DT;
      if (v->dir > 0 && v->x > v->maxP) v->x = v->minP;
      if (v->dir < 0 && v->x < v->minP) v->x = v->maxP;
    } else {
      v->y += v->dir * v->speed * DT;
      if (v->dir > 0 && v->y > v->maxP) v->y = v->minP;
      if (v->dir < 0 && v->y < v->minP) v->y = v->maxP;
    }
    // Volumetric warm headlights ahead of moving vehicles at Dusk / Night / Rain / Storm!
    if (nightFactor > 0.25f) {
      add_light(v3(v->x + fx * 34.0f, v->y + fy * 34.0f, 9.0f),
                1.05f * nightFactor, 0.90f * nightFactor, 0.55f * nightFactor, 68.0f);
    }
    // Subtle wet tire spray in rain/storm
    if (wetFactor > 0.4f && v->speed > 20.0f && ((frameN + i * 3) % 10 == 0)) {
      fx_water_spray(v->x - fx * 12.0f, v->y - fy * 12.0f, 1.5f, -fx * 18.0f, -fy * 18.0f, 1, 18.0f);
    }
  }
}

// ---------------------------------------------------------------- Main Simulation Step
static void game_step(PlayerInput in) {
  simT += DT; frameN++; nsrc = npush = nlights = 0;
  if (g_game.toastTimer > 0.0f) g_game.toastTimer = maxf(0.0f, g_game.toastTimer - DT);
  if (g_game.slowMoTimer > 0.0f) g_game.slowMoTimer = maxf(0.0f, g_game.slowMoTimer - DT);

  if (g_game.state == GS_TITLE) {
    g_pl.yaw = -0.35f + 0.14f * sinf(simT * 0.45f);
    float demoXform = sstep(0.35f, 0.75f, 0.5f + 0.5f * sinf(simT * 0.55f - 1.2f));
    mech_compute_pose(&g_pl.pose, g_pl.ch, g_pl.x, g_pl.y, demoXform * 14.0f, g_pl.yaw,
                      0.18f * sinf(simT * 0.7f), 0, 0, 0.12f, demoXform * 0.5f, 0, 0, 0.25f + 0.65f * demoXform, 0, demoXform, 0, v3(0, 0, 0));
    mech_xf(&g_pl.pose, g_pl.ch, &g_pl.mx);
    for (int s = 0; s < 2; s++) add_pusher(g_pl.mx.sole[s].x, g_pl.mx.sole[s].y, 10, 0.9f);
    update_weather_and_living_world(0);
    int dummy = 0; V3 hp, hv; props_update_sim(simT, &dummy, &hp, &hv);
    fx_update_particles(simT);
    g_game.camFX = 3580.0f + 92.0f * sinf(simT * 0.16f);
    g_game.camFY = 3485.0f + 54.0f * cosf(simT * 0.13f);
    camX = floorf(g_game.camFX - W * 0.5f); camY = floorf(g_game.camFY * SY - H * 0.5f);
    camXi = (int)camX; camYi = (int)camY;
    field_update(simT);
    synth_set_bgm_theme(BGM_EASTERN);
    synth_set_env(0.0f, 0.85f, 0.25f, 0.0f, 0.18f);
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
    if (in.transformPress) player_toggle_transform();
    float wantTK = g_pl.altMode ? 1.0f : 0.0f;
    g_pl.transformK += clampf(wantTK - g_pl.transformK, -2.5f * DT, 2.5f * DT);
    int isJetMode  = (g_pl.transformK > 0.45f && CHASSIS_SPECS[g_pl.ch].altForm == 0);
    int isTankMode = (g_pl.transformK > 0.45f && CHASSIS_SPECS[g_pl.ch].altForm == 1);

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

    int boosting = (in.jumpHold && g_pl.energy > 3.0f && !isTankMode);
    if (boosting) {
      float cost = (g_pl.ch == CHASSIS_KESTREL || isJetMode) ? 16.0f : 27.0f;
      g_pl.energy = maxf(0.0f, g_pl.energy - cost * DT);
      float targetAlt = (g_pl.ch == CHASSIS_KESTREL || isJetMode) ? 88.0f : 68.0f;
      g_pl.vz += ((targetAlt - g_pl.alt) * 10.0f - g_pl.vz * 4.5f) * DT;
      if (!g_pl.wasAir && g_pl.alt < 3.0f) {
        add_shock(g_pl.x, g_pl.y, 120.0f, 12.0f, 140.0f, 0.55f);
        play_sfx_3d(SFX_DASH, g_pl.x, g_pl.y, 0.8f, 0.72f);
      }
    } else if (isJetMode) {
      // Jet Fighter Mode cruises smoothly at low altitude WITHOUT draining jump fuel!
      float cruiseAlt = 24.0f + 2.5f * sinf(simT * 4.0f);
      g_pl.vz += ((cruiseAlt - g_pl.alt) * 12.0f - g_pl.vz * 5.0f) * DT;
      g_pl.energy = minf(g_pl.maxEnergy, g_pl.energy + 18.0f * DT);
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

    float formMult = isJetMode ? 2.05f : (isTankMode ? 0.78f : 1.0f);
    float airMult = (g_pl.alt > 2.0f && !isJetMode) ? 1.35f : 1.0f;
    float tvx = mx * baseSpeed * airMult * formMult, tvy = my * baseSpeed * airMult * formMult;
    if (g_pl.dashTimer > 0.0f) { tvx = g_pl.dashDX * baseSpeed * 2.75f; tvy = g_pl.dashDY * baseSpeed * 2.75f; }
    float accel = (g_pl.alt > 2.0f || isJetMode) ? 6.5f : 11.0f;
    g_pl.vx += (tvx - g_pl.vx) * minf(1.0f, accel * DT);
    g_pl.vy += (tvy - g_pl.vy) * minf(1.0f, accel * DT);
    g_pl.x = clampf(g_pl.x + g_pl.vx * DT, 56.0f, WX - 56.0f);
    g_pl.y = clampf(g_pl.y + g_pl.vy * DT, 56.0f, WYD - 56.0f);
    if (g_pl.alt < 34.0f) bldg_collide_circle(&g_pl.x, &g_pl.y, 11.0f);

    float spd = hypotf(g_pl.vx, g_pl.vy);
    float aimYaw = atan2f(g_pl.aimWorld.y - g_pl.y, g_pl.aimWorld.x - g_pl.x);
    float wantLegYaw = spd > 18.0f ? atan2f(g_pl.vy, g_pl.vx) : aimYaw;
    g_pl.yaw = wrap_angle(g_pl.yaw + wrap_angle(wantLegYaw - g_pl.yaw) * minf(1.0f, 6.2f * DT));
    float relTorso = wrap_angle(aimYaw - g_pl.yaw);
    g_pl.torsoYaw += (clampf(relTorso, -1.35f, 1.35f) - g_pl.torsoYaw) * minf(1.0f, 12.0f * DT);
    if (fabsf(relTorso) > 1.25f) g_pl.yaw = wrap_angle(g_pl.yaw + wrap_angle(aimYaw - g_pl.yaw) * minf(1.0f, 5.0f * DT));

    g_pl.crouchK = maxf(0.0f, g_pl.crouchK - DT * 2.2f);
    g_pl.airK = sstep(2.0f, 26.0f, g_pl.alt);
    if (g_pl.alt < 2.0f && spd > 12.0f && !isTankMode && !isJetMode) {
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
                      g_pl.wingK, g_pl.recoil, g_pl.transformK, 1, g_pl.aimWorld);
    mech_xf(&g_pl.pose, g_pl.ch, &g_pl.mx);

    float baseThr = boosting ? 1.0f : (g_pl.dashTimer > 0.0f ? 1.15f : (isJetMode ? (0.68f + 0.35f * clampf(spd / 160.0f, 0.0f, 1.0f)) : (g_pl.alt > 4.0f ? 0.35f : 0.0f)));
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

    if (in.firePrimary && g_pl.fireCD <= 0.0f && !g_pl.overheated) {
      player_fire_primary();
      if (isTankMode) g_pl.fireCD *= 0.69f; // Siege Tank mode +45% fire rate!
      else if (isJetMode) g_pl.fireCD *= 0.82f; // Jet Fighter rapid strafe!
    }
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
                      0.0f, 0.0f, 0.0f, 0.0f, e->isBoss ? 0.65f : 0.2f, e->recoil, 0.0f, 1, g_pl.mx.chest);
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
    } else if (curMap == MAP_HARVEST) {
      if (liveEnemies == 0) {
        g_game.waveDelay += DT;
        if (g_game.waveDelay > 2.2f) {
          g_game.waveDelay = 0;
          if (g_game.wave < g_game.maxWaves) { g_game.wave++; spawn_mission_wave(g_game.mission, g_game.wave); }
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

  // ---- Weather, Living Civilians/Traffic, Camera & Dynamic National / Boss BGM Theme!
  update_weather_and_living_world(liveEnemies > 0 || g_pl.fireCD > 0.0f);
  int hatBlew = 0; V3 hatP, hatV;
  props_update_sim(simT, &hatBlew, &hatP, &hatV);
  if (hatBlew) { Part *q = spawn_part(P_HAT, hatP, hatV, 6.0f, 3.0f); pcol(q, 0xd9b45a); }
  fx_update_particles(simT);

  // Offset camera center left by half of Red Alert Right Sidebar so mech stays centered in the visible battlefield!
  float sbOff = (g_game.hideHud || !g_game.showRadar) ? 0.0f : ((W < 560 ? 92.0f : 104.0f) * 0.5f);
  float lookX = clampf((g_pl.aimWorld.x - g_pl.x) * 0.22f, -88.0f, 88.0f);
  float lookY = clampf((g_pl.aimWorld.y - g_pl.y) * 0.22f, -70.0f, 70.0f);
  float tx = clampf(g_pl.x + lookX + sbOff, W * 0.5f + 12.0f, WX - W * 0.5f - 12.0f);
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

  BgmTheme baseBgm = (curMap == MAP_GRAND) ? BGM_EASTERN : (BgmTheme)curMap;
  synth_set_bgm_theme(bossActive ? BGM_BOSS : baseBgm);
  float urbanMix = (curMap == MAP_SKYLINE || curMap == MAP_GRAND) ? 0.65f : (curMap == MAP_FOUNDRY ? 0.55f : (curMap == MAP_CROSSING ? (g_pl.y < 2900.0f ? 0.60f : 0.15f) : 0.0f));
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
  for (int i = 0; i < MAX_CIV; i++) civ_draw(&civilians[i], 1);
  for (int i = 0; i < MAX_TRAFFIC; i++) traffic_draw(&traffic[i], 1);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive || vehicles[i].burnt) {
    const Vehicle *v = &vehicles[i];
    mscale = 0.50f;
    if (v->kind) {
      draw_model(v->burnt ? V_tank_wreck : V_tank_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 1);
      if (!v->burnt) draw_model(V_tank_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 7.0f)), O_VEHICLE, 1);
    } else {
      draw_model(v->burnt ? V_apc_wreck : V_apc_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 1);
      if (!v->burnt) draw_model(V_apc_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 8.0f)), O_VEHICLE, 1);
    }
    mscale = 1.0f;
  }
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) mech_draw(&emechs[i].mx, emechs[i].ch, 1);
  if (g_pl.hp > 0.0f) mech_draw(&g_pl.mx, g_pl.ch, 1);

  draw_ground(simT);
  draw_fields(simT);

  buildings_draw_all(0, simT);
  props_draw_all(0, simT);
  for (int i = 0; i < MAX_SOL; i++) sol_draw(&soldiers[i], 0);
  for (int i = 0; i < MAX_CIV; i++) civ_draw(&civilians[i], 0);
  for (int i = 0; i < MAX_TRAFFIC; i++) traffic_draw(&traffic[i], 0);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive || vehicles[i].burnt) {
    const Vehicle *v = &vehicles[i];
    cloudNow = cloud_shade(v->x, v->y, simT); flashAmt = v->flash; mscale = 0.50f;
    if (v->kind) {
      draw_model(v->burnt ? V_tank_wreck : V_tank_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 0);
      if (!v->burnt) draw_model(V_tank_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 7.0f)), O_VEHICLE, 0);
    } else {
      draw_model(v->burnt ? V_apc_wreck : V_apc_hull, xf(rotZ(v->yaw), v3(v->x, v->y, 0)), O_VEHICLE, 0);
      if (!v->burnt) draw_model(V_apc_turret, xf(rotZ(v->turYaw), v3(v->x, v->y, 8.0f)), O_VEHICLE, 0);
    }
    mscale = 1.0f; flashAmt = 0.0f;
  }
  for (int i = 0; i < MAX_PICKUP; i++) if (pickups[i].alive) {
    static float pc[3] = {0.2f, 1.8f, 0.7f};
    draw_puff(v3(pickups[i].x, pickups[i].y, pickups[i].z), 3.4f, pc, 1.0f, 1.8f, 0.0f);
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
      draw_plume(g_pl.mx.noz[i], g_pl.mx.nozDir[i], g_pl.thr[i], ms * (i >= 6 ? 0.85f : i >= 4 ? 0.95f : 1.25f), simT, i, warmPlume);
  }
  cloudNow = 1.0f;
  fx_draw_all();
  fx_draw_weather(simT);
  post_finish();
}

#endif // GAME_GAME_H
