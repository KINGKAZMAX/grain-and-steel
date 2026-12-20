// Post-processing: object-class depth outline, stippled emissive bloom, highlight soft shoulder,
// 5-bit/channel quantization, and 4x nearest PNG/PPM/RGBA output. Multi-threaded via jobs.h.
#ifndef ENGINE_POST_H
#define ENGINE_POST_H

#include "core.h"
#include "jobs.h"

static uint8_t out8[H][W][3];
static uint32_t out32[H][W]; // 0xAABBGGRR or ABGR8888 for SDL2
static float gl0[H][W][3], gl1[H][W][3], glTmp[H][W][3];
static float outlineBuf[H][W];
static float fadeK = 1.0f;
static float flashK = 0.0f;
static float outlineK = 0.55f;
static float g_flashScale = 0.80f; // Photosensitivity accessibility control (0.0..1.0)

static void post_outline_rows(int y0, int y1, int wid, void *ctx) {
  (void)wid; (void)ctx;
  static const int nx[4] = {1, -1, 0, 0}, ny[4] = {0, 0, 1, -1};
  for (int y = y0; y < y1; y++) {
    for (int x = 0; x < W; x++) {
      float k = 1.0f;
      uint8_t o = ob[y][x];
      float d = zb[y][x];
      for (int q = 0; q < 4; q++) {
        int xx = x + nx[q], yy = y + ny[q];
        if ((unsigned)xx >= W || (unsigned)yy >= H) continue;
        uint8_t o2 = ob[yy][xx];
        float d2 = zb[yy][xx];
        if ((o2 == O_MECH || o2 == O_HUMAN || o2 == O_VEHICLE || o2 == O_PROP) && o2 != o && d2 > d + 0.5f) {
          k = minf(k, outlineK);
        } else if (o2 == O_BLDG && o2 != o && d2 > d + 0.5f) {
          k = minf(k, 0.58f);
        } else if (o2 == O_MECH && o == O_MECH && d2 > d + 5.0f) {
          k = minf(k, 0.62f);
        } else if (o2 == O_HUMAN && o == O_HUMAN && d2 > d + 2.5f) {
          k = minf(k, 0.70f);
        } else if (o2 == O_VEHICLE && o == O_VEHICLE && d2 > d + 4.0f) {
          k = minf(k, 0.68f);
        } else if (o2 == O_BLDG && o == O_BLDG && d2 > d + 7.0f) {
          k = minf(k, 0.72f);
        } else if (o2 == O_PROP && o == O_PROP && d2 > d + 6.0f) {
          k = minf(k, 0.70f);
        } else if (o2 == O_TREE && o != O_TREE && d2 > d + 0.5f) {
          k = minf(k, 0.72f);
        }
      }
      outlineBuf[y][x] = k;
    }
  }
}

static void post_apply_outline_and_extract_glow(int y0, int y1, int wid, void *ctx) {
  (void)wid; (void)ctx;
  for (int y = y0; y < y1; y++) {
    for (int x = 0; x < W; x++) {
      float k = outlineBuf[y][x];
      if (k < 1.0f && em[y][x] < 0.05f) {
        fb[y][x][0] *= k * 0.92f;
        fb[y][x][1] *= k * 0.95f;
        fb[y][x][2] *= k * 1.06f;
      }
      float e = minf(em[y][x], 2.0f);
      gl0[y][x][0] = fb[y][x][0] * e;
      gl0[y][x][1] = fb[y][x][1] * e;
      gl0[y][x][2] = fb[y][x][2] * e;
    }
  }
}

typedef struct { float (*src)[W][3]; float (*dst)[W][3]; int R; } BlurCtx;

static void blur_h_rows(int y0, int y1, int wid, void *ctx) {
  (void)wid;
  BlurCtx *b = (BlurCtx *)ctx;
  int R = b->R;
  float inv = 1.0f / (2 * R + 1);
  for (int y = y0; y < y1; y++) {
    for (int c = 0; c < 3; c++) {
      float acc = 0.0f;
      for (int x = -R; x <= R; x++) acc += b->src[y][x < 0 ? 0 : x >= W ? W - 1 : x][c];
      for (int x = 0; x < W; x++) {
        glTmp[y][x][c] = acc * inv;
        int a = x + R + 1, bb = x - R;
        acc += b->src[y][a >= W ? W - 1 : a][c] - b->src[y][bb < 0 ? 0 : bb][c];
      }
    }
  }
}

static void blur_v_cols(int x0, int x1, int wid, void *ctx) {
  (void)wid;
  BlurCtx *b = (BlurCtx *)ctx;
  int R = b->R;
  float inv = 1.0f / (2 * R + 1);
  for (int x = x0; x < x1; x++) {
    for (int c = 0; c < 3; c++) {
      float acc = 0.0f;
      for (int y = -R; y <= R; y++) acc += glTmp[y < 0 ? 0 : y >= H ? H - 1 : y][x][c];
      for (int y = 0; y < H; y++) {
        b->dst[y][x][c] = acc * inv;
        int a = y + R + 1, bb = y - R;
        acc += glTmp[a >= H ? H - 1 : a][x][c] - glTmp[bb < 0 ? 0 : bb][x][c];
      }
    }
  }
}

static void blur_box_mt(float (*src)[W][3], float (*dst)[W][3], int R) {
  BlurCtx ctx = {src, dst, R};
  jobs_parallel_for(H, blur_h_rows, &ctx);
  jobs_parallel_for(W, blur_v_cols, &ctx);
}

static void post_tonemap_rows(int y0, int y1, int wid, void *ctx) {
  (void)wid; (void)ctx;
  float fk = clampf(fadeK, 0.0f, 1.0f);
  float fsc = clampf(g_flashScale, 0.0f, 1.0f);
  float fl = clampf(flashK, 0.0f, 0.30f) * fsc; // never wash out frame (>0.3 destroys contrast)
  float sf = clampf(stormFlashK, 0.0f, 0.85f) * fsc;
  float sfR = sf * 0.28f, sfG = sf * 0.34f, sfB = sf * 0.48f;
  float sfMul = 1.0f + sf * 0.65f;
  for (int y = y0; y < y1; y++) {
    for (int x = 0; x < W; x++) {
      float th = stip(x, y);
      float gr = gl0[y][x][0] * 0.9f, gg = gl0[y][x][1] * 0.9f, gb = gl0[y][x][2] * 0.9f;
      float gm = maxf(gr, maxf(gg, gb));
      if (gm > 1e-4f) {
        float q = floorf(minf(gm, 1.5f) * 5.0f + th) * (0.2f / gm);
        gr *= q; gg *= q; gb *= q;
      }
      float r = fb[y][x][0] * sfMul + gr + fl + sfR;
      float g = fb[y][x][1] * sfMul + gg + fl + sfG;
      float b = fb[y][x][2] * sfMul + gb + fl + sfB;

      // Exact voxel-pixel-film highlight soft shoulder: straight up to 0.6, then V = 0.6 + 0.4 * e / (1 + 0.68 * e)
      float m = maxf(r, maxf(g, b));
      if (m > 0.6f) {
        float e = (m - 0.6f) * 2.5f;
        float V = 0.6f + 0.4f * e / (1.0f + 0.68f * e);
        float s = minf(V, 1.0f) / m;
        r *= s; g *= s; b *= s;
      }
      // Subtle vignette at night/dusk or intense combat
      int ir = (int)(clampf(r, 0.0f, 1.0f) * GAMMA_LUT_N);
      int ig = (int)(clampf(g, 0.0f, 1.0f) * GAMMA_LUT_N);
      int ib = (int)(clampf(b, 0.0f, 1.0f) * GAMMA_LUT_N);
      uint8_t R8 = lut_gamma5[ir], G8 = lut_gamma5[ig], B8 = lut_gamma5[ib];
      if (fk < 0.999f) {
        R8 = (uint8_t)(R8 * fk); G8 = (uint8_t)(G8 * fk); B8 = (uint8_t)(B8 * fk);
      }
      out8[y][x][0] = R8; out8[y][x][1] = G8; out8[y][x][2] = B8;
    }
  }
}

static void post_finish(void) {
  jobs_parallel_for(H, post_outline_rows, NULL);
  jobs_parallel_for(H, post_apply_outline_and_extract_glow, NULL);
#ifdef __EMSCRIPTEN__
  if (g_quality <= 1) {
    blur_box_mt(gl0, gl1, 2);
    memcpy(gl0, gl1, sizeof gl0);
  } else {
    blur_box_mt(gl0, gl1, 3);
    blur_box_mt(gl1, gl0, 4);
  }
#else
  blur_box_mt(gl0, gl1, 3);
  blur_box_mt(gl1, gl0, 4);
#endif
  jobs_parallel_for(H, post_tonemap_rows, NULL);
}

// Convert out8 (after crisp UI overlay) into packed ABGR8888 texture for SDL2
static void post_pack_rgba(void) {
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      uint32_t r = out8[y][x][0], g = out8[y][x][1], b = out8[y][x][2];
      out32[y][x] = (0xFFu << 24) | (b << 16) | (g << 8) | r;
    }
  }
}

static void write_ppm(const char *path) {
  FILE *f = fopen(path, "wb");
  if (!f) return;
  fprintf(f, "P6\n%d %d\n255\n", W, H);
  fwrite(out8, 1, W * H * 3, f);
  fclose(f);
}

// Write a 4x nearest-upscaled 1920x1080 PPM directly (or 1x native)
static void write_ppm_scaled(const char *path, int scale) {
  if (scale <= 1) { write_ppm(path); return; }
  FILE *f = fopen(path, "wb");
  if (!f) return;
  int ow = W * scale, oh = H * scale;
  fprintf(f, "P6\n%d %d\n255\n", ow, oh);
  uint8_t *row = (uint8_t *)malloc((size_t)ow * 3);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      for (int s = 0; s < scale; s++) {
        int idx = (x * scale + s) * 3;
        row[idx + 0] = out8[y][x][0];
        row[idx + 1] = out8[y][x][1];
        row[idx + 2] = out8[y][x][2];
      }
    }
    for (int sy = 0; sy < scale; sy++) fwrite(row, 1, (size_t)ow * 3, f);
  }
  free(row);
  fclose(f);
}

#endif // ENGINE_POST_H
