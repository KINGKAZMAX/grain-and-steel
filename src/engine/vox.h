// Voxel CSG modeling, surface extraction + smoothed normals/AO, and forward splatting into shared depth buffer.
#ifndef ENGINE_VOX_H
#define ENGINE_VOX_H

#include "core.h"

typedef struct { float c[3]; float spec, shin, emis, rim; } Mat;
#define NMAT 160
static Mat mats[NMAT];
static inline void mat_set(int i, uint32_t hex, float spec, float shin, float emis, float rim) {
  if (i < 0 || i >= NMAT) return;
  hexlin(hex, mats[i].c);
  mats[i].spec = spec; mats[i].shin = shin; mats[i].emis = emis; mats[i].rim = rim;
}

typedef struct { int16_t x, y, z; int8_t nx, ny, nz; uint8_t mat, ao; } SV;
typedef struct {
  int x0, y0, z0, nx, ny, nz;      // bounds in part-local units; origin (0,0,0) is joint
  float boundR;                    // bounding sphere radius around origin for fast frustum culling
  uint8_t *v;
  SV *sv; int ns;
} Model;

static Model *mnew(int x0, int x1, int y0, int y1, int z0, int z1) {
  Model *m = (Model *)calloc(1, sizeof(Model));
  m->x0 = x0; m->y0 = y0; m->z0 = z0;
  m->nx = x1 - x0; m->ny = y1 - y0; m->nz = z1 - z0;
  m->v = (uint8_t *)calloc((size_t)m->nx * m->ny * m->nz, 1);
  return m;
}
static void mfree(Model *m) {
  if (!m) return;
  free(m->v); free(m->sv); free(m);
}
static inline uint8_t *mat_at(Model *m, int x, int y, int z) {
  x -= m->x0; y -= m->y0; z -= m->z0;
  if ((unsigned)x >= (unsigned)m->nx || (unsigned)y >= (unsigned)m->ny || (unsigned)z >= (unsigned)m->nz) return NULL;
  return &m->v[((size_t)z * m->ny + y) * m->nx + x];
}
static inline int mget(const Model *m, int x, int y, int z) {
  x -= m->x0; y -= m->y0; z -= m->z0;
  if ((unsigned)x >= (unsigned)m->nx || (unsigned)y >= (unsigned)m->ny || (unsigned)z >= (unsigned)m->nz) return 0;
  return m->v[((size_t)z * m->ny + y) * m->nx + x];
}

// modes: 0 fill, 1 paint (only where solid), 2 carve
static void mbox(Model *m, float x0, float x1, float y0, float y1, float z0, float z1, int mat, int mode) {
  int iz0 = (int)floorf(z0), iz1 = (int)ceilf(z1);
  int iy0 = (int)floorf(y0), iy1 = (int)ceilf(y1);
  int ix0 = (int)floorf(x0), ix1 = (int)ceilf(x1);
  for (int z = iz0; z < iz1; z++) for (int y = iy0; y < iy1; y++) for (int x = ix0; x < ix1; x++) {
    float cx = x + 0.5f, cy = y + 0.5f, cz = z + 0.5f;
    if (cx < x0 || cx > x1 || cy < y0 || cy > y1 || cz < z0 || cz > z1) continue;
    uint8_t *p = mat_at(m, x, y, z); if (!p) continue;
    if (mode == 0) *p = (uint8_t)mat;
    else if (mode == 1) { if (*p) *p = (uint8_t)mat; }
    else *p = 0;
  }
}
static void mell(Model *m, float cx, float cy, float cz, float rx, float ry, float rz, int mat, int mode) {
  int iz0 = (int)floorf(cz - rz), iz1 = (int)ceilf(cz + rz);
  int iy0 = (int)floorf(cy - ry), iy1 = (int)ceilf(cy + ry);
  int ix0 = (int)floorf(cx - rx), ix1 = (int)ceilf(cx + rx);
  for (int z = iz0; z <= iz1; z++) for (int y = iy0; y <= iy1; y++) for (int x = ix0; x <= ix1; x++) {
    float dx = (x + 0.5f - cx) / rx, dy = (y + 0.5f - cy) / ry, dz = (z + 0.5f - cz) / rz;
    if (dx * dx + dy * dy + dz * dz > 1.0f) continue;
    uint8_t *p = mat_at(m, x, y, z); if (!p) continue;
    if (mode == 0) *p = (uint8_t)mat;
    else if (mode == 1) { if (*p) *p = (uint8_t)mat; }
    else *p = 0;
  }
}
static void mcap(Model *m, V3 a, V3 b, float r, int mat, int mode) {
  V3 d = vsub(b, a); float L2 = vdot(d, d) + 1e-6f;
  int x0 = (int)floorf(minf(a.x, b.x) - r), x1 = (int)ceilf(maxf(a.x, b.x) + r);
  int y0 = (int)floorf(minf(a.y, b.y) - r), y1 = (int)ceilf(maxf(a.y, b.y) + r);
  int z0 = (int)floorf(minf(a.z, b.z) - r), z1 = (int)ceilf(maxf(a.z, b.z) + r);
  for (int z = z0; z <= z1; z++) for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
    V3 p = v3(x + 0.5f, y + 0.5f, z + 0.5f);
    float t = clampf(vdot(vsub(p, a), d) / L2, 0.0f, 1.0f);
    V3 q = vsub(p, vadd(a, vmul(d, t)));
    if (vdot(q, q) > r * r) continue;
    uint8_t *pp = mat_at(m, x, y, z); if (!pp) continue;
    if (mode == 0) *pp = (uint8_t)mat;
    else if (mode == 1) { if (*pp) *pp = (uint8_t)mat; }
    else *pp = 0;
  }
}
static void mcyl(Model *m, float cx, float cy, float z0, float z1, float r, int mat, int mode) {
  int iz0 = (int)floorf(z0), iz1 = (int)ceilf(z1);
  int iy0 = (int)floorf(cy - r), iy1 = (int)ceilf(cy + r);
  int ix0 = (int)floorf(cx - r), ix1 = (int)ceilf(cx + r);
  for (int z = iz0; z < iz1; z++) for (int y = iy0; y <= iy1; y++) for (int x = ix0; x <= ix1; x++) {
    float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
    if (dx * dx + dy * dy > r * r) continue;
    uint8_t *pp = mat_at(m, x, y, z); if (!pp) continue;
    if (mode == 0) *pp = (uint8_t)mat;
    else if (mode == 1) { if (*pp) *pp = (uint8_t)mat; }
    else *pp = 0;
  }
}
static void mplane(Model *m, float x0, float x1, float y0, float y1, float z0, float z1, V3 pt, V3 n, int mat, int mode) {
  int iz0 = (int)floorf(z0), iz1 = (int)ceilf(z1);
  int iy0 = (int)floorf(y0), iy1 = (int)ceilf(y1);
  int ix0 = (int)floorf(x0), ix1 = (int)ceilf(x1);
  for (int z = iz0; z < iz1; z++) for (int y = iy0; y < iy1; y++) for (int x = ix0; x < ix1; x++) {
    V3 p = v3(x + 0.5f, y + 0.5f, z + 0.5f);
    if (vdot(vsub(p, pt), n) <= 0.0f) continue;
    uint8_t *pp = mat_at(m, x, y, z); if (!pp) continue;
    if (mode == 2) *pp = 0;
    else if (mode == 1) { if (*pp) *pp = (uint8_t)mat; }
    else *pp = (uint8_t)mat;
  }
}
static void mmirror_y(Model *m) {
  for (int z = m->z0; z < m->z0 + m->nz; z++)
    for (int y = 0; y < m->y0 + m->ny; y++)
      for (int x = m->x0; x < m->x0 + m->nx; x++) {
        int a = mget(m, x, y, z);
        uint8_t *p = mat_at(m, x, -y - 1, z);
        if (p) *p = (uint8_t)a;
      }
}

static void mfinish(Model *m) {
  int cap = 0;
  float maxR2 = 1.0f;
  for (int z = m->z0; z < m->z0 + m->nz; z++)
    for (int y = m->y0; y < m->y0 + m->ny; y++)
      for (int x = m->x0; x < m->x0 + m->nx; x++) {
        if (!mget(m, x, y, z)) continue;
        if (mget(m, x + 1, y, z) && mget(m, x - 1, y, z) &&
            mget(m, x, y + 1, z) && mget(m, x, y - 1, z) &&
            mget(m, x, y, z + 1) && mget(m, x, y, z - 1)) continue;
        cap++;
      }
  free(m->sv);
  m->sv = (SV *)malloc(sizeof(SV) * (size_t)(cap + 1));
  m->ns = 0;
  for (int z = m->z0; z < m->z0 + m->nz; z++)
    for (int y = m->y0; y < m->y0 + m->ny; y++)
      for (int x = m->x0; x < m->x0 + m->nx; x++) {
        int mt = mget(m, x, y, z);
        if (!mt) continue;
        int e[6] = {
          !mget(m, x + 1, y, z), !mget(m, x - 1, y, z),
          !mget(m, x, y + 1, z), !mget(m, x, y - 1, z),
          !mget(m, x, y, z + 1), !mget(m, x, y, z - 1)
        };
        if (!(e[0] | e[1] | e[2] | e[3] | e[4] | e[5])) continue;
        float gx = 0, gy = 0, gz = 0; int occ = 0, tot = 0;
        for (int dz = -2; dz <= 2; dz++)
          for (int dy = -2; dy <= 2; dy++)
            for (int dx = -2; dx <= 2; dx++) {
              if (dx * dx + dy * dy + dz * dz > 6) continue;
              tot++;
              if (mget(m, x + dx, y + dy, z + dz)) { gx -= dx; gy -= dy; gz -= dz; occ++; }
            }
        float fx = (float)(e[0] - e[1]), fy = (float)(e[2] - e[3]), fz = (float)(e[4] - e[5]);
        V3 n = vnorm(v3(gx * 0.07f + fx, gy * 0.07f + fy, gz * 0.07f + fz));
        SV s;
        s.x = (int16_t)x; s.y = (int16_t)y; s.z = (int16_t)z;
        s.nx = (int8_t)(n.x * 127.0f); s.ny = (int8_t)(n.y * 127.0f); s.nz = (int8_t)(n.z * 127.0f);
        s.mat = (uint8_t)mt;
        s.ao = (uint8_t)(255.0f * clampf(1.25f - 0.95f * occ / (float)tot, 0.35f, 1.0f));
        m->sv[m->ns++] = s;
        float r2 = (float)(x * x + y * y + z * z);
        if (r2 > maxR2) maxR2 = r2;
      }
  m->boundR = sqrtf(maxR2) + 2.0f;
}

// ---------------------------------------------------------------- drawing
typedef struct { M3 R; V3 T; } Xf;
static inline Xf xf(M3 R, V3 T) { Xf x = {R, T}; return x; }
static inline Xf xf_child(Xf p, V3 off, M3 r) {
  Xf x; x.R = m3mul(p.R, r); x.T = vadd(p.T, m3v(p.R, off)); return x;
}
static inline V3 xf_pt(Xf x, V3 p) { return vadd(x.T, m3v(x.R, p)); }

static float flashAmt = 0.0f;      // 0..1 white hit flash
static float shear[3] = {0, 0, 0}; // tree/building sway: xy displacement at height shear[2]
static float cloudNow = 1.0f;      // smooth cloud factor at object
static float mscale = 1.0f;        // uniform scale of model
static float tintMul[3] = {1, 1, 1}; // optional team/damage tint multiplier
static float clipZMin = -1e9f;     // optional ground clip (used when collapsing buildings sink into rubble)

static void draw_model(const Model *m, Xf X, uint8_t cls, int shadowOnly) {
  if (!m || m->ns <= 0) return;
  float br = m->boundR * mscale + fabsf(shear[0]) + fabsf(shear[1]) + 6.0f;

  // Fast coarse frustum culling
  if (shadowOnly) {
    float sx0 = X.T.x - LGX * (X.T.z + br) - smX0;
    float sy0 = X.T.y - LGY * (X.T.z + br) - smY0;
    if (sx0 + br * 2.2f < 0 || sx0 - br * 2.2f > SMW || sy0 + br * 2.2f < 0 || sy0 - br * 2.2f > SMH) return;
  } else {
    int cx, cy; float cd;
    proj(X.T.x, X.T.y, X.T.z, &cx, &cy, &cd);
    if (cx + br < -16 || cx - br > W + 16 || cy + br * 1.4f < -16 || cy - br * 1.4f > H + 16) return;
  }

  const float *R = X.R.m;
  float hs = 0.25f * mscale;
  // Precompute the 8 rotated sub-voxel offsets once per draw_model call! (Huge speedup!)
  float ox8[8], oy8[8], oz8[8];
  for (int q = 0; q < 8; q++) {
    float ax = (q & 1) ? hs : -hs, ay = (q & 2) ? hs : -hs, az = (q & 4) ? hs : -hs;
    ox8[q] = R[0] * ax + R[1] * ay + R[2] * az;
    oy8[q] = R[3] * ax + R[4] * ay + R[5] * az;
    oz8[q] = R[6] * ax + R[7] * ay + R[8] * az;
  }

  // Pre-filter lights whose radius intersects this model's bounding sphere (massive speedup for city night!)
  int nearL[16], nNearL = 0;
  if (!shadowOnly) {
    for (int li = 0; li < nlights && nNearL < 16; li++) {
      const Light *l = &lights[li];
      float dx = l->p.x - X.T.x, dy = l->p.y - X.T.y, dz = l->p.z - (X.T.z + br * 0.5f);
      float rr = l->rad + br;
      if (dx * dx + dy * dy + dz * dz < rr * rr) nearL[nNearL++] = li;
    }
  }
  int perVoxelDyn = (cls == O_BLDG || cls == O_MECH);
  float objDL[3] = {0, 0, 0};
  if (!shadowOnly && !perVoxelDyn && nNearL > 0) {
    dyn_light(X.T.x, X.T.y, X.T.z + 8.0f, NULL, objDL);
  }

  float sunK = lerpf(cloudDim, 1.0f, cloudNow);
  int doClipZ = (clipZMin > -1e6f);
  int doShear = (shear[2] > 0.0f);
  float invShearZ = doShear ? (1.0f / shear[2]) : 0.0f;

  for (int i = 0; i < m->ns; i++) {
    const SV *s = &m->sv[i];
    float lx = (s->x + 0.5f) * mscale, ly = (s->y + 0.5f) * mscale, lz = (s->z + 0.5f) * mscale;
    float wx = R[0] * lx + R[1] * ly + R[2] * lz + X.T.x;
    float wy = R[3] * lx + R[4] * ly + R[5] * lz + X.T.y;
    float wz = R[6] * lx + R[7] * ly + R[8] * lz + X.T.z;
    if (doClipZ && wz < clipZMin) continue;
    if (doShear) {
      float q = maxf(0.0f, wz - X.T.z) * invShearZ; q *= q;
      wx += shear[0] * q; wy += shear[1] * q;
    }
    if (shadowOnly) {
      // Back-facing voxels on solid static structures cannot cast higher shadows than front/top faces
      if ((cls == O_BLDG || cls == O_TREE) && (s->nx * SUN.x + s->ny * SUN.y + s->nz * SUN.z) < -18.0f) continue;
      sm_put(wx, wy, wz);
      if (mscale > 1.12f) sm_put(wx + 0.5f, wy + 0.5f, wz);
      continue;
    }

    float nx = s->nx * (1.0f / 127.0f), ny = s->ny * (1.0f / 127.0f), nz = s->nz * (1.0f / 127.0f);
    float Nx = R[0] * nx + R[1] * ny + R[2] * nz;
    float Ny = R[3] * nx + R[4] * ny + R[5] * nz;
    float Nz = R[6] * nx + R[7] * ny + R[8] * nz;
    float ndv = Ny * VIEW.y + Nz * VIEW.z;
    if (ndv < -0.30f) continue;

    // Quick per-voxel screen check before expensive shading
    int vsx = (int)floorf(wx - camX), vsy = (int)floorf(wy * SY - wz * SZ - camY);
    if (vsx < -3 || vsx >= W + 3 || vsy < -3 || vsy >= H + 3) continue;

    const Mat *mt = &mats[s->mat];
    float ao = s->ao * (1.0f / 255.0f);
    float cl[3], e = 0.0f;
    if (mt->emis > 0.0f) {
      for (int k = 0; k < 3; k++) cl[k] = mt->c[k] * mt->emis;
      e = minf(1.5f, mt->emis * 0.6f);
    } else {
      float ndl = Nx * SUN.x + Ny * SUN.y + Nz * SUN.z;
      float dif = maxf(0.0f, (ndl + 0.18f) / 1.18f);
      dif = floorf(dif * 5.0f + 0.5f) * 0.2f; // banded hand shading
      float up = 0.5f + 0.5f * Nz;
      float fill = maxf(0.0f, Nx * 0.30f + Ny * 0.80f + Nz * 0.40f) * 0.42f * (1.0f - 0.65f * nightFactor);
      float ndh = Nx * HALFV.x + Ny * HALFV.y + Nz * HALFV.z;
      float sp = 0.0f;
      if (ndh > 0.0f && mt->spec > 0.02f) {
        // Fast polynomial specular replaces expensive per-voxel powf()!
        float p2 = ndh * ndh, p4 = p2 * p2, p8 = p4 * p4;
        sp = (mt->shin >= 24.0f ? (p8 * p8) : p8) * mt->spec;
      }
      float r1 = 1.0f - maxf(0.0f, ndv);
      float rim = r1 * r1 * r1 * mt->rim * (0.4f + 0.6f * up);
      float dl[3] = {0, 0, 0};
      if (perVoxelDyn) {
        for (int ni = 0; ni < nNearL; ni++) {
          const Light *l = &lights[nearL[ni]];
          float dx = l->p.x - wx, dy = l->p.y - wy, dz = l->p.z - wz;
          float a = 1.0f - (dx * dx + dy * dy + dz * dz) * l->invR2;
          if (a > 0.0f) { a *= a; dl[0] += l->r * a; dl[1] += l->g * a; dl[2] += l->b * a; }
        }
      } else { dl[0] = objDL[0]; dl[1] = objDL[1]; dl[2] = objDL[2]; }
      if (cls == O_MECH) { dl[0] *= 0.30f; dl[1] *= 0.30f; dl[2] *= 0.30f; }
      float sv = (dif <= 0.0f && sp <= 0.005f) ? 0.0f : sm_get(wx + Nx * 1.2f, wy + Ny * 1.2f, wz + Nz * 1.2f);
      int lit = (sv > 0.5f);
      for (int k = 0; k < 3; k++) {
        float mc = mt->c[k] * tintMul[k];
        float amb = (skyCol[k] * (0.55f + 0.75f * up) + bounceCol[k] * (1.0f - up) + fill * 0.9f) * ao;
        float base = mc * (amb + dl[k] * (0.6f + 0.4f * ao)) + skyCol[k] * rim;
        float colv = lit ? (base + mc * sunCol[k] * dif * 1.25f * sunK * (0.75f + 0.25f * ao) + sunCol[k] * sp * sunK) : base;
        if (flashAmt > 0.0f) colv = lerpf(colv, 1.6f, flashAmt);
        cl[k] = colv;
      }
    }
    // Splat into shared depth buffer: 4 regular-tetrahedron corners cover full X/Y/Z extent at mscale <= 1.18!
    if (mscale <= 1.18f) {
      static const int tet[4] = {0, 3, 5, 6};
      for (int qi = 0; qi < 4; qi++) {
        int q = tet[qi];
        float px = wx + ox8[q], py = wy + oy8[q], pz = wz + oz8[q];
        int sx = (int)floorf(px - camX);
        int sy = (int)floorf(py * SY - pz * SZ - camY);
        if ((unsigned)sx >= W || (unsigned)sy >= H) continue;
        float d = py * CY + pz * CZ;
        if (d <= zb[sy][sx]) continue;
        zb[sy][sx] = d;
        fb[sy][sx][0] = cl[0]; fb[sy][sx][1] = cl[1]; fb[sy][sx][2] = cl[2];
        em[sy][sx] = e; ob[sy][sx] = cls;
      }
    } else {
      for (int q = 0; q < 8; q++) {
        float px = wx + ox8[q], py = wy + oy8[q], pz = wz + oz8[q];
        int sx = (int)floorf(px - camX);
        int sy = (int)floorf(py * SY - pz * SZ - camY);
        if ((unsigned)sx >= W || (unsigned)sy >= H) continue;
        float d = py * CY + pz * CZ;
        if (d <= zb[sy][sx]) continue;
        zb[sy][sx] = d;
        fb[sy][sx][0] = cl[0]; fb[sy][sx][1] = cl[1]; fb[sy][sx][2] = cl[2];
        em[sy][sx] = e; ob[sy][sx] = cls;
      }
    }
  }
}

// Fast axis-aligned static voxel drawing for huge city buildings (exact AABB cull + 1-proj 2x2 splat = 4x faster!)
static void draw_model_aligned(const Model *m, V3 pos, uint8_t cls, int shadowOnly) {
  if (!m || m->ns <= 0) return;
  float minX = pos.x + m->x0 * mscale, maxX = pos.x + (m->x0 + m->nx) * mscale;
  float minY = pos.y + m->y0 * mscale, maxY = pos.y + (m->y0 + m->ny) * mscale;
  float minZ = pos.z + m->z0 * mscale, maxZ = pos.z + (m->z0 + m->nz) * mscale;

  if (shadowOnly) {
    float sxMin = minX - LGX * maxZ - smX0, sxMax = maxX - LGX * minZ - smX0;
    if (sxMin > sxMax) { float tmp = sxMin; sxMin = sxMax; sxMax = tmp; }
    float syMin = minY - LGY * maxZ - smY0, syMax = maxY - LGY * minZ - smY0;
    if (syMin > syMax) { float tmp = syMin; syMin = syMax; syMax = tmp; }
    if (sxMax < 0 || sxMin > SMW || syMax < 0 || syMin > SMH) return;
  } else {
    float scx0 = minX - camX, scx1 = maxX - camX;
    float scy0 = minY * SY - maxZ * SZ - camY, scy1 = maxY * SY - minZ * SZ - camY;
    if (scx1 < -4 || scx0 > W + 4 || scy1 < -4 || scy0 > H + 4) return;
  }

  int doShear = (shear[2] > 0.0f);
  if (doShear) { draw_model(m, xf(m3id(), pos), cls, shadowOnly); return; }

  int doClipZ = (clipZMin > -1e6f);
  if (shadowOnly) {
    int stepS = (mscale > 1.55f) ? 1 : 1; (void)stepS;
    for (int i = 0; i < m->ns; i++) {
      const SV *s = &m->sv[i];
      if ((s->nx * SUN.x + s->ny * SUN.y + s->nz * SUN.z) < -18.0f) continue;
      float wx = (s->x + 0.5f) * mscale + pos.x;
      float wy = (s->y + 0.5f) * mscale + pos.y;
      float wz = (s->z + 0.5f) * mscale + pos.z;
      if (doClipZ && wz < clipZMin) continue;
      sm_put(wx, wy, wz);
      if (mscale > 1.25f) sm_put(wx + 0.9f, wy + 0.9f, wz);
    }
    return;
  }

  // Pre-filter lights intersecting building AABB
  int nearL[16], nNearL = 0;
  float bxC = 0.5f * (minX + maxX), byC = 0.5f * (minY + maxY), bzC = 0.5f * (minZ + maxZ);
  float br = 0.5f * sqrtf((maxX - minX) * (maxX - minX) + (maxY - minY) * (maxY - minY) + (maxZ - minZ) * (maxZ - minZ));
  for (int li = 0; li < nlights && nNearL < 16; li++) {
    const Light *l = &lights[li];
    float dx = l->p.x - bxC, dy = l->p.y - byC, dz = l->p.z - bzC, rr = l->rad + br;
    if (dx * dx + dy * dy + dz * dz < rr * rr) nearL[nNearL++] = li;
  }

  float sunK = lerpf(cloudDim, 1.0f, cloudNow);
  int bigSplat = (mscale > 1.05f);
  for (int i = 0; i < m->ns; i++) {
    const SV *s = &m->sv[i];
    float nx = s->nx * (1.0f / 127.0f), ny = s->ny * (1.0f / 127.0f), nz = s->nz * (1.0f / 127.0f);
    float ndv = ny * VIEW.y + nz * VIEW.z;
    if (ndv < -0.25f) continue;
    float wx = (s->x + 0.5f) * mscale + pos.x;
    float wy = (s->y + 0.5f) * mscale + pos.y;
    float wz = (s->z + 0.5f) * mscale + pos.z;
    if (doClipZ && wz < clipZMin) continue;
    int sx = (int)floorf(wx - camX);
    if (sx < -2 || sx >= W + 1) continue;
    int sy = (int)floorf(wy * SY - wz * SZ - camY);
    if (sy < -2 || sy >= H + 1) continue;
    float d = wy * CY + wz * CZ;
    // Fast early-Z reject before lighting if center & +1 pixels are already occluded!
    if ((unsigned)sx < W && (unsigned)sy < H && d <= zb[sy][sx] &&
        (!bigSplat || ((unsigned)(sx + 1) < W && (unsigned)(sy + 1) < H && d <= zb[sy][sx + 1] && d <= zb[sy + 1][sx])))
      continue;

    const Mat *mt = &mats[s->mat];
    float cl[3], e = 0.0f;
    if (mt->emis > 0.0f) {
      for (int k = 0; k < 3; k++) cl[k] = mt->c[k] * mt->emis;
      e = minf(1.5f, mt->emis * 0.6f);
    } else {
      float ao = s->ao * (1.0f / 255.0f);
      float ndl = nx * SUN.x + ny * SUN.y + nz * SUN.z;
      float dif = maxf(0.0f, (ndl + 0.18f) / 1.18f);
      dif = floorf(dif * 5.0f + 0.5f) * 0.2f;
      float up = 0.5f + 0.5f * nz;
      float fill = maxf(0.0f, nx * 0.30f + ny * 0.80f + nz * 0.40f) * 0.42f * (1.0f - 0.65f * nightFactor);
      float ndh = nx * HALFV.x + ny * HALFV.y + nz * HALFV.z;
      float sp = 0.0f;
      if (ndh > 0.0f && mt->spec > 0.02f) {
        float p2 = ndh * ndh, p4 = p2 * p2, p8 = p4 * p4;
        sp = (mt->shin >= 24.0f ? (p8 * p8) : p8) * mt->spec;
      }
      float r1 = 1.0f - maxf(0.0f, ndv);
      float rim = r1 * r1 * r1 * mt->rim * (0.4f + 0.6f * up);
      float dl[3] = {0, 0, 0};
      for (int ni = 0; ni < nNearL; ni++) {
        const Light *l = &lights[nearL[ni]];
        float dx = l->p.x - wx, dy = l->p.y - wy, dz = l->p.z - wz;
        float a = 1.0f - (dx * dx + dy * dy + dz * dz) * l->invR2;
        if (a > 0.0f) { a *= a; dl[0] += l->r * a; dl[1] += l->g * a; dl[2] += l->b * a; }
      }
      float sv = (dif <= 0.0f && sp <= 0.005f) ? 0.0f : sm_get(wx + nx * 1.2f, wy + ny * 1.2f, wz + nz * 1.2f);
      int lit = (sv > 0.5f);
      for (int k = 0; k < 3; k++) {
        float mc = mt->c[k];
        float amb = (skyCol[k] * (0.55f + 0.75f * up) + bounceCol[k] * (1.0f - up) + fill * 0.9f) * ao;
        float base = mc * (amb + dl[k] * (0.6f + 0.4f * ao)) + skyCol[k] * rim;
        float colv = lit ? (base + mc * sunCol[k] * dif * 1.25f * sunK * (0.75f + 0.25f * ao) + sunCol[k] * sp * sunK) : base;
        if (flashAmt > 0.0f) colv = lerpf(colv, 1.6f, flashAmt);
        cl[k] = colv;
      }
    }
    put(sx, sy, d, cl[0], cl[1], cl[2], e, cls);
    if (bigSplat) {
      put(sx + 1, sy, d, cl[0], cl[1], cl[2], e, cls);
      put(sx, sy + 1, d, cl[0], cl[1], cl[2], e, cls);
      put(sx + 1, sy + 1, d, cl[0], cl[1], cl[2], e, cls);
      if (mscale > 1.68f) {
        put(sx + 2, sy, d, cl[0], cl[1], cl[2], e, cls);
        put(sx + 2, sy + 1, d, cl[0], cl[1], cl[2], e, cls);
      }
    }
  }
}

#endif // ENGINE_VOX_H
