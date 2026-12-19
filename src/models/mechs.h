// Articulated 18-part CSG voxel mechs: 3 playable player chassis + 3 enemy chassis (including Boss Colossus).
// Full IK walking, hover/boost flight, recoil, and independent mouse-tracked upper body & gun arm.
#ifndef MODELS_MECHS_H
#define MODELS_MECHS_H

#include "materials.h"

#define BX(m, x0, x1, y0, y1, z0, z1, mt) mbox(m, x0, x1, y0, y1, z0, z1, mt, 0)
#define PT(m, x0, x1, y0, y1, z0, z1, mt) mbox(m, x0, x1, y0, y1, z0, z1, mt, 1)
#define CV(m, x0, x1, y0, y1, z0, z1)     mbox(m, x0, x1, y0, y1, z0, z1, 0, 2)

static void bxs(Model *m, int s, float x0, float x1, float ya, float yb, float z0, float z1, int mt, int mode) {
  if (s > 0) mbox(m, x0, x1, ya, yb, z0, z1, mt, mode);
  else       mbox(m, x0, x1, -yb, -ya, z0, z1, mt, mode);
}

typedef enum {
  // 6 Playable National Mechs
  CHASSIS_VANGUARD = 0, // Eastern Commonwealth: Balanced blue/white autocannon + homing missiles
  CHASSIS_ANVIL    = 1, // Nordic Iron Empire: Heavy olive siege railgun + mortar
  CHASSIS_KESTREL  = 2, // Neo-Pacific Metroplex: Fast crimson aerial pulse + micro-swarm
  CHASSIS_SOLARIS  = 3, // Sunsea Coalition: Slender desert thermal plasma sniper + cluster
  CHASSIS_PALADIN  = 4, // Europa Aegis Union: Ivory/Royal shield fortress + flak scattergun
  CHASSIS_KILN     = 5, // Red Foundry Republic: Brutalist rust-red artillery + rocket barrage
  // Enemy Mechs & 3 Distinct National Bosses
  CHASSIS_E_SCOUT  = 6,
  CHASSIS_E_BRUISER= 7,
  CHASSIS_E_SNIPER = 8,
  CHASSIS_E_BOSS   = 9,  // COLOSSUS-OMEGA (Nordic/Metroplex Boss)
  CHASSIS_BOSS_PHARAOH = 10, // PHARAOH-TITAN (Sunsea Desert Boss)
  CHASSIS_BOSS_VULCAN  = 11, // TSAR-VULCAN (Red Foundry Winter Boss)
  CHASSIS_COUNT    = 12
} ChassisType;

typedef struct {
  int cArmor, cArmorL, cWhite, cAccent, cTrim, cVisor, cFrame, cGun;
  float bulkX, bulkY;
  int weaponStyle;  // 0 = twin autocannon, 1 = railgun, 2 = ultra-long plasma lance, 3 = wide flak scatter, 4 = heavy twin howitzer
  int dualPod;      // 1 = missile pods on both shoulders
  int forwardWings; // 1 = swept aero wings, 2 = towering artillery racks / furnace vents
  int bigShield;    // 1 = oversized Europa Aegis fortress shield
  int altForm;      // 0 = Jet Fighter transformation, 1 = Siege Tank transformation
  float scale;
} ChassisSpec;

// Panoramic Red Alert RTS miniature tactical scale (~0.56x-0.65x hero mechs, ~0.88x-0.92x bosses!)
static const ChassisSpec CHASSIS_SPECS[CHASSIS_COUNT] = {
  // 0: VANGUARD-07 (Eastern Commonwealth) -> Transforms into JET FIGHTER
  {M_ARMOR, M_ARMORL, M_WHITE, M_RED, M_GOLD, M_CYAN, M_FRAME, M_GUN, 1.00f, 1.00f, 0, 0, 0, 0, 0, 0.56f},
  // 1: ANVIL-IV (Nordic Iron Empire) -> Transforms into SIEGE TANK
  {M_OLIVE, M_OLIVED, M_STEEL, M_HAZARD, M_GOLD, M_AMBER, M_FRAME, M_GUN, 1.22f, 1.22f, 1, 1, 0, 0, 1, 0.64f},
  // 2: KESTREL-IX (Neo-Pacific Metroplex) -> Transforms into SUPERSONIC JET
  {M_CRIMSON, M_GRAPHITE, M_WHITE, M_STEEL, M_GOLD, M_CYAN, M_FRAME, M_GUN, 0.88f, 0.90f, 0, 0, 1, 0, 0, 0.52f},
  // 3: SOLARIS-V (Sunsea Coalition Sniper) -> Transforms into SOLAR JET
  {M_SAND_ARMOR, M_COBALT, M_WHITE, M_COPPER, M_GOLD, M_PLASMA, M_DARK, M_GUN, 0.82f, 0.84f, 2, 0, 1, 0, 0, 0.58f},
  // 4: PALADIN-XII (Europa Aegis Union Heavy Shield) -> Transforms into FORTRESS TANK
  {M_ROYAL, M_IVORY, M_WHITE, M_GOLD, M_GOLD, M_EMERALD, M_FRAME, M_GUN, 1.16f, 1.18f, 3, 0, 0, 1, 1, 0.63f},
  // 5: KILN-VIII (Red Foundry Republic Artillery) -> Transforms into ARTILLERY TANK
  {M_RUST_RED, M_CHARCOAL, M_STEEL, M_BRASS, M_FURNACE, M_FURNACE, M_DARK, M_GUN, 1.26f, 1.24f, 4, 1, 2, 0, 1, 0.65f},
  // 6: Enemy Scout
  {M_E_ARMOR, M_E_DARK, M_STEEL, M_E_STRIPE, M_E_STRIPE, M_E_VISOR, M_DARK, M_GUN, 0.86f, 0.86f, 0, 0, 0, 0, 0, 0.48f},
  // 7: Enemy Bruiser
  {M_E_ARMOR, M_E_DARK, M_E_STRIPE, M_RED, M_GOLD, M_E_VISOR, M_FRAME, M_GUN, 1.15f, 1.15f, 1, 0, 0, 0, 1, 0.58f},
  // 8: Enemy Sniper
  {M_GRAPHITE, M_E_DARK, M_STEEL, M_E_VISOR, M_COPPER, M_E_VISOR, M_DARK, M_GUN, 0.82f, 0.82f, 2, 0, 0, 0, 0, 0.50f},
  // 9: Boss COLOSSUS-OMEGA
  {M_BOSS_ARMOR, M_E_ARMOR, M_STEEL, M_RED, M_GOLD, M_BOSS_CORE, M_DARK, M_GUN, 1.28f, 1.26f, 1, 1, 1, 0, 1, 0.88f},
  // 10: Boss PHARAOH-TITAN (Sunsea Desert Boss)
  {M_COBALT, M_GOLD, M_SAND_ARMOR, M_COPPER, M_GOLD, M_PLASMA, M_DARK, M_GUN, 1.24f, 1.22f, 2, 1, 1, 1, 0, 0.86f},
  // 11: Boss TSAR-VULCAN (Red Foundry Ultimate Boss)
  {M_CHARCOAL, M_RUST_RED, M_BRASS, M_FURNACE, M_GOLD, M_FURNACE, M_DARK, M_GUN, 1.34f, 1.32f, 4, 1, 2, 0, 1, 0.92f}
};

typedef struct {
  Model *foot, *shin, *thigh, *pelvis, *torso, *head;
  Model *pauld[2], *uarm, *farm[2], *pack, *wing[2];
} MechModels;

static MechModels g_mechs[CHASSIS_COUNT];

static Model *build_m_foot(const ChassisSpec *S) {
  Model *m = mnew(-13, 19, -10, 10, -9, 6);
  BX(m, -9, 14, -6.5f * S->bulkY, 6.5f * S->bulkY, -7, -2, S->cArmor);
  BX(m, -10.5f, -5, -5.5f, 5.5f, -7, 0, S->cFrame);
  BX(m, 4, 15.5f, -7 * S->bulkY, 7 * S->bulkY, -7, -2.5f, S->cArmorL);
  mplane(m, 4, 17, -9, 9, -7, 0, v3(9, 0, -2.5f), vnorm(v3(0.55f, 0, 1)), 0, 2);
  BX(m, -5, 6, -4.5f, 4.5f, -3, 3, S->cFrame);
  BX(m, -3.5f, 4.5f, -6, 6, -2, 1.5f, S->cArmor);
  PT(m, 4, 6, -8, 8, -6.5f, -2, S->cAccent);
  BX(m, -9.5f, 14.5f, -6.5f, 6.5f, -8, -7, M_DARK);
  PT(m, -11, -9, -3, 3, -5, -2, M_NOZ);
  mfinish(m); return m;
}
static Model *build_m_shin(const ChassisSpec *S) {
  Model *m = mnew(-16, 15, -11, 11, -39, 9);
  float by = S->bulkY;
  BX(m, -5.5f, 6.5f, -6 * by, 6 * by, -34, -3, S->cArmor);
  BX(m, -7.5f, 8.5f, -7.5f * by, 7.5f * by, -34, -19, S->cArmor);
  mplane(m, -9, 10, -10, 10, -24, -14, v3(0, 7.2f * by, -19), vnorm(v3(0, 1, 0.9f)), 0, 2);
  mplane(m, -9, 10, -10, 10, -24, -14, v3(0, -7.2f * by, -19), vnorm(v3(0, -1, 0.9f)), 0, 2);
  BX(m, 6, 10.5f, -5 * by, 5 * by, -31, -7, S->cArmorL);
  mplane(m, 5, 11, -6, 6, -32, -24, v3(10, 0, -27), vnorm(v3(1, 0, -1.2f)), 0, 2);
  PT(m, 8.5f, 11, -1.6f, 1.6f, -27, -10, S->cAccent);
  mell(m, 6.5f, 0, 0.5f, 5.5f, 6.5f * by, 6.5f, S->cWhite, 0);
  BX(m, 3, 10.5f, -5.5f, 5.5f, -5, 3, S->cWhite);
  PT(m, 9.5f, 12, -2, 2, -1, 2, S->cTrim);
  BX(m, -12.5f, -5, -5, 5, -29, -11, S->cFrame);
  BX(m, -10, -4.5f, -6.5f, 6.5f, -22, -8, S->cArmorL);
  BX(m, -12, -6.5f, -4, 4, -33, -29, M_NOZ);
  BX(m, -5, 6, -5, 5, -38, -34, S->cFrame);
  PT(m, -9, 10, -10, 10, -19.6f, -18.6f, M_DARK);
  mfinish(m); return m;
}
static Model *build_m_thigh(const ChassisSpec *S) {
  Model *m = mnew(-11, 13, -11, 11, -33, 8);
  BX(m, -5, 5, -5, 5, -30, 0, S->cFrame);
  BX(m, -6.5f, 7, -6.5f * S->bulkY, 6.5f * S->bulkY, -25, -3, S->cArmor);
  BX(m, 5.5f, 9.5f, -5.5f, 5.5f, -24, -6, S->cArmorL);
  mplane(m, 5, 11, -7, 7, -12, -4, v3(7, 0, -6), vnorm(v3(1, 0, 1.1f)), 0, 2);
  BX(m, -6, 6, 6, 8.5f, -22, -3, S->cArmor); BX(m, -6, 6, -8.5f, -6, -22, -3, S->cArmor);
  mell(m, 0, 0, 0, 6, 6.5f, 6, S->cFrame, 0);
  mell(m, 0, 0, -30, 5.5f, 6, 5.5f, S->cFrame, 0);
  PT(m, 8.5f, 11, -4, 4, -14.6f, -12.6f, S->cWhite);
  PT(m, -8, 8, -9, 9, -16.6f, -15.6f, M_DARK);
  mfinish(m); return m;
}
static Model *build_m_pelvis(const ChassisSpec *S) {
  Model *m = mnew(-14, 16, -22, 22, -19, 10);
  BX(m, -7, 8, 0, 13, -6, 6, S->cFrame);
  BX(m, -8, 9, 0, 9, -9, 7, S->cArmor);
  BX(m, 6, 11.5f, 5, 15, -14, 5, S->cArmorL);
  mplane(m, 5, 13, 4, 16, -15, -6, v3(8, 0, -14), vnorm(v3(1, 0, -1.5f)), 0, 2);
  BX(m, -7, 8, 14.5f, 18.5f, -16, 4, S->cArmor);
  BX(m, -7, 8, 14.5f, 19, -17, -14.5f, S->cWhite);
  PT(m, -2, 3, 17.5f, 20, -10, -2, S->cAccent);
  BX(m, -11.5f, -6, 0, 12, -14, 5, S->cArmor);
  BX(m, -8, 9, 0, 11, 5, 8, M_DARK);
  mmirror_y(m);
  BX(m, 7, 12.5f, -4.5f, 4.5f, -13, 5, S->cAccent);
  mplane(m, 6, 14, -5, 5, -14, -5, v3(9, 0, -13), vnorm(v3(1, 0, -1.3f)), 0, 2);
  PT(m, 11, 13.5f, -1.5f, 1.5f, -4, 2, S->cTrim);
  mfinish(m); return m;
}
static Model *build_m_torso(const ChassisSpec *S) {
  Model *m = mnew(-18, 22, -27, 27, 0, 46);
  float bx = S->bulkX, by = S->bulkY;
  BX(m, -6, 7, 0, 8, 0, 9, S->cFrame);
  BX(m, 5, 9.5f, 0, 6, 1, 8, S->cArmor);
  PT(m, 8, 10, 0, 7, 3.6f, 4.6f, M_DARK);
  BX(m, -10 * bx, 11 * bx, 0, 17 * by, 8, 30, S->cArmor);
  mplane(m, -12, 13, 8, 20, 7, 16, v3(0, 17 * by, 12), vnorm(v3(0, 1, -1.4f)), 0, 2);
  BX(m, 9, 16 * bx, 0, 13 * by, 12, 28, S->cArmorL);
  mplane(m, 9, 19, 0, 16, 11, 29, v3(11.5f * bx, 0, 28), vnorm(v3(1, 0, 0.85f)), 0, 2);
  mplane(m, 9, 19, 0, 16, 11, 29, v3(11.5f * bx, 0, 12), vnorm(v3(1, 0, -1.25f)), 0, 2);
  mplane(m, 9, 19, 0, 16, 11, 29, v3(13 * bx, 10.5f * by, 20), vnorm(v3(1, 1.1f, 0)), 0, 2);
  PT(m, 12, 18, 6.5f, 11.5f, 15.6f, 16.6f, M_DARK);
  PT(m, 12, 18, 6.5f, 11.5f, 18.6f, 19.6f, M_DARK);
  PT(m, 12, 18, 6.5f, 11.5f, 21.6f, 22.6f, M_DARK);
  PT(m, 8, 18, 9, 14, 24.5f, 28, S->cAccent);
  BX(m, -6, 8, 0, 9, 30, 33, S->cFrame);
  BX(m, -8, -3, 0, 8, 30, 36, S->cArmor);
  BX(m, -7, 8, 16.5f, 21, 20, 31, S->cFrame);
  BX(m, -13, -9.5f, 0, 12, 10, 30, S->cFrame);
  PT(m, -11, 12, 16, 18, 15.6f, 16.6f, M_DARK);
  mmirror_y(m);
  // Reactor core / chest lens
  mell(m, 14.2f * bx, 0, 19.5f, 2.5f, 4.8f, 4.8f, S->cTrim, 0);
  mell(m, 15.6f * bx, 0, 19.5f, 1.9f, 3.1f, 3.1f, S->cVisor, 0);
  // Shoulder missile pod (left, and right too for Anvil / Boss)
  for (int side = -1; side <= (S->dualPod ? 1 : -1); side += 2) {
    float ya = side < 0 ? -24.5f : 14.0f, yb = side < 0 ? -14.0f : 24.5f;
    BX(m, -10, 7, ya, yb, 31, 41, S->cArmor);
    BX(m, -11, -9, ya + 0.5f, yb - 0.5f, 32, 40, S->cFrame);
    PT(m, 6, 8, ya, yb, 31, 41, M_DARK);
    for (int a = 0; a < 3; a++) for (int b = 0; b < 2; b++) {
      float py = (side < 0 ? -23.3f : 15.2f) + a * 3.3f;
      BX(m, 6.2f, 7.8f, py, py + 2.0f, 32.5f + b * 4.2f, 35.0f + b * 4.2f, S->cAccent);
    }
    PT(m, -10, 7, ya, yb, 40, 41.5f, S->cWhite);
  }
  if (!S->dualPod) {
    BX(m, -5, 3, 13, 18, 30, 34, S->cArmorL);
    mcap(m, v3(-3, 16, 34), v3(-6, 17, 44), 0.85f, S->cWhite, 0);
  }
  mfinish(m); return m;
}
static Model *build_m_head(const ChassisSpec *S) {
  Model *m = mnew(-11, 12, -11, 11, 0, 22);
  BX(m, -5, 5, 0, 5, 1, 10, S->cArmorL);
  BX(m, 4, 7.2f, 0, 4.2f, 1, 8.5f, S->cArmor);
  BX(m, 1, 6, 4.2f, 6.5f, 2, 8, S->cWhite);
  BX(m, -7.5f, -4, 0, 4, 2, 9, S->cFrame);
  mcap(m, v3(-2, 6.4f, 7), v3(-7.5f, 8.2f, 14.5f), 0.9f, S->cWhite, 0);
  mmirror_y(m);
  BX(m, 6.4f, 8.0f, -4.2f, 4.2f, 4.6f, 6.9f, S->cVisor);
  BX(m, 4, 8.6f, -2, 2, 0, 3.2f, S->cAccent);
  BX(m, -5, 6.5f, -1.2f, 1.2f, 10, S->forwardWings ? 19 : 17, S->cAccent);
  mplane(m, -6, 8, -2, 2, 9, 20, v3(6.5f, 0, 10.5f), vnorm(v3(0.75f, 0, 1)), 0, 2);
  mfinish(m); return m;
}
static Model *build_m_pauldron(const ChassisSpec *S, int s) {
  Model *m = mnew(-14, 14, -24, 24, -11, 19);
  float bx = S->bulkX;
  bxs(m, s, -9 * bx, 9 * bx, -2, 15, -4, 9, S->cArmor, 0);
  bxs(m, s, -10.5f * bx, 10.5f * bx, -3, 17, 8, 11, S->cArmorL, 0);
  bxs(m, s, -10.5f * bx, 10.5f * bx, 12, 18.5f, 10, 12.5f, S->cArmorL, 0);
  bxs(m, s, -10.5f * bx, 10.5f * bx, 16, 20.5f, 11, 15.5f, S->cAccent, 0);
  bxs(m, s, -11.5f * bx, 11.5f * bx, 19, 21.5f, 14, 16.5f, S->cTrim, 0);
  bxs(m, s, 9.5f * bx, 11 * bx, -3, 18, 8, 11, S->cWhite, 1);
  bxs(m, s, -11 * bx, -9.5f * bx, -3, 18, 8, 11, S->cWhite, 1);
  bxs(m, s, -7, 7, 12, 16, -10, -3, S->cArmor, 0);
  bxs(m, s, -8, 8, 15, 17, -10, -7, S->cWhite, 1);
  mell(m, 9.6f * bx, s * 6, 2.5f, 1.3f, 2.2f, 2.2f, S->cTrim, 0);
  bxs(m, s, -10, 10, 5, 6, 2, 9.5f, M_DARK, 1);
  mfinish(m); return m;
}
static Model *build_m_uarm(const ChassisSpec *S) {
  Model *m = mnew(-8, 8, -8, 8, -28, 6);
  mcap(m, v3(0, 0, 0), v3(0, 0, -22), 4.2f, S->cFrame, 0);
  BX(m, -5, 5, -5, 5, -17, -5, S->cArmor);
  PT(m, -6, 6, -6, 6, -11.6f, -10.6f, M_DARK);
  mell(m, 0, 0, -22, 5, 5.5f, 5, S->cFrame, 0);
  mfinish(m); return m;
}
static Model *build_m_farm_gun(const ChassisSpec *S) {
  int zmin = (S->weaponStyle == 2) ? -64 : (S->weaponStyle == 1 ? -54 : -44);
  Model *m = mnew(-10, 10, -10, 15, zmin, 6);
  BX(m, -5.5f, 5.5f, -5.5f, 5.5f, -24, -3, S->cArmor);
  BX(m, -6.5f, 6.5f, -6.5f, 6.5f, -22, -12, S->cArmorL);
  PT(m, 5.5f, 7, -3, 3, -20, -14, S->cWhite);
  BX(m, -4.5f, 4.5f, -5, 5, -31, -22, S->cGun);
  if (S->weaponStyle == 1) {
    // Nordic Electromagnetic Railgun
    BX(m, -3.5f, 3.5f, -4.5f, 4.5f, -51, -28, S->cGun);
    BX(m, -1.2f, 1.2f, -1.2f, 1.2f, -50, -31, S->cVisor);
    BX(m, -4.0f, 4.0f, -5.5f, 5.5f, -52, -48, S->cFrame);
    PT(m, -4.2f, 4.2f, -5.6f, 5.6f, -41, -39, S->cAccent);
  } else if (S->weaponStyle == 2) {
    // Sunsea Ultra-Long Thermal Plasma Lance Sniper Barrel!
    BX(m, -2.6f, 2.6f, -3.0f, 3.0f, -62, -26, S->cGun);
    BX(m, -1.2f, 1.2f, -3.6f, 3.6f, -58, -32, S->cVisor);
    BX(m, -3.4f, 3.4f, -4.2f, 4.2f, -36, -28, S->cAccent);
    BX(m, -3.2f, 3.2f, -4.0f, 4.0f, -62, -59, S->cTrim);
  } else if (S->weaponStyle == 3) {
    // Europa Heavy Multi-Barrel Rotary Flak Scatter-Cannon
    BX(m, -6.0f, 6.0f, -6.5f, 6.5f, -38, -24, S->cArmorL);
    mcap(m, v3(-2.6f, -2.6f, -26), v3(-2.6f, -2.6f, -42), 1.6f, S->cGun, 0);
    mcap(m, v3( 2.6f, -2.6f, -26), v3( 2.6f, -2.6f, -42), 1.6f, S->cGun, 0);
    mcap(m, v3(-2.6f,  2.6f, -26), v3(-2.6f,  2.6f, -42), 1.6f, S->cGun, 0);
    mcap(m, v3( 2.6f,  2.6f, -26), v3( 2.6f,  2.6f, -42), 1.6f, S->cGun, 0);
    PT(m, -6.4f, 6.4f, -6.8f, 6.8f, -34, -31, S->cTrim);
  } else if (S->weaponStyle == 4) {
    // Red Foundry Heavy Twin 40mm Explosive Howitzer
    mcap(m, v3(0, -3.2f, -26), v3(0, -3.2f, -42), 2.7f, S->cGun, 0);
    mcap(m, v3(0,  3.2f, -26), v3(0,  3.2f, -42), 2.7f, S->cGun, 0);
    BX(m, -4.2f, 4.2f, -7.2f, 7.2f, -43, -38, S->cAccent);
    BX(m, -3.0f, 3.0f, -6.0f, 6.0f, -34, -27, S->cVisor);
  } else {
    mcap(m, v3(0, -2.4f, -28), v3(0, -2.4f, -40), 1.8f, S->cGun, 0);
    mcap(m, v3(0,  2.4f, -28), v3(0,  2.4f, -40), 1.8f, S->cGun, 0);
    BX(m, -2.8f, 2.8f, -5.2f, 5.2f, -41.5f, -38, S->cFrame);
    PT(m, -3, 3, -6, 6, -35.6f, -34.6f, S->cArmorL);
  }
  mcap(m, v3(-1, 9, -8), v3(-1, 9, -20), 3.8f, S->cFrame, 0);
  PT(m, -6, 5, 5, 14, -15, -13, S->cAccent);
  mfinish(m); return m;
}
static Model *build_m_farm_shield(const ChassisSpec *S) {
  int shW = S->bigShield ? 15 : 12;
  Model *m = mnew(-shW, shW, -15, 8, -42, 12);
  BX(m, -5.5f, 5.5f, -5.5f, 5.5f, -24, -3, S->cArmor);
  BX(m, -4, 4, -4, 4, -30, -24, S->cFrame);
  PT(m, 2.5f, 4, -4, 4, -29, -26, S->cWhite);
  float sw = S->bigShield ? 13.5f : 9.5f;
  float sz0 = S->bigShield ? -40.0f : -35.0f;
  float sz1 = S->bigShield ? 11.0f : 7.0f;
  BX(m, -sw, sw, -12.5f, -7.5f, sz0, sz1, S->cArmorL);
  mplane(m, -sw - 1, sw + 1, -13, -7, sz0 - 1, -22, v3(sw, 0, -27), vnorm(v3(1, 0, -1.1f)), 0, 2);
  mplane(m, -sw - 1, sw + 1, -13, -7, sz0 - 1, -22, v3(-sw, 0, -27), vnorm(v3(-1, 0, -1.1f)), 0, 2);
  PT(m, -2.4f, 2.4f, -13, -9, sz0 - 1, sz1 + 1, S->cAccent);
  PT(m, -sw - 0.5f, -sw + 2.0f, -13, -9, sz0 - 1, sz1 + 1, S->cWhite);
  PT(m,  sw - 2.0f,  sw + 0.5f, -13, -9, sz0 - 1, sz1 + 1, S->cWhite);
  mell(m, 0, -12.6f, -8, S->bigShield ? 4.8f : 3.4f, 1.6f, S->bigShield ? 4.8f : 3.4f, S->cTrim, 0);
  if (S->bigShield) mell(m, 0, -13.2f, -8, 2.6f, 1.4f, 2.6f, S->cVisor, 0);
  mfinish(m); return m;
}
static Model *build_m_pack(const ChassisSpec *S) {
  Model *m = mnew(-15, 4, -16, 16, -19, 17);
  BX(m, -10, 1, 0, 12, -8, 12, S->cArmor);
  BX(m, -12, -8, 0, 9, -4, 10, S->cArmorL);
  BX(m, -9, -1, 4, 10, 12, 15, M_DARK);
  mcap(m, v3(-6, 6.5f, -7), v3(-8, 6.5f, -15), 4.4f, S->cFrame, 0);
  mcap(m, v3(-7.6f, 6.5f, -13), v3(-8.4f, 6.5f, -17.5f), 3.0f, M_NOZ, 0);
  PT(m, -13, -9, 0, 9, 6, 8, S->cAccent);
  mmirror_y(m);
  mfinish(m); return m;
}
static Model *build_m_wing(const ChassisSpec *S, int s) {
  Model *m = mnew(-21, 9, -52, 52, -4, 5);
  #define PY(a, b) (s > 0 ? (a) : -(b)), (s > 0 ? (b) : -(a))
  float span = S->forwardWings ? 48.0f : 44.0f;
  bxs(m, s, -16, 3, 2, span, -1.5f, 1.5f, S->cArmor, 0);
  mplane(m, -18, 5, PY(2, 50), -3, 3, v3(-16, s * 8, 0), vnorm(v3(-1, s * 0.30f, 0)), 0, 2);
  mplane(m, -18, 5, PY(2, 50), -3, 3, v3(3, s * 6, 0), vnorm(v3(1, s * (S->forwardWings ? -0.10f : 0.16f), 0)), 0, 2);
  bxs(m, s, -0.5f, 4, 2, span, -3, 3, S->cWhite, 1);
  bxs(m, s, -18, 5, span - 7, span + 2, -3, 3, S->cAccent, 1);
  bxs(m, s, -18, 5, span - 8.5f, span - 7.5f, -3, 3, S->cTrim, 1);
  bxs(m, s, -18, 5, 21, 22, -3, 3, M_DARK, 1);
  bxs(m, s, -10, 0, 0, 5, -2.5f, 2.5f, S->cFrame, 0);
  bxs(m, s, -15, -5, 11, 19, -3.5f, 3, S->cFrame, 0);
  bxs(m, s, -18.5f, -15, 12, 18, -2.5f, 2, M_NOZ, 0);
  #undef PY
  mfinish(m); return m;
}

static void mechs_build_all(void) {
  for (int i = 0; i < CHASSIS_COUNT; i++) {
    const ChassisSpec *S = &CHASSIS_SPECS[i];
    MechModels *M = &g_mechs[i];
    M->foot = build_m_foot(S); M->shin = build_m_shin(S); M->thigh = build_m_thigh(S);
    M->pelvis = build_m_pelvis(S); M->torso = build_m_torso(S); M->head = build_m_head(S);
    M->pauld[0] = build_m_pauldron(S, -1); M->pauld[1] = build_m_pauldron(S, 1);
    M->uarm = build_m_uarm(S);
    M->farm[0] = build_m_farm_shield(S); M->farm[1] = build_m_farm_gun(S);
    M->pack = build_m_pack(S);
    M->wing[0] = build_m_wing(S, -1); M->wing[1] = build_m_wing(S, 1);
  }
}

// ---------------------------------------------------------------- Skeleton & IK
#define L_THIGH 30.0f
#define L_SHIN  36.0f
#define ANKLE_H  8.0f
#define HIP_DROP 3.0f

typedef struct {
  V3 pos; float yaw, pitch, roll;
  float torsoPitch, torsoYaw, headYaw, headPitch;
  float hipP[2], hipR[2], knee[2], footX[2];
  float shP[2], shR[2], elbow[2];
  float wing;
  float transformK; // 0.0 = Upright Biped Mech, 1.0 = Transformed Jet Fighter / Siege Tank!
  int aim; V3 aimAt;
} MechPose;

typedef struct {
  Xf pelvis, torso, head, thigh[2], shin[2], foot[2], uarm[2], farm[2], pauld[2], pack, wing[2];
  V3 muzzle, muzzleDir, noz[8], nozDir[8], chest, podTip, podTipR, sole[2];
} MechXf;

static void leg_ik(float Hh, float *hipP, float *knee) {
  Hh = clampf(Hh, 20.0f, L_THIGH + L_SHIN - 0.5f);
  float ck = (Hh * Hh - L_THIGH * L_THIGH - L_SHIN * L_SHIN) / (2.0f * L_THIGH * L_SHIN);
  float k = acosf(clampf(ck, -1.0f, 1.0f));
  *knee = k;
  *hipP = atan2f(L_SHIN * sinf(k), L_THIGH + L_SHIN * cosf(k));
}

static void mech_xf(const MechPose *p, ChassisType ch, MechXf *x) {
  float ms = CHASSIS_SPECS[ch].scale;
  int altForm = CHASSIS_SPECS[ch].altForm;
  float tk = clampf(p->transformK, 0.0f, 1.0f);
  float te = tk * tk * (3.0f - 2.0f * tk);
  float torsoZ = (altForm == 1) ? lerpf(7.0f, 2.0f, te) : 7.0f;
  float headZ  = (altForm == 0) ? lerpf(33.0f, 24.5f, te) : lerpf(33.0f, 29.0f, te);
  x->pelvis = xf(m3mul(rotZ(p->yaw), m3mul(rotY(p->pitch), rotX(p->roll))), p->pos);
  x->torso  = xf_child(x->pelvis, vmul(v3(0, 0, torsoZ), ms), m3mul(rotZ(p->torsoYaw), rotY(p->torsoPitch)));
  x->head   = xf_child(x->torso,  vmul(v3(2, 0, headZ), ms), m3mul(rotZ(p->headYaw), rotY(p->headPitch)));
  x->pack   = xf_child(x->torso,  vmul(v3(-12, 0, 20), ms), m3id());
  float wa = lerpf(-1.42f, 0.30f, p->wing), sw = lerpf(0.0f, -0.35f, p->wing);
  if (altForm == 0 && te > 0.01f) {
    // Sleek horizontal swept-delta jet fighter wings!
    wa = lerpf(wa, -0.04f, te);
    sw = lerpf(sw, -0.48f, te);
  } else if (altForm == 1 && te > 0.01f) {
    // Heavy side armored skirt fins in tank mode
    wa = lerpf(wa, -0.85f, te);
    sw = lerpf(sw, 0.10f, te);
  }
  for (int s = 0; s < 2; s++) {
    float sg = s ? 1.0f : -1.0f;
    x->thigh[s] = xf_child(x->pelvis, vmul(v3(0, sg * 11, -HIP_DROP), ms), m3mul(rotX(sg * p->hipR[s]), rotY(-p->hipP[s])));
    x->shin[s]  = xf_child(x->thigh[s], vmul(v3(0, 0, -L_THIGH), ms), rotY(p->knee[s]));
    x->foot[s]  = xf_child(x->shin[s], vmul(v3(0, 0, -L_SHIN), ms), rotY(p->hipP[s] - p->knee[s] + p->footX[s]));
    x->sole[s]  = xf_pt(x->foot[s], vmul(v3(1, 0, -8), ms));
    M3 ra = m3mul(rotX(sg * p->shR[s]), rotY(-p->shP[s]));
    Xf sh = xf_child(x->torso, vmul(v3(1, sg * 21, 26), ms), m3id());
    if (s == 1 && p->aim) {
      M3 Rt = sh.R, Ri = {{Rt.m[0], Rt.m[3], Rt.m[6], Rt.m[1], Rt.m[4], Rt.m[7], Rt.m[2], Rt.m[5], Rt.m[8]}};
      V3 d = vnorm(m3v(Ri, vsub(p->aimAt, sh.T)));
      V3 cz = vmul(d, -1.0f), cx = vnorm(vcross(v3(0, 1, 0), cz)), cy = vcross(cz, cx);
      M3 A = {{cx.x, cy.x, cz.x, cx.y, cy.y, cz.y, cx.z, cy.z, cz.z}};
      ra = m3mul(A, rotY(p->elbow[s]));
    }
    x->uarm[s]  = xf(m3mul(sh.R, ra), sh.T);
    x->pauld[s] = xf_child(x->torso, vmul(v3(1, sg * 21, 27), ms), rotX(sg * (0.10f + 0.35f * p->shR[s])));
    x->farm[s]  = xf_child(x->uarm[s], vmul(v3(0, 0, -22), ms), rotY(-p->elbow[s]));
    x->wing[s]  = xf_child(x->pack, vmul(v3(-5, sg * 11, 8), ms), m3mul(rotX(sg * wa), rotZ(sg * sw)));
  }
  float muzZ = (CHASSIS_SPECS[ch].weaponStyle == 2) ? -63.0f : (CHASSIS_SPECS[ch].weaponStyle == 1 ? -53.0f : -42.0f);
  x->muzzle    = xf_pt(x->farm[1], vmul(v3(0, 0, muzZ), ms));
  x->muzzleDir = m3v(x->farm[1].R, v3(0, 0, -1));
  x->chest     = xf_pt(x->torso, vmul(v3(8, 0, 20), ms));
  x->podTip    = xf_pt(x->torso, vmul(v3(9, -19, 36), ms));
  x->podTipR   = xf_pt(x->torso, vmul(v3(9,  19, 36), ms));
  for (int s = 0; s < 2; s++) {
    float sg = s ? 1.0f : -1.0f;
    x->noz[s]     = xf_pt(x->pack, vmul(v3(-8.5f, sg * 6.5f, -18), ms)); x->nozDir[s]     = m3v(x->pack.R, vnorm(v3(-0.25f, 0, -1)));
    x->noz[2 + s] = xf_pt(x->shin[s], vmul(v3(-9, 0, -34), ms));         x->nozDir[2 + s] = m3v(x->shin[s].R, vnorm(v3(-0.20f, 0, -1)));
    x->noz[4 + s] = xf_pt(x->wing[s], vmul(v3(-19, sg * 15, 0), ms));    x->nozDir[4 + s] = m3v(x->wing[s].R, v3(-1, 0, 0));
    x->noz[6 + s] = xf_pt(x->foot[s], vmul(v3(0, 0, -8.5f), ms));        x->nozDir[6 + s] = m3v(x->foot[s].R, v3(0, 0, -1));
  }
}

static void mech_draw(const MechXf *x, ChassisType ch, int shadowOnly) {
  const MechModels *M = &g_mechs[ch];
  mscale = CHASSIS_SPECS[ch].scale;
  draw_model(M->pelvis, x->pelvis, O_MECH, shadowOnly);
  draw_model(M->torso,  x->torso,  O_MECH, shadowOnly);
  draw_model(M->head,   x->head,   O_MECH, shadowOnly);
  draw_model(M->pack,   x->pack,   O_MECH, shadowOnly);
  for (int s = 0; s < 2; s++) {
    draw_model(M->thigh,   x->thigh[s], O_MECH, shadowOnly);
    draw_model(M->shin,    x->shin[s],  O_MECH, shadowOnly);
    draw_model(M->foot,    x->foot[s],  O_MECH, shadowOnly);
    draw_model(M->uarm,    x->uarm[s],  O_MECH, shadowOnly);
    draw_model(M->farm[s], x->farm[s],  O_MECH, shadowOnly);
    draw_model(M->pauld[s],x->pauld[s], O_MECH, shadowOnly);
    draw_model(M->wing[s], x->wing[s],  O_MECH, shadowOnly);
  }
  mscale = 1.0f;
}

// Compute complete procedural pose for walking, crouching, hovering, dashing, transforming (Jet/Tank), and aiming!
static void mech_compute_pose(MechPose *p, ChassisType ch, float gx, float gy, float alt,
                              float yaw, float torsoYaw, float walkPhase, float moveSpeed,
                              float crouchK, float airK, float pitchIn, float rollIn,
                              float wingK, float recoil, float transformK, int aim, V3 aimAt) {
  memset(p, 0, sizeof *p);
  float ms = CHASSIS_SPECS[ch].scale;
  int altForm = CHASSIS_SPECS[ch].altForm;
  float tk = clampf(transformK, 0.0f, 1.0f);
  float te = tk * tk * (3.0f - 2.0f * tk);

  float hipBase = lerpf(62.0f, 34.0f, crouchK);
  float walkBob = (1.0f - airK) * (1.0f - te) * clampf(moveSpeed / 70.0f, 0.0f, 1.0f) * fabsf(cosf(walkPhase)) * 4.5f;
  float hipH = lerpf(hipBase - walkBob, 60.0f, airK);
  float hp, kn; leg_ik(hipH, &hp, &kn);

  float baseZ = (ANKLE_H + hipH + HIP_DROP) * ms + alt;
  float altZ  = (altForm == 0 ? 34.0f : 19.0f) * ms + alt;
  p->pos = v3(gx, gy, lerpf(baseZ, altZ, te));
  p->yaw = yaw;
  p->pitch = lerpf(pitchIn, altForm == 0 ? (1.42f + pitchIn * 0.35f) : (pitchIn * 0.25f), te);
  p->roll = lerpf(rollIn, altForm == 0 ? (rollIn * 1.45f) : (rollIn * 0.2f), te);
  p->torsoYaw = (altForm == 0) ? lerpf(torsoYaw, 0.0f, te) : torsoYaw;
  p->torsoPitch = lerpf(0.05f + 0.36f * crouchK + 0.12f * airK + 0.08f * clampf(moveSpeed / 90.0f, 0.0f, 1.0f),
                        altForm == 0 ? 0.06f : 0.14f, te);
  p->headYaw = clampf(p->torsoYaw * 0.45f, -0.55f, 0.55f);
  p->headPitch = lerpf(0.25f * crouchK, altForm == 0 ? -0.45f : 0.08f, te);

  float stride = clampf(moveSpeed / 65.0f, 0.0f, 1.0f) * (1.0f - airK) * (1.0f - te);
  float sway = 0.06f * sinf(simT * 2.4f);
  for (int s = 0; s < 2; s++) {
    float ph = walkPhase + (s ? PI : 0.0f);
    float sw = sinf(ph) * 0.52f * stride;
    float lift = maxf(0.0f, cosf(ph)) * 0.42f * stride;
    float walkHip = hp + sw + lift * 0.45f;
    float walkKnee = kn + lift * 0.85f;
    float airHip = (s == 0) ? (-0.28f + sway - pitchIn * 0.5f) : (0.48f - sway - pitchIn * 0.5f);
    float airKnee = (s == 0) ? 0.60f : 1.08f;
    float bipHip = lerpf(walkHip, airHip, airK);
    float bipKnee = lerpf(walkKnee, airKnee, airK);
    float bipHipR = lerpf(0.13f + 0.08f * crouchK, 0.20f, airK);
    float bipFoot = lerpf(-sw * 0.3f, 0.55f, airK);
    if (altForm == 0) {
      // JET FIGHTER: Legs lock straight aft as twin afterburner thruster nacelles!
      p->hipP[s]  = lerpf(bipHip,  0.04f, te);
      p->knee[s]  = lerpf(bipKnee, 0.04f, te);
      p->hipR[s]  = lerpf(bipHipR, 0.04f, te);
      p->footX[s] = lerpf(bipFoot, -1.42f, te);
    } else {
      // SIEGE TANK: Legs splay wide & fold flat into armored crawler sponsons!
      p->hipP[s]  = lerpf(bipHip,  1.45f, te);
      p->knee[s]  = lerpf(bipKnee, 2.55f, te);
      p->hipR[s]  = lerpf(bipHipR, 0.46f, te);
      p->footX[s] = lerpf(bipFoot, 0.08f, te);
    }
  }
  // Left shield arm
  float shP0 = lerpf(0.16f + 0.35f * crouchK - sinf(walkPhase) * 0.22f * stride, 0.55f, airK);
  float shR0 = lerpf(0.26f, 0.52f, airK);
  float elb0 = lerpf(0.45f, 1.05f, airK);
  if (altForm == 0) {
    // Tuck shield flush under nose fuselage as aerodynamic belly cowl
    p->shP[0] = lerpf(shP0, -1.40f, te);
    p->shR[0] = lerpf(shR0, 0.06f, te);
    p->elbow[0] = lerpf(elb0, 0.08f, te);
  } else {
    // Swing shield across tank turret front as heavy armor glacis/dozer!
    p->shP[0] = lerpf(shP0, 1.38f, te);
    p->shR[0] = lerpf(shR0, -0.15f, te);
    p->elbow[0] = lerpf(elb0, 0.22f, te);
  }
  // Right weapon arm
  p->shP[1] = 0.14f + 0.35f * crouchK - recoil * 0.38f;
  p->shR[1] = lerpf(0.24f, altForm == 0 ? 0.05f : 0.14f, te);
  p->elbow[1] = aim ? (0.22f + recoil * 0.26f) : 0.42f;
  p->wing = (altForm == 0) ? maxf(wingK, te) : lerpf(wingK, 0.22f, te);
  p->transformK = tk;
  p->aim = aim;
  p->aimAt = aimAt;
}

#endif // MODELS_MECHS_H
