// 100% Pure-Code Steam Storefront Asset & Icon Generator
// Renders crisp pixel-art Steam capsules, Library Hero, transparent Logo, and App Icon from live voxel engine captures!
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "../src/engine/core.h"

// Use tiny standalone RGB buffer writer/reader so zero SDL/window dependency!
typedef struct {
  int w, h;
  uint8_t *px; // RGB
} Img;

static Img img_new(int w, int h) {
  Img im = {w, h, (uint8_t *)calloc((size_t)w * h * 3, 1)};
  return im;
}
static void img_free(Img *im) { free(im->px); im->px = NULL; }

static Img img_load_ppm(const char *path) {
  Img im = {0, 0, NULL};
  FILE *f = fopen(path, "rb");
  if (!f) { fprintf(stderr, "Missing %s\n", path); return im; }
  char hdr[16]; int w = 0, h = 0, mv = 0;
  if (fscanf(f, "%15s %d %d %d", hdr, &w, &h, &mv) != 4 || strcmp(hdr, "P6") != 0) {
    fclose(f); return im;
  }
  fgetc(f); // single whitespace after maxval
  im = img_new(w, h);
  fread(im.px, 1, (size_t)w * h * 3, f);
  fclose(f);
  return im;
}

static void img_save_ppm(const Img *im, const char *path) {
  FILE *f = fopen(path, "wb");
  if (!f) return;
  fprintf(f, "P6\n%d %d\n255\n", im->w, im->h);
  fwrite(im->px, 1, (size_t)im->w * im->h * 3, f);
  fclose(f);
}

static void img_blit_cover(Img *dst, const Img *src, float focusX, float focusY, float darken, int cropRightPx, int cropTopPx, int cropBotPx) {
  if (!src->px) return;
  int usableW = src->w - cropRightPx;
  int usableH = src->h - cropTopPx - cropBotPx;
  if (usableW < 64) usableW = src->w;
  if (usableH < 64) usableH = src->h;
  float dstA = (float)dst->w / dst->h;
  float srcA = (float)usableW / usableH;
  float cropW = (float)usableW, cropH = (float)usableH;
  if (srcA > dstA) cropW = usableH * dstA;
  else cropH = usableW / dstA;
  float x0 = (usableW - cropW) * focusX;
  float y0 = cropTopPx + (usableH - cropH) * focusY;
  for (int y = 0; y < dst->h; y++) {
    int sy = (int)(y0 + (y + 0.5f) / dst->h * cropH);
    if (sy < 0) sy = 0; if (sy >= src->h) sy = src->h - 1;
    float vg = 1.0f - darken * powf((float)y / dst->h, 1.8f);
    for (int x = 0; x < dst->w; x++) {
      int sx = (int)(x0 + (x + 0.5f) / dst->w * cropW);
      if (sx < 0) sx = 0; if (sx >= src->w) sx = src->w - 1;
      const uint8_t *sp = &src->px[(sy * src->w + sx) * 3];
      uint8_t *dp = &dst->px[(y * dst->w + x) * 3];
      dp[0] = (uint8_t)clampf(sp[0] * vg, 0, 255);
      dp[1] = (uint8_t)clampf(sp[1] * vg, 0, 255);
      dp[2] = (uint8_t)clampf(sp[2] * vg, 0, 255);
    }
  }
}

static void img_rect(Img *im, int x0, int y0, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
  for (int y = y0; y < y0 + h; y++) {
    if (y < 0 || y >= im->h) continue;
    for (int x = x0; x < x0 + w; x++) {
      if (x < 0 || x >= im->w) continue;
      uint8_t *p = &im->px[(y * im->w + x) * 3];
      p[0] = r; p[1] = g; p[2] = b;
    }
  }
}

static void img_frame(Img *im, int thick, uint8_t r, uint8_t g, uint8_t b) {
  img_rect(im, 0, 0, im->w, thick, r, g, b);
  img_rect(im, 0, im->h - thick, im->w, thick, r, g, b);
  img_rect(im, 0, 0, thick, im->h, r, g, b);
  img_rect(im, im->w - thick, 0, thick, im->h, r, g, b);
}

// 5x7 Pure-code bold pixel font stamp for crisp Steam store emblem titles!
static const uint8_t CAP_GLYPH[][5] = {
  {0x7C,0x82,0x92,0x92,0x5C}, // G (clean classic open-top G, zero Q artifact!)
  {0xFE,0x90,0x90,0x98,0x66}, // R
  {0x7E,0x90,0x90,0x90,0x7E}, // A
  {0x82,0x82,0xFE,0x82,0x82}, // I
  {0xFE,0x40,0x30,0x08,0xFE}, // N
  {0x6C,0x92,0xAA,0x44,0x0A}, // &
  {0x64,0x92,0x92,0x92,0x4C}, // S
  {0x80,0x80,0xFE,0x80,0x80}, // T
  {0xFE,0x92,0x92,0x82,0x82}, // E
  {0xFE,0x02,0x02,0x02,0x02}, // L
  {0x00,0x00,0x00,0x00,0x00}, // space
};
static int cap_glyph_idx(char c) {
  switch (c) {
    case 'G': return 0; case 'R': return 1; case 'A': return 2; case 'I': return 3;
    case 'N': return 4; case '&': return 5; case 'S': return 6; case 'T': return 7;
    case 'E': return 8; case 'L': return 9; default: return 10;
  }
}

static void img_draw_title(Img *im, const char *txt, int cy, int scale, uint8_t r, uint8_t g, uint8_t b) {
  int len = (int)strlen(txt);
  int tw = len * 6 * scale - scale;
  int x0 = (im->w - tw) / 2;
  int y0 = cy - (7 * scale) / 2;
  // Crisp dark drop shadow for instant store-page legibility
  for (int i = 0; i < len; i++) {
    int gi = cap_glyph_idx(txt[i]);
    for (int col = 0; col < 5; col++) {
      uint8_t bits = CAP_GLYPH[gi][col];
      for (int row = 0; row < 7; row++) {
        if ((bits >> (7 - row)) & 1) {
          img_rect(im, x0 + (i * 6 + col) * scale + scale / 2 + 2, y0 + row * scale + scale / 2 + 2, scale, scale, 10, 12, 16);
        }
      }
    }
  }
  for (int i = 0; i < len; i++) {
    int gi = cap_glyph_idx(txt[i]);
    for (int col = 0; col < 5; col++) {
      uint8_t bits = CAP_GLYPH[gi][col];
      for (int row = 0; row < 7; row++) {
        if ((bits >> (7 - row)) & 1) {
          img_rect(im, x0 + (i * 6 + col) * scale, y0 + row * scale, scale, scale, r, g, b);
        }
      }
    }
  }
}

static void make_capsule(const Img *src, const char *outPath, int w, int h, float fx, float fy, int titleScale, int border, int drawText) {
  Img c = img_new(w, h);
  // Crop out right sidebar (118px) + top mission/achievement strip (36px) + bottom toast bar (46px) for pure art!
  img_blit_cover(&c, src, fx, fy, drawText ? 0.45f : 0.22f, 120, 36, 48);
  // Iconic crimson tactical band behind title
  if (drawText) {
    int barH = titleScale * 10 + 16;
    int by = (h > w) ? (h - barH - h / 8) : (h - barH - h / 12);
    for (int y = by; y < by + barH; y++) {
      if (y < 0 || y >= h) continue;
      for (int x = 0; x < w; x++) {
        uint8_t *p = &c.px[(y * w + x) * 3];
        p[0] = (uint8_t)(p[0] * 0.30f + 16);
        p[1] = (uint8_t)(p[1] * 0.26f + 14);
        p[2] = (uint8_t)(p[2] * 0.34f + 22);
      }
    }
    img_rect(&c, 0, by, w, maxf(2, border), 214, 52, 42);
    img_rect(&c, 0, by + barH - maxf(2, border), w, maxf(2, border), 245, 198, 72);
    img_draw_title(&c, "GRAIN & STEEL", by + barH / 2, titleScale, 255, 224, 118);
  }
  img_frame(&c, border, 214, 52, 42);
  img_save_ppm(&c, outPath);
  img_free(&c);
}

// Pure-code procedural 512x512 App Icon (Golden Wheat + Crimson Star Crest + V-Fin Mech Silhouette!)
static void make_app_icon(const char *outPath) {
  int S = 512;
  Img im = img_new(S, S);
  for (int y = 0; y < S; y++) {
    float ty = y / (float)S;
    for (int x = 0; x < S; x++) {
      uint8_t r, g, b;
      if (ty < 0.58f) { r = 20; g = 34; b = 56; }
      else { r = (uint8_t)(198 - (ty - 0.58f) * 90); g = (uint8_t)(152 - (ty - 0.58f) * 90); b = 46; }
      // Diagonal wheat wave stripes
      if (ty >= 0.58f && ((x + (int)(sinf(y * 0.08f) * 18.0f)) % 24) < 8) {
        r = (uint8_t)minf(255, r + 32); g = (uint8_t)minf(255, g + 26);
      }
      uint8_t *p = &im.px[(y * S + x) * 3];
      p[0] = r; p[1] = g; p[2] = b;
    }
  }
  // Crimson armor octagon backing
  img_rect(&im, 64, 64, 384, 384, 16, 22, 32);
  img_rect(&im, 76, 76, 360, 360, 178, 36, 34);
  img_rect(&im, 96, 96, 320, 320, 22, 32, 48);
  // Crisp white-blue voxel Gundam/Mech helmet + glowing cyan visor + golden V-fin!
  img_rect(&im, 176, 156, 160, 156, 232, 238, 246);
  img_rect(&im, 192, 132, 128, 32, 232, 238, 246);
  img_rect(&im, 196, 220, 120, 36, 56, 236, 255); // glowing visor
  img_rect(&im, 236, 180, 40, 40, 220, 42, 42);   // crest gem
  // Iconic stepped pixel Golden V-Fin!
  for (int i = 0; i < 12; i++) {
    img_rect(&im, 244 - i * 12, 200 - i * 9, 20, 18, 252, 210, 62);
    img_rect(&im, 248 + i * 12, 200 - i * 9, 20, 18, 252, 210, 62);
  }
  // Shoulder armor blocks & golden horizon bar
  img_rect(&im, 112, 328, 288, 60, 46, 96, 178);
  img_rect(&im, 112, 384, 288, 20, 252, 204, 68);
  img_frame(&im, 16, 252, 204, 68);
  img_save_ppm(&im, outPath);
  img_free(&im);
}

int main(void) {
  Img titleBg = img_load_ppm("captures/v61_missile_cancel_shield.ppm");
  Img jetBg   = img_load_ppm("captures/v61_supersonic_framed.ppm");
  Img stormBg = img_load_ppm("captures/v61_night_colorblind_en.ppm");
  if (!titleBg.px) titleBg = img_load_ppm("captures/v6_title_ra2_gundam.ppm");
  if (!jetBg.px)   jetBg   = titleBg;
  if (!stormBg.px) stormBg = titleBg;

  make_capsule(&titleBg, "steam/header_capsule_920x430.ppm",  920, 430, 0.36f, 0.42f, 8, 5, 1);
  make_capsule(&titleBg, "steam/main_capsule_1232x706.ppm",  1232, 706, 0.38f, 0.44f, 11, 6, 1);
  make_capsule(&jetBg,   "steam/small_capsule_462x174.ppm",   462, 174, 0.42f, 0.46f, 4, 3, 1);
  make_capsule(&stormBg, "steam/vertical_capsule_748x896.ppm",748, 896, 0.38f, 0.42f, 7, 5, 1);
  make_capsule(&titleBg, "steam/library_capsule_600x900.ppm", 600, 900, 0.36f, 0.44f, 6, 5, 1);
  make_capsule(&jetBg,   "steam/library_hero_3840x1240.ppm", 3840, 1240, 0.35f, 0.45f, 0, 0, 0);
  // Logo banner (rendered cleanly on dark matte ready for Store transparent overlay / composite)
  Img logo = img_new(1280, 720);
  img_draw_title(&logo, "GRAIN & STEEL", 360, 14, 255, 224, 112);
  img_save_ppm(&logo, "steam/library_logo_1280x720.ppm");
  img_free(&logo);
  make_app_icon("steam/app_icon_512.ppm");

  img_free(&titleBg); img_free(&jetBg); img_free(&stormBg);
  printf("Generated all pure-code Steam storefront capsules & app icon in steam/!\n");
  return 0;
}
