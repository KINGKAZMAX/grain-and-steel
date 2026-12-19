// Articulated Voxel Infantry (Rifle + RPG), Armored APCs, and Main Battle Tanks.
#ifndef MODELS_UNITS_H
#define MODELS_UNITS_H

#include "mechs.h"

#define HS 1.42f // Infantry drawn slightly larger than life so they stay ultra-readable in tall wheat!

static Model *H_torso, *H_head, *H_leg, *H_arm, *H_rifle, *H_rpg;
static Model *V_apc_hull, *V_apc_turret, *V_apc_wreck;
static Model *V_tank_hull, *V_tank_turret, *V_tank_wreck;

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

#endif // MODELS_UNITS_H
