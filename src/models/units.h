// Articulated Voxel Infantry (Rifle + RPG), Civilians, Traffic, Red Alert Heavy Armor, Modern Military & Naval/Air Units.
#ifndef MODELS_UNITS_H
#define MODELS_UNITS_H

#include "mechs.h"

#define HS 0.68f // Crisp Red Alert 2 miniature infantry & civilian scale!

static Model *H_torso, *H_head, *H_leg, *H_arm, *H_rifle, *H_rpg;
static Model *H_civ_torso[3], *H_civ_head[3], *H_umbrella[2];
static Model *V_apc_hull, *V_apc_turret, *V_apc_wreck;
static Model *V_tank_hull, *V_tank_turret, *V_tank_wreck;
static Model *V_apoc_hull, *V_apoc_turret, *V_apoc_wreck;
static Model *V_prism_hull, *V_prism_turret, *V_prism_wreck;
static Model *V_kirov_body, *V_kirov_prop;
static Model *V_bus, *V_truck, *V_sedan[3], *V_pickup, *V_civ_wreck;
// Modern Military & Red Alert Expansion Units
static Model *V_harv_hull, *V_harv_wreck;
static Model *V_mlrs_hull, *V_mlrs_pod, *V_mlrs_wreck;
static Model *V_sam_hull, *V_sam_pod, *V_sam_wreck;
static Model *V_heli_body, *V_heli_rotor, *V_heli_tailrot;
static Model *V_stealth_wing;
static Model *V_destroyer, *V_ship_radar;
static Model *V_drone;

static void units_models_build(void) {
  // ---- Infantry (shared models, team tint or enemy uniform)
  H_torso = mnew(-4, 3, -3, 3, 0, 8);
  BX(H_torso, -1.5f, 1.5f, -2.5f, 2.5f, 0, 7, M_UNI);
  PT(H_torso, -2, 2, -3, 3, 0, 1, M_WEB);
  PT(H_torso, 0.5f, 2, -3, 3, 3, 5, M_WEB);
  BX(H_torso, -3.2f, -1.5f, -2, 2, 1.5f, 6.5f, M_UNID);
  mfinish(H_torso);

  H_head = mnew(-3, 4, -3, 3, 0, 6);
  BX(H_head, -1.5f, 1.5f, -1.5f, 1.5f, 0, 3, M_SKIN);
  BX(H_head, -2.2f, 2.2f, -2.2f, 2.2f, 2.0f, 4.4f, M_HELM);
  BX(H_head, 1.5f, 3, -1.6f, 1.6f, 2.0f, 2.9f, M_HELM);
  mfinish(H_head);

  H_leg = mnew(-2, 3, -2, 2, -10, 1);
  BX(H_leg, -1, 1, -1, 1, -9, 0, M_UNID);
  BX(H_leg, -1, 2, -1, 1, -9.6f, -7.2f, M_BOOT);
  mfinish(H_leg);

  H_arm = mnew(-2, 2, -2, 2, -7, 1);
  BX(H_arm, -0.9f, 0.9f, -0.9f, 0.9f, -6, 0, M_UNI);
  PT(H_arm, -1, 1, -1, 1, -6, -5, M_SKIN);
  mfinish(H_arm);

  H_rifle = mnew(-4, 10, -1, 1, -2, 2);
  BX(H_rifle, -2, 8.5f, -0.5f, 0.5f, 0, 1, M_RIFLE);
  BX(H_rifle, -3.5f, -1, -0.5f, 0.5f, -1, 1, M_WOOD);
  mfinish(H_rifle);

  H_rpg = mnew(-7, 12, -2, 2, -2, 3);
  BX(H_rpg, -6, 7, -0.8f, 0.8f, 0, 1.6f, M_ROCKET);
  mell(H_rpg, 8.5f, 0, 0.8f, 2.4f, 1.3f, 1.3f, M_UNID, 0);
  BX(H_rpg, -7, -5, -1.2f, 1.2f, -0.4f, 2, M_TDARK);
  mfinish(H_rpg);

  // ---- Armored Personnel Carrier (APC) — 6-wheeled tactical vehicle + rotating turret
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-24, 25, -14, 14, 0, 22);
    int body = burnt ? M_DARK : M_E_ARMOR;
    int dark = burnt ? M_NOZ  : M_E_DARK;
    int strp = burnt ? M_TDARK : M_E_STRIPE;
    int gl   = burnt ? M_NOZ  : M_GLASS;
    // 6 heavy wheels
    for (int s = -1; s <= 1; s += 2) {
      for (int w = 0; w < 3; w++) {
        float wx = -14.0f + w * 14.0f;
        mcap(m, v3(wx, s * 8.5f, 5.2f), v3(wx, s * 11.8f, 5.2f), 5.0f, M_TIRE, 0);
        mell(m, wx, s * 12.2f, 5.2f, 2.2f, 1.0f, 2.2f, dark, 0);
      }
    }
    // Sloped armored hull
    BX(m, -21, 21, -9.5f, 9.5f, 5, 16, body);
    mplane(m, 10, 23, -10, 10, 9, 18, v3(17, 0, 16), vnorm(v3(1, 0, 0.9f)), 0, 2);
    mplane(m, -23, -14, -10, 10, 9, 18, v3(-19, 0, 16), vnorm(v3(-1, 0, 1.2f)), 0, 2);
    BX(m, 9, 18, -7, 7, 11, 15, gl); // armored windshield slit
    PT(m, -21, 21, -10, 10, 10, 11.5f, strp);
    BX(m, 20.5f, 21.8f, -7, -4.5f, 7.5f, 9.5f, burnt ? M_DARK : M_AMBER);
    BX(m, 20.5f, 21.8f,  4.5f, 7, 7.5f, 9.5f, burnt ? M_DARK : M_AMBER);
    BX(m, -21.8f, -20.5f, -7, -5, 8, 10, burnt ? M_DARK : M_RED);
    BX(m, -21.8f, -20.5f,  5,  7, 8, 10, burnt ? M_DARK : M_RED);
    mfinish(m);
    if (!burnt) V_apc_hull = m; else V_apc_wreck = m;
  }
  V_apc_turret = mnew(-8, 22, -7, 7, 0, 9);
  BX(V_apc_turret, -6, 6, -5.5f, 5.5f, 0, 6.5f, M_E_DARK);
  PT(V_apc_turret, -6, 6, -6, 6, 4.5f, 6.8f, M_E_ARMOR);
  mcap(V_apc_turret, v3(4, 0, 3.6f), v3(20, 0, 3.6f), 1.4f, M_GUN, 0);
  BX(V_apc_turret, -2, 3, -2, 2, 6, 8, M_E_VISOR);
  mfinish(V_apc_turret);

  // ---- Main Battle Tank — wide tracks, sloped glacis, heavy rotating turret + 120mm cannon
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-30, 31, -19, 19, 0, 18);
    int body = burnt ? M_DARK : M_OLIVED;
    int armor = burnt ? M_NOZ : M_OLIVE;
    int strp = burnt ? M_TDARK : M_E_STRIPE;
    // Left & right armored tracks
    for (int s = -1; s <= 1; s += 2) {
      float ya = s > 0 ? 9.5f : -16.5f, yb = s > 0 ? 16.5f : -9.5f;
      BX(m, -26, 26, ya, yb, 0.5f, 9.5f, M_TIRE);
      BX(m, -27, 27, ya - 0.5f, yb + 0.5f, 8.5f, 11.5f, body); // track skirt
      for (int w = -20; w <= 20; w += 8) {
        mell(m, (float)w, s * 13.5f, 4.5f, 3.2f, 3.6f, 3.2f, M_TDARK, 0);
      }
    }
    // Sloped tank hull
    BX(m, -24, 24, -10.5f, 10.5f, 4, 14.5f, armor);
    mplane(m, 12, 26, -12, 12, 8, 16, v3(19, 0, 14.5f), vnorm(v3(1, 0, 1.35f)), 0, 2);
    PT(m, -24, 18, -11, 11, 13.5f, 15.0f, body);
    PT(m, -22, -10, -8, 8, 13.8f, 15.2f, M_DARK); // rear engine grille
    PT(m, -6, 6, -11, 11, 9, 11, strp);
    mfinish(m);
    if (!burnt) V_tank_hull = m; else V_tank_wreck = m;
  }
  V_tank_turret = mnew(-16, 44, -13, 13, 0, 13);
  BX(V_tank_turret, -14, 12, -11, 11, 0, 9.5f, M_OLIVE);
  mplane(V_tank_turret, 4, 14, -12, 12, 0, 11, v3(10, 0, 9), vnorm(v3(1, 0, 0.9f)), 0, 2);
  mplane(V_tank_turret, -15, 13, 6, 12, 0, 11, v3(0, 10.5f, 7), vnorm(v3(0, 1, 0.8f)), 0, 2);
  mplane(V_tank_turret, -15, 13, -12, -6, 0, 11, v3(0, -10.5f, 7), vnorm(v3(0, -1, 0.8f)), 0, 2);
  PT(V_tank_turret, -14, -8, -9, 9, 5, 9.8f, M_E_STRIPE);
  BX(V_tank_turret, -6, 4, -5, 5, 9.5f, 11.8f, M_OLIVED); // cupola
  BX(V_tank_turret, 2, 6, -3, 3, 9.5f, 11.4f, M_E_VISOR); // targeting optic
  // 120mm cannon barrel + fume extractor
  mcap(V_tank_turret, v3(9, 0, 4.8f), v3(42, 0, 4.8f), 1.9f, M_GUN, 0);
  mcap(V_tank_turret, v3(21, 0, 4.8f), v3(28, 0, 4.8f), 2.8f, M_OLIVED, 0);
  mfinish(V_tank_turret);

  // ---- Living Civilians (0=Student w/ backpack, 1=City Commuter, 2=Countryside Farmer w/ straw hat)
  int civBody[3] = {M_CIV_STUDENT, M_CIV_JACKET, M_CIV_FARMER};
  for (int c = 0; c < 3; c++) {
    Model *mt = mnew(-4, 3, -3, 3, 0, 8);
    BX(mt, -1.5f, 1.5f, -2.4f, 2.4f, 0, 7, civBody[c]);
    if (c == 0) {
      PT(mt, -1.6f, 1.6f, -2.5f, 2.5f, 5.2f, 7.2f, M_WHITE); // crisp school uniform collar
      BX(mt, -3.5f, -1.5f, -1.9f, 1.9f, 1.2f, 6.4f, M_RED);  // student backpack!
    } else if (c == 1) {
      PT(mt, 0.4f, 1.8f, -1.2f, 1.2f, 1.5f, 6.8f, M_WHITE);  // commuter shirt/scarf
    } else {
      PT(mt, -1.6f, 1.6f, -2.5f, 2.5f, 4.5f, 7.2f, M_CLOTH2); // farmer plaid shirt
    }
    mfinish(mt); H_civ_torso[c] = mt;

    Model *mh = mnew(-4, 4, -4, 4, 0, 6);
    BX(mh, -1.5f, 1.5f, -1.5f, 1.5f, 0, 3.2f, M_SKIN);
    if (c == 2) {
      // Wide rural straw sun hat!
      mcyl(mh, 0, 0, 2.8f, 3.8f, 3.6f, M_STRAW, 0);
      mcyl(mh, 0, 0, 3.6f, 5.4f, 1.9f, M_STRAW, 0);
      mcyl(mh, 0, 0, 3.5f, 4.1f, 2.0f, M_RED, 1);
    } else {
      BX(mh, -1.8f, 1.8f, -1.8f, 1.8f, 2.5f, 4.5f, M_HAIR);
    }
    mfinish(mh); H_civ_head[c] = mh;
  }
  // Rain umbrellas (vivid red & sky-blue domes!)
  for (int u = 0; u < 2; u++) {
    Model *mu = mnew(-6, 6, -6, 6, 0, 12);
    mcap(mu, v3(0, 0, 0), v3(0, 0, 10.5f), 0.5f, M_DARK, 0);
    mell(mu, 0, 0, 8.2f, 5.5f, 5.5f, 2.6f, u ? M_UMBRELLA_B : M_UMBRELLA_R, 0);
    mbox(mu, -6, 6, -6, 6, 5.0f, 8.0f, 0, 2); // hollow underside
    mfinish(mu); H_umbrella[u] = mu;
  }

  // ---- Moving Road Traffic Vehicles (School Bus, Freight Truck, City Sedans/Taxi, Farm Pickup)
  // 1) Classic Yellow School Bus
  V_bus = mnew(-27, 27, -12, 12, 0, 23);
  BX(V_bus, -25, 24, -9.5f, 9.5f, 4.5f, 20.5f, M_SCHOOL_BUS);
  BX(V_bus, -25.4f, 24.4f, -10.0f, 10.0f, 10.5f, 12.0f, M_DARK); // side trim stripe
  for (int x = -21; x <= 14; x += 6) {
    BX(V_bus, (float)x, (float)(x + 4.2f), -9.8f, 9.8f, 13.0f, 18.2f, M_BGLASS_WARM);
  }
  BX(V_bus, 18, 24.6f, -8.5f, 8.5f, 12.5f, 18.5f, M_GLASS); // wide windshield
  BX(V_bus, -18, 16, -7.5f, 7.5f, 20.5f, 21.8f, M_WHITE);  // roof vent cap
  for (int s = -1; s <= 1; s += 2) {
    mcap(V_bus, v3(-15, s * 8.0f, 4.4f), v3(-15, s * 10.6f, 4.4f), 4.2f, M_TIRE, 0);
    mcap(V_bus, v3( 15, s * 8.0f, 4.4f), v3( 15, s * 10.6f, 4.4f), 4.2f, M_TIRE, 0);
  }
  BX(V_bus, 23.6f, 25.0f, -8.0f, -5.0f, 6.5f, 9.0f, M_HEADLIGHT);
  BX(V_bus, 23.6f, 25.0f,  5.0f,  8.0f, 6.5f, 9.0f, M_HEADLIGHT);
  BX(V_bus, -25.6f, -24.4f, -8.0f, -5.0f, 6.5f, 9.0f, M_TAILLIGHT);
  BX(V_bus, -25.6f, -24.4f,  5.0f,  8.0f, 6.5f, 9.0f, M_TAILLIGHT);
  mfinish(V_bus);

  // 2) Cargo Logistics Freight Truck
  V_truck = mnew(-27, 27, -12, 12, 0, 25);
  BX(V_truck, -25, 8, -10.0f, 10.0f, 6.0f, 23.5f, M_TRUCK_BOX);
  PT(V_truck, -25, 8, -10.2f, 10.2f, 13.5f, 16.0f, M_COBALT);
  BX(V_truck, 9, 24, -9.2f, 9.2f, 4.5f, 18.5f, M_TRED); // cab
  BX(V_truck, 17, 24.4f, -8.0f, 8.0f, 11.5f, 17.0f, M_GLASS);
  for (int s = -1; s <= 1; s += 2) {
    mcap(V_truck, v3(-17, s * 8.2f, 4.5f), v3(-17, s * 10.8f, 4.5f), 4.3f, M_TIRE, 0);
    mcap(V_truck, v3( -6, s * 8.2f, 4.5f), v3( -6, s * 10.8f, 4.5f), 4.3f, M_TIRE, 0);
    mcap(V_truck, v3( 16, s * 8.2f, 4.5f), v3( 16, s * 10.8f, 4.5f), 4.3f, M_TIRE, 0);
  }
  BX(V_truck, 23.6f, 25.0f, -7.8f, -5.0f, 6.0f, 8.5f, M_HEADLIGHT);
  BX(V_truck, 23.6f, 25.0f,  5.0f,  7.8f, 6.0f, 8.5f, M_HEADLIGHT);
  BX(V_truck, -25.6f, -24.4f, -8.0f, -5.2f, 6.5f, 9.0f, M_TAILLIGHT);
  BX(V_truck, -25.6f, -24.4f,  5.2f,  8.0f, 6.5f, 9.0f, M_TAILLIGHT);
  mfinish(V_truck);

  // 3) City Sedans & Yellow Taxi (3 liveries)
  int sedCols[3] = {M_CAR_YELLOW, M_CAR_BLUE, M_CAR_WHITE};
  for (int c = 0; c < 3; c++) {
    Model *m = mnew(-17, 17, -10, 10, 0, 15);
    BX(m, -15, 15, -7.8f, 7.8f, 3.0f, 8.5f, sedCols[c]);
    BX(m, -7, 7, -6.8f, 6.8f, 8.5f, 13.0f, sedCols[c]);
    BX(m, -5.5f, 5.5f, -7.1f, 7.1f, 9.0f, 12.2f, M_GLASS);
    BX(m, 5.0f, 7.4f, -5.8f, 5.8f, 8.8f, 12.2f, M_GLASS);
    if (c == 0) BX(m, -2, 2, -2.5f, 2.5f, 13.0f, 14.5f, M_AMBER); // glowing TAXI roof sign!
    for (int s = -1; s <= 1; s += 2) {
      mcap(m, v3(-9, s * 6.5f, 3.2f), v3(-9, s * 8.6f, 3.2f), 3.1f, M_TIRE, 0);
      mcap(m, v3( 9, s * 6.5f, 3.2f), v3( 9, s * 8.6f, 3.2f), 3.1f, M_TIRE, 0);
    }
    BX(m, 14.6f, 15.8f, -6.5f, -4.2f, 4.8f, 6.8f, M_HEADLIGHT);
    BX(m, 14.6f, 15.8f,  4.2f,  6.5f, 4.8f, 6.8f, M_HEADLIGHT);
    BX(m, -15.8f, -14.6f, -6.5f, -4.2f, 4.8f, 6.8f, M_TAILLIGHT);
    BX(m, -15.8f, -14.6f,  4.2f,  6.5f, 4.8f, 6.8f, M_TAILLIGHT);
    mfinish(m); V_sedan[c] = m;
  }

  // 4) Rural Countryside Pickup Truck carrying hay/crates
  V_pickup = mnew(-19, 19, -10, 10, 0, 16);
  BX(V_pickup, -17, 17, -8.0f, 8.0f, 3.5f, 8.5f, M_OLIVE);
  BX(V_pickup, -1, 10, -7.2f, 7.2f, 8.5f, 14.5f, M_OLIVE);
  BX(V_pickup, 7.5f, 10.5f, -6.2f, 6.2f, 9.2f, 13.5f, M_GLASS);
  BX(V_pickup, -15.5f, -2.5f, -6.5f, 6.5f, 6.5f, 11.5f, M_STRAW); // golden hay cargo in bed!
  for (int s = -1; s <= 1; s += 2) {
    mcap(V_pickup, v3(-11, s * 6.8f, 3.6f), v3(-11, s * 8.8f, 3.6f), 3.5f, M_TIRE, 0);
    mcap(V_pickup, v3( 10, s * 6.8f, 3.6f), v3( 10, s * 8.8f, 3.6f), 3.5f, M_TIRE, 0);
  }
  BX(V_pickup, 16.5f, 17.8f, -6.8f, -4.4f, 5.0f, 7.0f, M_HEADLIGHT);
  BX(V_pickup, 16.5f, 17.8f,  4.4f,  6.8f, 5.0f, 7.0f, M_HEADLIGHT);
  BX(V_pickup, -17.8f, -16.5f, -6.8f, -4.4f, 5.0f, 7.0f, M_TAILLIGHT);
  BX(V_pickup, -17.8f, -16.5f,  4.4f,  6.8f, 5.0f, 7.0f, M_TAILLIGHT);
  mfinish(V_pickup);

  // Charred civilian vehicle wreck
  V_civ_wreck = mnew(-17, 17, -10, 10, 0, 13);
  BX(V_civ_wreck, -15, 15, -7.5f, 7.5f, 2.5f, 8.0f, M_DARK);
  BX(V_civ_wreck, -6, 6, -6.2f, 6.2f, 8.0f, 11.5f, M_TDARK);
  mfinish(V_civ_wreck);

  // ---- Red Alert APOCALYPSE TANK — Extra-wide quad-track sponsons, twin 120mm cannons & dorsal AA missile pods
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-35, 35, -24, 24, 0, 19);
    int body = burnt ? M_DARK : M_CHARCOAL;
    int trim = burnt ? M_TDARK : M_CRIMSON;
    int gold = burnt ? M_TDARK : M_KIROV_GOLD;
    int glow = burnt ? M_DARK : M_FURNACE;
    // 4 segmented armored quad-track sponsons (front-L, front-R, rear-L, rear-R)
    for (int s = -1; s <= 1; s += 2) {
      float ya = s > 0 ? 12.0f : -21.5f, yb = s > 0 ? 21.5f : -12.0f;
      // Central heavy suspension bridge connecting front & rear quad-track pods
      BX(m, -6, 6, s > 0 ? 9.5f : -17.5f, s > 0 ? 17.5f : -9.5f, 4.5f, 11.0f, body);
      for (int seg = -1; seg <= 1; seg += 2) {
        float xa = seg > 0 ? 3.5f : -32.0f;
        float xb = seg > 0 ? 32.0f : -3.5f;
        BX(m, xa, xb, ya, yb, 0.5f, 9.5f, M_TIRE);
        BX(m, xa - 0.8f, xb + 0.8f, ya - 0.6f, yb + 0.6f, 8.5f, 12.2f, body); // armored track skirt
        PT(m, xa, xb, ya - 0.8f, yb + 0.8f, 9.5f, 11.4f, trim);               // crimson flank stripe
        mplane(m, xb - 4.0f, xb + 2.0f, ya - 1.0f, yb + 1.0f, 7.0f, 13.0f,
               v3(xb - 1.0f, 0, 12.0f), vnorm(v3(1.0f, 0, 1.1f)), 0, 2);
        mplane(m, xa - 2.0f, xa + 4.0f, ya - 1.0f, yb + 1.0f, 7.0f, 13.0f,
               v3(xa + 1.0f, 0, 12.0f), vnorm(v3(-1.0f, 0, 1.1f)), 0, 2);
        float wMid = (xa + xb) * 0.5f;
        for (int w = -1; w <= 1; w++) {
          mell(m, wMid + w * 8.5f, s * 16.8f, 4.5f, 3.3f, 3.4f, 3.3f, M_TDARK, 0);
        }
      }
    }
    // Heavy sloped charcoal & crimson armored hull
    BX(m, -28, 28, -12.5f, 12.5f, 3.5f, 15.5f, body);
    mplane(m, 15, 30, -13.5f, 13.5f, 8.0f, 16.5f, v3(23, 0, 15.5f), vnorm(v3(1.0f, 0, 1.25f)), 0, 2);
    mplane(m, -30, -20, -13.5f, 13.5f, 8.0f, 16.5f, v3(-25, 0, 15.5f), vnorm(v3(-1.0f, 0, 1.35f)), 0, 2);
    PT(m, -26, 26, -13.0f, 13.0f, 14.2f, 15.8f, trim);  // crimson upper deck armor
    PT(m, 16, 25, -10.5f, 10.5f, 10.0f, 12.0f, gold);   // gold hazard glacis trim
    PT(m, -24, -14, -9.0f, 9.0f, 14.4f, 16.0f, M_DARK); // rear reactor grille
    BX(m, -28.6f, -27.2f, -9.0f, -5.0f, 8.5f, 11.5f, glow);
    BX(m, -28.6f, -27.2f,  5.0f,  9.0f, 8.5f, 11.5f, glow);
    BX(m, 27.0f, 28.4f, -9.0f, -6.0f, 7.0f, 9.5f, burnt ? M_DARK : M_HEADLIGHT);
    BX(m, 27.0f, 28.4f,  6.0f,  9.0f, 7.0f, 9.5f, burnt ? M_DARK : M_HEADLIGHT);
    mfinish(m);
    if (!burnt) V_apoc_hull = m; else V_apoc_wreck = m;
  }
  V_apoc_turret = mnew(-22, 52, -18, 18, 0, 17);
  BX(V_apoc_turret, -19, 15, -15.0f, 15.0f, 0.0f, 10.5f, M_CHARCOAL);
  mplane(V_apoc_turret, 5, 17, -16, 16, 0, 12, v3(12, 0, 10.5f), vnorm(v3(1.0f, 0, 0.9f)), 0, 2);
  mplane(V_apoc_turret, -20, 16, 9, 16, 0, 12, v3(0, 14.5f, 8), vnorm(v3(0, 1.0f, 0.85f)), 0, 2);
  mplane(V_apoc_turret, -20, 16, -16, -9, 0, 12, v3(0, -14.5f, 8), vnorm(v3(0, -1.0f, 0.85f)), 0, 2);
  PT(V_apoc_turret, -18, 10, -15.2f, 15.2f, 6.0f, 10.8f, M_CRIMSON);
  PT(V_apoc_turret, -18, -11, -12.0f, 12.0f, 8.0f, 10.8f, M_KIROV_GOLD); // gold rear turret band
  BX(V_apoc_turret, -6, 5, -5.0f, 5.0f, 10.5f, 13.0f, M_CHARCOAL); // commander cupola
  BX(V_apoc_turret, 3, 7, -3.5f, 3.5f, 10.5f, 12.6f, M_E_VISOR);   // red targeting optic
  // TWIN parallel 120mm heavy cannons
  for (int s = -1; s <= 1; s += 2) {
    float cy = s * 5.6f;
    mcap(V_apoc_turret, v3(10.0f, cy, 5.2f), v3(50.0f, cy, 5.2f), 2.0f, M_GUN, 0);
    mcap(V_apoc_turret, v3(10.0f, cy, 5.2f), v3(21.0f, cy, 5.2f), 3.1f, M_CRIMSON, 0); // mantlet sleeve
    mcap(V_apoc_turret, v3(46.0f, cy, 5.2f), v3(50.2f, cy, 5.2f), 2.6f, M_DARK, 0);    // muzzle brake
    // Twin dorsal AA missile pods
    float py0 = s > 0 ? 7.5f : -14.5f, py1 = s > 0 ? 14.5f : -7.5f;
    BX(V_apoc_turret, -16.5f, -4.0f, py0, py1, 10.2f, 15.8f, M_CHARCOAL);
    PT(V_apoc_turret, -16.0f, -4.5f, py0 - 0.2f, py1 + 0.2f, 13.5f, 16.0f, M_CRIMSON);
    BX(V_apoc_turret, -4.2f, -3.0f, py0 + 0.8f, py1 - 0.8f, 10.8f, 15.0f, M_DARK);
    BX(V_apoc_turret, -3.4f, -2.4f, py0 + 1.4f, py0 + 2.8f, 11.4f, 12.8f, M_RED);
    BX(V_apoc_turret, -3.4f, -2.4f, py1 - 2.8f, py1 - 1.4f, 13.2f, 14.6f, M_WHITE);
  }
  mfinish(V_apoc_turret);

  // ---- Red Alert PRISM TANK — Sleek Ivory & Royal-Blue hull + Articulated Parabolic Mirror & Glowing Prism Crystal
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-28, 29, -18, 18, 0, 17);
    int body = burnt ? M_DARK : M_IVORY;
    int royal = burnt ? M_NOZ : M_ROYAL;
    int crys = burnt ? M_TDARK : M_PRISM_CRYSTAL;
    // Sleek Allied tracks
    for (int s = -1; s <= 1; s += 2) {
      float ya = s > 0 ? 9.0f : -15.5f, yb = s > 0 ? 15.5f : -9.0f;
      BX(m, -24, 24, ya, yb, 0.5f, 8.5f, M_TIRE);
      BX(m, -25, 25, ya - 0.5f, yb + 0.5f, 7.5f, 10.5f, royal);
      for (int w = -18; w <= 18; w += 9) {
        mell(m, (float)w, s * 12.5f, 4.2f, 3.0f, 3.2f, 3.0f, M_TDARK, 0);
      }
    }
    // Sleek sloped ivory & royal-blue hull
    BX(m, -23, 24, -10.0f, 10.0f, 4.0f, 13.0f, body);
    mplane(m, 11, 26, -11.5f, 11.5f, 7.0f, 14.5f, v3(19, 0, 13.0f), vnorm(v3(1.0f, 0, 1.45f)), 0, 2);
    mplane(m, -25, -16, -11.5f, 11.5f, 7.0f, 14.5f, v3(-21, 0, 13.0f), vnorm(v3(-1.0f, 0, 1.3f)), 0, 2);
    PT(m, -22, 16, -10.5f, 10.5f, 9.0f, 10.6f, royal);
    BX(m, 12, 18, -5.5f, 5.5f, 10.5f, 12.8f, burnt ? M_DARK : M_GLASS); // sensor slit
    // Rear prism capacitor bank glowing cells
    BX(m, -20, -10, -7.5f, -3.5f, 12.5f, 15.2f, crys);
    BX(m, -20, -10,  3.5f,  7.5f, 12.5f, 15.2f, crys);
    BX(m, 23.0f, 24.5f, -7.5f, -5.0f, 6.2f, 8.2f, burnt ? M_DARK : M_HEADLIGHT);
    BX(m, 23.0f, 24.5f,  5.0f,  7.5f, 6.2f, 8.2f, burnt ? M_DARK : M_HEADLIGHT);
    mfinish(m);
    if (!burnt) V_prism_hull = m; else V_prism_wreck = m;
  }
  V_prism_turret = mnew(-16, 28, -15, 15, 0, 23);
  mcyl(V_prism_turret, 0, 0, 0.0f, 5.5f, 10.0f, M_ROYAL, 0);
  BX(V_prism_turret, -11, 8, -7.5f, 7.5f, 4.5f, 10.5f, M_IVORY);
  // Twin articulated support struts for parabolic mirror
  mcap(V_prism_turret, v3(-4.0f, -6.5f, 9.0f), v3(2.0f, -7.5f, 15.0f), 1.6f, M_ROYAL, 0);
  mcap(V_prism_turret, v3(-4.0f,  6.5f, 9.0f), v3(2.0f,  7.5f, 15.0f), 1.6f, M_ROYAL, 0);
  // Parabolic focusing reflector dish (concave inner chrome + royal-blue backing)
  mell(V_prism_turret, 3.0f, 0.0f, 14.5f, 5.5f, 11.5f, 7.5f, M_ROYAL, 0);
  mell(V_prism_turret, 4.6f, 0.0f, 14.5f, 4.8f, 10.0f, 6.2f, M_CHROME, 0);
  mell(V_prism_turret, 8.2f, 0.0f, 14.5f, 4.4f,  8.6f, 5.2f, 0, 2); // carve parabolic concavity!
  // Glowing M_PRISM_CRYSTAL core emitter + forward focusing prongs
  mell(V_prism_turret, 8.5f, 0.0f, 14.5f, 4.0f, 3.2f, 3.2f, M_PRISM_CRYSTAL, 0);
  mcap(V_prism_turret, v3(7.0f, 0.0f, 14.5f), v3(25.0f, 0.0f, 14.5f), 1.8f, M_PRISM_CRYSTAL, 0);
  mcap(V_prism_turret, v3(5.0f, -4.5f, 14.5f), v3(19.0f, -2.5f, 14.5f), 1.0f, M_GOLD, 0);
  mcap(V_prism_turret, v3(5.0f,  4.5f, 14.5f), v3(19.0f,  2.5f, 14.5f), 1.0f, M_GOLD, 0);
  mfinish(V_prism_turret);

  // ---- Red Alert KIROV AIRSHIP — Iconic Soviet Heavy Zeppelin w/ Shark-Mouth Nose Teeth & Bomb-Bay Gondola
  V_kirov_body = mnew(-46, 46, -24, 24, -26, 25);
  // Massive sculpted cigar ellipsoid hull (x: -44..44, y: -18..18, z: -18..20)
  mell(V_kirov_body, 0.0f, 0.0f, 1.0f, 43.5f, 17.5f, 18.0f, M_KIROV_RED, 0);
  // Steel reinforcement ribs along hull
  for (int rx = -24; rx <= 24; rx += 12) {
    PT(V_kirov_body, (float)rx - 1.0f, (float)rx + 1.0f, -18.5f, 18.5f, -18.5f, 20.5f, M_STEEL);
  }
  // Bold M_KIROV_GOLD stripes & dorsal crest
  PT(V_kirov_body, 19.0f, 25.5f, -18.5f, 18.5f, -18.5f, 20.5f, M_KIROV_GOLD);
  PT(V_kirov_body, -30.0f, 20.0f, -18.5f, 18.5f, -0.5f, 3.0f, M_KIROV_GOLD);
  PT(V_kirov_body, -26.0f, 24.0f, -2.5f, 2.5f, 13.0f, 20.5f, M_KIROV_GOLD);
  // Ferocious white/red jagged shark-mouth nose teeth on forward prow!
  PT(V_kirov_body, 28.0f, 44.5f, -12.0f, 12.0f, -8.5f, -0.5f, M_RED);
  PT(V_kirov_body, 30.0f, 44.5f, -9.5f, 9.5f, -6.5f, -2.5f, M_DARK);
  for (int t = -8; t <= 8; t += 4) {
    PT(V_kirov_body, 29.0f, 44.5f, (float)t - 1.2f, (float)t + 1.2f, -3.2f, -0.5f, M_WHITE); // upper fangs
    PT(V_kirov_body, 29.0f, 44.5f, (float)t + 0.6f, (float)t + 2.8f, -7.8f, -5.0f, M_WHITE); // lower fangs
  }
  // Painted menacing eyes above shark mouth
  PT(V_kirov_body, 27.0f, 34.0f, -11.5f, -6.5f, 3.5f, 6.8f, M_WHITE);
  PT(V_kirov_body, 27.0f, 34.0f,   6.5f, 11.5f, 3.5f, 6.8f, M_WHITE);
  PT(V_kirov_body, 29.0f, 33.0f, -10.0f, -7.5f, 4.2f, 5.8f, M_DARK);
  PT(V_kirov_body, 29.0f, 33.0f,   7.5f, 10.0f, 4.2f, 5.8f, M_DARK);
  // 4 cruciform rear stabilizer fins with red stars/stripes
  BX(V_kirov_body, -43.5f, -26.0f, -1.5f, 1.5f, 11.0f, 23.5f, M_KIROV_RED);  // dorsal fin
  BX(V_kirov_body, -43.5f, -26.0f, -1.5f, 1.5f, -22.5f, -10.0f, M_KIROV_RED); // ventral fin
  BX(V_kirov_body, -43.5f, -26.0f, -23.0f, -10.0f, -0.5f, 2.5f, M_KIROV_RED); // port fin
  BX(V_kirov_body, -43.5f, -26.0f,  10.0f,  23.0f, -0.5f, 2.5f, M_KIROV_RED); // starboard fin
  mplane(V_kirov_body, -44, -25, -24, 24, -24, 25, v3(-27, 0, 19), vnorm(v3(1.0f, 0, 1.0f)), 0, 2);
  PT(V_kirov_body, -43.5f, -38.5f, -23.5f, 23.5f, -23.0f, 24.0f, M_KIROV_GOLD); // gold fin trailing trim
  PT(V_kirov_body, -37.0f, -32.0f, -21.0f, 21.0f, -20.5f, 21.5f, M_RED);        // bold crimson star/stripe accent
  // Slung dark armored bomb-bay gondola underneath (z: -24..-14)
  BX(V_kirov_body, -12.0f, 12.0f, -4.5f, 4.5f, -15.5f, -11.5f, M_STEEL);
  BX(V_kirov_body, -17.0f, 17.0f, -6.5f, 6.5f, -24.0f, -14.0f, M_CHARCOAL);
  mplane(V_kirov_body, 10, 19, -7, 7, -25, -13, v3(14, 0, -19), vnorm(v3(1.0f, 0, -0.8f)), 0, 2);
  PT(V_kirov_body, -16.5f, 16.5f, -6.8f, 6.8f, -17.5f, -15.5f, M_CRIMSON);
  BX(V_kirov_body, 12.5f, 16.5f, -4.5f, 4.5f, -20.5f, -17.0f, M_E_VISOR); // bridge visor
  BX(V_kirov_body, -12.0f, 10.0f, -4.5f, 4.5f, -24.6f, -23.0f, M_DARK);   // bomb-bay doors
  // Twin aft propeller outrigger booms
  for (int s = -1; s <= 1; s += 2) {
    mcap(V_kirov_body, v3(-26.0f, s * 10.0f, -2.5f), v3(-28.0f, s * 17.5f, -2.5f), 1.8f, M_STEEL, 0);
  }
  mfinish(V_kirov_body);

  // Kirov dual aft propeller blades
  V_kirov_prop = mnew(-4, 4, -11, 11, -11, 11);
  mell(V_kirov_prop, 0.0f, 0.0f, 0.0f, 3.0f, 2.5f, 2.5f, M_KIROV_GOLD, 0);
  BX(V_kirov_prop, -0.8f, 0.8f, -10.5f, 10.5f, -1.6f, 1.6f, M_STEEL);
  BX(V_kirov_prop, -0.8f, 0.8f, -1.6f, 1.6f, -10.5f, 10.5f, M_STEEL);
  PT(V_kirov_prop, -1.0f, 1.0f, -10.8f, -8.5f, -2.0f, 2.0f, M_KIROV_GOLD);
  PT(V_kirov_prop, -1.0f, 1.0f,   8.5f, 10.8f, -2.0f, 2.0f, M_KIROV_GOLD);
  PT(V_kirov_prop, -1.0f, 1.0f, -2.0f, 2.0f, -10.8f, -8.5f, M_KIROV_GOLD);
  PT(V_kirov_prop, -1.0f, 1.0f, -2.0f, 2.0f,   8.5f, 10.8f, M_KIROV_GOLD);
  mfinish(V_kirov_prop);

  // ---- 1. Red Alert ORE HARVESTER — Heavy tracked mining truck, M_HARV_GOLD dump bed w/ gleaming M_ORE_GOLD crystals & toothed ore-scoop drum
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-29, 33, -19, 19, 0, 24);
    int hullCol = burnt ? M_DARK : M_HARV_GOLD;
    int frmCol  = burnt ? M_NOZ  : M_CHARCOAL;
    int hazCol  = burnt ? M_TDARK : M_HAZARD;
    int glCol   = burnt ? M_NOZ  : M_CHRONO_BLUE;
    int glHi    = burnt ? M_NOZ  : M_GLASS;
    int oreCol  = burnt ? M_TDARK : M_ORE_GOLD;
    int gemCol  = burnt ? M_DARK : M_ORE_RUBY;
    int steel   = burnt ? M_TDARK : M_STEEL;
    int teeth   = burnt ? M_TDARK : M_CHROME;
    // Heavy industrial caterpillar tracks + hazard-striped track skirts
    for (int s = -1; s <= 1; s += 2) {
      float ya = s > 0 ? 10.5f : -17.5f, yb = s > 0 ? 17.5f : -10.5f;
      BX(m, -25.5f, 21.5f, ya, yb, 0.5f, 9.5f, M_TIRE);
      BX(m, -26.5f, 22.5f, ya - 0.6f, yb + 0.6f, 8.2f, 11.5f, hullCol);
      for (int hx = -22; hx <= 16; hx += 8) {
        PT(m, (float)hx, (float)(hx + 3.6f), ya - 0.7f, yb + 0.7f, 8.5f, 11.3f, M_DARK);
      }
      for (int wi = 0; wi < 5; wi++) {
        float wx = -19.0f + wi * 9.0f;
        mell(m, wx, s * 14.2f, 4.4f, 3.2f, 3.8f, 3.2f, M_TDARK, 0);
      }
    }
    // Central heavy chassis frame & rear bumper
    BX(m, -26.5f, 22.5f, -11.0f, 11.0f, 4.0f, 11.5f, frmCol);
    BX(m, -27.5f, -25.8f, -13.0f, 13.0f, 6.0f, 10.5f, hazCol);
    for (int hx = -11; hx <= 9; hx += 5) {
      PT(m, -27.7f, -25.6f, (float)hx, (float)(hx + 2.4f), 6.0f, 10.6f, M_DARK);
    }
    BX(m, -27.8f, -26.4f, -12.5f, -9.5f, 7.0f, 9.5f, burnt ? M_DARK : M_TAILLIGHT);
    BX(m, -27.8f, -26.4f,   9.5f, 12.5f, 7.0f, 9.5f, burnt ? M_DARK : M_TAILLIGHT);
    // Armored yellow/gold rear ore dump hopper
    BX(m, -26.5f, 3.5f, -14.8f, 14.8f, 10.5f, 19.2f, hullCol);
    PT(m, -26.8f, 3.5f, -15.0f, 15.0f, 13.5f, 15.2f, hazCol);
    for (int rx = -23; rx <= 0; rx += 6) {
      BX(m, (float)rx, (float)(rx + 2.0f), -15.4f, 15.4f, 11.0f, 18.8f, hullCol);
      PT(m, (float)rx, (float)(rx + 2.0f), -15.6f, 15.6f, 13.5f, 15.4f, M_DARK);
    }
    CV(m, -24.0f, 1.5f, -12.2f, 12.2f, 13.0f, 20.0f); // open dump bed interior
    // Gleaming M_ORE_GOLD crystal cargo heaped inside dump bed (+ ruby high-grade ore gems!)
    mell(m, -11.5f, 0.0f, 14.2f, 12.2f, 11.6f, 5.2f, oreCol, 0);
    BX(m, -20.5f, -13.5f, -7.5f, -1.5f, 14.0f, 20.8f, oreCol);
    BX(m, -15.0f,  -7.5f,  1.5f,  8.5f, 14.0f, 21.4f, oreCol);
    BX(m,  -9.5f,  -2.0f, -6.5f,  2.0f, 14.0f, 20.4f, oreCol);
    mell(m, -17.0f, 5.0f, 17.5f, 4.2f, 4.0f, 3.6f, oreCol, 0);
    BX(m, -13.0f, -9.5f, -3.0f, 0.5f, 16.5f, 22.0f, gemCol);
    BX(m, -19.5f, -16.5f, 2.5f, 5.8f, 16.0f, 21.0f, gemCol);
    // Forward armored cab with blue panoramic cab glass & amber roof beacon
    BX(m, 4.5f, 21.5f, -10.5f, 10.5f, 11.0f, 21.5f, hullCol);
    mplane(m, 14.0f, 22.5f, -11.5f, 11.5f, 13.0f, 22.5f, v3(18.2f, 0, 21.5f), vnorm(v3(1.0f, 0, 1.15f)), 0, 2);
    BX(m, 14.5f, 21.2f, -8.5f, 8.5f, 14.6f, 19.6f, glHi);
    PT(m, 14.5f, 21.4f, -8.6f, 8.6f, 14.6f, 17.6f, glCol);
    BX(m, 9.0f, 15.0f, -10.8f, 10.8f, 15.0f, 19.2f, glCol);
    BX(m, 17.2f, 21.3f, -1.0f, 1.0f, 14.4f, 20.0f, hullCol); // center windshield armor bar
    PT(m, 4.5f, 21.2f, -10.7f, 10.7f, 12.2f, 13.6f, hazCol);
    mcyl(m, 10.5f, 0.0f, 21.5f, 23.4f, 2.0f, burnt ? M_DARK : M_AMBER, 0);
    for (int s = -1; s <= 1; s += 2) {
      mcyl(m, 4.0f, s * 11.6f, 11.5f, 23.2f, 1.5f, steel, 0);
      mcyl(m, 4.0f, s * 11.6f, 22.4f, 23.6f, 1.7f, M_NOZ, 0);
      BX(m, 20.8f, 22.4f, s > 0 ? 5.5f : -8.8f, s > 0 ? 8.8f : -5.5f, 11.8f, 13.8f, burnt ? M_DARK : M_HEADLIGHT);
      // Forward hydraulic ore-scoop boom arms & end shields
      mcap(m, v3(18.0f, s * 13.5f, 9.8f), v3(27.0f, s * 13.5f, 5.5f), 2.0f, hullCol, 0);
      BX(m, 23.8f, 30.6f, s > 0 ? 12.5f : -14.8f, s > 0 ? 14.8f : -12.5f, 2.0f, 9.8f, hazCol);
      PT(m, 25.5f, 28.5f, s > 0 ? 12.3f : -15.0f, s > 0 ? 15.0f : -12.3f, 3.0f, 9.0f, M_DARK);
    }
    // Massive forward toothed steel ore-scoop crusher drum + top hazard shroud
    mcap(m, v3(27.2f, -12.4f, 5.4f), v3(27.2f, 12.4f, 5.4f), 3.6f, steel, 0);
    BX(m, 22.8f, 29.8f, -13.2f, 13.2f, 8.8f, 10.6f, hazCol);
    for (int hx = -11; hx <= 9; hx += 5) {
      PT(m, 22.6f, 30.0f, (float)hx, (float)(hx + 2.4f), 8.7f, 10.7f, M_DARK);
    }
    for (int ty = -10; ty <= 10; ty += 4) {
      BX(m, 29.8f, 32.3f, (float)ty - 0.9f, (float)ty + 0.9f, 5.6f, 7.5f, teeth);
      if (ty + 2 <= 10) {
        BX(m, 29.4f, 32.0f, (float)ty + 1.1f, (float)ty + 2.9f, 2.4f, 4.2f, teeth);
      }
    }
    mfinish(m);
    if (!burnt) V_harv_hull = m; else V_harv_wreck = m;
  }

  // ---- 2. Modern HIMARS / MLRS Rocket Artillery Truck — 6x6 armored olive-khaki truck + elevating 6-tube rocket pod
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-28, 29, -15, 15, 0, 21);
    int drab = burnt ? M_DARK  : M_OLIVE_DRAB;
    int khak = burnt ? M_TDARK : M_KHAKI;
    int gl   = burnt ? M_NOZ   : M_GLASS;
    // 6x6 heavy tactical off-road wheels
    float wxs[3] = {-19.0f, -8.5f, 17.5f};
    for (int s = -1; s <= 1; s += 2) {
      for (int wi = 0; wi < 3; wi++) {
        mcap(m, v3(wxs[wi], s * 8.6f, 5.0f), v3(wxs[wi], s * 12.2f, 5.0f), 4.7f, M_TIRE, 0);
        mell(m, wxs[wi], s * 12.5f, 5.0f, 2.2f, 1.0f, 2.2f, khak, 0);
      }
    }
    // Armored chassis spine, rear stabilizer jacks & flatbed turntable deck
    BX(m, -26.5f, 25.5f, -8.2f, 8.2f, 5.0f, 10.5f, M_E_DARK);
    BX(m, -26.5f, 11.0f, -11.0f, 11.0f, 10.0f, 12.5f, drab);
    PT(m, -25.0f, 9.5f, -11.2f, 11.2f, 11.2f, 12.6f, khak);
    mcyl(m, -1.5f, 0.0f, 12.0f, 13.2f, 6.2f, M_E_DARK, 0);
    for (int s = -1; s <= 1; s += 2) {
      BX(m, -1.5f, 10.5f, s > 0 ? 8.2f : -11.2f, s > 0 ? 11.2f : -8.2f, 5.6f, 10.2f, khak);
      BX(m, -27.2f, -24.8f, s > 0 ? 9.0f : -11.8f, s > 0 ? 11.8f : -9.0f, 2.0f, 12.2f, M_E_DARK);
      PT(m, -27.4f, -24.6f, s > 0 ? 8.9f : -11.9f, s > 0 ? 11.9f : -8.9f, 4.5f, 7.2f, burnt ? M_TDARK : M_HAZARD);
      BX(m, -27.4f, -26.2f, s > 0 ? 5.2f : -8.0f, s > 0 ? 8.0f : -5.2f, 8.2f, 10.2f, burnt ? M_DARK : M_TAILLIGHT);
    }
    // Forward armored HIMARS FMTV cab (x: 12.5..27.0) with split ballistic glass
    BX(m, 12.5f, 26.8f, -10.2f, 10.2f, 5.8f, 19.5f, drab);
    mplane(m, 21.0f, 28.0f, -11.0f, 11.0f, 12.0f, 20.5f, v3(24.5f, 0, 19.5f), vnorm(v3(1.0f, 0, 0.48f)), 0, 2);
    PT(m, 13.0f, 23.0f, -10.4f, 10.4f, 16.8f, 19.6f, khak);
    PT(m, 15.0f, 22.0f, -10.4f, 10.4f, 8.5f, 12.0f, khak);
    BX(m, 22.4f, 26.9f, -8.5f, -1.2f, 13.2f, 17.5f, gl);
    BX(m, 22.4f, 26.9f,  1.2f,  8.5f, 13.2f, 17.5f, gl);
    BX(m, 16.5f, 21.8f, -10.4f, 10.4f, 13.5f, 17.2f, gl);
    BX(m, 15.5f, 20.5f, -3.5f, 3.5f, 19.5f, 20.5f, khak); // roof hatch
    BX(m, 26.0f, 27.3f, -6.2f, 6.2f, 7.2f, 11.5f, M_DARK); // armored radiator grille
    BX(m, 26.2f, 27.5f, -9.2f, -6.8f, 7.4f, 9.6f, burnt ? M_DARK : M_HEADLIGHT);
    BX(m, 26.2f, 27.5f,  6.8f,  9.2f, 7.4f, 9.6f, burnt ? M_DARK : M_HEADLIGHT);
    mfinish(m);
    if (!burnt) V_mlrs_hull = m; else V_mlrs_wreck = m;
  }
  V_mlrs_pod = mnew(-18, 13, -11, 11, 0, 21);
  mcyl(V_mlrs_pod, -1.5f, 0.0f, 0.0f, 3.2f, 5.8f, M_OLIVE_DRAB, 0);
  for (int s = -1; s <= 1; s += 2) {
    BX(V_mlrs_pod, -8.5f, 3.0f, s > 0 ? 6.8f : -8.8f, s > 0 ? 8.8f : -6.8f, 1.5f, 9.5f, M_KHAKI);
    mcap(V_mlrs_pod, v3(1.5f, s * 4.5f, 2.0f), v3(6.5f, s * 4.5f, 9.5f), 1.1f, M_CHROME, 0);
  }
  // Elevated rectangular 6-tube rocket launcher pod (2x3 tubes w/ visible M_RED missile warhead tips!)
  BX(V_mlrs_pod, -16.0f, 10.5f, -8.2f, 8.2f, 2.5f, 19.5f, M_OLIVE_DRAB);
  mplane(V_mlrs_pod, -17.0f, 12.0f, -9.0f, 9.0f, 2.0f, 20.5f, v3(-2.5f, 0, 15.3f), vnorm(v3(-0.28f, 0, 1.0f)), 0, 2);
  mplane(V_mlrs_pod, -17.0f, 12.0f, -9.0f, 9.0f, 2.0f, 20.5f, v3(-2.5f, 0, 6.3f),  vnorm(v3( 0.28f, 0, -1.0f)), 0, 2);
  PT(V_mlrs_pod, -14.0f, 8.5f, -8.5f, 8.5f, 8.5f, 12.5f, M_KHAKI);
  PT(V_mlrs_pod, 6.5f, 9.5f, -8.5f, 8.5f, 9.0f, 19.0f, M_HAZARD);
  for (int row = -1; row <= 1; row += 2) {
    float zFront = 14.3f + row * 2.2f;
    float zRear  = 7.3f  + row * 2.2f;
    for (int col = -1; col <= 1; col++) {
      float cy = col * 5.0f;
      mcap(V_mlrs_pod, v3(5.2f, cy, zFront - 0.8f), v3(11.0f, cy, zFront + 0.8f), 1.95f, M_DARK, 0);
      mcap(V_mlrs_pod, v3(5.8f, cy, zFront - 0.6f), v3(9.6f,  cy, zFront + 0.45f), 1.35f, M_RED, 0);
      mell(V_mlrs_pod, 9.8f, cy, zFront + 0.5f, 0.8f, 0.8f, 0.8f, M_WHITE, 0);
      BX(V_mlrs_pod, -16.4f, -15.0f, cy - 1.4f, cy + 1.4f, zRear - 1.4f, zRear + 1.4f, M_NOZ);
    }
  }
  mfinish(V_mlrs_pod);

  // ---- 3. Modern Patriot / Mobile SAM Anti-Air Launcher — Armored carrier + rotating quad white Patriot canisters & M_RADAR_GREEN dish
  for (int burnt = 0; burnt < 2; burnt++) {
    Model *m = mnew(-29, 29, -16, 16, 0, 17);
    int drab = burnt ? M_DARK  : M_OLIVE_DRAB;
    int khak = burnt ? M_TDARK : M_KHAKI;
    int gl   = burnt ? M_NOZ   : M_GLASS;
    // 8x8 heavy armored carrier wheels + armored side skirts
    for (int s = -1; s <= 1; s += 2) {
      float ya = s > 0 ? 9.5f : -14.8f, yb = s > 0 ? 14.8f : -9.5f;
      for (int wi = 0; wi < 4; wi++) {
        float wx = -19.5f + wi * 13.0f;
        mcap(m, v3(wx, s * 9.0f, 4.6f), v3(wx, s * 12.6f, 4.6f), 4.4f, M_TIRE, 0);
        mell(m, wx, s * 13.0f, 4.6f, 2.0f, 1.0f, 2.0f, drab, 0);
      }
      BX(m, -25.5f, 25.5f, ya, yb, 8.2f, 11.4f, khak);
      BX(m, -26.8f, -23.5f, ya - 0.5f, yb + 0.5f, 2.0f, 11.2f, burnt ? M_TDARK : M_HAZARD);
      PT(m, -27.0f, -23.3f, ya - 0.6f, yb + 0.6f, 4.5f, 7.5f, M_DARK);
    }
    // Low-profile sloped armored carrier deck & wedge forward cab
    BX(m, -26.0f, 26.0f, -10.2f, 10.2f, 4.5f, 12.2f, drab);
    BX(m, 14.5f, 27.0f, -9.8f, 9.8f, 5.0f, 15.0f, drab);
    mplane(m, 20.0f, 28.0f, -10.5f, 10.5f, 9.0f, 16.0f, v3(23.5f, 0, 15.0f), vnorm(v3(1.0f, 0, 0.85f)), 0, 2);
    PT(m, -24.0f, 13.0f, -10.4f, 10.4f, 10.8f, 12.4f, khak);
    mcyl(m, -2.0f, 0.0f, 11.8f, 13.0f, 6.5f, M_E_DARK, 0);
    BX(m, 21.0f, 26.5f, -7.8f, 7.8f, 10.8f, 13.8f, gl);
    BX(m, 23.0f, 26.8f, -0.9f, 0.9f, 10.5f, 14.0f, drab);
    BX(m, -24.5f, -15.0f, -7.5f, 7.5f, 12.0f, 13.6f, M_DARK); // aft generator vents
    BX(m, 26.0f, 27.4f, -8.5f, -5.8f, 6.8f, 8.8f, burnt ? M_DARK : M_HEADLIGHT);
    BX(m, 26.0f, 27.4f,  5.8f,  8.5f, 6.8f, 8.8f, burnt ? M_DARK : M_HEADLIGHT);
    BX(m, -26.8f, -25.5f, -8.5f, -5.8f, 7.5f, 9.5f, burnt ? M_DARK : M_TAILLIGHT);
    BX(m, -26.8f, -25.5f,  5.8f,  8.5f, 7.5f, 9.5f, burnt ? M_DARK : M_TAILLIGHT);
    mfinish(m);
    if (!burnt) V_sam_hull = m; else V_sam_wreck = m;
  }
  V_sam_pod = mnew(-20, 21, -15, 15, 0, 25);
  mcyl(V_sam_pod, -1.0f, 0.0f, 0.0f, 3.8f, 6.0f, M_OLIVE_DRAB, 0);
  BX(V_sam_pod, -6.5f, 4.5f, -6.5f, 6.5f, 3.2f, 10.2f, M_KHAKI);
  BX(V_sam_pod, -3.5f, 2.5f, -6.8f, 6.8f, 8.5f, 17.5f, M_OLIVE_DRAB); // quad canister binding collar
  // Quad white Patriot missile canisters (2x2 cluster) with crisp M_RED tactical bands
  for (int row = -1; row <= 1; row += 2) {
    for (int col = -1; col <= 1; col += 2) {
      float cy = col * 3.6f;
      V3 pa = v3(-15.5f, cy, 6.5f + row * 3.2f);
      V3 pb = v3( 16.5f, cy, 19.2f + row * 3.2f);
      mcap(V_sam_pod, pa, pb, 2.65f, M_SAM_WHITE, 0);
      mcap(V_sam_pod, v3(15.2f, cy, 18.7f + row * 3.2f), v3(17.2f, cy, 19.5f + row * 3.2f), 2.1f, M_DARK, 0);
      mell(V_sam_pod, 16.8f, cy, 19.3f + row * 3.2f, 1.4f, 1.4f, 1.4f, M_RED, 0);
      mcap(V_sam_pod, v3(-16.5f, cy, 6.1f + row * 3.2f), v3(-15.0f, cy, 6.7f + row * 3.2f), 2.2f, M_NOZ, 0);
    }
  }
  PT(V_sam_pod, 9.0f, 12.5f, -7.0f, 7.0f, 11.0f, 24.5f, M_RED);
  PT(V_sam_pod, -12.5f, -9.2f, -7.0f, 7.0f, 2.5f, 15.5f, M_RED);
  // Starboard phased-array / parabolic engagement radar dish in glowing M_RADAR_GREEN
  BX(V_sam_pod, -5.0f, 0.8f, 6.0f, 10.6f, 5.8f, 11.5f, M_OLIVE_DRAB);
  mell(V_sam_pod, 0.4f, 10.8f, 14.8f, 2.8f, 3.8f, 5.2f, M_STEEL, 0);
  mell(V_sam_pod, 2.0f, 10.8f, 15.0f, 2.2f, 3.2f, 4.4f, M_RADAR_GREEN, 0);
  mcap(V_sam_pod, v3(2.0f, 10.8f, 15.0f), v3(6.2f, 10.8f, 16.4f), 0.8f, M_DARK, 0);
  mfinish(V_sam_pod);

  // ---- 4. Modern Attack Helicopter (Apache AH-64D style) — Tandem dark olive fuselage, stub wings, rocket pods, 30mm gun & rotors
  V_heli_body = mnew(-38, 30, -20, 20, -9, 15);
  mell(V_heli_body, 5.0f, 0.0f, 1.5f, 19.5f, 5.0f, 5.0f, M_OLIVE_DRAB, 0);
  BX(V_heli_body, -10.5f, 21.0f, -4.6f, 4.6f, -3.2f, 2.5f, M_OLIVE_DRAB);
  PT(V_heli_body, -10.5f, 21.0f, -4.8f, 4.8f, -3.4f, -1.2f, M_OLIVED);
  // Nose TADS/PNVS FLIR electro-optical sensor turret
  mcyl(V_heli_body, 24.8f, 0.0f, -1.6f, 3.0f, 3.1f, M_DARK, 0);
  BX(V_heli_body, 26.5f, 28.5f, -2.2f, -0.3f, -0.6f, 2.0f, M_RADAR_GREEN);
  BX(V_heli_body, 26.5f, 28.5f,  0.3f,  2.2f, -0.6f, 2.0f, M_AMBER);
  // Stepped tandem flat-pane armored glass cockpit
  BX(V_heli_body, 11.0f, 20.5f, -3.5f, 3.5f, 2.8f, 8.0f, M_GLASS);
  BX(V_heli_body,  2.0f, 12.0f, -3.6f, 3.6f, 3.8f, 9.8f, M_GLASS);
  mplane(V_heli_body, 14.0f, 22.0f, -4.5f, 4.5f, 2.5f, 10.5f, v3(17.5f, 0, 8.0f), vnorm(v3(1.0f, 0, 1.0f)), 0, 2);
  PT(V_heli_body, 2.0f, 20.6f, -0.6f, 0.6f, 3.0f, 10.0f, M_OLIVED); // canopy spine frame
  PT(V_heli_body, 11.2f, 12.6f, -3.8f, 3.8f, 3.0f, 10.0f, M_OLIVED); // front/rear cockpit divider
  // Rotor mast collar
  mcyl(V_heli_body, -1.0f, 0.0f, 7.5f, 12.6f, 2.4f, M_DARK, 0);
  // Twin turboshaft nacelles, stub weapon wings, Hydra rocket pods & Hellfire missiles
  for (int s = -1; s <= 1; s += 2) {
    mell(V_heli_body, -2.0f, s * 6.2f, 5.6f, 9.2f, 2.9f, 2.9f, M_OLIVE_DRAB, 0);
    BX(V_heli_body, 5.2f, 7.6f, s > 0 ? 4.4f : -7.6f, s > 0 ? 7.6f : -4.4f, 4.4f, 7.2f, M_DARK);
    BX(V_heli_body, -12.0f, -8.4f, s > 0 ? 4.6f : -8.0f, s > 0 ? 8.0f : -4.6f, 5.4f, 8.6f, M_NOZ);
    // Stubby weapon wing + nav light
    BX(V_heli_body, -4.5f, 4.5f, s > 0 ? 4.4f : -18.0f, s > 0 ? 18.0f : -4.4f, 0.8f, 2.6f, M_OLIVE_DRAB);
    BX(V_heli_body, -2.0f, 2.0f, s > 0 ? 17.8f : -18.8f, s > 0 ? 18.8f : -17.8f, 1.0f, 2.4f, s < 0 ? M_RED : M_RADAR_GREEN);
    // Outer Hydra-70 cylindrical rocket pod
    BX(V_heli_body, -2.0f, 2.5f, s * 14.2f - 0.8f, s * 14.2f + 0.8f, -1.6f, 1.0f, M_OLIVED);
    mcap(V_heli_body, v3(-5.5f, s * 14.2f, -2.5f), v3(6.8f, s * 14.2f, -2.5f), 2.35f, M_OLIVED, 0);
    mcap(V_heli_body, v3(6.0f, s * 14.2f, -2.5f), v3(7.4f, s * 14.2f, -2.5f), 2.05f, M_DARK, 0);
    // Inner Hellfire anti-armor missile
    BX(V_heli_body, -1.5f, 2.0f, s * 9.4f - 0.7f, s * 9.4f + 0.7f, -1.5f, 1.0f, M_OLIVED);
    mcap(V_heli_body, v3(-4.2f, s * 9.4f, -2.2f), v3(7.5f, s * 9.4f, -2.2f), 1.15f, M_CHARCOAL, 0);
    mell(V_heli_body, 8.0f, s * 9.4f, -2.2f, 1.3f, 1.1f, 1.1f, M_RED, 0);
    // Main landing gear struts & wheels
    mcap(V_heli_body, v3(8.5f, s * 3.8f, -2.8f), v3(9.5f, s * 5.8f, -7.0f), 0.8f, M_DARK, 0);
    mell(V_heli_body, 9.5f, s * 6.0f, -7.2f, 1.8f, 1.0f, 1.8f, M_TIRE, 0);
  }
  // Belly 30mm M230 Chain Gun autocannon
  BX(V_heli_body, 10.5f, 15.2f, -1.8f, 1.8f, -5.6f, -2.8f, M_DARK);
  mcap(V_heli_body, v3(13.5f, 0.0f, -4.8f), v3(24.5f, 0.0f, -4.8f), 1.0f, M_GUN, 0);
  // Tapered tail boom, swept vertical fin & horizontal stabilator
  mcap(V_heli_body, v3(-9.0f, 0.0f, 2.6f), v3(-34.5f, 0.0f, 3.6f), 2.45f, M_OLIVE_DRAB, 0);
  BX(V_heli_body, -36.5f, -28.5f, -1.4f, 1.4f, 3.5f, 13.8f, M_OLIVE_DRAB);
  mplane(V_heli_body, -37.0f, -27.5f, -2.0f, 2.0f, 3.5f, 14.5f, v3(-28.5f, 0, 3.5f), vnorm(v3(1.0f, 0, 0.52f)), 0, 2);
  BX(V_heli_body, -36.2f, -31.0f, -7.5f, 7.5f, 2.2f, 3.6f, M_OLIVED);
  mfinish(V_heli_body);

  // Spinning 4-blade overhead main rotor + Longbow mast radar dome
  V_heli_rotor = mnew(-32, 32, -32, 32, -2, 6);
  mell(V_heli_rotor, 0.0f, 0.0f, 2.6f, 4.6f, 4.6f, 2.1f, M_OLIVE_DRAB, 0);
  PT(V_heli_rotor, -5.0f, 5.0f, -5.0f, 5.0f, 2.0f, 3.0f, M_KHAKI);
  mcyl(V_heli_rotor, 0.0f, 0.0f, -1.0f, 1.5f, 2.8f, M_DARK, 0);
  BX(V_heli_rotor, -31.0f, 31.0f, -1.5f, 1.5f, -0.4f, 0.8f, M_CHARCOAL);
  BX(V_heli_rotor, -1.5f, 1.5f, -31.0f, 31.0f, -0.4f, 0.8f, M_CHARCOAL);
  PT(V_heli_rotor,  27.0f, 31.2f, -1.6f, 1.6f, -0.5f, 0.9f, M_HAZARD);
  PT(V_heli_rotor, -31.2f, -27.0f, -1.6f, 1.6f, -0.5f, 0.9f, M_HAZARD);
  PT(V_heli_rotor, -1.6f, 1.6f,  27.0f, 31.2f, -0.5f, 0.9f, M_HAZARD);
  PT(V_heli_rotor, -1.6f, 1.6f, -31.2f, -27.0f, -0.5f, 0.9f, M_HAZARD);
  mfinish(V_heli_rotor);

  // Tiny 4-blade side tail rotor
  V_heli_tailrot = mnew(-8, 8, -2, 2, -8, 8);
  mell(V_heli_tailrot, 0.0f, 0.0f, 0.0f, 1.8f, 1.4f, 1.8f, M_DARK, 0);
  BX(V_heli_tailrot, -7.2f, 7.2f, -0.7f, 0.7f, -1.0f, 1.0f, M_CHARCOAL);
  BX(V_heli_tailrot, -1.0f, 1.0f, -0.7f, 0.7f, -7.2f, 7.2f, M_CHARCOAL);
  PT(V_heli_tailrot,  5.4f, 7.3f, -0.8f, 0.8f, -1.1f, 1.1f, M_RED);
  PT(V_heli_tailrot, -7.3f, -5.4f, -0.8f, 0.8f, -1.1f, 1.1f, M_RED);
  PT(V_heli_tailrot, -1.1f, 1.1f, -0.8f, 0.8f,  5.4f, 7.3f, M_SAM_WHITE);
  PT(V_heli_tailrot, -1.1f, 1.1f, -0.8f, 0.8f, -7.3f, -5.4f, M_SAM_WHITE);
  mfinish(V_heli_tailrot);

  // ---- 5. Modern B-2 / Stealth Flying-Wing Bomber — Razor-sharp faceted M_STEALTH delta wing w/ W-sawtooth trailing edge
  V_stealth_wing = mnew(-24, 27, -44, 44, -4, 8);
  BX(V_stealth_wing, -22.0f, 25.5f, -42.5f, 42.5f, -1.0f, 2.4f, M_STEALTH);
  mell(V_stealth_wing, 2.5f, 0.0f, 1.6f, 21.5f, 11.8f, 4.4f, M_STEALTH, 0);
  // Razor-sharp stealth airfoil bevels toward wingtips
  mplane(V_stealth_wing, -23.0f, 26.0f,  10.0f, 43.5f, 0.4f, 7.0f, v3(0, 42.0f, 1.2f), vnorm(v3(0.0f, 0.12f, 1.0f)), 0, 2);
  mplane(V_stealth_wing, -23.0f, 26.0f, -43.5f, -10.0f, 0.4f, 7.0f, v3(0, -42.0f, 1.2f), vnorm(v3(0.0f, -0.12f, 1.0f)), 0, 2);
  // Swept leading edges converging at sharp falcon-beak nose (25, 0) out to wingtips (-12, +-42)
  mplane(V_stealth_wing, -24.0f, 27.0f,   0.0f, 44.0f, -4.0f, 8.0f, v3(25.0f, 0, 0), vnorm(v3(42.0f,  37.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 27.0f, -44.0f,  0.0f, -4.0f, 8.0f, v3(25.0f, 0, 0), vnorm(v3(42.0f, -37.0f, 0.0f)), 0, 2);
  // Iconic B-2 double-diamond sawtooth "W" trailing edge: (-12,+-42) -> (-21,+-27) -> (-10,+-13) -> (-20,0)
  mplane(V_stealth_wing, -24.0f, 10.0f,  27.0f, 44.0f, -4.0f, 8.0f, v3(-21.0f,  27.0f, 0), vnorm(v3(-15.0f,   9.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 10.0f, -44.0f, -27.0f, -4.0f, 8.0f, v3(-21.0f, -27.0f, 0), vnorm(v3(-15.0f,  -9.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 10.0f,  13.0f, 27.0f, -4.0f, 8.0f, v3(-10.0f,  13.0f, 0), vnorm(v3(-14.0f, -11.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 10.0f, -27.0f, -13.0f, -4.0f, 8.0f, v3(-10.0f, -13.0f, 0), vnorm(v3(-14.0f,  11.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 10.0f,   0.0f, 13.0f, -4.0f, 8.0f, v3(-20.0f,   0.0f, 0), vnorm(v3(-13.0f,  10.0f, 0.0f)), 0, 2);
  mplane(V_stealth_wing, -24.0f, 10.0f, -13.0f,  0.0f, -4.0f, 8.0f, v3(-20.0f,   0.0f, 0), vnorm(v3(-13.0f, -10.0f, 0.0f)), 0, 2);
  // Faceted dark glass cockpit slits
  PT(V_stealth_wing, 12.0f, 18.8f, -5.2f, -0.8f, 3.2f, 6.2f, M_BGLASS);
  PT(V_stealth_wing, 12.0f, 18.8f,  0.8f,  5.2f, 3.2f, 6.2f, M_BGLASS);
  PT(V_stealth_wing, 14.0f, 18.2f, -4.4f, -1.2f, 3.6f, 5.8f, M_GLASS);
  PT(V_stealth_wing, 14.0f, 18.2f,  1.2f,  4.4f, 3.6f, 5.8f, M_GLASS);
  // Dorsal serrated S-duct intakes & glowing twin buried exhaust vents
  for (int s = -1; s <= 1; s += 2) {
    BX(V_stealth_wing, -1.5f, 7.5f, s > 0 ? 5.2f : -9.6f, s > 0 ? 9.6f : -5.2f, 2.4f, 4.8f, M_STEALTH);
    BX(V_stealth_wing,  5.8f, 7.8f, s > 0 ? 5.8f : -9.0f, s > 0 ? 9.0f : -5.8f, 2.6f, 4.4f, M_NOZ);
    BX(V_stealth_wing, -12.5f, -6.5f, s > 0 ? 5.0f : -9.0f, s > 0 ? 9.0f : -5.0f, 1.5f, 3.2f, M_NOZ);
    BX(V_stealth_wing, -11.5f, -8.2f, s > 0 ? 5.6f : -8.4f, s > 0 ? 8.4f : -5.6f, 1.8f, 3.0f, M_FURNACE);
    // Subtle red wingtip nav light
    BX(V_stealth_wing, -13.2f, -10.8f, s > 0 ? 39.6f : -41.8f, s > 0 ? 41.8f : -39.6f, 0.2f, 1.4f, M_RED);
  }
  PT(V_stealth_wing, -14.0f, 11.0f, -6.5f, 6.5f, -3.5f, -1.2f, M_CHARCOAL); // belly bomb-bay doors
  mfinish(V_stealth_wing);

  // ---- 6. Modern Aegis Guided-Missile Destroyer — Long x:-54..54 warship, VLS cells, 5-inch gun, SPY-1 bridge & M_HELIPAD_YEL 'H'
  V_destroyer = mnew(-55, 56, -14, 14, 0, 34);
  // Waterline M_NAVY_DARK lower hull + flared M_NAVY_GRAY upper hull
  BX(V_destroyer, -54.0f, 54.0f, -11.5f, 11.5f, 0.0f, 3.5f, M_NAVY_DARK);
  BX(V_destroyer, -54.0f, 22.0f, -12.0f, 12.0f, 3.5f, 10.2f, M_NAVY_GRAY);
  BX(V_destroyer,  18.0f, 54.0f, -12.0f, 12.0f, 3.5f, 11.8f, M_NAVY_GRAY);
  CV(V_destroyer, -54.5f, -32.0f, -13.0f, 13.0f, 8.8f, 12.5f); // low stern helipad freeboard
  // Razor-sharp raked clipper bow planes (converging to x=54, y=0, z=11.8 with authentic naval bow flare)
  mplane(V_destroyer, 15.0f, 55.5f,   0.0f, 13.5f, -0.5f, 13.0f, v3(54.0f, 0, 11.8f), vnorm(v3(12.0f,  38.0f, -5.5f)), 0, 2);
  mplane(V_destroyer, 15.0f, 55.5f, -13.5f,  0.0f, -0.5f, 13.0f, v3(54.0f, 0, 11.8f), vnorm(v3(12.0f, -38.0f, -5.5f)), 0, 2);
  // Stern quarter taper
  mplane(V_destroyer, -55.0f, -33.0f,   0.0f, 13.5f, -0.5f, 12.0f, v3(-54.0f,  9.8f, 0), vnorm(v3(-2.2f,  20.0f, 0.0f)), 0, 2);
  mplane(V_destroyer, -55.0f, -33.0f, -13.5f,  0.0f, -0.5f, 12.0f, v3(-54.0f, -9.8f, 0), vnorm(v3(-2.2f, -20.0f, 0.0f)), 0, 2);
  PT(V_destroyer, 18.5f, 50.5f, -9.5f, 9.5f, 11.0f, 12.0f, M_NAVY_DARK);
  // Forward 5-inch stealth naval deck gun turret
  BX(V_destroyer, 33.0f, 40.5f, -3.8f, 3.8f, 11.8f, 16.2f, M_NAVY_GRAY);
  mplane(V_destroyer, 37.0f, 41.5f, -4.5f, 4.5f, 11.8f, 17.0f, v3(38.5f, 0, 16.2f), vnorm(v3(1.0f, 0, 0.9f)), 0, 2);
  mcap(V_destroyer, v3(39.0f, 0.0f, 14.2f), v3(48.5f, 0.0f, 16.6f), 1.0f, M_GUN, 0);
  // Forward Mk-41 VLS missile hatch matrix
  BX(V_destroyer, 19.5f, 30.5f, -5.2f, 5.2f, 11.5f, 12.8f, M_STEEL);
  for (int xi = 0; xi < 4; xi++) {
    for (int yi = -1; yi <= 1; yi++) {
      float vx = 20.4f + xi * 2.5f, vy = yi * 2.6f;
      int cellMat = (xi == 2 && yi == 0) ? M_RED : M_SAM_WHITE;
      BX(V_destroyer, vx, vx + 1.7f, vy - 0.8f, vy + 0.8f, 12.0f, 13.0f, cellMat);
    }
  }
  // Stepped stealth superstructure, AN/SPY-1 phased-array panels, bridge, funnels & CIWS domes
  BX(V_destroyer, -32.0f, 17.5f, -9.2f, 9.2f, 9.8f, 15.2f, M_NAVY_GRAY);
  BX(V_destroyer,  -2.0f, 15.5f, -8.0f, 8.0f, 15.2f, 20.5f, M_NAVY_GRAY);
  BX(V_destroyer,   3.0f, 13.2f, -6.8f, 6.8f, 20.5f, 23.8f, M_NAVY_GRAY);
  BX(V_destroyer,   9.8f, 13.5f, -5.6f, 5.6f, 21.3f, 22.9f, M_GLASS); // bridge windows
  BX(V_destroyer,   5.5f, 12.5f, -7.0f, 7.0f, 21.4f, 22.8f, M_BGLASS);
  for (int s = -1; s <= 1; s += 2) {
    // Octagonal AN/SPY-1 Aegis radar array panels on forward & side superstructure
    BX(V_destroyer, 13.5f, 15.8f, s > 0 ? 2.5f : -6.5f, s > 0 ? 6.5f : -2.5f, 16.0f, 19.6f, M_STEEL);
    BX(V_destroyer,  8.5f, 12.5f, s > 0 ? 7.6f : -8.3f, s > 0 ? 8.3f : -7.6f, 16.0f, 19.6f, M_STEEL);
    // Midship angled Harpoon anti-ship missile canisters
    mcap(V_destroyer, v3(-19.5f, s * 6.5f, 15.5f), v3(-15.0f, s * 2.0f, 18.2f), 1.2f, M_NAVY_DARK, 0);
  }
  // Twin raked turbine exhaust funnels + fore/aft Phalanx CIWS white domes
  BX(V_destroyer, -14.5f, -4.5f, -4.6f, 4.6f, 15.2f, 22.2f, M_NAVY_GRAY);
  BX(V_destroyer, -13.2f, -9.8f, -3.2f, 3.2f, 21.5f, 22.8f, M_NOZ);
  BX(V_destroyer,  -8.8f, -5.6f, -3.2f, 3.2f, 21.5f, 22.8f, M_NOZ);
  mcyl(V_destroyer,  16.2f, 0.0f, 15.2f, 18.8f, 1.7f, M_SAM_WHITE, 0);
  mcyl(V_destroyer, -17.5f, 0.0f, 15.2f, 18.8f, 1.7f, M_SAM_WHITE, 0);
  // Aft Mk-41 VLS missile hatch block
  BX(V_destroyer, -30.5f, -20.5f, -5.2f, 5.2f, 14.8f, 15.8f, M_STEEL);
  for (int xi = 0; xi < 4; xi++) {
    for (int yi = -1; yi <= 1; yi++) {
      float vx = -29.8f + xi * 2.3f, vy = yi * 2.6f;
      BX(V_destroyer, vx, vx + 1.6f, vy - 0.8f, vy + 0.8f, 15.2f, 16.1f, (xi == 1 && yi == 1) ? M_RED : M_SAM_WHITE);
    }
  }
  // Aegis lattice radar mast tower
  BX(V_destroyer, -2.0f, 1.5f, -2.0f, 2.0f, 23.8f, 31.8f, M_NAVY_GRAY);
  BX(V_destroyer, -1.2f, 0.8f, -6.5f, 6.5f, 27.2f, 28.4f, M_NAVY_DARK);
  BX(V_destroyer, -1.0f, 0.6f, -7.2f, -6.2f, 27.4f, 28.6f, M_RED);
  BX(V_destroyer, -1.0f, 0.6f,  6.2f,  7.2f, 27.4f, 28.6f, M_RADAR_GREEN);
  // Helicopter hangar shutter doors + rear dark flight deck with bold M_HELIPAD_YEL 'H' marking!
  BX(V_destroyer, -32.6f, -31.2f, -6.2f, -0.6f, 8.8f, 14.0f, M_NAVY_DARK);
  BX(V_destroyer, -32.6f, -31.2f,  0.6f,  6.2f, 8.8f, 14.0f, M_NAVY_DARK);
  PT(V_destroyer, -53.2f, -32.2f, -10.5f, 10.5f, 7.8f, 9.0f, M_NAVY_DARK);
  // Helipad yellow perimeter box
  PT(V_destroyer, -51.5f, -50.2f, -8.2f,  8.2f, 7.8f, 9.0f, M_HELIPAD_YEL);
  PT(V_destroyer, -35.8f, -34.5f, -8.2f,  8.2f, 7.8f, 9.0f, M_HELIPAD_YEL);
  PT(V_destroyer, -51.5f, -34.5f, -8.4f, -7.2f, 7.8f, 9.0f, M_HELIPAD_YEL);
  PT(V_destroyer, -51.5f, -34.5f,  7.2f,  8.4f, 7.8f, 9.0f, M_HELIPAD_YEL);
  // Bold 'H' painted in M_HELIPAD_YEL on rear helipad
  PT(V_destroyer, -47.5f, -38.5f, -4.6f, -2.6f, 7.8f, 9.0f, M_HELIPAD_YEL);
  PT(V_destroyer, -47.5f, -38.5f,  2.6f,  4.6f, 7.8f, 9.0f, M_HELIPAD_YEL);
  PT(V_destroyer, -44.0f, -42.0f, -4.6f,  4.6f, 7.8f, 9.0f, M_HELIPAD_YEL);
  mfinish(V_destroyer);

  // Destroyer mast-top spinning air-search radar bar
  V_ship_radar = mnew(-3, 3, -9, 9, -2, 3);
  BX(V_ship_radar, -1.4f, 1.4f, -8.2f, 8.2f, -0.4f, 1.8f, M_NAVY_GRAY);
  PT(V_ship_radar,  0.5f, 1.6f, -7.6f, 7.6f, -0.2f, 1.6f, M_RADAR_GREEN);
  mfinish(V_ship_radar);

  // ---- 7. Autonomous Recon / Combat UAV Drone — Sleek high-aspect wings, V-tail & glowing M_RADAR_GREEN nose sensor
  V_drone = mnew(-22, 22, -27, 27, -5, 10);
  mell(V_drone, 9.2f, 0.0f, 1.4f, 10.2f, 3.0f, 2.7f, M_STEALTH, 0);
  mcap(V_drone, v3(8.0f, 0.0f, 1.0f), v3(-17.5f, 0.0f, 1.4f), 2.1f, M_NAVY_GRAY, 0);
  // Glowing M_RADAR_GREEN nose sensor dome & under-chin EO/IR gimbal turret
  mell(V_drone, 18.8f, 0.0f, 1.1f, 2.2f, 1.8f, 1.5f, M_RADAR_GREEN, 0);
  mell(V_drone, 13.5f, 0.0f, -1.6f, 2.1f, 1.9f, 1.9f, M_DARK, 0);
  BX(V_drone, 14.4f, 16.0f, -1.4f, 1.4f, -2.6f, -0.6f, M_RADAR_GREEN);
  // Dorsal turbofan intake & glowing exhaust nozzle
  mcap(V_drone, v3(-9.5f, 0.0f, 2.8f), v3(-17.5f, 0.0f, 2.8f), 1.6f, M_DARK, 0);
  mell(V_drone, -18.0f, 0.0f, 2.8f, 1.2f, 1.2f, 1.2f, M_CYAN, 0);
  // High-aspect swept wings, underwing tactical micro-missiles & canted V-tail
  for (int s = -1; s <= 1; s += 2) {
    mcap(V_drone, v3(2.2f, s * 2.0f, 1.0f), v3(-3.5f, s * 25.5f, 1.4f), 2.1f, M_STEALTH, 0);
    CV(V_drone, -9.0f, 8.0f, s > 0 ? 3.5f : -26.5f, s > 0 ? 26.5f : -3.5f, 2.2f, 5.0f);
    CV(V_drone, -9.0f, 8.0f, s > 0 ? 3.5f : -26.5f, s > 0 ? 26.5f : -3.5f, -4.5f, 0.0f);
    BX(V_drone, -4.8f, -2.5f, s > 0 ? 24.8f : -26.0f, s > 0 ? 26.0f : -24.8f, 0.6f, 2.2f, s < 0 ? M_RED : M_RADAR_GREEN);
    // Underwing micro-missile
    mcap(V_drone, v3(-2.5f, s * 9.0f, -1.0f), v3(5.5f, s * 9.0f, -1.0f), 0.95f, M_SAM_WHITE, 0);
    mell(V_drone, 6.0f, s * 9.0f, -1.0f, 1.1f, 0.9f, 0.9f, M_RED, 0);
    // Upward canted V-tail stabilizer fins
    mcap(V_drone, v3(-14.5f, s * 1.0f, 1.8f), v3(-19.5f, s * 8.2f, 8.2f), 1.3f, M_STEALTH, 0);
    mcap(V_drone, v3(-12.5f, s * 0.8f, 1.8f), v3(-17.5f, s * 7.8f, 8.0f), 1.1f, M_NAVY_GRAY, 0);
  }
  mfinish(V_drone);
}

// ---------------------------------------------------------------- Soldier skeleton helper
enum { H_WAIT = 0, H_WALK, H_AIM, H_RUN, H_HIT, H_DEAD, H_FLY, H_GONE };

typedef struct {
  int state, kind, id; // kind 0 = rifle, 1 = RPG
  V3 pos, vel;
  float yaw, anim, fall, fallTo, stateT, lean, spin, speed, aimP, flash;
  float hp;
  float fireT; int burst, loaded;
  float poseA, poseB;
  V3 muzzle;
  float patrolX, patrolY;
} Soldier;

static void sol_xf(const Soldier *s, Xf *root, Xf *torso, Xf *head, Xf leg[2], Xf arm[2], Xf *gun) {
  *root = xf(m3mul(rotZ(s->yaw), rotY(s->fall)), s->pos);
  float sw = 0.0f, crouch = 0.0f;
  if (s->state == H_WALK || s->state == H_RUN) sw = sinf(s->anim) * (s->state == H_RUN ? 0.85f : 0.60f);
  if (s->state == H_AIM) crouch = 0.25f;
  float bob = (s->state == H_WALK || s->state == H_RUN) ? fabsf(cosf(s->anim)) * 0.8f : 0.0f;
  *torso = xf_child(*root, vmul(v3(0, 0, 9.5f - crouch * 4.0f + bob), HS), rotY(s->lean));
  *head  = xf_child(*torso, vmul(v3(0.2f, 0, 7.0f), HS), m3id());
  float dead = (s->state == H_DEAD || s->state == H_HIT || s->state == H_FLY) ? 1.0f : 0.0f;
  for (int k = 0; k < 2; k++) {
    float sg = k ? 1.0f : -1.0f;
    float la = sg * sw + crouch * (k ? 1.1f : -0.5f) + dead * (k ? s->poseA : -s->poseB) * 0.7f;
    leg[k] = xf_child(*root, vmul(v3(0, sg * 1.2f, 9.5f - crouch * 4.0f + bob), HS),
                      m3mul(rotX(sg * dead * 0.35f), rotY(-la)));
    float ap = dead > 0.0f ? (k ? 2.2f * s->poseB : -0.6f - s->poseA) : (1.15f + s->aimP * 0.8f);
    arm[k] = xf_child(*torso, vmul(v3(0.3f, sg * 3.2f, 6.5f), HS),
                      m3mul(rotX(sg * (dead > 0.0f ? 0.9f : -0.35f)), rotY(-ap)));
  }
  *gun = xf_child(*torso, vmul(v3(2.4f, 1.4f, s->kind ? 7.4f : 5.4f), HS), rotY(-s->aimP));
}

static void sol_draw(const Soldier *s, int shadowOnly) {
  if (s->state == H_WAIT || s->state == H_GONE) return;
  Xf root, torso, head, leg[2], arm[2], gun;
  sol_xf(s, &root, &torso, &head, leg, arm, &gun);
  flashAmt = s->flash; mscale = HS; cloudNow = cloud_shade(s->pos.x, s->pos.y, simT);
  draw_model(H_torso, torso, O_HUMAN, shadowOnly);
  draw_model(H_head,  head,  O_HUMAN, shadowOnly);
  for (int k = 0; k < 2; k++) {
    draw_model(H_leg, leg[k], O_HUMAN, shadowOnly);
    draw_model(H_arm, arm[k], O_HUMAN, shadowOnly);
  }
  if (s->state != H_DEAD && s->state != H_FLY && (s->kind == 0 || s->loaded >= 0)) {
    draw_model(s->kind ? H_rpg : H_rifle, gun, O_HUMAN, shadowOnly);
  }
  flashAmt = 0.0f; mscale = 1.0f;
}

// ---------------------------------------------------------------- Living Civilians & Road Traffic Vehicles
typedef struct {
  int active, kind; // 0=Student, 1=City Commuter, 2=Village Farmer
  int panic, umbrella;
  float x, y, yaw, anim, speed, homeX, homeY, tgtX, tgtY, waitT;
} Civilian;

static void civ_draw(const Civilian *c, int shadowOnly) {
  if (!c->active) return;
  if (c->x < camX - 40.0f || c->x > camX + W + 40.0f ||
      c->y < camY / SY - 50.0f || c->y > (camY + H) / SY + 60.0f) return;
  Xf root = xf(rotZ(c->yaw), v3(c->x, c->y, 0.0f));
  float sw = sinf(c->anim) * (c->panic ? 0.90f : 0.55f);
  float bob = fabsf(cosf(c->anim)) * (c->panic ? 1.1f : 0.6f);
  Xf torso = xf_child(root, vmul(v3(0, 0, 9.2f + bob), HS), rotY(c->panic ? 0.25f : 0.05f));
  Xf head  = xf_child(torso, vmul(v3(0.1f, 0, 7.0f), HS), m3id());
  int hasUmb = (c->umbrella && (curWeather == WTH_RAIN || curWeather == WTH_STORM));
  flashAmt = 0.0f; mscale = HS * 0.94f; cloudNow = cloud_shade(c->x, c->y, simT);
  draw_model(H_civ_torso[c->kind % 3], torso, O_HUMAN, shadowOnly);
  draw_model(H_civ_head[c->kind % 3],  head,  O_HUMAN, shadowOnly);
  for (int k = 0; k < 2; k++) {
    float sg = k ? 1.0f : -1.0f;
    Xf leg = xf_child(root, vmul(v3(0, sg * 1.1f, 9.2f + bob), HS), rotY(-sg * sw));
    float armAng = (hasUmb && k == 1) ? 1.35f : (-sg * sw * 0.65f);
    Xf arm = xf_child(torso, vmul(v3(0.2f, sg * 3.0f, 6.2f), HS), rotY(-armAng));
    draw_model(H_leg, leg, O_HUMAN, shadowOnly);
    draw_model(H_arm, arm, O_HUMAN, shadowOnly);
  }
  if (hasUmb) {
    Xf umb = xf_child(torso, vmul(v3(1.5f, 2.2f, 6.8f), HS), rotY(0.18f));
    draw_model(H_umbrella[c->umbrella & 1], umb, O_PROP, shadowOnly);
  }
  mscale = 1.0f;
}

enum { TVEH_BUS = 0, TVEH_TRUCK = 1, TVEH_SEDAN = 2, TVEH_PICKUP = 3 };
typedef struct {
  int active, burnt, kind, var; // var selects sedan color
  int axis;     // 0 = moves along X (constant y = lane), 1 = moves along Y (constant x = lane)
  float dir;    // +1 or -1
  float lane;   // fixed lane coordinate
  float minP, maxP; // patrol bounds along axis (wraps seamlessly!)
  float x, y, yaw, speed, maxSpeed, hp, flash, hornCD;
} TrafficVeh;

static void traffic_draw(const TrafficVeh *v, int shadowOnly) {
  if (!v->active) return;
  if (v->x < camX - 70.0f || v->x > camX + W + 70.0f ||
      v->y < camY / SY - 70.0f || v->y > (camY + H) / SY + 90.0f) return;
  Model *m = v->burnt ? V_civ_wreck
           : (v->kind == TVEH_BUS ? V_bus
           : (v->kind == TVEH_TRUCK ? V_truck
           : (v->kind == TVEH_PICKUP ? V_pickup : V_sedan[v->var % 3])));
  cloudNow = cloud_shade(v->x, v->y, simT);
  flashAmt = v->flash;
  mscale = 0.50f;
  draw_model(m, xf(m3mul(rotZ(v->yaw), rotX(v->burnt ? 0.12f : 0.0f)), v3(v->x, v->y, 0.0f)), O_VEHICLE, shadowOnly);
  mscale = 1.0f;
  flashAmt = 0.0f;
}

typedef struct {
  int alive;
  float x, y, z, yaw, speed, hp, maxHp;
  float bombCD, flash, propAng, hornCD, tgtX, tgtY;
} Kirov;

static void kirov_draw(const Kirov *k, int shadowOnly) {
  if (!k->alive) return;
  cloudNow = cloud_shade(k->x, k->y, simT);
  flashAmt = k->flash;
  mscale = 0.78f;
  Xf root = xf(rotZ(k->yaw), v3(k->x, k->y, k->z));
  draw_model(V_kirov_body, root, O_VEHICLE, shadowOnly);
  for (int s = -1; s <= 1; s += 2) {
    Xf prop = xf_child(root, vmul(v3(-28.0f, (float)s * 17.5f, -2.5f), mscale), rotX(k->propAng));
    draw_model(V_kirov_prop, prop, O_VEHICLE, shadowOnly);
  }
  mscale = 1.0f;
  flashAmt = 0.0f;
}

// ---------------------------------------------------------------- Modern Military & Red Alert Expansion Units
enum {
  VEH_APC   = 0,
  VEH_TANK  = 1,
  VEH_APOC  = 2,
  VEH_PRISM = 3,
  VEH_MLRS  = 4,
  VEH_SAM   = 5
};

static void mlrs_draw(float x, float y, float yaw, float turYaw, int burnt, float flash, int shadowOnly) {
  if (!shadowOnly) {
    cloudNow = cloud_shade(x, y, simT);
    flashAmt = flash;
  }
  mscale = 0.52f;
  draw_model(burnt ? V_mlrs_wreck : V_mlrs_hull,
             xf(m3mul(rotZ(yaw), rotX(burnt ? 0.08f : 0.0f)), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
  if (!burnt) {
    draw_model(V_mlrs_pod, xf(rotZ(turYaw), v3(x, y, 6.5f)), O_VEHICLE, shadowOnly);
  }
  mscale = 1.0f;
  flashAmt = 0.0f;
}

static void sam_draw(float x, float y, float yaw, float turYaw, int burnt, float flash, int shadowOnly) {
  if (!shadowOnly) {
    cloudNow = cloud_shade(x, y, simT);
    flashAmt = flash;
  }
  mscale = 0.52f;
  draw_model(burnt ? V_sam_wreck : V_sam_hull,
             xf(m3mul(rotZ(yaw), rotX(burnt ? 0.08f : 0.0f)), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
  if (!burnt) {
    draw_model(V_sam_pod, xf(rotZ(turYaw), v3(x, y, 6.4f)), O_VEHICLE, shadowOnly);
  }
  mscale = 1.0f;
  flashAmt = 0.0f;
}

static void combat_veh_draw(int kind, float x, float y, float yaw, float turYaw, int burnt, float flash, int shadowOnly) {
  if (kind == VEH_MLRS) { mlrs_draw(x, y, yaw, turYaw, burnt, flash, shadowOnly); return; }
  if (kind == VEH_SAM)  { sam_draw(x, y, yaw, turYaw, burnt, flash, shadowOnly);  return; }
  if (!shadowOnly) {
    cloudNow = cloud_shade(x, y, simT);
    flashAmt = flash;
  }
  if (kind == VEH_APOC) {
    mscale = 0.56f;
    draw_model(burnt ? V_apoc_wreck : V_apoc_hull, xf(rotZ(yaw), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
    if (!burnt) draw_model(V_apoc_turret, xf(rotZ(turYaw), v3(x, y, 8.4f)), O_VEHICLE, shadowOnly);
  } else if (kind == VEH_PRISM) {
    mscale = 0.52f;
    draw_model(burnt ? V_prism_wreck : V_prism_hull, xf(rotZ(yaw), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
    if (!burnt) draw_model(V_prism_turret, xf(rotZ(turYaw), v3(x, y, 6.6f)), O_VEHICLE, shadowOnly);
  } else if (kind == VEH_TANK) {
    mscale = 0.50f;
    draw_model(burnt ? V_tank_wreck : V_tank_hull, xf(rotZ(yaw), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
    if (!burnt) draw_model(V_tank_turret, xf(rotZ(turYaw), v3(x, y, 7.0f)), O_VEHICLE, shadowOnly);
  } else {
    mscale = 0.50f;
    draw_model(burnt ? V_apc_wreck : V_apc_hull, xf(rotZ(yaw), v3(x, y, 0.0f)), O_VEHICLE, shadowOnly);
    if (!burnt) draw_model(V_apc_turret, xf(rotZ(turYaw), v3(x, y, 8.0f)), O_VEHICLE, shadowOnly);
  }
  mscale = 1.0f;
  flashAmt = 0.0f;
}

typedef struct {
  int alive, burnt, allied;
  float x, y, yaw, cargo, maxCargo, mineT, speed, hp, maxHp, flash;
  int state;
  float tgtX, tgtY;
} Harvester;

static void harvester_draw(const Harvester *h, int shadowOnly) {
  if (!h->alive && !h->burnt) return;
  if (!shadowOnly) {
    cloudNow = cloud_shade(h->x, h->y, simT);
    flashAmt = h->flash;
  }
  mscale = 0.54f;
  float pitch = (!h->burnt && h->mineT > 0.0f) ? sinf(simT * 26.0f) * 0.03f : 0.0f;
  float roll  = h->burnt ? 0.09f : 0.0f;
  Xf root = xf(m3mul(rotZ(h->yaw), m3mul(rotY(pitch), rotX(roll))), v3(h->x, h->y, 0.0f));
  draw_model(h->burnt ? V_harv_wreck : V_harv_hull, root, O_VEHICLE, shadowOnly);
  mscale = 1.0f;
  flashAmt = 0.0f;
}

enum { AIR_HELI = 0, AIR_STEALTH = 1, AIR_DRONE = 2 };

typedef struct {
  int alive, kind; // 0=Apache Attack Heli, 1=Stealth Bomber, 2=Recon/Combat UAV Drone
  float x, y, z, yaw, speed, hp, maxHp, fireCD, rotorAng, flash, orbitA, cx, cy;
} AirUnit;

static void airunit_draw(const AirUnit *a, int shadowOnly) {
  if (!a->alive) return;
  if (!shadowOnly) {
    cloudNow = cloud_shade(a->x, a->y, simT);
    flashAmt = a->flash;
  }
  if (a->kind == AIR_HELI) {
    mscale = 0.56f;
    float pitch = clampf(a->speed * 0.0020f, 0.0f, 0.14f);
    Xf root = xf(m3mul(rotZ(a->yaw), rotY(pitch)), v3(a->x, a->y, a->z));
    draw_model(V_heli_body, root, O_VEHICLE, shadowOnly);
    Xf mainRot = xf_child(root, vmul(v3(-1.0f, 0.0f, 12.6f), mscale), rotZ(a->rotorAng));
    draw_model(V_heli_rotor, mainRot, O_VEHICLE, shadowOnly);
    Xf tailRot = xf_child(root, vmul(v3(-33.5f, -2.1f, 10.5f), mscale), rotY(a->rotorAng * 2.4f));
    draw_model(V_heli_tailrot, tailRot, O_VEHICLE, shadowOnly);
  } else if (a->kind == AIR_STEALTH) {
    mscale = 0.64f;
    float bank = 0.06f * sinf(simT * 1.3f + a->orbitA);
    Xf root = xf(m3mul(rotZ(a->yaw), rotX(bank)), v3(a->x, a->y, a->z));
    draw_model(V_stealth_wing, root, O_VEHICLE, shadowOnly);
  } else {
    mscale = 0.50f;
    float bank = 0.10f * sinf(simT * 2.1f + a->orbitA);
    Xf root = xf(m3mul(rotZ(a->yaw), rotX(bank)), v3(a->x, a->y, a->z));
    draw_model(V_drone, root, O_VEHICLE, shadowOnly);
  }
  mscale = 1.0f;
  flashAmt = 0.0f;
}

typedef struct {
  int alive, axis;
  float x, y, minP, maxP, dir, yaw, speed, hp, maxHp, fireCD, radarAng, flash;
} NavalShip;

static void ship_draw(const NavalShip *s, int shadowOnly) {
  if (!s->alive) return;
  if (!shadowOnly) {
    cloudNow = cloud_shade(s->x, s->y, simT);
    flashAmt = s->flash;
  }
  mscale = 0.66f;
  float bobZ = sinf(simT * 1.6f + s->x * 0.015f) * 0.45f;
  float roll = sinf(simT * 1.2f + s->y * 0.015f) * 0.025f;
  Xf root = xf(m3mul(rotZ(s->yaw), rotX(roll)), v3(s->x, s->y, bobZ));
  draw_model(V_destroyer, root, O_VEHICLE, shadowOnly);
  Xf rad = xf_child(root, vmul(v3(-0.25f, 0.0f, 32.2f), mscale), rotZ(s->radarAng));
  draw_model(V_ship_radar, rad, O_VEHICLE, shadowOnly);
  mscale = 1.0f;
  flashAmt = 0.0f;
}

#endif // MODELS_UNITS_H
