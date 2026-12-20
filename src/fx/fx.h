// Volumetric depth-buffered particles, Bayer-stippled toon puffs, shock-diamond thruster plumes,
// tracers, railbeams, homing missiles, RPGs, explosions, water spray, blood splatters, and ground fires.
#ifndef FX_FX_H
#define FX_FX_H

#include "../engine/core.h"
#include "../world/world.h"

enum {
  P_CHAFF = 0, P_DUST, P_SMOKE, P_FIRE, P_SPARK, P_BLOOD, P_MIST,
  P_DEBRIS, P_SHELL, P_EMBER, P_STRAW, P_HAT, P_STEAM, P_FLASH,
  P_WATER_SPRAY, P_RAIL_BEAM,
  P_CONTRAIL, P_TESLA_ARC, P_PRISM_BEAM, P_SONIC_RING
};

typedef struct {
  uint8_t type, alive, flag;
  V3 p, v, p2; // p2 used by P_RAIL_BEAM, P_TESLA_ARC, P_PRISM_BEAM end point
  float age, life, size, seed;
  float c[3];
} Part;

#define MAXPART 8192
static Part parts[MAXPART];
static int partHi;
static float shakeAmp;

static Part *spawn_part(int type, V3 p, V3 v, float life, float size) {
  for (int k = 0; k < MAXPART; k++) {
    int i = (partHi + k) % MAXPART;
    if (!parts[i].alive) {
      Part *q = &parts[i]; memset(q, 0, sizeof *q);
      q->type = (uint8_t)type; q->alive = 1;
      q->p = p; q->v = v; q->life = life; q->size = size; q->seed = frand();
      partHi = (i + 1) % MAXPART;
      return q;
    }
  }
  Part *q = &parts[partHi];
  partHi = (partHi + 1) % MAXPART;
  memset(q, 0, sizeof *q);
  q->type = (uint8_t)type; q->alive = 1;
  q->p = p; q->v = v; q->life = life; q->size = size; q->seed = frand();
  return q;
}
static inline void pcol(Part *q, uint32_t hex) { hexlin(hex, q->c); }

// ---------------------------------------------------------------- shock rings, ground fires, flash lights
typedef struct { float x, y, age, life, speed, w, v; } ShockRing;
#define MAXRING 20
static ShockRing rings[MAXRING];
static void add_shock(float x, float y, float speed, float w, float v, float life) {
  for (int i = 0; i < MAXRING; i++) if (rings[i].life <= 0) {
    ShockRing r = {x, y, 0, life, speed, w, v}; rings[i] = r; return;
  }
}

typedef struct { float x, y, rad, life, age, power; } GFire;
#define MAXGF 36
static GFire gfires[MAXGF];
static void add_gfire(float x, float y, float rad, float life, float power) {
  int slot = -1;
  float oldest = -1.0f;
  for (int i = 0; i < MAXGF; i++) {
    if (gfires[i].life <= 0.0f) { slot = i; break; }
    if (gfires[i].age > oldest) { oldest = gfires[i].age; slot = i; }
  }
  GFire f = {x, y, rad, life, 0, power};
  gfires[slot] = f;
}

typedef struct { V3 p; float r, g, b, rad, age, life; } FlashL;
#define MAXFL 24
static FlashL flashes[MAXFL];
static void add_flash(V3 p, float r, float g, float b, float rad, float life) {
  for (int i = 0; i < MAXFL; i++) if (flashes[i].life <= 0) {
    FlashL f = {p, r, g, b, rad, 0, life}; flashes[i] = f; return;
  }
}

// ---------------------------------------------------------------- projectiles
enum { TR_AUTOCANNON = 0, TR_PULSE, TR_RIFLE, TR_TANK_SHELL, TR_ENEMY_CANNON };
typedef struct {
  int alive, kind, fromPlayer;
  V3 p, dir, prevP;
  float speed, distLeft, damage;
} Tracer;
#define MAXTR 320
static Tracer tracers[MAXTR];

static void fire_tracer(int kind, int fromPlayer, V3 from, V3 dir, float speed, float maxDist, float damage) {
  for (int i = 0; i < MAXTR; i++) if (!tracers[i].alive) {
    Tracer *t = &tracers[i];
    t->alive = 1; t->kind = kind; t->fromPlayer = fromPlayer;
    t->p = from; t->prevP = from; t->dir = vnorm(dir);
    t->speed = speed; t->distLeft = maxDist; t->damage = damage;
    return;
  }
}

enum { RK_RPG = 0, RK_HOMING, RK_MORTAR, RK_ENEMY_MISSILE, RK_FLARE };
typedef struct {
  int alive, kind, fromPlayer;
  int targetType, targetIdx; // optional homing lock (-1 = ground point)
  int chaffBroken;           // 1 = missile radar lock broken by chaff/flare decoys!
  V3 p, prevP, v, to;
  float age, life, damage, splashRad;
} Rocket;
#define MAXRK 64
static Rocket rockets[MAXRK];

static void fire_rocket(int kind, int fromPlayer, V3 from, V3 to, V3 v0, float life, float damage, float splashRad, int tType, int tIdx) {
  for (int i = 0; i < MAXRK; i++) if (!rockets[i].alive) {
    Rocket *r = &rockets[i];
    memset(r, 0, sizeof *r);
    r->alive = 1; r->kind = kind; r->fromPlayer = fromPlayer;
    r->p = from; r->prevP = from; r->to = to; r->v = v0; r->age = 0; r->life = life;
    r->damage = damage; r->splashRad = splashRad;
    r->targetType = tType; r->targetIdx = tIdx;
    return;
  }
}

// Exact 3D segment-segment closest squared distance (for zero-tunneling missile-vs-missile physical interception!)
static inline float seg_seg_dist2(V3 p1, V3 q1, V3 p2, V3 q2, V3 *outMid) {
  V3 d1 = vsub(q1, p1), d2 = vsub(q2, p2), r = vsub(p1, p2);
  float a = vdot(d1, d1), e = vdot(d2, d2), f = vdot(d2, r);
  float s = 0.0f, t = 0.0f;
  if (a <= 1e-6f && e <= 1e-6f) {
    if (outMid) *outMid = vmul(vadd(p1, p2), 0.5f);
    return vdot(r, r);
  }
  if (a <= 1e-6f) {
    s = 0.0f; t = clampf(f / e, 0.0f, 1.0f);
  } else {
    float c = vdot(d1, r);
    if (e <= 1e-6f) {
      t = 0.0f; s = clampf(-c / a, 0.0f, 1.0f);
    } else {
      float b = vdot(d1, d2);
      float denom = a * e - b * b;
      s = (denom != 0.0f) ? clampf((b * f - c * e) / denom, 0.0f, 1.0f) : 0.0f;
      t = (b * s + f) / e;
      if (t < 0.0f) { t = 0.0f; s = clampf(-c / a, 0.0f, 1.0f); }
      else if (t > 1.0f) { t = 1.0f; s = clampf((b - c) / a, 0.0f, 1.0f); }
    }
  }
  V3 c1 = vadd(p1, vmul(d1, s));
  V3 c2 = vadd(p2, vmul(d2, t));
  if (outMid) *outMid = vmul(vadd(c1, c2), 0.5f);
  return vlen2(vsub(c1, c2));
}

static void fx_clear_all(void) {
  memset(parts, 0, sizeof parts); partHi = 0;
  memset(rings, 0, sizeof rings);
  memset(gfires, 0, sizeof gfires);
  memset(flashes, 0, sizeof flashes);
  memset(tracers, 0, sizeof tracers);
  memset(rockets, 0, sizeof rockets);
  shakeAmp = 0.0f;
}

// ---------------------------------------------------------------- depth-buffered puff & line drawing
static void draw_puff(V3 c, float r, const float *col, float alpha, float emis, float glowUnder) {
  if (r > 13.0f) r = 13.0f;
  int cx, cy; float cd; proj(c.x, c.y, c.z, &cx, &cy, &cd);
  int R = (int)ceilf(r);
  if (cx + R < 0 || cx - R >= W || cy + R < 0 || cy - R >= H) return;
  float dl[3] = {0, 0, 0};
  if (emis <= 0.0f && nlights > 0 && r >= 2.2f) dyn_light(c.x, c.y, c.z, NULL, dl);
  float inv = 1.0f / maxf(r, 0.5f);
  float maxD = cd + r * 0.55f;
  for (int dy = -R; dy <= R; dy++) {
    int sy = cy + dy;
    if ((unsigned)sy >= H) continue;
    float ny = (dy + 0.5f) * inv;
    float ny2 = ny * ny;
    for (int dx = -R; dx <= R; dx++) {
      int sx = cx + dx;
      if ((unsigned)sx >= W) continue;
      if (maxD <= zb[sy][sx]) continue; // fast early-Z reject before sqrtf & Bayer stipple!
      float nx = (dx + 0.5f) * inv;
      float rr = nx * nx + ny2;
      if (rr >= 1.0f) continue;
      float nz = sqrtf(1.0f - rr), d = cd + nz * r * 0.55f;
      if (d <= zb[sy][sx]) continue;
      float a = alpha * (rr > 0.6f ? 1.0f - (rr - 0.6f) * 1.5f : 1.0f);
      if (a < 1.0f && a <= stip(sx, sy)) continue;
      float o[3], e = 0.0f;
      if (emis > 0.0f) {
        float k = emis * (0.75f + 0.5f * nz);
        o[0] = col[0] * k; o[1] = col[1] * k; o[2] = col[2] * k;
        e = minf(1.2f, emis * 0.5f);
      } else {
        float ndl = nx * lsx + ny * lsy + nz * lsz;
        float band = ndl > 0.35f ? 1.0f : ndl > -0.15f ? 0.62f : 0.30f;
        float under = glowUnder * maxf(0.0f, ny) * 1.2f;
        for (int k = 0; k < 3; k++) o[k] = col[k] * (sunCol[k] * band + skyCol[k] * 0.9f + dl[k]);
        o[0] += under * 1.6f; o[1] += under * 0.55f; o[2] += under * 0.08f;
      }
      zb[sy][sx] = d; fb[sy][sx][0] = o[0]; fb[sy][sx][1] = o[1]; fb[sy][sx][2] = o[2];
      em[sy][sx] = e; ob[sy][sx] = O_FX;
    }
  }
}

static inline void fx_px(V3 p, float r, float g, float b, float e) {
  int sx, sy; float d; proj(p.x, p.y, p.z, &sx, &sy, &d);
  put(sx, sy, d, r, g, b, e, O_FX);
}

static void fx_line(V3 a, V3 b, float r, float g, float bl, float e, int thick) {
  int ax, ay, bx, by; float ad, bd;
  proj(a.x, a.y, a.z, &ax, &ay, &ad);
  proj(b.x, b.y, b.z, &bx, &by, &bd);
  int n = abs(bx - ax) > abs(by - ay) ? abs(bx - ax) : abs(by - ay);
  if (n < 1) n = 1; if (n > 460) return;
  for (int i = 0; i <= n; i++) {
    float t = i / (float)n;
    int x = (int)lroundf(ax + (bx - ax) * t);
    int y = (int)lroundf(ay + (by - ay) * t);
    float d = ad + (bd - ad) * t;
    float k = 0.45f + 0.55f * t;
    put(x, y, d, r * k, g * k, bl * k, e, O_FX);
    if (thick) put(x, y + 1, d, r * k * 0.7f, g * k * 0.7f, bl * k * 0.7f, e, O_FX);
  }
}

// ---------------------------------------------------------------- emitters
static void fx_chaff(float x, float y, float z, float vx, float vy, float vz, int n, float spread) {
  static const uint32_t cols[5] = {0xf6cf55, 0xe0a82a, 0xfff0a8, 0xc48a22, 0xd9c070};
  for (int i = 0; i < n; i++) {
    Part *q = spawn_part(frand() < 0.25f ? P_STRAW : P_CHAFF,
                         v3(x + frands() * spread, y + frands() * spread, z + frand() * 4.0f),
                         v3(vx + frands() * 30.0f, vy + frands() * 30.0f, vz * (0.4f + frand())),
                         0.9f + frand() * 1.5f, 1.0f);
    pcol(q, cols[(int)(frand() * 5.0f) % 5]);
  }
}
static void fx_water_spray(float x, float y, float z, float vx, float vy, int n, float speed) {
  for (int i = 0; i < n; i++) {
    float a = frand() * TAU, s = speed * (0.3f + frand() * 0.8f);
    Part *q = spawn_part(P_WATER_SPRAY, v3(x + frands() * 4, y + frands() * 4, z + 1.0f),
                         v3(vx + cosf(a) * s, vy + sinf(a) * s, 45.0f + frand() * 90.0f),
                         0.35f + frand() * 0.45f, 1.2f + frand() * 1.2f);
    pcol(q, frand() < 0.5f ? 0xdaf4ff : 0x7fd4ee);
  }
}
static void fx_dust(float x, float y, float z, float vx, float vy, int n, float size) {
  for (int i = 0; i < n; i++) {
    Part *q = spawn_part(P_DUST, v3(x + frands() * size, y + frands() * size, z + frand() * 3.0f),
                         v3(vx + frands() * 14.0f, vy + frands() * 14.0f, 8.0f + frand() * 16.0f),
                         0.7f + frand() * 0.9f, size * (0.6f + frand() * 0.7f));
    pcol(q, frand() < 0.5f ? 0xd8c08a : 0xbfa46c);
  }
}
static void fx_sparks(V3 p, V3 dir, int n, float speed) {
  for (int i = 0; i < n; i++) {
    V3 v = vadd(vmul(dir, speed * (0.4f + frand())),
                v3(frands() * speed * 0.6f, frands() * speed * 0.6f, frands() * speed * 0.6f + speed * 0.3f));
    Part *q = spawn_part(P_SPARK, p, v, 0.15f + frand() * 0.32f, 1.0f);
    pcol(q, frand() < 0.5f ? 0xfff2b0 : 0xffb347);
  }
}
static void fx_blood(V3 p, V3 dir, int n, float speed) {
  for (int i = 0; i < n; i++) {
    V3 v = vadd(vmul(dir, speed * (0.25f + frand() * 0.9f)),
                v3(frands() * speed * 0.45f, frands() * speed * 0.45f, speed * (0.15f + frand() * 0.75f)));
    Part *q = spawn_part(P_BLOOD, vadd(p, v3(frands() * 1.5f, frands() * 1.5f, frands() * 2.0f)),
                         v, 2.5f, 1.0f + (frand() < 0.3f));
    pcol(q, frand() < 0.5f ? 0xb80c12 : 0x8e080e);
  }
  for (int i = 0; i < 2 + n / 10; i++) {
    Part *q = spawn_part(P_MIST, vadd(p, v3(frands() * 2.0f, frands() * 2.0f, frands() * 2.0f)),
                         vadd(vmul(dir, speed * 0.25f * frand()), v3(frands() * 10, frands() * 10, 6 + frand() * 10)),
                         0.28f + frand() * 0.30f, 2.5f + frand() * 2.5f);
    pcol(q, 0xa50d14);
  }
}
static void fx_debris(float x, float y, float z, int n, float speed, uint32_t hex) {
  for (int i = 0; i < n; i++) {
    float a = frand() * TAU, s = speed * (0.3f + frand());
    Part *q = spawn_part(P_DEBRIS, v3(x + frands() * 4.0f, y + frands() * 4.0f, z + frand() * 4.0f),
                         v3(cosf(a) * s, sinf(a) * s, speed * (0.6f + frand() * 1.2f)),
                         2.0f, 1.0f + (frand() < 0.40f));
    pcol(q, hex);
  }
}
static void fx_smoke(V3 p, V3 v, float life, float size, uint32_t hex) {
  Part *q = spawn_part(P_SMOKE, p, v, life, size); pcol(q, hex);
}
static void fx_fire(V3 p, V3 v, float life, float size) { spawn_part(P_FIRE, p, v, life, size); }

static void fx_rail_beam(V3 a, V3 b, uint32_t hex) {
  Part *q = spawn_part(P_RAIL_BEAM, a, v3(0, 0, 0), 0.34f, 3.0f);
  q->p2 = b; pcol(q, hex);
  // Smoke rings along the beam
  V3 d = vsub(b, a); float L = vlen(d);
  int steps = (int)(L / 26.0f); if (steps > 14) steps = 14;
  for (int i = 1; i < steps; i++) {
    V3 pt = vlerp(a, b, i / (float)steps);
    fx_smoke(pt, v3(frands() * 12, frands() * 12, 10 + frand() * 14), 0.55f + frand() * 0.4f, 2.5f + frand() * 1.8f, 0xc8d8e8);
  }
}

static void fx_contrail(V3 p, V3 v) {
  Part *q = spawn_part(P_CONTRAIL, p, v, 0.42f, 1.6f);
  pcol(q, 0xeaf7ff);
}

static void fx_tesla_arc(V3 a, V3 b) {
  Part *q = spawn_part(P_TESLA_ARC, a, v3(0, 0, 0), 0.28f, 2.0f);
  q->p2 = b;
  pcol(q, 0x55e8ff);
  add_flash(a, 0.65f, 2.4f, 3.6f, 52.0f, 0.18f);
  add_flash(b, 0.85f, 2.8f, 4.0f, 76.0f, 0.24f);
  V3 dir = vnorm(vsub(b, a));
  for (int i = 0; i < 4; i++) {
    Part *sp = spawn_part(P_SPARK, a, vadd(vmul(dir, 30.0f + frand() * 55.0f),
                                          v3(frands() * 48.0f, frands() * 48.0f, frands() * 38.0f + 15.0f)),
                          0.14f + frand() * 0.16f, 1.0f);
    pcol(sp, frand() < 0.5f ? 0xd8fbff : 0x4ad8ff);
  }
  for (int i = 0; i < 7; i++) {
    Part *sp = spawn_part(P_SPARK, b, vadd(vmul(dir, -35.0f * frand()),
                                          v3(frands() * 72.0f, frands() * 72.0f, frand() * 68.0f + 22.0f)),
                          0.16f + frand() * 0.24f, 1.0f);
    pcol(sp, frand() < 0.5f ? 0xffffff : 0x40e4ff);
  }
}

static void fx_prism_beam(V3 a, V3 b) {
  Part *q = spawn_part(P_PRISM_BEAM, a, v3(0, 0, 0), 0.34f, 2.6f);
  q->p2 = b;
  pcol(q, 0xfff3b0);
  add_flash(a, 2.4f, 2.6f, 3.2f, 58.0f, 0.20f);
  add_flash(b, 3.8f, 3.4f, 2.0f, 96.0f, 0.28f);
  // 3 mini-split refraction scatter sparks at target
  for (int i = 0; i < 3; i++) {
    float ang = frand() * TAU;
    float spd = 85.0f + frand() * 65.0f;
    Part *sp = spawn_part(P_SPARK, b, v3(cosf(ang) * spd, sinf(ang) * spd, 28.0f + frand() * 52.0f),
                          0.22f + frand() * 0.16f, 1.0f);
    pcol(sp, i == 0 ? 0xffffff : (i == 1 ? 0xffe066 : 0x7ff6ff));
  }
}

static void fx_sonic_ring(V3 p, V3 dir) {
  Part *q = spawn_part(P_SONIC_RING, p, vnorm(dir), 0.36f, 3.0f);
  pcol(q, 0xf2fbff);
}

static void fx_bolt_seg(V3 a, V3 b, float fade, int mainBolt) {
  int ax, ay, bx, by; float ad, bd;
  proj(a.x, a.y, a.z, &ax, &ay, &ad);
  proj(b.x, b.y, b.z, &bx, &by, &bd);
  int n = abs(bx - ax) > abs(by - ay) ? abs(bx - ax) : abs(by - ay);
  if (n < 1) n = 1; if (n > 220) n = 220;
  float hr = 0.4f * fade, hg = 1.4f * fade, hb = 3.5f * fade;
  float cr = 1.6f * fade, cg = 3.2f * fade, cb = 4.0f * fade;
  float emHalo = 1.1f * fade, emCore = 1.65f * fade;
  for (int s = 0; s <= n; s++) {
    float u = s / (float)n;
    int x = (int)lroundf(ax + (bx - ax) * u), y = (int)lroundf(ay + (by - ay) * u);
    float d = ad + (bd - ad) * u;
    if (mainBolt) {
      put(x, y - 1, d - 0.02f, hr, hg, hb, emHalo, O_FX);
      put(x, y + 1, d - 0.02f, hr, hg, hb, emHalo, O_FX);
      put(x - 1, y, d - 0.02f, hr, hg, hb, emHalo, O_FX);
      put(x + 1, y, d - 0.02f, hr, hg, hb, emHalo, O_FX);
    }
    put(x, y, d, cr, cg, cb, emCore, O_FX);
  }
}

static void fx_impact_ground(float x, float y, float power) {
  int ty = world_gtype(x, y);
  if (ty == T_WATER) {
    stamp_ripple(x, y, 16.0f * power, 1.6f * power);
    fx_water_spray(x, y, 1.0f, 0, 0, (int)(12 * power), 55.0f * power);
    return;
  }
  stamp(cutg, x, y, 3.2f * power, 0.95f, 0);
  stamp(burn, x, y, 2.4f * power, 0.55f, 0);
  uint32_t debCol = (ty == T_ASPHALT || ty == T_SIDEWALK || ty == T_PLAZA || ty == T_BRIDGE) ? 0x6b6e74 : 0x2a1d17;
  fx_debris(x, y, 1.0f, (int)(8 * power), 58.0f, debCol);
  if (ty == T_WHEAT || ty == T_VERGE || ty == T_CORN) {
    fx_chaff(x, y, 3.0f, 0, 0, 90.0f, (int)(8 * power), 3.0f);
  } else {
    fx_sparks(v3(x, y, 2.0f), v3(0, 0, 1), (int)(5 * power), 70.0f);
  }
  fx_dust(x, y, 2.0f, 0, 0, 2 + (int)power, 3.4f * power);
}

static void fx_explosion(float x, float y, float z, float size) {
  shakeAmp = maxf(shakeAmp, 5.2f * size);
  int ty = world_gtype(x, y);
  stamp_flat(x, y, 64.0f * size, 1.0f, 0, 0);
  stamp(burn, x, y, 21.0f * size, 1.0f, 0);
  stamp(cutg, x, y, 13.0f * size, 1.0f, 0);
  stamp(heat, x, y, 19.0f * size, 1.0f, 0);
  add_shock(x, y, 195.0f, 16.0f, 300.0f * size, 0.85f);
  if (ty == T_WATER) {
    stamp_ripple(x, y, 42.0f * size, 2.8f * size);
    fx_water_spray(x, y, 2.0f, 0, 0, (int)(36 * size), 110.0f * size);
  } else {
    add_gfire(x, y, 14.0f * size, 10.0f, size);
  }
  add_flash(v3(x, y, z + 14.0f), 4.2f, 2.9f, 1.3f, 150.0f * size, 0.35f);
  for (int i = 0; i < (int)(32 * size); i++) {
    float a = frand() * TAU, s = 60.0f * size * frand(), up = 30.0f + frand() * 90.0f * size;
    fx_fire(v3(x + cosf(a) * 4, y + sinf(a) * 4, z + 3 + frand() * 6),
            v3(cosf(a) * s, sinf(a) * s, up), 0.35f + frand() * 0.50f, (5.0f + frand() * 6.0f) * size);
  }
  for (int i = 0; i < (int)(24 * size); i++) {
    float a = frand() * TAU, s = 34.0f * size * frand();
    // Bright-base smoke so it reads crisply against golden wheat & dark city streets (SKILL.md rule!)
    fx_smoke(v3(x + cosf(a) * 6, y + sinf(a) * 6, z + 6 + frand() * 10),
             v3(cosf(a) * s, sinf(a) * s, 22 + frand() * 40),
             1.6f + frand() * 2.1f, (5.0f + frand() * 6.0f) * size,
             frand() < 0.5f ? 0x5c554e : 0x433d38);
  }
  uint32_t dcol = (ty == T_ASPHALT || ty == T_PLAZA || ty == T_SIDEWALK) ? 0x7a7e84 : 0x4a3524;
  fx_debris(x, y, z + 2.0f, (int)(38 * size), 115.0f * size, dcol);
  fx_debris(x, y, z + 2.0f, (int)(18 * size), 145.0f * size, 0x1c1815);
  if (ty == T_WHEAT || ty == T_VERGE || ty == T_CORN) {
    fx_chaff(x, y, 4.0f, 0, 0, 190.0f, (int)(90 * size), 14.0f * size);
  }
  for (int i = 0; i < (int)(36 * size); i++) {
    float a = frand() * TAU, s = 150.0f * size * (0.3f + frand());
    Part *q = spawn_part(P_SPARK, v3(x, y, z + 4),
                         v3(cosf(a) * s, sinf(a) * s, 60.0f + frand() * 155.0f), 0.30f + frand() * 0.45f, 1.0f);
    pcol(q, 0xffd27a);
  }
  for (int i = 0; i < 10; i++) {
    fx_dust(x + frands() * 20 * size, y + frands() * 20 * size, 2.0f, frands() * 60, frands() * 60, 1, 7.0f * size);
  }
}

static void fx_building_collapse_burst(float x, float y, float hx, float hy, float h) {
  shakeAmp = maxf(shakeAmp, 7.5f);
  stamp_flat(x, y, maxf(hx, hy) + 55.0f, 1.0f, 0, 0);
  stamp(burn, x, y, maxf(hx, hy) + 12.0f, 0.85f, 0);
  add_shock(x, y, 165.0f, 22.0f, 280.0f, 1.05f);
  for (int i = 0; i < 32; i++) {
    float ox = frands() * hx * 1.1f, oy = frands() * hy * 1.1f, oz = frand() * h * 0.6f;
    fx_smoke(v3(x + ox, y + oy, oz + 4.0f),
             v3(ox * 1.8f + frands() * 25, oy * 1.8f + frands() * 25, 16.0f + frand() * 34.0f),
             2.2f + frand() * 2.2f, 7.0f + frand() * 7.0f,
             frand() < 0.6f ? 0x9c9890 : 0x73706a);
  }
  fx_debris(x, y, h * 0.4f, 54, 105.0f, 0x8a8e94);
  fx_debris(x, y, h * 0.2f, 24, 90.0f, 0x4c7896); // glass shards!
}

// ---------------------------------------------------------------- thruster plume with Mach shock diamonds
static void draw_plume(V3 noz, V3 dir, float k, float scale, float t, int idx, int isEnemy) {
  if (k <= 0.02f) return;
  float L = (10.0f + 28.0f * k) * scale * (0.9f + 0.1f * sinf(t * 61.0f + idx * 2.1f));
  static float cw[3], cc[3], cb[3], eo[3], er[3]; static int init = 0;
  if (!init) {
    hexlin(0xffffff, cw); hexlin(0x7fe8ff, cc); hexlin(0x2f7bff, cb);
    hexlin(0xffb44c, eo); hexlin(0xe83818, er);
    init = 1;
  }
  int n = (int)L + 1;
  for (int s = 0; s <= n; s++) {
    float q = s / (float)n;
    V3 p = vadd(noz, vmul(dir, (float)s));
    if (p.z < 0.5f) break;
    float r = (3.4f * (1.0f - q * 0.75f) + 0.45f * sinf(q * 16.0f - t * 70.0f + idx)) * scale * (0.6f + 0.5f * k);
    float s1 = maxf(0.0f, sinf(q * 18.0f - 0.6f));
    float dia = 0.75f + 0.45f * (s1 * s1 * s1);
    const float *c = q < 0.22f ? cw : (q < 0.6f ? (isEnemy ? eo : cc) : (isEnemy ? er : cb));
    float al = q < 0.55f ? 1.0f : 1.0f - (q - 0.55f) * 1.7f;
    draw_puff(p, maxf(0.8f, r), c, al, (2.6f - 1.4f * q) * dia * (0.6f + 0.4f * k), 0.0f);
  }
}

// ---------------------------------------------------------------- particle & ground-fire update
static int fx_active_fire_count(float cx, float cy) {
  int cnt = 0;
  for (int i = 0; i < MAXGF; i++) {
    if (gfires[i].life > 0.0f && hypotf(gfires[i].x - cx, gfires[i].y - cy) < 380.0f) cnt++;
  }
  return cnt;
}

static void fx_update_particles(float t) {
  for (int i = 0; i < MAXRING; i++) if (rings[i].life > 0.0f) {
    ShockRing *r = &rings[i]; r->age += DT;
    if (r->age > r->life) { r->life = 0.0f; continue; }
    float k = 1.0f - r->age / r->life;
    add_ring(r->x, r->y, r->speed * r->age, r->w, r->v * k);
  }
  for (int i = 0; i < MAXFL; i++) if (flashes[i].life > 0.0f) {
    FlashL *f = &flashes[i]; f->age += DT;
    if (f->age >= f->life) { f->life = 0.0f; continue; }
    float k = 1.0f - f->age / f->life; k *= k;
    add_light(f->p, f->r * k, f->g * k, f->b * k, f->rad);
  }
  for (int i = 0; i < MAXGF; i++) if (gfires[i].life > 0.0f) {
    GFire *f = &gfires[i]; f->age += DT;
    if (f->age > f->life) { f->life = 0.0f; continue; }
    float k = minf(1.0f, (f->life - f->age) / 2.5f) * minf(1.0f, f->age * 4.0f);
    int n = (int)(f->power * k * 2.0f + frand());
    for (int j = 0; j < n; j++) {
      float a = frand() * TAU, rr = sqrtf(frand()) * f->rad;
      fx_fire(v3(f->x + cosf(a) * rr, f->y + sinf(a) * rr, 1.0f + frand() * 3.0f),
              v3(WDX * 9 + frands() * 5, WDY * 9 + frands() * 5, 20 + frand() * 22),
              0.35f + frand() * 0.4f, (2.6f + frand() * 2.6f) * (0.6f + 0.4f * f->power));
    }
    if (f->power >= 0.9f) {
      for (int rep = 0; rep < 2; rep++) if (frand() < 0.45f * k * f->power) {
        float a = frand() * TAU, rr = sqrtf(frand()) * f->rad * 0.6f;
        fx_smoke(v3(f->x + cosf(a) * rr, f->y + sinf(a) * rr, 9.0f + frand() * 8.0f),
                 v3(WDX * 8 + frands() * 5, WDY * 8 + frands() * 5, 32.0f + frand() * 16.0f),
                 2.2f + frand() * 2.0f, (2.4f + frand() * 3.2f) * (0.7f + 0.3f * f->power),
                 frand() < 0.5f ? 0x5c534b : 0x453e38);
      }
    }
    if (frand() < 0.45f * k) {
      Part *q = spawn_part(P_EMBER, v3(f->x + frands() * f->rad, f->y + frands() * f->rad, 3.0f),
                           v3(WDX * 20 + frands() * 12, WDY * 20 + frands() * 12, 30 + frand() * 40),
                           0.8f + frand() * 1.2f, 1.0f);
      pcol(q, 0xffa040);
    }
    stamp(heat, f->x, f->y, f->rad, 0.9f * k, 0);
    float li = k * f->power * (0.85f + 0.15f * sinf(t * 23.0f + i));
    add_light(v3(f->x, f->y, 9.0f), 1.05f * li, 0.66f * li, 0.24f * li, f->rad * 3.0f + 24.0f);
  }

  for (int i = 0; i < MAXPART; i++) {
    Part *q = &parts[i]; if (!q->alive) continue;
    q->age += DT;
    if (q->age >= q->life) { q->alive = 0; continue; }
    float ax, ay;
    switch (q->type) {
      case P_CHAFF: case P_STRAW: case P_HAT: {
        field_vel(q->p.x, q->p.y, &ax, &ay);
        float g = wind_gust(q->p.x, q->p.y, t), hk = clampf(1.2f - q->p.z / 70.0f, 0.1f, 1.0f);
        float wx = ax * hk * 0.8f + WDX * 26.0f * g, wy = ay * hk * 0.8f + WDY * 26.0f * g;
        float dr = q->type == P_HAT ? 1.6f : 3.2f;
        q->v.x += (wx - q->v.x) * dr * DT; q->v.y += (wy - q->v.y) * dr * DT;
        float lift = sqrtf(ax * ax + ay * ay) * hk * 0.7f * (q->p.z < 16.0f);
        q->v.z += (-70.0f + lift * 4.0f - q->v.z * 2.2f) * DT;
        q->v.x += sinf(q->age * 9.0f + q->seed * 40.0f) * 40.0f * DT;
        q->v.y += cosf(q->age * 7.0f + q->seed * 31.0f) * 40.0f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        if (q->p.z < 0.6f) { q->p.z = 0.6f; q->v = vmul(q->v, 0.3f); if (q->flag++ > 30) q->alive = 0; }
      } break;
      case P_DUST: case P_STEAM:
        field_vel(q->p.x, q->p.y, &ax, &ay);
        q->v.x += (ax * 0.5f + WDX * 14.0f - q->v.x) * 2.5f * DT;
        q->v.y += (ay * 0.5f + WDY * 14.0f - q->v.y) * 2.5f * DT;
        q->v.z += (10.0f - q->v.z) * 1.5f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        break;
      case P_SMOKE:
        field_vel(q->p.x, q->p.y, &ax, &ay);
        q->v.x += (ax * 0.3f + WDX * 18.0f - q->v.x) * 0.9f * DT;
        q->v.y += (ay * 0.3f + WDY * 18.0f - q->v.y) * 0.9f * DT;
        q->v.z += (24.0f - q->v.z) * 0.9f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        break;
      case P_FLASH: case P_RAIL_BEAM: case P_TESLA_ARC: case P_PRISM_BEAM: case P_SONIC_RING: break;
      case P_CONTRAIL:
        q->v = vmul(q->v, 1.0f - 2.4f * DT);
        q->v.z += 3.5f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        break;
      case P_FIRE: case P_MIST:
        q->v = vmul(q->v, 1.0f - 2.6f * DT);
        q->v.z += (q->type == P_FIRE ? 34.0f : -6.0f) * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        break;
      case P_EMBER:
        q->v.x += sinf(q->age * 11.0f + q->seed * 50.0f) * 60.0f * DT;
        q->v.z += -8.0f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        break;
      case P_WATER_SPRAY:
        q->v.z -= 220.0f * DT;
        q->p = vadd(q->p, vmul(q->v, DT));
        if (q->p.z <= 0.5f) q->alive = 0;
        break;
      case P_SPARK: case P_DEBRIS: case P_SHELL: case P_BLOOD:
        q->v.z -= (q->type == P_SPARK ? 240.0f : 300.0f) * DT;
        if (q->type == P_BLOOD) q->v = vmul(q->v, 1.0f - 0.9f * DT);
        q->p = vadd(q->p, vmul(q->v, DT));
        if (q->p.z <= 0.5f) {
          if (q->type == P_BLOOD) stamp(blood, q->p.x, q->p.y, 1.4f + q->size * 1.3f, 0.5f + 0.4f * frand(), 1);
          if (q->type == P_SPARK && frand() < 0.3f) { q->p.z = 0.6f; q->v.z = -q->v.z * 0.3f; }
          else q->alive = 0;
        }
        break;
    }
  }
  shakeAmp = maxf(0.0f, shakeAmp - shakeAmp * 5.5f * DT - 1.2f * DT);
}

// ---------------------------------------------------------------- draw all FX & projectiles
static void fx_draw_all(void) {
  static float fw[3], fy[3], fo[3], fr[3]; static int init = 0;
  if (!init) {
    hexlin(0xfff6c8, fw); hexlin(0xffd64a, fy); hexlin(0xff8a1e, fo); hexlin(0xd0341a, fr);
    init = 1;
  }
  for (int i = 0; i < MAXPART; i++) {
    Part *q = &parts[i]; if (!q->alive) continue;
    float a = q->age / q->life;
    switch (q->type) {
      case P_CHAFF: {
        float sh = sm_get(q->p.x, q->p.y, q->p.z) > 0.5f ? 1.0f : 0.45f;
        float k = sh * (0.85f + 0.3f * sinf(q->age * 30.0f + q->seed * 9.0f));
        fx_px(q->p, q->c[0] * k * 1.15f, q->c[1] * k * 1.1f, q->c[2] * k, 0.0f);
      } break;
      case P_STRAW: {
        float ang = q->age * (6.0f + q->seed * 8.0f) + q->seed * 6.0f;
        float sh = sm_get(q->p.x, q->p.y, q->p.z) > 0.5f ? 1.0f : 0.45f;
        V3 d = v3(cosf(ang) * 1.5f, sinf(ang) * 1.5f, sinf(ang * 1.7f) * 1.2f);
        fx_line(vsub(q->p, d), vadd(q->p, d), q->c[0] * sh * 1.1f, q->c[1] * sh * 1.1f, q->c[2] * sh, 0.0f, 0);
      } break;
      case P_WATER_SPRAY: {
        float k = 1.0f - a * 0.4f;
        fx_px(q->p, q->c[0] * k * 1.2f, q->c[1] * k * 1.2f, q->c[2] * k * 1.2f, 0.15f);
      } break;
      case P_HAT: {
        float c2[3]; hexlin(0xd9b45a, c2);
        draw_puff(q->p, 2.6f, c2, 1.0f, 0.0f, 0.0f);
      } break;
      case P_FLASH: {
        V3 d = vnorm(q->v), s = vnorm(vcross(d, v3(0, 0, 1)));
        float L = q->size * (1.2f - a);
        fx_line(q->p, vadd(q->p, vmul(d, L * 2.4f)), 3.4f, 2.6f, 1.0f, 1.5f, 1);
        fx_line(vsub(q->p, vmul(s, L)), vadd(q->p, vmul(s, L)), 3.4f, 2.2f, 0.7f, 1.3f, 0);
        fx_line(vsub(q->p, v3(0, 0, L)), vadd(q->p, v3(0, 0, L)), 3.4f, 2.2f, 0.7f, 1.3f, 0);
        draw_puff(vadd(q->p, vmul(d, L * 0.5f)), q->size * 0.55f, fw, 1.0f, 3.0f, 0.0f);
      } break;
      case P_RAIL_BEAM: {
        float k = (1.0f - a) * (1.0f - a);
        int ax, ay, bx, by; float ad, bd;
        proj(q->p.x, q->p.y, q->p.z, &ax, &ay, &ad);
        proj(q->p2.x, q->p2.y, q->p2.z, &bx, &by, &bd);
        int n = abs(bx - ax) > abs(by - ay) ? abs(bx - ax) : abs(by - ay);
        if (n < 1) n = 1; if (n > 500) n = 500;
        for (int s = 0; s <= n; s++) {
          float u = s / (float)n;
          int x = (int)lroundf(ax + (bx - ax) * u), y = (int)lroundf(ay + (by - ay) * u);
          float d = ad + (bd - ad) * u;
          if (k > 0.35f) {
            put(x, y - 1, d - 0.02f, q->c[0] * 2.6f * k, q->c[1] * 2.6f * k, q->c[2] * 2.6f * k, 1.2f * k, O_FX);
            put(x, y + 1, d - 0.02f, q->c[0] * 2.6f * k, q->c[1] * 2.6f * k, q->c[2] * 2.6f * k, 1.2f * k, O_FX);
          }
          put(x, y, d, (1.5f + q->c[0] * 2.5f) * k, (1.5f + q->c[1] * 2.5f) * k, (1.5f + q->c[2] * 2.5f) * k, 1.6f * k, O_FX);
        }
      } break;
      case P_CONTRAIL: {
        float k = 1.0f - a;
        draw_puff(q->p, 1.2f + 1.0f * a, q->c, 0.88f * k, 1.05f * k, 0.0f);
      } break;
      case P_TESLA_ARC: {
        float k = 1.0f - a * 0.85f;
        V3 seg = vsub(q->p2, q->p);
        float L = vlen(seg);
        V3 dir = vnorm(seg);
        V3 ref = (fabsf(dir.z) < 0.85f) ? v3(0, 0, 1) : v3(1, 0, 0);
        V3 rgt = vnorm(vcross(dir, ref));
        V3 up  = vcross(rgt, dir);
        float jAmp = minf(16.0f, 3.0f + L * 0.08f);
        uint32_t st = hash32((uint32_t)(q->seed * 65535.0f) + (uint32_t)(frameN / 2) * 2654435761u);
        V3 prev = q->p;
        for (int s = 1; s <= 7; s++) {
          float u = s / 7.0f;
          V3 pt = vlerp(q->p, q->p2, u);
          if (s < 7) {
            st = st * 1664525u + 1013904223u;
            float j1 = (rnd01(st) * 2.0f - 1.0f) * jAmp * sinf(u * PI);
            st = st * 1664525u + 1013904223u;
            float j2 = (rnd01(st) * 2.0f - 1.0f) * jAmp * 0.85f * sinf(u * PI);
            pt = vadd(pt, vadd(vmul(rgt, j1), vmul(up, j2)));
          }
          fx_bolt_seg(prev, pt, k, 1);
          // 2 jagged side forks branching off the main bolt
          if (s == 2 || s == 4) {
            st = st * 1664525u + 1013904223u;
            float fsign = (st & 1u) ? 1.0f : -1.0f;
            float flen = 8.0f + rnd01(st >> 1) * 14.0f;
            V3 fk1 = vadd(pt, vadd(vmul(dir, flen * 0.55f), vadd(vmul(rgt, fsign * flen * 0.72f), vmul(up, (rnd01(st) * 2.0f - 1.0f) * 6.0f))));
            st = st * 1664525u + 1013904223u;
            V3 fk2 = vadd(fk1, vadd(vmul(dir, flen * 0.50f), vadd(vmul(rgt, fsign * flen * 0.65f), vmul(up, (rnd01(st) * 2.0f - 1.0f) * 7.0f))));
            fx_bolt_seg(pt, fk1, k * 0.78f, 0);
            fx_bolt_seg(fk1, fk2, k * 0.52f, 0);
          }
          prev = pt;
        }
      } break;
      case P_PRISM_BEAM: {
        float k = (1.0f - a) * (1.0f - a * 0.35f);
        int ax, ay, bx, by; float ad, bd;
        proj(q->p.x, q->p.y, q->p.z, &ax, &ay, &ad);
        proj(q->p2.x, q->p2.y, q->p2.z, &bx, &by, &bd);
        int n = abs(bx - ax) > abs(by - ay) ? abs(bx - ax) : abs(by - ay);
        if (n < 1) n = 1; if (n > 500) n = 500;
        for (int s = 0; s <= n; s++) {
          float u = s / (float)n;
          int x = (int)lroundf(ax + (bx - ax) * u), y = (int)lroundf(ay + (by - ay) * u);
          float d = ad + (bd - ad) * u;
          // Golden-cyan outer refraction glow
          float gr = (s & 1) ? 0.9f : 3.4f, gg = (s & 1) ? 2.8f : 2.5f, gb = (s & 1) ? 3.6f : 0.7f;
          put(x, y - 1, d - 0.02f, gr * k, gg * k, gb * k, 1.35f * k, O_FX);
          put(x, y + 1, d - 0.02f, gb * k, gg * k, gr * k, 1.35f * k, O_FX);
          put(x - 1, y, d - 0.02f, gr * k, gg * k, gb * k, 1.15f * k, O_FX);
          put(x + 1, y, d - 0.02f, gb * k, gg * k, gr * k, 1.15f * k, O_FX);
          // Blinding crystalline white core
          put(x, y, d, 4.0f * k, 3.85f * k, 3.3f * k, 1.8f * k, O_FX);
        }
        // Shimmering diamond glint cross at both ends
        int rad = 2 + (int)(5.0f * k);
        for (int end = 0; end < 2; end++) {
          int ex = end ? bx : ax, ey = end ? by : ay;
          float ed = (end ? bd : ad) + 0.1f;
          put(ex, ey, ed, 4.2f * k, 4.0f * k, 3.5f * k, 1.9f * k, O_FX);
          for (int g = 1; g <= rad; g++) {
            float gk = k * (1.0f - g / (float)(rad + 1));
            put(ex - g, ey, ed, 3.4f * gk, 3.1f * gk, 1.6f * gk, 1.4f * gk, O_FX);
            put(ex + g, ey, ed, 3.4f * gk, 3.1f * gk, 1.6f * gk, 1.4f * gk, O_FX);
            put(ex, ey - g, ed, 1.4f * gk, 3.2f * gk, 3.8f * gk, 1.4f * gk, O_FX);
            put(ex, ey + g, ed, 1.4f * gk, 3.2f * gk, 3.8f * gk, 1.4f * gk, O_FX);
          }
        }
      } break;
      case P_SONIC_RING: {
        float k = a;
        float fade = 1.0f - a;
        float rad = 6.0f + k * 28.0f;
        V3 nrm = vnorm(q->v);
        V3 ref = (fabsf(nrm.z) < 0.85f) ? v3(0, 0, 1) : v3(1, 0, 0);
        V3 b1 = vnorm(vcross(nrm, ref));
        V3 b2 = vcross(nrm, b1);
        float al = fade * 0.95f;
        for (int s = 0; s < 24; s++) {
          float ang = (s / 24.0f) * TAU;
          V3 off = vadd(vmul(b1, cosf(ang) * rad), vmul(b2, sinf(ang) * rad));
          V3 rp = vadd(q->p, off);
          int sx, sy; float d;
          proj(rp.x, rp.y, rp.z, &sx, &sy, &d);
          if ((unsigned)sx < W && (unsigned)sy < H && al > stip(sx, sy)) {
            put(sx, sy, d, 2.2f * fade, 2.5f * fade, 2.8f * fade, 1.15f * fade, O_FX);
          }
          if (fade > 0.35f) {
            V3 rp2 = vadd(q->p, vmul(off, 0.90f));
            int sx2, sy2; float d2;
            proj(rp2.x, rp2.y, rp2.z, &sx2, &sy2, &d2);
            if ((unsigned)sx2 < W && (unsigned)sy2 < H && (al * 0.65f) > stip(sx2, sy2)) {
              put(sx2, sy2, d2, 1.5f * fade, 1.9f * fade, 2.4f * fade, 0.85f * fade, O_FX);
            }
          }
        }
      } break;
      case P_DUST:  draw_puff(q->p, q->size * (0.7f + 1.3f * a), q->c, 0.5f * (1.0f - a), 0.0f, 0.0f); break;
      case P_STEAM: { float c2[3] = {0.8f, 0.82f, 0.85f}; draw_puff(q->p, q->size * (0.7f + 1.5f * a), c2, 0.5f * (1.0f - a), 0.0f, 0.0f); } break;
      case P_MIST:  draw_puff(q->p, q->size * (0.6f + 0.9f * a), q->c, 0.8f * (1.0f - a), 0.0f, 0.0f); break;
      case P_SMOKE: {
        float al = a < 0.40f ? 1.0f : 1.0f - (a - 0.40f) / 0.60f, lt = 1.45f + 1.15f * a;
        float c2[3] = {q->c[0] * lt, q->c[1] * lt, q->c[2] * lt};
        draw_puff(q->p, q->size * (0.55f + 1.75f * a), c2, al, 0.0f, maxf(0.0f, 0.6f - a * 2.4f));
      } break;
      case P_FIRE: {
        const float *c = a < 0.18f ? fw : a < 0.45f ? fy : a < 0.72f ? fo : fr;
        draw_puff(q->p, maxf(0.8f, q->size * (1.05f - 0.75f * a)), c, 1.0f, 1.9f - 1.0f * a, 0.0f);
      } break;
      case P_SPARK: {
        V3 b = vsub(q->p, vmul(q->v, 0.022f));
        fx_line(b, q->p, q->c[0] * 2.4f, q->c[1] * 2.4f, q->c[2] * 2.4f, 1.0f, 0);
      } break;
      case P_EMBER: {
        float k = 1.6f * (1.0f - a) * (0.6f + 0.4f * sinf(q->age * 40.0f + q->seed * 20.0f));
        fx_px(q->p, q->c[0] * k * 2.0f, q->c[1] * k * 2.0f, q->c[2] * k * 2.0f, 0.9f);
      } break;
      case P_BLOOD: {
        V3 b = vsub(q->p, vmul(q->v, 0.022f));
        fx_line(b, q->p, q->c[0] * 1.25f, q->c[1] * 1.25f, q->c[2] * 1.25f, 0.0f, q->size > 1.5f);
      } break;
      case P_DEBRIS: case P_SHELL: {
        fx_px(q->p, q->c[0] * 0.9f, q->c[1] * 0.9f, q->c[2] * 0.9f, 0.0f);
        if (q->size > 1.5f) fx_px(vadd(q->p, v3(1, 0, 0)), q->c[0] * 0.7f, q->c[1] * 0.7f, q->c[2] * 0.7f, 0.0f);
      } break;
    }
  }

  // ---- Tracers (3px white-hot core + colored rim for heavy cannons!)
  for (int i = 0; i < MAXTR; i++) if (tracers[i].alive) {
    Tracer *tr = &tracers[i];
    float len = (tr->kind == TR_AUTOCANNON) ? 54.0f : (tr->kind == TR_TANK_SHELL ? 44.0f : (tr->kind == TR_PULSE ? 36.0f : (tr->kind == TR_ENEMY_CANNON ? 42.0f : 13.0f)));
    V3 tail = vsub(tr->p, vmul(tr->dir, len));
    if (tr->kind == TR_AUTOCANNON || tr->kind == TR_PULSE || tr->kind == TR_TANK_SHELL || tr->kind == TR_ENEMY_CANNON) {
      int ax, ay, bx, by; float ad, bd;
      proj(tail.x, tail.y, tail.z, &ax, &ay, &ad);
      proj(tr->p.x, tr->p.y, tr->p.z, &bx, &by, &bd);
      int n = abs(bx - ax) > abs(by - ay) ? abs(bx - ax) : abs(by - ay);
      if (n < 1) n = 1; if (n > 200) n = 200;
      float rr = 2.8f, rg = 0.45f, rb = 0.10f; // classic hot red rim
      if (tr->kind == TR_PULSE)        { rr = 0.30f; rg = 2.10f; rb = 3.00f; }
      else if (tr->kind == TR_TANK_SHELL) { rr = 3.00f; rg = 1.50f; rb = 0.25f; }
      else if (tr->kind == TR_ENEMY_CANNON) { rr = 3.00f; rg = 0.25f; rb = 0.45f; }
      for (int pass = 0; pass < 2; pass++) for (int k = 0; k <= n; k++) {
        float u = k / (float)n;
        int x = (int)lroundf(ax + (bx - ax) * u), y = (int)lroundf(ay + (by - ay) * u);
        float d = ad + (bd - ad) * u, w = 0.35f + 0.65f * u;
        if (pass == 0) {
          put(x, y - 1, d - 0.02f, rr * w, rg * w, rb * w, 0.9f, O_FX);
          put(x, y + 1, d - 0.02f, rr * w, rg * w, rb * w, 0.9f, O_FX);
          put(x - 1, y, d - 0.02f, rr * w, rg * w, rb * w, 0.9f, O_FX);
          put(x + 1, y, d - 0.02f, rr * w, rg * w, rb * w, 0.9f, O_FX);
        } else {
          put(x, y, d, 3.6f, 3.4f * w + 0.4f, 2.6f * w, 1.4f, O_FX);
        }
      }
    } else {
      fx_line(tail, tr->p, 0.9f, 3.0f, 1.0f, 1.0f, 0);
    }
  }

  // ---- Rockets & Missiles
  for (int i = 0; i < MAXRK; i++) if (rockets[i].alive) {
    Rocket *r = &rockets[i]; V3 d = vnorm(r->v);
    float c[3]; hexlin(r->fromPlayer ? 0xe8ecef : (r->kind == RK_RPG ? 0x59603f : 0xd04028), c);
    for (int s = 0; s < 6; s++) {
      V3 p = vsub(r->p, vmul(d, (float)s));
      int sx, sy; float dd; proj(p.x, p.y, p.z, &sx, &sy, &dd);
      put(sx, sy, dd, c[0], c[1], c[2], 0, O_PROP);
      put(sx, sy + 1, dd, c[0] * 0.6f, c[1] * 0.6f, c[2] * 0.6f, 0, O_PROP);
    }
    draw_puff(vsub(r->p, vmul(d, 7.0f)), 2.2f, fw, 1.0f, 2.6f, 0.0f);
  }
}

// ---------------------------------------------------------------- Dynamic Weather Overlay (Rain, Snow, Storm Lightning)
static void fx_blend_px(int sx, int sy, float r, float g, float b, float a, float emAdd) {
  if ((unsigned)sx >= W || (unsigned)sy >= H) return;
  fb[sy][sx][0] = lerpf(fb[sy][sx][0], r, a);
  fb[sy][sx][1] = lerpf(fb[sy][sx][1], g, a);
  fb[sy][sx][2] = lerpf(fb[sy][sx][2], b, a);
  if (emAdd > em[sy][sx]) em[sy][sx] = emAdd;
}

static void fx_draw_lightning_seg(float x0, float y0, float x1, float y1, float bright, int thick) {
  int n = (int)maxf(fabsf(x1 - x0), fabsf(y1 - y0)) + 1;
  if (n > 220) n = 220;
  for (int i = 0; i <= n; i++) {
    float u = i / (float)n;
    int sx = (int)lroundf(x0 + (x1 - x0) * u);
    int sy = (int)lroundf(y0 + (y1 - y0) * u);
    fx_blend_px(sx, sy, 2.6f * bright, 2.9f * bright, 3.6f * bright, 0.96f, 1.65f * bright);
    if (thick) {
      fx_blend_px(sx - 1, sy, 0.85f * bright, 1.35f * bright, 2.20f * bright, 0.72f, 1.1f * bright);
      fx_blend_px(sx + 1, sy, 0.85f * bright, 1.35f * bright, 2.20f * bright, 0.72f, 1.1f * bright);
    }
  }
}

static void fx_draw_weather(float t) {
  if (curWeather == WTH_CLEAR) return;

  if (curWeather == WTH_RAIN || curWeather == WTH_STORM) {
    int storm = (curWeather == WTH_STORM);
    int count = storm ? (W < 420 ? 190 : 280) : (W < 420 ? 125 : 185);
    float windTilt = storm ? -0.44f : -0.24f;
    float fallSpd  = storm ? 430.0f : 310.0f;
    float baseLen  = storm ? 12.0f  : 8.5f;

    for (int i = 0; i < count; i++) {
      uint32_t h = hash32((uint32_t)i * 747796405u + 2891336453u);
      float depth = 0.55f + 0.45f * rnd01(h);
      float rx0 = rnd01(h * 1664525u + 13u) * (W + 80.0f) - 40.0f;
      float ry0 = rnd01(h * 22695477u + 97u) * (H + 60.0f);
      float spd = fallSpd * depth;
      float px = fmodf(rx0 - camX * (0.45f + 0.55f * depth) + t * spd * windTilt + 100000.0f, (float)(W + 60)) - 30.0f;
      float py = fmodf(ry0 - camY * (0.45f + 0.55f * depth) + t * spd + 100000.0f, (float)(H + 30)) - 15.0f;
      int len = (int)(baseLen * depth);
      float al = (storm ? 0.34f : 0.25f) * depth;
      float rr = 0.62f + stormFlashK * 0.8f, rg = 0.76f + stormFlashK * 0.9f, rb = 0.96f + stormFlashK * 1.1f;
      for (int s = 0; s < len; s++) {
        int sx = (int)(px - windTilt * s);
        int sy = (int)(py - s);
        float k = 1.0f - (float)s / (float)(len + 1);
        fx_blend_px(sx, sy, rr, rg, rb, al * k, 0.0f);
      }
      // Crisp animated ground raindrop splash rings!
      if ((i & 3) == 0) {
        float phase = fmodf(t * (storm ? 5.2f : 3.8f) + rnd01(h + 77u) * 9.0f, 1.0f);
        if (phase < 0.32f) {
          float spx = fmodf(rnd01(h * 9781u + 3u) * W * 2.0f - camX + 100000.0f, (float)W);
          float spy = fmodf(rnd01(h * 40503u + 11u) * H * 2.0f - camY + 100000.0f, (float)H);
          int rad = 1 + (int)(phase * 7.5f);
          float sa = (1.0f - phase / 0.32f) * (storm ? 0.42f : 0.30f);
          int cx = (int)spx, cy = (int)spy;
          fx_blend_px(cx - rad, cy, rr, rg, rb, sa, 0.0f);
          fx_blend_px(cx + rad, cy, rr, rg, rb, sa, 0.0f);
          fx_blend_px(cx, cy - maxf(1, rad / 2), rr, rg, rb, sa * 0.8f, 0.0f);
          fx_blend_px(cx, cy + maxf(1, rad / 2), rr, rg, rb, sa * 0.8f, 0.0f);
        }
      }
    }

    // Jagged forked lightning bolt during storm flashes!
    if (storm && stormFlashK > 0.14f) {
      float bright = clampf((stormFlashK - 0.12f) * 1.45f, 0.0f, 1.0f);
      uint32_t st = lightningSeed * 1664525u + 1013904223u;
      float bx = lightningSX + ((int)(st & 31) - 16) * 0.7f;
      float by = 0.0f;
      int segs = 9;
      for (int s = 1; s <= segs; s++) {
        st = st * 1664525u + 1013904223u;
        float u = s / (float)segs;
        float nx = lerpf(bx, lightningSX, u * 0.55f) + (((int)((st >> 8) & 255) / 127.5f) - 1.0f) * 16.0f * (1.0f - u * 0.4f);
        float ny = lightningSY * u;
        fx_draw_lightning_seg(bx, by, nx, ny, bright, s < 7);
        // Side fork branches
        if (s == 3 || s == 5 || s == 6) {
          st = st * 1664525u + 1013904223u;
          float fdir = ((st >> 16) & 1) ? 1.0f : -1.0f;
          float fx1 = nx + fdir * (14.0f + ((st >> 8) & 15));
          float fy1 = ny + 14.0f + ((st >> 12) & 15);
          fx_draw_lightning_seg(nx, ny, fx1, fy1, bright * 0.72f, 0);
          float fx2 = fx1 + fdir * 10.0f;
          float fy2 = fy1 + 12.0f;
          fx_draw_lightning_seg(fx1, fy1, fx2, fy2, bright * 0.45f, 0);
        }
        bx = nx; by = ny;
      }
    }
  } else if (curWeather == WTH_SNOW) {
    int count = (W < 420) ? 115 : 165;
    for (int i = 0; i < count; i++) {
      uint32_t h = hash32((uint32_t)i * 2654435761u + 97u);
      float depth = 0.45f + 0.55f * rnd01(h);
      float rx0 = rnd01(h * 1664525u + 5u) * (W + 80.0f);
      float ry0 = rnd01(h * 22695477u + 31u) * (H + 60.0f);
      float sway = sinf(t * (1.6f + depth * 1.4f) + i * 0.9f) * 11.0f * depth;
      float px = fmodf(rx0 - camX * (0.4f + 0.6f * depth) + t * (28.0f * depth) + sway + 100000.0f, (float)(W + 20)) - 10.0f;
      float py = fmodf(ry0 - camY * (0.4f + 0.6f * depth) + t * (44.0f * depth) + 100000.0f, (float)(H + 20)) - 10.0f;
      int sx = (int)px, sy = (int)py;
      float al = 0.48f + 0.42f * depth;
      float cR = 0.88f, cG = 0.94f, cB = 1.04f;
      fx_blend_px(sx, sy, cR, cG, cB, al, 0.08f);
      if (depth > 0.78f) {
        fx_blend_px(sx + 1, sy, cR, cG, cB, al * 0.78f, 0.05f);
        fx_blend_px(sx, sy + 1, cR, cG, cB, al * 0.78f, 0.05f);
        fx_blend_px(sx + 1, sy + 1, cR, cG, cB, al * 0.55f, 0.0f);
      }
    }
  }
}

#endif // FX_FX_H
