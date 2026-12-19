// Visual & performance inspection test for Step 3: Mechs, Boss, Infantry, Tanks, Props, and City Buildings.
#include "../src/engine/core.h"
#include "../src/engine/jobs.h"
#include "../src/engine/post.h"
#include "../src/world/world.h"
#include "../src/models/materials.h"
#include "../src/models/mechs.h"
#include "../src/models/units.h"
#include "../src/models/props.h"
#include "../src/world/buildings.h"
#include <sys/time.h>

static double now_ms(void) {
  struct timeval tv; gettimeofday(&tv, NULL);
  return tv.tv_sec * 1000.0 + tv.tv_usec * 0.001;
}

int main(void) {
  core_init_luts();
  field_init();
  mats_init();
  jobs_init(0);
  double tb = now_ms();
  mechs_build_all();
  units_models_build();
  props_models_build();
  buildings_models_build();
  printf("All CSG voxel models built in %.1f ms\n", now_ms() - tb);

  // ---- Shot 1: 3 Playable Mechs + Boss standing in Golden Wheat Field (Day)
  {
    curMap = MAP_HARVEST; core_set_tod(TOD_DAY); mats_update_tod();
    world_clear_grids(); nTrees = nProps = 0; buildings_clear();
    float cx = 920.0f, cy = 840.0f;
    camX = floorf(cx - W * 0.5f); camY = floorf(cy * SY - H * 0.5f);
    camXi = (int)camX; camYi = (int)camY;
    for (frameN = 0; frameN < 60; frameN++) { simT = frameN * DT; nsrc = npush = nlights = 0; field_update(simT); }

    ChassisType chs[4] = {CHASSIS_VANGUARD, CHASSIS_ANVIL, CHASSIS_KESTREL, CHASSIS_E_BOSS};
    float xs[4] = {cx - 155, cx - 55, cx + 45, cx + 150};
    float ys[4] = {cy + 18,  cy - 8,  cy + 12, cy - 16};
    MechXf mx[4];
    for (int i = 0; i < 4; i++) {
      MechPose p;
      mech_compute_pose(&p, chs[i], xs[i], ys[i], (i == 2 ? 22.0f : 0.0f),
                        0.65f + i * 0.15f, -0.2f, 0.4f * i, (i == 1 ? 50.0f : 0.0f),
                        0.0f, (i == 2 ? 0.85f : 0.0f), 0.0f, 0.0f, (i == 2 ? 1.0f : 0.25f),
                        0.0f, 1, v3(cx, cy + 160, 20));
      mech_xf(&p, chs[i], &mx[i]);
      stamp_flat(xs[i], ys[i], 24.0f, 0.85f, 0, 0);
    }
    sm_clear();
    for (int i = 0; i < 4; i++) mech_draw(&mx[i], chs[i], 1);
    draw_ground(simT);
    draw_fields(simT);
    for (int i = 0; i < 4; i++) {
      cloudNow = cloud_shade(xs[i], ys[i], simT);
      mech_draw(&mx[i], chs[i], 0);
    }
    post_finish();
    write_ppm("captures/m_mechs.ppm");
  }

  // ---- Shot 2: Rural Farmstead (Barn, Silo, Poplars, Tractor, Hay, Scarecrow, Infantry Squad, Tank & APC!)
  {
    curMap = MAP_HARVEST; core_set_tod(TOD_DAY); mats_update_tod();
    world_clear_grids(); nTrees = nProps = 0; buildings_clear();
    float cx = 560.0f, cy = 540.0f;
    camX = floorf(cx - W * 0.5f); camY = floorf(cy * SY - H * 0.5f);
    camXi = (int)camX; camYi = (int)camY;
    add_building(BSTYLE_BARN, 415, 455, 0);
    add_building(BSTYLE_SILO, 468, 448, 0);
    for (int i = 0; i < 8; i++) add_tree(360 + i * 56.0f, 385 + i * 10.0f, 1.05f, 0, i % 3);
    add_prop(PROP_HAY, 440, 560, 0.4f, 0);
    add_prop(PROP_HAY, 466, 578, 1.1f, 0);
    add_prop(PROP_SCARE, 540, 625, 0.8f, 0);
    add_prop(PROP_TRACTOR, 555, 510, 0.25f, 0);
    for (int i = 0; i < 3; i++) add_prop(PROP_POLE, 380 + i * 195.0f, 520 + i * 38.0f, 1.76f, 0);

    Soldier sols[5];
    for (int i = 0; i < 5; i++) {
      memset(&sols[i], 0, sizeof(Soldier));
      sols[i].state = (i == 0 ? H_WALK : H_AIM); sols[i].kind = (i == 2);
      sols[i].pos = v3(580 + i * 26.0f, 595 + (i & 1) * 18.0f, 0);
      sols[i].yaw = -2.4f; sols[i].anim = i * 1.1f; sols[i].loaded = 1;
    }
    for (frameN = 0; frameN < 40; frameN++) { simT = frameN * DT; nsrc = npush = nlights = 0; field_update(simT); }

    double t0 = now_ms();
    sm_clear();
    buildings_draw_all(1, simT);
    props_draw_all(1, simT);
    for (int i = 0; i < 5; i++) sol_draw(&sols[i], 1);
    draw_model(V_tank_hull, xf(rotZ(2.6f), v3(665, 570, 0)), O_VEHICLE, 1);
    draw_model(V_tank_turret, xf(rotZ(2.9f), v3(665, 570, 14)), O_VEHICLE, 1);
    draw_model(V_apc_hull, xf(rotZ(2.8f), v3(720, 630, 0)), O_VEHICLE, 1);
    draw_model(V_apc_turret, xf(rotZ(3.1f), v3(720, 630, 16)), O_VEHICLE, 1);

    draw_ground(simT);
    draw_fields(simT);
    buildings_draw_all(0, simT);
    props_draw_all(0, simT);
    for (int i = 0; i < 5; i++) sol_draw(&sols[i], 0);
    cloudNow = cloud_shade(665, 570, simT);
    draw_model(V_tank_hull, xf(rotZ(2.6f), v3(665, 570, 0)), O_VEHICLE, 0);
    draw_model(V_tank_turret, xf(rotZ(2.9f), v3(665, 570, 14)), O_VEHICLE, 0);
    draw_model(V_apc_hull, xf(rotZ(2.8f), v3(720, 630, 0)), O_VEHICLE, 0);
    draw_model(V_apc_turret, xf(rotZ(3.1f), v3(720, 630, 16)), O_VEHICLE, 0);
    post_finish();
    printf("Farm+Units frame time: %.2f ms\n", now_ms() - t0);
    write_ppm("captures/m_farm_units.ppm");
  }

  // ---- Shot 3 & 4: Destructible City Downtown + Central Park (Dusk & Cyber Midnight!)
  for (int pass = 0; pass < 2; pass++) {
    curMap = MAP_SKYLINE;
    core_set_tod(pass == 0 ? TOD_DUSK : TOD_NIGHT);
    mats_update_tod();
    world_clear_grids(); nTrees = nProps = 0; buildings_clear();
    float cx = 740.0f, cy = 540.0f;
    camX = floorf(cx - W * 0.5f); camY = floorf(cy * SY - H * 0.5f);
    camXi = (int)camX; camYi = (int)camY;
    int b0 = add_building(BSTYLE_TOWER,     620, 420, 0); (void)b0;
    int b1 = add_building(BSTYLE_APARTMENT, 620, 625, 0); bldgs[b1].state = BSTATE_DAMAGED;
    int b2 = add_building(BSTYLE_RADAR,     845, 425, 1); (void)b2;
    int b3 = add_building(BSTYLE_WAREHOUSE, 540, 635, 0); bldgs[b3].state = BSTATE_RUBBLE;
    add_building(BSTYLE_TOWER, 865, 340, 0);
    add_tree(825, 625, 1.0f, 1, 0);
    add_tree(885, 640, 1.1f, 0, 1);
    add_tree(930, 610, 0.95f, 1, 1);
    add_prop(PROP_LAMP, 702, 480, 0.0f, 0);
    add_prop(PROP_LAMP, 778, 480, PI, 0);
    add_prop(PROP_LAMP, 702, 600, 0.0f, 0);
    add_prop(PROP_LAMP, 778, 600, PI, 0);
    add_prop(PROP_CAR, 725, 550, 1.57f, 0);
    add_prop(PROP_CAR, 756, 460, -1.57f, 1);
    add_prop(PROP_BARRICADE, 736, 515, 0.0f, 0);

    MechPose mp; MechXf mxf;
    mech_compute_pose(&mp, CHASSIS_VANGUARD, 742, 575, 0, -0.7f, 0.35f, 0.9f, 40.0f, 0, 0, 0, 0, 0.4f, 0, 1, v3(845, 425, 25));
    mech_xf(&mp, CHASSIS_VANGUARD, &mxf);

    int dummy = 0; V3 hp, hv;
    for (frameN = 0; frameN < 30; frameN++) {
      simT = frameN * DT; nsrc = npush = nlights = 0;
      props_update_sim(simT, &dummy, &hp, &hv);
      field_update(simT);
    }
    double t0 = now_ms();
    nsrc = npush = nlights = 0;
    props_update_sim(simT, &dummy, &hp, &hv);
    sm_clear();
    buildings_draw_all(1, simT);
    props_draw_all(1, simT);
    mech_draw(&mxf, CHASSIS_VANGUARD, 1);
    draw_ground(simT);
    draw_fields(simT);
    buildings_draw_all(0, simT);
    props_draw_all(0, simT);
    cloudNow = cloud_shade(742, 575, simT);
    mech_draw(&mxf, CHASSIS_VANGUARD, 0);
    post_finish();
    printf("City pass=%d frame time: %.2f ms\n", pass, now_ms() - t0);
    write_ppm(pass == 0 ? "captures/m_city_dusk.ppm" : "captures/m_city_night.ppm");
  }

  jobs_shutdown();
  return 0;
}
