// Articulated 18-part CSG voxel mechs: 12 playable player chassis (6 national + 6 Gundam/MS) + 3 enemy chassis + 4 bosses.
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

#define PLAYABLE_CHASSIS_COUNT 12

typedef enum {
  // 6 Playable National Mechs
  CHASSIS_VANGUARD = 0, // Eastern Commonwealth: Balanced blue/white autocannon + homing missiles
  CHASSIS_ANVIL    = 1, // Nordic Iron Empire: Heavy olive siege railgun + mortar
  CHASSIS_KESTREL  = 2, // Neo-Pacific Metroplex: Fast crimson aerial pulse + micro-swarm
  CHASSIS_SOLARIS  = 3, // Sunsea Coalition: Slender desert thermal plasma sniper + cluster
  CHASSIS_PALADIN  = 4, // Europa Aegis Union: Ivory/Royal shield fortress + flak scattergun
  CHASSIS_KILN     = 5, // Red Foundry Republic: Brutalist rust-red artillery + rocket barrage
  // 6 NEW Playable Gundam / Mobile Suit Archetypes (all altForm = 0 Waverider/Aircraft)
  CHASSIS_STARBLADE = 6,  // RX-89 White/Blue/Red/Yellow V-Fin Classic Core-Fighter MS
  CHASSIS_ZEPHYR    = 7,  // Z-07 Zeta Delta Waverider MS (Fastest Waverider!)
  CHASSIS_SERAPHIM  = 8,  // F-92 Freedom/Wing Angelic Wing Array MS
  CHASSIS_MONOCORN  = 9,  // U-01 Unicorn NT-D Pure-White + Glowing Crimson Psycho-Frame
  CHASSIS_COMET     = 10, // MS-06S Crimson Char-style Mono-Eye Zaku Commander
  CHASSIS_AETHER    = 11, // NU-93 Black/White/Gold Fin-Funnel Asymmetric MS
  // Enemy Mechs & 4 Distinct Bosses
  CHASSIS_E_SCOUT      = 12,
  CHASSIS_E_BRUISER    = 13,
  CHASSIS_E_SNIPER     = 14,
  CHASSIS_E_BOSS       = 15, // COLOSSUS-OMEGA
  CHASSIS_BOSS_PHARAOH = 16, // PHARAOH-TITAN
  CHASSIS_BOSS_VULCAN  = 17, // TSAR-VULCAN
  CHASSIS_BOSS_PSYCHO  = 18, // ORBITAL-ARCHON (Psycho-Gundam colossal black/gold/crimson fortress boss)
  CHASSIS_BOSS_KAIJU   = 19, // LEVIATHAN-V (Category-V Bioluminescent Kaiju Titan — Victoria Harbour!)
  CHASSIS_COUNT        = 20
} ChassisType;

typedef struct {
  int cArmor, cArmorL, cWhite, cAccent, cTrim, cVisor, cFrame, cGun;
  float bulkX, bulkY;
  int weaponStyle;    // 0 = twin autocannon, 1 = railgun, 2 = ultra-long plasma lance, 3 = wide flak scatter, 4 = heavy twin howitzer, 5 = Gundam beam rifle
  int dualPod;        // 1 = missile pods on both shoulders
  int forwardWings;   // 1 = swept aero wings, 2 = towering artillery racks / furnace vents
  int bigShield;      // 1 = oversized Europa Aegis / Gundam fortress shield
  int altForm;        // 0 = Supersonic Aircraft / Waverider transformation (all 12 playable mechs), 1 = Siege Tank (enemy)
  float scale;
  int jetStyle;       // 0=Variable Delta Fighter, 1=Heavy VTOL Gunship, 2=Mach-3 Tengu Interceptor, 3=Solar Stealth Striker, 4=Aegis Valkyrie Cruiser, 5=Heavy Rocket Bomber
  float jetSpeedMult; // top-speed multiplier in supersonic aircraft/waverider mode
  int headStyle;      // 0 = standard visor crest, 1 = Gundam golden V-Fin, 2 = Unicorn single horn, 3 = Zaku mono-eye dome + cables + blade horn
  int wingStyle;      // 0 = standard swept wing, 1 = angelic feathered array, 2 = asymmetric 6-blade Fin-Funnel rack, 3 = delta waverider canard wing
  int spikedPauldron; // 1 = 3 sharp armored conical spikes on left shoulder (s < 0)
} ChassisSpec;

// True Red Alert 2 Panoramic Diorama Scale (~0.42x-0.52x hero mechs, ~0.70x-0.80x mega-bosses!)
static const ChassisSpec CHASSIS_SPECS[CHASSIS_COUNT] = {
  // 0: VANGUARD-07 (Eastern Commonwealth) -> Variable Delta Fighter
  {M_ARMOR, M_ARMORL, M_WHITE, M_RED, M_GOLD, M_CYAN, M_FRAME, M_GUN, 1.00f, 1.00f, 0, 0, 0, 0, 0, 0.44f, 0, 3.95f, 0, 0, 0},
  // 1: ANVIL-IV (Nordic Iron Empire) -> Heavy VTOL Gunship
  {M_OLIVE, M_OLIVED, M_STEEL, M_HAZARD, M_GOLD, M_AMBER, M_FRAME, M_GUN, 1.22f, 1.22f, 1, 1, 0, 0, 0, 0.50f, 1, 3.25f, 0, 0, 0},
  // 2: KESTREL-IX (Neo-Pacific Metroplex) -> Mach-3 Tengu Interceptor
  {M_CRIMSON, M_GRAPHITE, M_WHITE, M_STEEL, M_GOLD, M_CYAN, M_FRAME, M_GUN, 0.88f, 0.90f, 0, 0, 1, 0, 0, 0.42f, 2, 4.55f, 0, 0, 0},
  // 3: SOLARIS-V (Sunsea Coalition Sniper) -> Solar Stealth Striker
  {M_SAND_ARMOR, M_COBALT, M_WHITE, M_COPPER, M_GOLD, M_PLASMA, M_DARK, M_GUN, 0.82f, 0.84f, 2, 0, 1, 0, 0, 0.46f, 3, 4.15f, 0, 0, 0},
  // 4: PALADIN-XII (Europa Aegis Union Heavy Shield) -> Aegis Valkyrie Cruiser
  {M_ROYAL, M_IVORY, M_WHITE, M_GOLD, M_GOLD, M_EMERALD, M_FRAME, M_GUN, 1.16f, 1.18f, 3, 0, 0, 1, 0, 0.50f, 4, 3.45f, 0, 0, 0},
  // 5: KILN-VIII (Red Foundry Republic Artillery) -> Heavy Rocket Bomber
  {M_RUST_RED, M_CHARCOAL, M_STEEL, M_BRASS, M_FURNACE, M_FURNACE, M_DARK, M_GUN, 1.26f, 1.24f, 4, 1, 2, 0, 0, 0.52f, 5, 3.30f, 0, 0, 0},
  // 6: STARBLADE (RX-89 White/Blue/Red/Yellow V-Fin Classic Core-Fighter MS)
  {M_MS_BLUE, M_MS_WHITE, M_MS_WHITE, M_RED, M_MS_YELLOW, M_MS_BEAM_GREEN, M_FRAME, M_GUN, 0.96f, 0.96f, 5, 0, 1, 0, 0, 0.45f, 0, 4.10f, 1, 0, 0},
  // 7: ZEPHYR (Z-07 Zeta Delta Waverider MS - Fastest Waverider!)
  {M_MS_WHITE, M_MS_BLUE, M_MS_WHITE, M_RED, M_MS_GOLD_FIN, M_MS_BEAM_GREEN, M_MS_BLACK, M_GUN, 0.86f, 0.88f, 2, 0, 1, 0, 0, 0.44f, 2, 4.85f, 1, 3, 0},
  // 8: SERAPHIM (F-92 Freedom/Wing Angelic Wing Array MS)
  {M_MS_WHITE, M_ROYAL, M_MS_WHITE, M_CRIMSON, M_MS_GOLD_FIN, M_MS_BEAM_GREEN, M_MS_TITAN, M_GUN, 0.88f, 0.90f, 5, 0, 1, 0, 0, 0.45f, 3, 4.50f, 1, 1, 0},
  // 9: MONOCORN (U-01 Unicorn NT-D Pure-White + Glowing Crimson Psycho-Frame)
  {M_MS_WHITE, M_MS_WHITE, M_MS_WHITE, M_MS_PSYCHO, M_MS_GOLD_FIN, M_MS_PSYCHO, M_MS_TITAN, M_MS_TITAN, 0.92f, 0.92f, 1, 0, 1, 1, 0, 0.46f, 2, 4.40f, 2, 3, 0},
  // 10: COMET (MS-06S Crimson Char-style Mono-Eye Zaku Commander)
  {M_MS_ZEON_RED, M_MS_ZEON_PINK, M_MS_ZEON_PINK, M_MS_BLACK, M_MS_GOLD_FIN, M_MS_BEAM_PINK, M_MS_BLACK, M_GUN, 1.12f, 1.10f, 4, 0, 0, 0, 0, 0.46f, 2, 4.25f, 3, 0, 1},
  // 11: AETHER (NU-93 Black/White/Gold Fin-Funnel Asymmetric MS)
  {M_MS_WHITE, M_MS_BLACK, M_MS_WHITE, M_MS_GOLD_FIN, M_MS_GOLD_FIN, M_MS_BEAM_GREEN, M_MS_TITAN, M_MS_TITAN, 0.94f, 0.95f, 5, 0, 1, 1, 0, 0.47f, 4, 4.30f, 1, 2, 0},
  // 12: Enemy Scout
  {M_E_ARMOR, M_E_DARK, M_STEEL, M_E_STRIPE, M_E_STRIPE, M_E_VISOR, M_DARK, M_GUN, 0.86f, 0.86f, 0, 0, 0, 0, 0, 0.38f, 0, 1.0f, 0, 0, 0},
  // 13: Enemy Bruiser
  {M_E_ARMOR, M_E_DARK, M_E_STRIPE, M_RED, M_GOLD, M_E_VISOR, M_FRAME, M_GUN, 1.15f, 1.15f, 1, 0, 0, 0, 1, 0.46f, 1, 1.0f, 0, 0, 0},
  // 14: Enemy Sniper
  {M_GRAPHITE, M_E_DARK, M_STEEL, M_E_VISOR, M_COPPER, M_E_VISOR, M_DARK, M_GUN, 0.82f, 0.82f, 2, 0, 0, 0, 0, 0.40f, 3, 1.0f, 0, 0, 0},
  // 15: Boss COLOSSUS-OMEGA
  {M_BOSS_ARMOR, M_E_ARMOR, M_STEEL, M_RED, M_GOLD, M_BOSS_CORE, M_DARK, M_GUN, 1.28f, 1.26f, 1, 1, 1, 0, 1, 0.72f, 1, 1.0f, 0, 0, 0},
  // 16: Boss PHARAOH-TITAN (Sunsea Desert Boss)
  {M_COBALT, M_GOLD, M_SAND_ARMOR, M_COPPER, M_GOLD, M_PLASMA, M_DARK, M_GUN, 1.24f, 1.22f, 2, 1, 1, 1, 0, 0.70f, 3, 1.0f, 0, 0, 0},
  // 17: Boss TSAR-VULCAN (Red Foundry Ultimate Boss)
  {M_CHARCOAL, M_RUST_RED, M_BRASS, M_FURNACE, M_GOLD, M_FURNACE, M_DARK, M_GUN, 1.34f, 1.32f, 4, 1, 2, 0, 1, 0.76f, 5, 1.0f, 0, 0, 0},
  // 18: Boss ORBITAL-ARCHON (Psycho-Gundam colossal black/gold/crimson fortress boss)
  {M_MS_BLACK, M_MS_TITAN, M_MS_GOLD_FIN, M_MS_PSYCHO, M_MS_GOLD_FIN, M_MS_PSYCHO, M_DARK, M_GUN, 1.36f, 1.34f, 5, 1, 1, 1, 1, 0.80f, 4, 1.0f, 1, 1, 1},
  // 19: Boss LEVIATHAN-V (Category-V Bioluminescent Kaiju Titan — obsidian hide + electric cyan plasma plates!)
  {M_KAIJU_SKIN, M_DARK, M_HK_STEEL_BLUE, M_KAIJU_BIO, M_KAIJU_BIO, M_KAIJU_BIO, M_DARK, M_KAIJU_SKIN, 1.48f, 1.44f, 4, 0, 2, 0, 0, 0.86f, 1, 1.0f, 4, 0, 1}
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
  Model *m = mnew(-18, 25, -27, 27, 0, 46);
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
  if (S->cTrim == M_MS_YELLOW) {
    PT(m, 11.5f, 18, 5.8f, 12.2f, 14.8f, 23.4f, M_MS_YELLOW);
  }
  PT(m, 12, 18, 6.5f, 11.5f, 15.6f, 16.6f, M_DARK);
  PT(m, 12, 18, 6.5f, 11.5f, 18.6f, 19.6f, M_DARK);
  PT(m, 12, 18, 6.5f, 11.5f, 21.6f, 22.6f, M_DARK);
  if (S->cAccent == M_MS_PSYCHO) {
    // Glowing NT-D / Psycho-Frame seam lines carved across torso armor edges
    PT(m, 10, 17 * bx, 3.0f, 4.4f, 12.0f, 27.5f, M_MS_PSYCHO);
    PT(m, 10, 17 * bx, 10.2f, 11.4f, 14.0f, 25.5f, M_MS_PSYCHO);
    PT(m, -8 * bx, 8 * bx, 14.5f * by, 17.5f * by, 12.0f, 24.0f, M_MS_PSYCHO);
  } else if (S->headStyle == 4) {
    // Category-V Kaiju jagged glowing bioluminescent ribs & spinal dorsal fins!
    PT(m, 10, 17 * bx, 3.5f, 5.2f, 11.0f, 26.0f, M_KAIJU_BIO);
    PT(m, 10, 17 * bx, 9.5f, 11.4f, 13.0f, 24.0f, M_KAIJU_BIO);
    mcap(m, v3(-12.0f * bx, 0.0f, 14.0f), v3(-22.0f * bx, 0.0f, 34.0f), 2.8f, M_KAIJU_BIO, 0);
    mcap(m, v3(-12.0f * bx, 4.5f, 22.0f), v3(-20.0f * bx, 8.5f, 42.0f), 2.2f, M_KAIJU_SKIN, 0);
  }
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
  if (S->headStyle == 1) {
    // Classic Gundam sculpted helmet + wide sweeping golden V-Fin crest + red chin diamond
    Model *m = mnew(-11, 14, -19, 19, 0, 26);
    int hShell = (S->cArmor == M_MS_BLACK) ? M_MS_BLACK : S->cWhite;
    int hFace  = (S->cArmor == M_MS_BLACK) ? M_MS_TITAN : S->cWhite;
    BX(m, -5.5f, 5.2f, 0, 5.4f, 1, 10.5f, hShell);
    BX(m, 3.8f, 7.6f, 0, 4.2f, 1, 8.8f, hFace);
    BX(m, 0.5f, 5.5f, 4.6f, 6.8f, 2.2f, 7.8f, S->cArmorL);
    BX(m, -7.8f, -4.0f, 0, 4.0f, 2.0f, 9.2f, S->cFrame);
    PT(m, 5.6f, 7.2f, 2.6f, 4.2f, 6.6f, 7.8f, S->cTrim);
    mcap(m, v3(-2.0f, 5.8f, 8.2f), v3(-7.0f, 7.2f, 14.5f), 0.8f, hShell, 0);
    // Wide sweeping golden V-Fin blade (mirrored to both sides)
    mcap(m, v3(8.2f, 0.2f, 8.6f), v3(4.2f, 16.8f, 20.5f), 1.05f, M_MS_GOLD_FIN, 0);
    if (S->wingStyle == 1 || S->wingStyle == 2) {
      // Double-tiered majestic upper V-Fin for Seraphim / Aether / Psycho Boss
      mcap(m, v3(8.0f, 0.6f, 9.8f), v3(5.2f, 14.0f, 22.8f), 0.72f, M_MS_GOLD_FIN, 0);
    }
    mmirror_y(m);
    // Glowing twin eyes recessed beneath dark brow ridge
    BX(m, 6.6f, 8.4f, -4.0f, 4.0f, 4.8f, 6.8f, S->cVisor);
    BX(m, 6.5f, 8.6f, -4.4f, 4.4f, 6.8f, 7.8f, M_DARK);
    PT(m, 7.6f, 8.6f, -0.7f, 0.7f, 4.6f, 6.8f, hFace);
    // Iconic red chin diamond + forehead V-Fin hub jewel
    BX(m, 6.2f, 9.2f, -1.8f, 1.8f, 0.4f, 2.8f, M_RED);
    BX(m, -5.5f, 7.2f, -1.6f, 1.6f, 9.8f, 16.5f, S->cAccent);
    mplane(m, -6, 8, -2, 2, 9, 18, v3(6.8f, 0, 10.5f), vnorm(v3(0.75f, 0, 1)), 0, 2);
    BX(m, 7.5f, 9.8f, -1.7f, 1.7f, 7.2f, 10.6f, M_RED);
    BX(m, 5.2f, 7.2f, -1.2f, 1.2f, 11.2f, 13.6f, S->cVisor);
    mfinish(m); return m;
  } else if (S->headStyle == 2) {
    // Towering sleek Unicorn single horn + glowing crimson psycho-frame seams
    Model *m = mnew(-11, 14, -12, 12, 0, 29);
    BX(m, -5.5f, 5.5f, 0, 5.2f, 1, 11.0f, S->cWhite);
    BX(m, 3.8f, 7.8f, 0, 4.2f, 1, 9.0f, S->cWhite);
    BX(m, 1.5f, 6.8f, 4.2f, 6.2f, 2.0f, 8.2f, S->cWhite);
    PT(m, 3.0f, 4.2f, 5.5f, 6.6f, 2.5f, 7.8f, M_MS_PSYCHO);
    BX(m, -7.8f, -4.2f, 0, 4.2f, 2.0f, 9.5f, S->cFrame);
    PT(m, 4.2f, 5.6f, 3.6f, 4.6f, 7.0f, 9.6f, M_MS_PSYCHO);
    mmirror_y(m);
    BX(m, 6.5f, 8.6f, -3.8f, 3.8f, 5.0f, 6.8f, M_MS_PSYCHO);
    BX(m, 7.2f, 8.9f, -2.0f, 2.0f, 1.2f, 4.8f, S->cWhite);
    BX(m, 7.6f, 9.3f, -1.2f, 1.2f, 0.4f, 2.0f, M_MS_PSYCHO);
    BX(m, -6.0f, 7.4f, -1.6f, 1.6f, 10.5f, 15.0f, S->cWhite);
    PT(m, -5.0f, 7.0f, -0.7f, 0.7f, 11.2f, 14.8f, M_MS_PSYCHO);
    // Towering tapered golden Unicorn horn with inner crimson psycho seam
    mcap(m, v3(7.5f, 0.0f, 8.5f), v3(9.6f, 0.0f, 19.0f), 1.25f, M_MS_GOLD_FIN, 0);
    mcap(m, v3(9.6f, 0.0f, 19.0f), v3(11.5f, 0.0f, 27.0f), 0.78f, M_MS_GOLD_FIN, 0);
    BX(m, 6.8f, 8.5f, -0.6f, 0.6f, 9.2f, 16.5f, M_MS_PSYCHO);
    mfinish(m); return m;
  } else if (S->headStyle == 4) {
    // Category-V Bioluminescent Kaiju Skull: hammerhead armored crest, twin curved horns, glowing cyan maw & eyes!
    Model *m = mnew(-16, 18, -19, 19, -2, 24);
    mell(m, 0.0f, 0.0f, 7.5f, 11.5f, 10.5f, 7.5f, M_KAIJU_SKIN, 0);
    // Elongated armored snout + lower jaw + glowing bioluminescent plasma throat
    BX(m, 6.5f, 15.8f, -6.5f, 6.5f, 5.2f, 11.8f, M_KAIJU_SKIN);
    BX(m, 7.0f, 15.0f, -5.0f, 5.0f, 0.5f, 3.8f, M_DARK);
    BX(m, 8.2f, 14.5f, -3.8f, 3.8f, 3.0f, 5.4f, M_KAIJU_BIO);
    // Sweeping twin Kaiju dorsal blade horns (mirrored)
    mcap(m, v3(2.0f, 7.5f, 10.0f), v3(-6.0f, 15.5f, 20.5f), 2.4f, M_KAIJU_SKIN, 0);
    mcap(m, v3(2.5f, 9.0f, 10.5f), v3(-4.0f, 16.8f, 18.8f), 1.05f, M_KAIJU_BIO, 0);
    // Twin blazing cyan eyes on skull ridges
    mell(m, 10.2f, 6.6f, 9.2f, 2.2f, 1.8f, 1.8f, M_KAIJU_BIO, 0);
    mell(m, 10.2f, 7.6f, 9.2f, 1.1f, 1.0f, 1.0f, M_WHITE, 1);
    mmirror_y(m);
    // Central bioluminescent nasal crest ridge
    mcap(m, v3(12.5f, 0.0f, 11.5f), v3(-8.5f, 0.0f, 19.5f), 1.9f, M_KAIJU_SKIN, 0);
    mcap(m, v3(10.0f, 0.0f, 13.0f), v3(-7.0f, 0.0f, 20.8f), 1.0f, M_KAIJU_BIO, 0);
    mfinish(m); return m;
  } else if (S->headStyle == 3) {
    // Rounded Zaku mono-eye dome + dark eye track + blazing glowing eye + power cables + commander blade horn
    Model *m = mnew(-12, 14, -13, 13, 0, 26);
    mell(m, 0.0f, 0.0f, 6.2f, 7.2f, 7.2f, 6.2f, S->cArmor, 0);
    mell(m, -0.2f, 0.0f, 2.2f, 7.6f, 7.8f, 2.4f, S->cArmor, 0);
    // Iconic forward snout + dark vent
    mcap(m, v3(4.0f, 0.0f, 2.4f), v3(9.8f, 0.0f, 1.8f), 2.8f, S->cArmor, 0);
    BX(m, 9.2f, 11.4f, -1.6f, 1.6f, 0.8f, 3.0f, M_DARK);
    // Wrap-around dark mono-eye track painted onto the curved dome
    PT(m, 2.5f, 9.0f, -8.0f, 8.0f, 4.6f, 7.0f, M_DARK);
    // Blazing glowing mono-eye visor
    mell(m, 6.9f, 0.0f, 5.8f, 1.6f, 1.8f, 1.4f, S->cVisor, 0);
    // Iconic twin side power cables with ribbed dark grooves
    mcap(m, v3(7.4f,  2.8f, 1.8f), v3(2.0f,  8.0f, 1.6f), 1.35f, S->cArmorL, 0);
    mcap(m, v3(2.0f,  8.0f, 1.6f), v3(-6.2f, 5.6f, 2.4f), 1.35f, S->cArmorL, 0);
    mcap(m, v3(7.4f, -2.8f, 1.8f), v3(2.0f, -8.0f, 1.6f), 1.35f, S->cArmorL, 0);
    mcap(m, v3(2.0f, -8.0f, 1.6f), v3(-6.2f,-5.6f, 2.4f), 1.35f, S->cArmorL, 0);
    PT(m, 4.0f, 5.0f, -9.5f, 9.5f, 0.4f, 3.2f, M_DARK);
    PT(m, 0.0f, 1.0f, -9.8f, 9.8f, 0.4f, 3.2f, M_DARK);
    PT(m, -4.0f, -3.0f, -8.8f, 8.8f, 0.4f, 3.8f, M_DARK);
    // Swept commander blade antenna horn
    BX(m, 3.8f, 6.2f, -1.0f, 1.0f, 9.8f, 12.2f, M_MS_BLACK);
    mcap(m, v3(5.2f, 0.0f, 11.5f), v3(-1.5f, 0.0f, 19.0f), 1.05f, S->cArmor, 0);
    mcap(m, v3(-1.5f, 0.0f, 19.0f), v3(-8.5f, 0.0f, 23.8f), 0.72f, M_MS_GOLD_FIN, 0);
    mfinish(m); return m;
  }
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
  int yMin = (S->spikedPauldron && s < 0) ? -36 : -25;
  int zMax = (S->spikedPauldron && s < 0) ? 23 : 20;
  Model *m = mnew(-17, 17, yMin, 25, -12, zMax);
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
  if (S->spikedPauldron && s < 0) {
    // 3 sharp armored conical spikes radiating outward from the left shoulder
    const float sx0[3] = {  0.0f,  7.5f * bx, -7.5f * bx };
    const float sy0[3] = {-19.5f, -19.0f,     -19.0f };
    const float sz0[3] = { 13.0f,  10.8f,      10.8f };
    const float sx1[3] = {  0.0f, 12.2f,      -12.2f };
    const float sy1[3] = {-33.5f, -31.2f,     -31.2f };
    const float sz1[3] = { 17.5f,  13.2f,      13.2f };
    for (int k = 0; k < 3; k++) {
      mell(m, sx0[k], sy0[k] + 0.5f, sz0[k], 3.7f, 2.0f, 3.7f, S->cFrame, 0);
      for (int i = 0; i <= 10; i++) {
        float t = i / 10.0f;
        float px = lerpf(sx0[k], sx1[k], t);
        float py = lerpf(sy0[k], sy1[k], t);
        float pz = lerpf(sz0[k], sz1[k], t);
        float rr = lerpf(3.2f, 0.65f, t);
        mell(m, px, py, pz, rr, rr, rr, (i >= 7) ? S->cTrim : S->cArmor, 0);
      }
    }
  }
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
  int zmin = (S->weaponStyle == 5) ? ((S->wingStyle == 2) ? -66 : -58) :
             (S->weaponStyle == 2) ? -64 : (S->weaponStyle == 1 ? -54 : -44);
  Model *m = mnew(-10, 14, -12, 16, zmin, 8);
  BX(m, -5.5f, 5.5f, -5.5f, 5.5f, -24, -3, S->cArmor);
  BX(m, -6.5f, 6.5f, -6.5f, 6.5f, -22, -12, S->cArmorL);
  PT(m, 5.5f, 7, -3, 3, -20, -14, S->cWhite);
  BX(m, -4.5f, 4.5f, -5, 5, -31, -22, S->cGun);
  if (S->weaponStyle == 1) {
    // Nordic Electromagnetic Railgun / Monocorn Beam Magnum
    BX(m, -3.5f, 3.5f, -4.5f, 4.5f, -51, -28, S->cGun);
    BX(m, -1.2f, 1.2f, -1.2f, 1.2f, -50, -31, S->cVisor);
    BX(m, -4.0f, 4.0f, -5.5f, 5.5f, -52, -48, S->cFrame);
    PT(m, -4.2f, 4.2f, -5.6f, 5.6f, -41, -39, S->cAccent);
  } else if (S->weaponStyle == 2) {
    // Sunsea Ultra-Long Thermal Plasma Lance Sniper Barrel / Zeta Hyper Mega-Launcher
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
    // Red Foundry Heavy Twin 40mm Explosive Howitzer / Zaku Drum Bazooka-Autocannon
    mcap(m, v3(0, -3.2f, -26), v3(0, -3.2f, -42), 2.7f, S->cGun, 0);
    mcap(m, v3(0,  3.2f, -26), v3(0,  3.2f, -42), 2.7f, S->cGun, 0);
    BX(m, -4.2f, 4.2f, -7.2f, 7.2f, -43, -38, S->cAccent);
    BX(m, -3.0f, 3.0f, -6.0f, 6.0f, -34, -27, S->cVisor);
    if (S->headStyle == 3) {
      mell(m, 0.5f, -7.8f, -31.5f, 3.8f, 3.2f, 3.8f, S->cFrame, 0);
    }
  } else if (S->weaponStyle == 5) {
    // Sleek Gundam Beam Rifle w/ glowing M_MS_BEAM_PINK energy core, focusing barrel & top scope
    float brLen = (S->wingStyle == 2) ? -63.0f : -55.0f;
    BX(m, -3.4f, 4.4f, -3.8f, 3.8f, -42.0f, -24.0f, S->cGun);
    BX(m, 1.0f, 4.8f, -2.6f, 2.6f, -40.0f, -26.0f, S->cWhite);
    BX(m, -1.6f, 2.2f, -4.3f, 4.3f, -40.0f, -29.0f, M_MS_BEAM_PINK);
    mcap(m, v3(0.4f, 0.0f, -40.0f), v3(0.4f, 0.0f, brLen), 1.95f, S->cGun, 0);
    BX(m, -2.4f, 3.0f, -3.0f, 3.0f, brLen + 0.5f, brLen + 4.0f, S->cFrame);
    BX(m, -1.6f, 2.2f, -2.2f, 2.2f, brLen - 0.5f, brLen + 1.0f, M_MS_BEAM_PINK);
    BX(m, -4.6f, -2.0f, -2.2f, 2.2f, -49.0f, -32.0f, S->cFrame);
    // Top targeting scope housing (+X points up when aiming)
    BX(m, 4.2f, 9.2f, -2.2f, 2.2f, -38.0f, -28.0f, S->cGun);
    BX(m, 4.8f, 8.6f, -1.6f, 1.6f, -39.5f, -37.2f, S->cTrim);
    BX(m, 5.2f, 8.2f, -1.4f, 1.4f, -40.2f, -39.0f, M_MS_BEAM_GREEN);
    if (S->wingStyle == 1) {
      // Twin-beam secondary barrel for Seraphim & Psycho Boss
      mcap(m, v3(-3.2f, 0.0f, -38.0f), v3(-3.2f, 0.0f, brLen + 2.0f), 1.35f, S->cGun, 0);
      BX(m, -4.2f, -2.2f, -1.4f, 1.4f, brLen + 1.5f, brLen + 3.0f, M_MS_BEAM_PINK);
    }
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
  #define PY(a, b) (s > 0 ? (a) : -(b)), (s > 0 ? (b) : -(a))
  if (S->wingStyle == 1) {
    // Dramatic sweeping layered angelic feathered wing blades spanning wide (span = 58.0f)!
    Model *m = mnew(-34, 14, -64, 64, -6, 6);
    int isPsycho = (S->cArmor == M_MS_BLACK);
    int wMain = isPsycho ? M_MS_BLACK    : M_MS_WHITE;
    int wDark = isPsycho ? M_MS_TITAN    : M_ARMOR;
    int wTrim = M_MS_GOLD_FIN;
    int wGlow = isPsycho ? M_MS_PSYCHO   : M_MS_BEAM_GREEN;
    bxs(m, s, -12, 5, 0, 10, -4, 4, S->cFrame, 0);
    bxs(m, s, -16, -9, 3, 9, -3, 3, M_NOZ, 0);
    bxs(m, s, -8, 6, 4, 24, -1.8f, 1.8f, wDark, 0);
    bxs(m, s, -14, -2, 8, 18, -1.5f, 1.5f, wMain, 0);
    // Swept golden-trimmed leading spar reaching span = 58.0f
    mcap(m, v3(4.0f, s * 2.0f, 0.0f), v3(10.0f, s * 28.0f, 0.0f), 2.4f, wDark, 0);
    mcap(m, v3(10.0f, s * 28.0f, 0.0f), v3(-4.0f, s * 58.0f, 0.0f), 1.9f, wMain, 0);
    mcap(m, v3(5.0f, s * 4.0f, 0.0f), v3(11.0f, s * 28.0f, 0.0f), 1.1f, wTrim, 0);
    // 5 fanned layered feather wing blades
    const float yA[5] = {  6.0f,  16.0f,  27.0f,  38.0f,  47.0f };
    const float xA[5] = {  2.0f,   5.0f,   7.0f,   5.0f,   1.0f };
    const float yB[5] = { 18.0f,  30.0f,  42.0f,  52.0f,  60.0f };
    const float xB[5] = {-29.0f, -27.0f, -23.0f, -17.0f, -11.0f };
    const float thk[5]= {  2.3f,   2.1f,   1.9f,   1.6f,   1.3f };
    for (int k = 0; k < 5; k++) {
      int bMat = (k % 2 == 0) ? wMain : wDark;
      float ym = 0.5f * (yA[k] + yB[k]), xm = 0.5f * (xA[k] + xB[k]);
      mcap(m, v3(xA[k], s * yA[k], 0), v3(xm + 1.5f, s * ym, 0), thk[k], bMat, 0);
      mcap(m, v3(xm + 1.5f, s * ym, 0), v3(xB[k], s * yB[k], 0), thk[k] * 0.72f, wMain, 0);
      mcap(m, v3(xA[k] + 0.8f, s * (yA[k] + 1.0f), 0), v3(xm + 2.0f, s * ym, 0), 0.75f, (k == 0 || k == 4) ? wTrim : wGlow, 0);
    }
    mfinish(m); return m;
  } else if (S->wingStyle == 2) {
    // AETHER asymmetric wing array: left (s < 0) = towering 6-blade Fin-Funnel rack; right (s > 0) = sleek stabilizer wing!
    Model *m = mnew(-30, 18, -58, 42, -6, 6);
    if (s < 0) {
      BX(m, -14.0f, 6.0f, -8.0f, 0.0f, -3.2f, 3.2f, M_MS_TITAN);
      BX(m, -18.0f, -13.0f, -7.0f, -2.0f, -2.6f, 2.6f, M_NOZ);
      for (int k = 0; k < 6; k++) {
        float y0 = -6.0f - k * 8.2f;
        float y1 = y0 - 6.6f;
        float xBack = -26.0f + k * 2.4f;
        float xFwd  =  15.0f - k * 2.2f;
        float xm = 0.5f * (xBack + xFwd);
        BX(m, xBack, xFwd, y1, y0, -2.6f, 2.6f, M_MS_WHITE);
        PT(m, xm - 2.2f, xm + 2.2f, y1 - 0.1f, y0 + 0.1f, -2.8f, 2.8f, M_MS_BLACK);
        PT(m, xBack - 0.1f, xBack + 2.6f, y1, y0, -2.8f, 2.8f, M_MS_BLACK);
        PT(m, xFwd - 4.0f, xFwd - 1.5f, y1 - 0.1f, y0 + 0.1f, -2.8f, 2.8f, M_MS_GOLD_FIN);
        BX(m, xBack + 3.5f, xFwd - 5.0f, y1 + 1.6f, y0 - 1.6f, -3.1f, 3.1f, M_MS_BEAM_GREEN);
        if (k < 5) {
          BX(m, xm - 1.5f, xm + 1.5f, y1 - 2.2f, y1 + 0.4f, -1.6f, 1.6f, M_MS_TITAN);
        }
      }
    } else {
      // Compact sleek Nu-style right wing binder & saber pod
      BX(m, -14.0f, 6.0f, 0.0f, 8.0f, -3.0f, 3.0f, M_MS_BLACK);
      BX(m, -16.0f, 4.0f, 2.0f, 36.0f, -1.6f, 1.6f, M_MS_WHITE);
      mplane(m, -18.0f, 6.0f, 2.0f, 38.0f, -3.0f, 3.0f, v3(-16.0f, 8.0f, 0), vnorm(v3(-1, 0.34f, 0)), 0, 2);
      mplane(m, -18.0f, 6.0f, 2.0f, 38.0f, -3.0f, 3.0f, v3(4.0f, 6.0f, 0), vnorm(v3(1, 0.24f, 0)), 0, 2);
      PT(m, -18.0f, 6.0f, 30.0f, 37.0f, -2.5f, 2.5f, M_MS_BLACK);
      PT(m, -18.0f, 6.0f, 27.5f, 29.0f, -2.5f, 2.5f, M_MS_GOLD_FIN);
      PT(m, -14.0f, 2.0f, 14.0f, 16.0f, -2.5f, 2.5f, M_MS_BEAM_GREEN);
      mcap(m, v3(2.0f, 5.0f, 0.0f), v3(12.0f, 5.0f, 0.0f), 1.8f, M_MS_BLACK, 0);
      BX(m, -18.0f, -13.0f, 9.0f, 15.0f, -2.6f, 2.6f, M_NOZ);
    }
    mfinish(m); return m;
  } else if (S->wingStyle == 3) {
    // ZEPHYR / MONOCORN razor-sharp long Waverider delta-canard wings
    Model *m = mnew(-26, 16, -60, 60, -5, 5);
    bxs(m, s, -15, 10, 0, 10, -3.2f, 3.2f, S->cFrame, 0);
    bxs(m, s, -22, 8, 2, 54, -1.6f, 1.6f, S->cArmor, 0);
    mplane(m, -24, 10, PY(2, 58), -3, 3, v3(8, s * 6, 0), vnorm(v3(1, s * 0.56f, 0)), 0, 2);
    mplane(m, -24, 10, PY(2, 58), -3, 3, v3(-22, s * 10, 0), vnorm(v3(-1, s * 0.14f, 0)), 0, 2);
    // Razor-sharp forward canard blade
    bxs(m, s, 4, 14, 5, 22, -1.1f, 1.1f, S->cArmorL, 0);
    mplane(m, 2, 16, PY(4, 24), -2, 2, v3(14, s * 6, 0), vnorm(v3(1, s * 0.65f, 0)), 0, 2);
    bxs(m, s, -23, 10, 48, 55, -2.5f, 2.5f, S->cAccent, 1);
    bxs(m, s, -23, 10, 45.5f, 47.0f, -2.5f, 2.5f, S->cTrim, 1);
    bxs(m, s, -20, 4, 26, 28, -2.5f, 2.5f, S->cVisor, 1);
    bxs(m, s, -18, -5, 11, 18, -3.6f, 3.0f, S->cFrame, 0);
    bxs(m, s, -22, -17, 12, 17, -2.6f, 2.2f, M_NOZ, 0);
    mfinish(m); return m;
  }
  Model *m = mnew(-21, 9, -52, 52, -4, 5);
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
  float wingScale;
  V3 wingTip[2];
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
  int jetStyle = CHASSIS_SPECS[ch].jetStyle;
  float tk = clampf(p->transformK, 0.0f, 1.0f);
  float te = tk * tk * (3.0f - 2.0f * tk);
  float torsoZ = (altForm == 1) ? lerpf(7.0f, 2.0f, te) : 7.0f;
  float headZ  = (altForm == 0) ? lerpf(33.0f, 22.0f, te) : lerpf(33.0f, 29.0f, te);
  // Apply roll around flight heading axis (rotX after rotY) so aircraft wings bank dramatically!
  x->pelvis = xf(m3mul(rotZ(p->yaw), m3mul(rotX(p->roll), rotY(p->pitch))), p->pos);
  x->torso  = xf_child(x->pelvis, vmul(v3(0, 0, torsoZ), ms), m3mul(rotZ(p->torsoYaw), rotY(p->torsoPitch)));
  x->head   = xf_child(x->torso,  vmul(v3(2, 0, headZ), ms), m3mul(rotZ(p->headYaw), rotY(p->headPitch)));
  x->pack   = xf_child(x->torso,  vmul(v3(-12, 0, 20), ms), m3id());
  float wa = lerpf(-1.42f, 0.30f, p->wing), sw = lerpf(0.0f, -0.35f, p->wing);
  float wFlat = 0.0f;
  float wsTarget = 1.0f;
  if (altForm == 0 && te > 0.01f) {
    // Distinct horizontal wide swept supersonic aircraft wings per national jetStyle!
    float swJet = (jetStyle == 2) ? -0.62f : ((jetStyle == 1 || jetStyle == 5) ? -0.25f : -0.48f);
    wa = lerpf(wa, -0.02f, te);
    sw = lerpf(sw, swJet, te);
    wFlat = -1.52f * te; // flatten wing chord horizontally into the flight plane!
    wsTarget = (jetStyle == 2) ? 1.40f : ((jetStyle == 3) ? 1.36f : ((jetStyle == 1 || jetStyle == 5) ? 1.28f : 1.32f));
  } else if (altForm == 1 && te > 0.01f) {
    // Heavy side armored skirt fins in tank mode
    wa = lerpf(wa, -0.85f, te);
    sw = lerpf(sw, 0.10f, te);
  }
  x->wingScale = lerpf(1.0f, wsTarget, te);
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
    // rotY(wFlat) pitches wing flat horizontally in jet mode; rotZ(-sg*sw) sweeps negative sw cleanly aft!
    float waS = wa, swS = sw, wFlatS = wFlat;
    float tipSpan = (CHASSIS_SPECS[ch].wingStyle == 1) ? 58.0f : ((CHASSIS_SPECS[ch].wingStyle == 3) ? 54.0f : 44.0f);
    if (CHASSIS_SPECS[ch].wingStyle == 2) {
      if (s == 0) {
        // Towering Nu-style asymmetric 6-blade Fin-Funnel rack angled dramatically up in biped, flat in jet mode
        waS = lerpf(0.32f, -0.02f, te);
        swS = lerpf(-0.18f, -0.44f, te);
        wFlatS = lerpf(-0.65f, -1.52f, te);
        tipSpan = 53.0f;
      } else {
        tipSpan = 36.0f;
      }
    }
    x->wing[s]  = xf_child(x->pack, vmul(v3(-5, sg * 11, 8), ms), m3mul(rotY(wFlatS), m3mul(rotX(sg * waS), rotZ(-sg * swS))));
    x->wingTip[s] = xf_pt(x->wing[s], vmul(v3(-14.0f, sg * tipSpan, 0), ms * x->wingScale));
  }
  float muzZ = (CHASSIS_SPECS[ch].weaponStyle == 5) ? ((CHASSIS_SPECS[ch].wingStyle == 2) ? -64.0f : -56.0f) :
               (CHASSIS_SPECS[ch].weaponStyle == 2) ? -63.0f : (CHASSIS_SPECS[ch].weaponStyle == 1 ? -53.0f : -42.0f);
  x->muzzle    = xf_pt(x->farm[1], vmul(v3(0, 0, muzZ), ms));
  x->muzzleDir = m3v(x->farm[1].R, v3(0, 0, -1));
  x->chest     = xf_pt(x->torso, vmul(v3(8, 0, 20), ms));
  x->podTip    = xf_pt(x->torso, vmul(v3(9, -19, 36), ms));
  x->podTipR   = xf_pt(x->torso, vmul(v3(9,  19, 36), ms));
  V3 jetAft    = m3v(rotZ(p->yaw), v3(-1.0f, 0.0f, 0.0f));
  int jetNoz   = (altForm == 0 && te > 0.5f);
  for (int s = 0; s < 2; s++) {
    float sg = s ? 1.0f : -1.0f;
    x->noz[s]     = xf_pt(x->pack, vmul(v3(-8.5f, sg * 6.5f, -18), ms));
    x->nozDir[s]  = jetNoz ? jetAft : m3v(x->pack.R, vnorm(v3(-0.25f, 0, -1)));
    x->noz[2 + s] = xf_pt(x->shin[s], vmul(v3(-9, 0, -34), ms));
    x->nozDir[2 + s] = jetNoz ? jetAft : m3v(x->shin[s].R, vnorm(v3(-0.20f, 0, -1)));
    x->noz[4 + s] = xf_pt(x->wing[s], vmul(v3(-19, sg * 15, 0), ms * x->wingScale));
    x->nozDir[4 + s] = jetNoz ? jetAft : m3v(x->wing[s].R, v3(-1, 0, 0));
    x->noz[6 + s] = xf_pt(x->foot[s], vmul(v3(0, 0, -8.5f), ms));
    x->nozDir[6 + s] = jetNoz ? jetAft : m3v(x->foot[s].R, v3(0, 0, -1));
  }
}

static void mech_draw(const MechXf *x, ChassisType ch, int shadowOnly) {
  const MechModels *M = &g_mechs[ch];
  float baseScale = CHASSIS_SPECS[ch].scale;
  mscale = baseScale;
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
  }
  mscale = baseScale * (x->wingScale > 0.01f ? x->wingScale : 1.0f);
  for (int s = 0; s < 2; s++) {
    draw_model(M->wing[s], x->wing[s],  O_MECH, shadowOnly);
  }
  mscale = 1.0f;
}

// Compute complete procedural pose for walking, crouching, hovering, dashing, transforming (Supersonic Aircraft/Tank), and aiming!
static void mech_compute_pose(MechPose *p, ChassisType ch, float gx, float gy, float alt,
                              float yaw, float torsoYaw, float walkPhase, float moveSpeed,
                              float crouchK, float airK, float pitchIn, float rollIn,
                              float wingK, float recoil, float transformK, int aim, V3 aimAt) {
  memset(p, 0, sizeof *p);
  float ms = CHASSIS_SPECS[ch].scale;
  int altForm = CHASSIS_SPECS[ch].altForm;
  int jetStyle = CHASSIS_SPECS[ch].jetStyle;
  float tk = clampf(transformK, 0.0f, 1.0f);
  float te = tk * tk * (3.0f - 2.0f * tk);

  float hipBase = lerpf(62.0f, 34.0f, crouchK);
  float walkBob = (1.0f - airK) * (1.0f - te) * clampf(moveSpeed / 70.0f, 0.0f, 1.0f) * fabsf(cosf(walkPhase)) * 4.5f;
  float hipH = lerpf(hipBase - walkBob, 60.0f, airK);
  float hp, kn; leg_ik(hipH, &hp, &kn);

  float baseZ = (ANKLE_H + hipH + HIP_DROP) * ms + alt;
  float jetAlt = (jetStyle == 2 || jetStyle == 3) ? 36.0f : ((jetStyle == 1 || jetStyle == 5) ? 31.0f : 34.0f);
  float altZ  = (altForm == 0 ? jetAlt : 19.0f) * ms + alt;
  p->pos = v3(gx, gy, lerpf(baseZ, altZ, te));
  p->yaw = yaw;
  float jetPitch = (jetStyle == 2) ? 1.50f : ((jetStyle == 1 || jetStyle == 5) ? 1.45f : 1.48f);
  float maxBank = (jetStyle == 2) ? 0.66f : ((jetStyle == 1 || jetStyle == 5) ? 0.50f : 0.62f);
  float bankGain = (jetStyle == 2) ? 2.35f : ((jetStyle == 1 || jetStyle == 5) ? 1.85f : 2.10f);
  p->pitch = lerpf(pitchIn, altForm == 0 ? (jetPitch + pitchIn * 0.25f) : (pitchIn * 0.25f), te);
  p->roll = lerpf(rollIn, altForm == 0 ? clampf(rollIn * bankGain, -maxBank, maxBank) : (rollIn * 0.2f), te);
  p->torsoYaw = (altForm == 0) ? lerpf(torsoYaw, 0.0f, te) : torsoYaw;
  p->torsoPitch = lerpf(0.05f + 0.36f * crouchK + 0.12f * airK + 0.08f * clampf(moveSpeed / 90.0f, 0.0f, 1.0f),
                        altForm == 0 ? 0.04f : 0.14f, te);
  p->headYaw = clampf(p->torsoYaw * 0.45f, -0.55f, 0.55f);
  p->headPitch = lerpf(0.25f * crouchK, altForm == 0 ? -0.48f : 0.08f, te);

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
      // SUPERSONIC AIRCRAFT: Legs lock straight aft as twin Mach afterburner engine pods!
      float podSpread = (jetStyle == 1 || jetStyle == 5) ? 0.14f : 0.04f;
      p->hipP[s]  = lerpf(bipHip,  0.02f, te);
      p->knee[s]  = lerpf(bipKnee, 0.02f, te);
      p->hipR[s]  = lerpf(bipHipR, podSpread, te);
      p->footX[s] = lerpf(bipFoot, -1.48f, te);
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
    // Tuck shield flush under nose fuselage as pointed aerodynamic radome (uarm down-aft, farm forward!)
    p->shP[0] = lerpf(shP0, 0.65f, te);
    p->shR[0] = lerpf(shR0, 0.06f, te);
    p->elbow[0] = lerpf(elb0, 2.45f, te);
  } else {
    // Swing shield across tank turret front as heavy armor glacis/dozer!
    p->shP[0] = lerpf(shP0, 1.38f, te);
    p->shR[0] = lerpf(shR0, -0.15f, te);
    p->elbow[0] = lerpf(elb0, 0.22f, te);
  }
  // Right weapon arm: tuck parallel under fuselage as forward-firing nose autocannon/railgun in jet mode!
  p->shP[1] = lerpf(0.14f + 0.35f * crouchK - recoil * 0.38f, altForm == 0 ? (0.65f - recoil * 0.22f) : (0.14f + 0.35f * crouchK - recoil * 0.38f), te);
  p->shR[1] = lerpf(0.24f, altForm == 0 ? 0.06f : 0.14f, te);
  p->elbow[1] = aim ? (0.22f + recoil * 0.26f) : lerpf(0.42f, altForm == 0 ? (2.45f + recoil * 0.20f) : 0.42f, te);
  p->wing = (altForm == 0) ? maxf(wingK, te) : lerpf(wingK, 0.22f, te);
  p->transformK = tk;
  p->aim = aim;
  p->aimAt = aimAt;
}

#endif // MODELS_MECHS_H
