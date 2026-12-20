// Unified PBR-lite quantized material palette for Mechs, Infantry, Vehicles, Nature Props, and City Architecture.
#ifndef MODELS_MATERIALS_H
#define MODELS_MATERIALS_H

#include "../engine/vox.h"

enum {
  M_NONE = 0,
  // Hero Mech 1: Vanguard-07 (Blue / White / Red / Gold — inspired by voxel-pixel-film)
  M_FRAME, M_ARMOR, M_ARMORL, M_WHITE, M_RED, M_REDD, M_GUN, M_CYAN, M_NOZ, M_GOLD, M_DARK, M_HOT,
  // Hero Mech 2: Anvil-IV (Olive Heavy / Hazard Yellow / Orange Visor)
  M_OLIVE, M_OLIVED, M_HAZARD, M_AMBER,
  // Hero Mech 3: Kestrel-IX (Crimson / Graphite / Ice Visor)
  M_CRIMSON, M_GRAPHITE, M_STEEL,
  // Enemy Mechs & Vehicles (Gunmetal / Rust / Red-Orange Visor / Tank Olive)
  M_E_ARMOR, M_E_DARK, M_E_STRIPE, M_E_VISOR, M_BOSS_ARMOR, M_BOSS_CORE,
  // Infantry
  M_UNI, M_UNID, M_HELM, M_SKIN, M_BOOT, M_WEB, M_RIFLE, M_BLOODY, M_E_UNI, M_E_HELM,
  // Nature & Rural Props
  M_BARK, M_LEAF1, M_LEAF2, M_LEAF3, M_PINE1, M_PINE2,
  M_STRAW, M_STRAWD, M_TRED, M_TDARK, M_TIRE, M_WOOD, M_WOODD, M_CLOTH, M_CLOTH2, M_POLE, M_ROCKET, M_GLASS, M_CHROME,
  // City Buildings, Streets, Neon, and Rubble
  M_CONC1, M_CONC2, M_CONCD, M_BRICK, M_BRICKD, M_ROOF, M_BGLASS, M_BGLASS_LIT, M_BGLASS_WARM,
  M_NEON_CYAN, M_NEON_PINK, M_NEON_AMBER, M_LAMP_GLOW, M_CAR_BLUE, M_CAR_YELLOW, M_CAR_WHITE, M_RUBBLE, M_REBAR, M_SIGN_BG,
  M_SILO_METAL, M_BARN_RED,
  // New National Mechs & Biomes (Sunsea Desert, Europa Aegis, Red Foundry Winter)
  M_SAND_ARMOR, M_COPPER, M_COBALT, M_PLASMA,
  M_IVORY, M_ROYAL, M_EMERALD,
  M_RUST_RED, M_CHARCOAL, M_BRASS, M_FURNACE,
  M_SANDSTONE, M_SANDSTONED, M_SNOW_ROOF, M_SNOW_PINE, M_PALM_LEAF,
  // Living World: School, Village Cottages, Civilians, Umbrellas & Traffic Vehicles
  M_STUCCO, M_TILE_ROOF, M_SCHOOL_BUS, M_CIV_STUDENT, M_CIV_JACKET, M_CIV_FARMER,
  M_UMBRELLA_R, M_UMBRELLA_B, M_HEADLIGHT, M_TAILLIGHT, M_CLOCK_FACE, M_TRUCK_BOX, M_HAIR,
  // Red Alert Classics: Tesla, Prism, Ore Fields & Kirov Airship
  M_TESLA_ARC, M_PRISM_CRYSTAL, M_ORE_GOLD, M_ORE_RUBY, M_KIROV_RED, M_KIROV_GOLD,
  M_KV_BLIMP,
  // Gundam / Mobile Suit Archetypes
  M_MS_WHITE, M_MS_BLUE, M_MS_YELLOW, M_MS_PSYCHO, M_MS_ZEON_RED, M_MS_ZEON_PINK,
  M_MS_BLACK, M_MS_GOLD_FIN, M_MS_BEAM_PINK, M_MS_BEAM_GREEN, M_MS_TITAN,
  // Modern Military & Red Alert Advanced Structures/Units
  M_NAVY_GRAY, M_NAVY_DARK, M_STEALTH, M_OLIVE_DRAB, M_KHAKI, M_HARV_GOLD,
  M_SAM_WHITE, M_CHRONO_BLUE, M_RADAR_GREEN, M_SANDBAG, M_HELIPAD_YEL,
  // v7 Hong Kong Victoria Harbour & Pacific Rim Tribute
  M_HK_NEON_RED, M_HK_NEON_JADE, M_HK_NEON_BLUE, M_HK_NEON_GOLD, M_HK_NEON_MAG,
  M_HK_GLASS_DARK, M_HK_STEEL_BLUE, M_BAMBOO,
  M_KAIJU_SKIN, M_KAIJU_BIO, M_CONTAINER_RED, M_CONTAINER_ORG,
  M_JAEGER_PLASMA, M_JAEGER_VISOR,
  M_COUNT
};
_Static_assert(M_COUNT <= NMAT, "Material palette exceeds NMAT");

static void mats_init(void) {
  // Vanguard-07
  mat_set(M_FRAME,   0x1a1d25, 0.20f, 16, 0.0f, 0.45f);
  mat_set(M_ARMOR,   0x30405c, 0.40f, 26, 0.0f, 0.70f);
  mat_set(M_ARMORL,  0xcdd6e0, 0.45f, 30, 0.0f, 0.40f);
  mat_set(M_WHITE,   0xeef1f4, 0.35f, 30, 0.0f, 0.30f);
  mat_set(M_RED,     0xdb3a1c, 0.45f, 28, 0.0f, 0.35f);
  mat_set(M_REDD,    0x9b2412, 0.30f, 20, 0.0f, 0.30f);
  mat_set(M_GUN,     0x1d2027, 0.70f, 44, 0.0f, 0.50f);
  mat_set(M_CYAN,    0x8ff8ff, 0.00f,  1, 2.3f, 0.00f);
  mat_set(M_NOZ,     0x0e0f12, 0.10f,  8, 0.0f, 0.10f);
  mat_set(M_GOLD,    0xe2b23c, 0.90f, 36, 0.0f, 0.30f);
  mat_set(M_DARK,    0x15171c, 0.10f,  8, 0.0f, 0.15f);
  mat_set(M_HOT,     0xffc070, 0.00f,  1, 2.6f, 0.00f);

  // Anvil-IV
  mat_set(M_OLIVE,   0x4c5c3c, 0.30f, 20, 0.0f, 0.50f);
  mat_set(M_OLIVED,  0x2d3724, 0.25f, 16, 0.0f, 0.40f);
  mat_set(M_HAZARD,  0xebb424, 0.45f, 28, 0.0f, 0.35f);
  mat_set(M_AMBER,   0xffb840, 0.00f,  1, 2.4f, 0.00f);

  // Kestrel-IX
  mat_set(M_CRIMSON, 0xb8202a, 0.50f, 32, 0.0f, 0.55f);
  mat_set(M_GRAPHITE,0x2b303a, 0.55f, 36, 0.0f, 0.65f);
  mat_set(M_STEEL,   0x8c9aa8, 0.65f, 38, 0.0f, 0.50f);

  // Enemy Mechs / Tanks / Boss
  mat_set(M_E_ARMOR, 0x3b3f44, 0.35f, 22, 0.0f, 0.50f);
  mat_set(M_E_DARK,  0x222428, 0.25f, 16, 0.0f, 0.35f);
  mat_set(M_E_STRIPE,0xc95a22, 0.35f, 22, 0.0f, 0.30f);
  mat_set(M_E_VISOR, 0xff3820, 0.00f,  1, 2.4f, 0.00f);
  mat_set(M_BOSS_ARMOR, 0x262932, 0.50f, 32, 0.0f, 0.65f);
  mat_set(M_BOSS_CORE,  0xff5522, 0.00f,  1, 2.8f, 0.00f);

  // Infantry
  mat_set(M_UNI,     0x4b5a32, 0.05f,  8, 0.0f, 0.25f);
  mat_set(M_UNID,    0x35411f, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_HELM,    0x2c3620, 0.25f, 18, 0.0f, 0.30f);
  mat_set(M_SKIN,    0xe0a37c, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_BOOT,    0x1e1a17, 0.10f,  8, 0.0f, 0.10f);
  mat_set(M_WEB,     0x8a7a4c, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_RIFLE,   0x15151a, 0.50f, 30, 0.0f, 0.30f);
  mat_set(M_BLOODY,  0x8e0a10, 0.50f, 30, 0.0f, 0.10f);
  mat_set(M_E_UNI,   0x544a3c, 0.05f,  8, 0.0f, 0.25f);
  mat_set(M_E_HELM,  0x36322d, 0.25f, 18, 0.0f, 0.30f);

  // Nature & Rural Props
  mat_set(M_BARK,    0xb9b5a0, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_LEAF1,   0x1f5a36, 0.05f,  8, 0.0f, 0.30f);
  mat_set(M_LEAF2,   0x3b8f3a, 0.08f, 10, 0.0f, 0.30f);
  mat_set(M_LEAF3,   0x9fd14a, 0.10f, 10, 0.0f, 0.30f);
  mat_set(M_PINE1,   0x173c2a, 0.05f,  8, 0.0f, 0.25f);
  mat_set(M_PINE2,   0x285c3a, 0.08f, 10, 0.0f, 0.28f);
  mat_set(M_STRAW,   0xe8c460, 0.10f, 10, 0.0f, 0.30f);
  mat_set(M_STRAWD,  0xb98a2e, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_TRED,    0xd22f22, 0.55f, 30, 0.0f, 0.40f);
  mat_set(M_TDARK,   0x25272c, 0.30f, 20, 0.0f, 0.30f);
  mat_set(M_TIRE,    0x17171a, 0.05f,  8, 0.0f, 0.15f);
  mat_set(M_WOOD,    0x7a5a3a, 0.05f,  8, 0.0f, 0.20f);
  mat_set(M_WOODD,   0x4f3822, 0.05f,  8, 0.0f, 0.15f);
  mat_set(M_CLOTH,   0x3b62a8, 0.05f,  8, 0.0f, 0.25f);
  mat_set(M_CLOTH2,  0xc9463a, 0.05f,  8, 0.0f, 0.25f);
  mat_set(M_POLE,    0x9a9488, 0.10f, 10, 0.0f, 0.20f);
  mat_set(M_ROCKET,  0x596046, 0.30f, 20, 0.0f, 0.30f);
  mat_set(M_GLASS,   0x9fd8ee, 0.90f, 50, 0.0f, 0.60f);
  mat_set(M_CHROME,  0xcfd6dc, 0.90f, 50, 0.0f, 0.50f);

  // City Architecture & Streets
  mat_set(M_CONC1,   0xb4b6b8, 0.12f, 12, 0.0f, 0.25f);
  mat_set(M_CONC2,   0x8c9096, 0.12f, 12, 0.0f, 0.25f);
  mat_set(M_CONCD,   0x585c62, 0.10f, 10, 0.0f, 0.20f);
  mat_set(M_BRICK,   0xa8553c, 0.08f, 10, 0.0f, 0.20f);
  mat_set(M_BRICKD,  0x743828, 0.08f, 10, 0.0f, 0.18f);
  mat_set(M_ROOF,    0x454a52, 0.12f, 12, 0.0f, 0.25f);
  mat_set(M_BGLASS,  0x4c7896, 0.95f, 48, 0.0f, 0.70f);
  mat_set(M_BGLASS_LIT,  0x84d8f2, 0.60f, 36, 0.0f, 0.40f);
  mat_set(M_BGLASS_WARM, 0xffd27a, 0.40f, 28, 0.0f, 0.30f);
  mat_set(M_NEON_CYAN,   0x4cf6ff, 0.00f,  1, 1.8f, 0.00f);
  mat_set(M_NEON_PINK,   0xff4488, 0.00f,  1, 1.8f, 0.00f);
  mat_set(M_NEON_AMBER,  0xffaa28, 0.00f,  1, 1.8f, 0.00f);
  mat_set(M_LAMP_GLOW,   0xffe296, 0.00f,  1, 0.4f, 0.00f);
  mat_set(M_CAR_BLUE,    0x3a6494, 0.70f, 36, 0.0f, 0.45f);
  mat_set(M_CAR_YELLOW,  0xdca828, 0.65f, 34, 0.0f, 0.40f);
  mat_set(M_CAR_WHITE,   0xdcdde0, 0.60f, 32, 0.0f, 0.40f);
  mat_set(M_RUBBLE,      0x6b6863, 0.08f,  8, 0.0f, 0.18f);
  mat_set(M_REBAR,       0x4e3528, 0.40f, 20, 0.0f, 0.30f);
  mat_set(M_SIGN_BG,     0x1c202a, 0.20f, 16, 0.0f, 0.25f);
  mat_set(M_SILO_METAL,  0xb8c0c8, 0.75f, 38, 0.0f, 0.45f);
  mat_set(M_BARN_RED,    0x9e3024, 0.15f, 12, 0.0f, 0.25f);

  // Sunsea Coalition (Solaris-V / Pharaoh-Titan / Sandstone Bastions)
  mat_set(M_SAND_ARMOR,  0xdcb874, 0.35f, 24, 0.0f, 0.40f);
  mat_set(M_COPPER,      0xc46b32, 0.85f, 36, 0.0f, 0.45f);
  mat_set(M_COBALT,      0x20548c, 0.45f, 28, 0.0f, 0.55f);
  mat_set(M_PLASMA,      0xff8c28, 0.00f,  1, 2.7f, 0.00f);

  // Europa Aegis Union (Paladin-XII)
  mat_set(M_IVORY,       0xf2eee2, 0.40f, 28, 0.0f, 0.35f);
  mat_set(M_ROYAL,       0x1f3a78, 0.48f, 30, 0.0f, 0.60f);
  mat_set(M_EMERALD,     0x4cf0a4, 0.00f,  1, 2.4f, 0.00f);

  // Red Foundry Republic (Kiln-VIII / Tsar-Vulcan / Winter Mills)
  mat_set(M_RUST_RED,    0x9e281c, 0.35f, 22, 0.0f, 0.45f);
  mat_set(M_CHARCOAL,    0x272a2e, 0.40f, 24, 0.0f, 0.50f);
  mat_set(M_BRASS,       0xd6a038, 0.85f, 34, 0.0f, 0.40f);
  mat_set(M_FURNACE,     0xff5e1a, 0.00f,  1, 2.7f, 0.00f);

  // Desert & Winter Architecture / Trees
  mat_set(M_SANDSTONE,   0xd6b078, 0.10f, 10, 0.0f, 0.22f);
  mat_set(M_SANDSTONED,  0xa68050, 0.08f,  8, 0.0f, 0.18f);
  mat_set(M_SNOW_ROOF,   0xe4ecf4, 0.25f, 16, 0.0f, 0.35f);
  mat_set(M_SNOW_PINE,   0xd0dfea, 0.20f, 14, 0.0f, 0.30f);
  mat_set(M_PALM_LEAF,   0x4c9436, 0.12f, 12, 0.0f, 0.30f);

  // Living World: School, Cottages, Civilians, Umbrellas & Traffic
  mat_set(M_STUCCO,      0xede2cb, 0.10f, 10, 0.0f, 0.24f);
  mat_set(M_TILE_ROOF,   0xb84a2c, 0.18f, 14, 0.0f, 0.26f);
  mat_set(M_SCHOOL_BUS,  0xf0b220, 0.55f, 30, 0.0f, 0.40f);
  mat_set(M_CIV_STUDENT, 0x243b68, 0.10f, 10, 0.0f, 0.28f);
  mat_set(M_CIV_JACKET,  0x2c787e, 0.12f, 12, 0.0f, 0.28f);
  mat_set(M_CIV_FARMER,  0x466896, 0.08f, 10, 0.0f, 0.24f);
  mat_set(M_UMBRELLA_R,  0xdd3438, 0.45f, 24, 0.0f, 0.35f);
  mat_set(M_UMBRELLA_B,  0x36a2e8, 0.45f, 24, 0.0f, 0.35f);
  mat_set(M_HEADLIGHT,   0xfff2ba, 0.00f,  1, 0.35f, 0.00f);
  mat_set(M_TAILLIGHT,   0xff2c24, 0.00f,  1, 0.45f, 0.00f);
  mat_set(M_CLOCK_FACE,  0xf8f4e2, 0.15f, 12, 0.25f, 0.10f);
  mat_set(M_TRUCK_BOX,   0xd6dee6, 0.35f, 22, 0.0f, 0.35f);
  mat_set(M_HAIR,        0x261e18, 0.12f, 12, 0.0f, 0.20f);

  // Red Alert Classics
  mat_set(M_TESLA_ARC,     0x90f8ff, 0.00f,  1, 2.8f, 0.00f);
  mat_set(M_PRISM_CRYSTAL, 0xfff8cc, 0.25f, 24, 2.9f, 0.00f);
  mat_set(M_ORE_GOLD,      0xffcc22, 0.95f, 44, 0.85f, 0.35f);
  mat_set(M_ORE_RUBY,      0xff3868, 0.95f, 44, 0.95f, 0.35f);
  mat_set(M_KIROV_RED,     0xb8221e, 0.45f, 26, 0.0f, 0.45f);
  mat_set(M_KIROV_GOLD,    0xf0ba32, 0.80f, 36, 0.0f, 0.35f);
  mat_set(M_KV_BLIMP,      0x5e768e, 0.18f, 14, 0.0f, 0.45f);

  // Gundam / Mobile Suit Archetypes
  mat_set(M_MS_WHITE,      0xf4f7fa, 0.45f, 30, 0.00f, 0.45f);
  mat_set(M_MS_BLUE,       0x1e4ea8, 0.50f, 32, 0.00f, 0.65f);
  mat_set(M_MS_YELLOW,     0xf2c22e, 0.55f, 30, 0.00f, 0.40f);
  mat_set(M_MS_PSYCHO,     0xff2c6a, 0.20f, 16, 2.70f, 0.00f);
  mat_set(M_MS_ZEON_RED,   0xb0303a, 0.45f, 28, 0.00f, 0.55f);
  mat_set(M_MS_ZEON_PINK,  0xd9686e, 0.40f, 26, 0.00f, 0.50f);
  mat_set(M_MS_BLACK,      0x1c1f28, 0.60f, 38, 0.00f, 0.70f);
  mat_set(M_MS_GOLD_FIN,   0xf5cc48, 0.92f, 44, 0.35f, 0.40f);
  mat_set(M_MS_BEAM_PINK,  0xff52b8, 0.00f,  1, 2.90f, 0.00f);
  mat_set(M_MS_BEAM_GREEN, 0x4cffb0, 0.00f,  1, 2.80f, 0.00f);
  mat_set(M_MS_TITAN,      0x3b4860, 0.55f, 34, 0.00f, 0.55f);

  // Modern Military & Red Alert Advanced Structures/Units
  mat_set(M_NAVY_GRAY,     0x6a7682, 0.38f, 22, 0.00f, 0.35f);
  mat_set(M_NAVY_DARK,     0x3a434d, 0.30f, 18, 0.00f, 0.28f);
  mat_set(M_STEALTH,       0x20242c, 0.22f, 20, 0.00f, 0.40f);
  mat_set(M_OLIVE_DRAB,    0x56623e, 0.20f, 14, 0.00f, 0.32f);
  mat_set(M_KHAKI,         0xbca97c, 0.14f, 10, 0.00f, 0.25f);
  mat_set(M_HARV_GOLD,     0xe6a820, 0.65f, 34, 0.10f, 0.38f);
  mat_set(M_SAM_WHITE,     0xe6eaee, 0.40f, 26, 0.00f, 0.35f);
  mat_set(M_CHRONO_BLUE,   0x4ce0ff, 0.25f, 20, 2.85f, 0.00f);
  mat_set(M_RADAR_GREEN,   0x38ff8c, 0.00f,  1, 2.30f, 0.00f);
  mat_set(M_SANDBAG,       0xa6946c, 0.05f,  6, 0.00f, 0.20f);
  mat_set(M_HELIPAD_YEL,   0xf4c830, 0.20f, 12, 0.25f, 0.15f);

  // v7 Hong Kong Neon, Victoria Harbour Architecture, Bamboo Scaffolding & Pacific Rim Kaiju/Jaeger
  mat_set(M_HK_NEON_RED,   0xf02444, 0.05f,  6, 1.05f, 0.00f);
  mat_set(M_HK_NEON_JADE,  0x1de890, 0.05f,  6, 1.00f, 0.00f);
  mat_set(M_HK_NEON_BLUE,  0x24b8f8, 0.05f,  6, 1.05f, 0.00f);
  mat_set(M_HK_NEON_GOLD,  0xf4be26, 0.05f,  6, 0.95f, 0.00f);
  mat_set(M_HK_NEON_MAG,   0xdc30ec, 0.05f,  6, 1.05f, 0.00f);
  mat_set(M_HK_GLASS_DARK, 0x162230, 0.92f, 52, 0.04f, 0.78f);
  mat_set(M_HK_STEEL_BLUE, 0x7cb4d4, 0.80f, 44, 0.36f, 0.64f);
  mat_set(M_BAMBOO,        0xa68e50, 0.08f,  8, 0.00f, 0.22f);
  mat_set(M_KAIJU_SKIN,    0x162630, 0.42f, 28, 0.00f, 0.48f);
  mat_set(M_KAIJU_BIO,     0x20e6f8, 0.15f, 12, 1.45f, 0.00f);
  mat_set(M_CONTAINER_RED, 0xb83028, 0.25f, 16, 0.00f, 0.30f);
  mat_set(M_CONTAINER_ORG, 0xd86c22, 0.25f, 16, 0.00f, 0.30f);
  mat_set(M_JAEGER_PLASMA, 0xff9a28, 0.00f,  1, 2.95f, 0.00f);
  mat_set(M_JAEGER_VISOR,  0xffe668, 0.15f, 16, 2.25f, 0.00f);
}

// Adjust city/school/cottage windows, streetlights & car headlights from live nightFactor (covers Night, Dusk, Rain & Storm!)
static void mats_update_tod(void) {
  float nf = clampf(nightFactor, 0.0f, 1.0f);
  if (nf < 0.20f) {
    mats[M_BGLASS_LIT].emis  = 0.0f;
    mats[M_BGLASS_WARM].emis = 0.0f;
    mats[M_LAMP_GLOW].emis   = 0.25f;
    mats[M_NEON_CYAN].emis   = 1.15f;
    mats[M_NEON_PINK].emis   = 1.15f;
    mats[M_NEON_AMBER].emis  = 1.15f;
    mats[M_HEADLIGHT].emis   = 0.25f;
    mats[M_TAILLIGHT].emis   = 0.35f;
    mats[M_CLOCK_FACE].emis  = 0.15f;
    mats[M_HK_NEON_RED].emis  = 0.55f; mats[M_HK_NEON_JADE].emis = 0.50f;
    mats[M_HK_NEON_BLUE].emis = 0.55f; mats[M_HK_NEON_GOLD].emis = 0.48f; mats[M_HK_NEON_MAG].emis = 0.55f;
    mats[M_KAIJU_BIO].emis    = 1.10f;
  } else if (nf < 0.75f) {
    mats[M_BGLASS_LIT].emis  = 0.78f;
    mats[M_BGLASS_WARM].emis = 1.32f;
    mats[M_LAMP_GLOW].emis   = 1.85f;
    mats[M_NEON_CYAN].emis   = 1.90f;
    mats[M_NEON_PINK].emis   = 1.90f;
    mats[M_NEON_AMBER].emis  = 1.90f;
    mats[M_HEADLIGHT].emis   = 1.95f;
    mats[M_TAILLIGHT].emis   = 1.65f;
    mats[M_CLOCK_FACE].emis  = 0.85f;
    mats[M_HK_NEON_RED].emis  = 0.95f; mats[M_HK_NEON_JADE].emis = 0.92f;
    mats[M_HK_NEON_BLUE].emis = 0.95f; mats[M_HK_NEON_GOLD].emis = 0.88f; mats[M_HK_NEON_MAG].emis = 0.95f;
    mats[M_KAIJU_BIO].emis    = 1.32f;
  } else {
    mats[M_BGLASS_LIT].emis  = 1.35f;
    mats[M_BGLASS_WARM].emis = 1.80f;
    mats[M_LAMP_GLOW].emis   = 2.60f;
    mats[M_NEON_CYAN].emis   = 2.50f;
    mats[M_NEON_PINK].emis   = 2.50f;
    mats[M_NEON_AMBER].emis  = 2.40f;
    mats[M_HEADLIGHT].emis   = 2.65f;
    mats[M_TAILLIGHT].emis   = 2.15f;
    mats[M_CLOCK_FACE].emis  = 1.35f;
    mats[M_HK_NEON_RED].emis  = 1.28f; mats[M_HK_NEON_JADE].emis = 1.22f;
    mats[M_HK_NEON_BLUE].emis = 1.26f; mats[M_HK_NEON_GOLD].emis = 1.18f; mats[M_HK_NEON_MAG].emis = 1.28f;
    mats[M_KAIJU_BIO].emis    = 1.55f;
  }
}

#endif // MODELS_MATERIALS_H
