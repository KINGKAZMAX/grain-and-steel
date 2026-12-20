// 100% code-generated 5x7 crisp pixel bitmap font and HUD drawing primitives on out8[H][W][3].
// Zero external font files.
#ifndef ENGINE_FONT_H
#define ENGINE_FONT_H

#include "post.h"
#include "font_zh.h"
#include <stdarg.h>

static inline void ui_px(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
  if ((unsigned)x >= W || (unsigned)y >= H) return;
  out8[y][x][0] = r; out8[y][x][1] = g; out8[y][x][2] = b;
}

static inline void ui_px_alpha(int x, int y, uint8_t r, uint8_t g, uint8_t b, int a255) {
  if ((unsigned)x >= W || (unsigned)y >= H) return;
  int ia = 255 - a255;
  out8[y][x][0] = (uint8_t)((out8[y][x][0] * ia + r * a255) >> 8);
  out8[y][x][1] = (uint8_t)((out8[y][x][1] * ia + g * a255) >> 8);
  out8[y][x][2] = (uint8_t)((out8[y][x][2] * ia + b * a255) >> 8);
}

static inline void ui_rect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
  int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
  int x1 = x + w > W ? W : x + w, y1 = y + h > H ? H : y + h;
  for (int j = y0; j < y1; j++)
    for (int i = x0; i < x1; i++) {
      out8[j][i][0] = r; out8[j][i][1] = g; out8[j][i][2] = b;
    }
}

static inline void ui_rect_alpha(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b, int a255) {
  int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
  int x1 = x + w > W ? W : x + w, y1 = y + h > H ? H : y + h;
  int ia = 255 - a255;
  for (int j = y0; j < y1; j++)
    for (int i = x0; i < x1; i++) {
      out8[j][i][0] = (uint8_t)((out8[j][i][0] * ia + r * a255) >> 8);
      out8[j][i][1] = (uint8_t)((out8[j][i][1] * ia + g * a255) >> 8);
      out8[j][i][2] = (uint8_t)((out8[j][i][2] * ia + b * a255) >> 8);
    }
}

static inline void ui_frame(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
  ui_rect(x, y, w, 1, r, g, b);
  ui_rect(x, y + h - 1, w, 1, r, g, b);
  ui_rect(x, y, 1, h, r, g, b);
  ui_rect(x + w - 1, y, 1, h, r, g, b);
}

static inline void ui_line(int x0, int y0, int x1, int y1, uint8_t r, uint8_t g, uint8_t b) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  for (;;) {
    ui_px(x0, y0, r, g, b);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

// Compact 5x7 uppercase + digit + symbol pixel font (each glyph is 7 rows of 5 bits, MSB on left)
static const uint8_t *font5x7_glyph(char ch) {
  if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 'A');
  static const uint8_t g_space[7] = {0,0,0,0,0,0,0};
  static const uint8_t g_bang[7]  = {0x04,0x04,0x04,0x04,0x04,0x00,0x04};
  static const uint8_t g_pct[7]   = {0x19,0x19,0x02,0x04,0x08,0x13,0x13};
  static const uint8_t g_lpar[7]  = {0x02,0x04,0x08,0x08,0x08,0x04,0x02};
  static const uint8_t g_rpar[7]  = {0x08,0x04,0x02,0x02,0x02,0x04,0x08};
  static const uint8_t g_plus[7]  = {0x00,0x04,0x04,0x1F,0x04,0x04,0x00};
  static const uint8_t g_comma[7] = {0x00,0x00,0x00,0x00,0x06,0x04,0x08};
  static const uint8_t g_minus[7] = {0x00,0x00,0x00,0x1F,0x00,0x00,0x00};
  static const uint8_t g_dot[7]   = {0x00,0x00,0x00,0x00,0x00,0x06,0x06};
  static const uint8_t g_slash[7] = {0x01,0x02,0x02,0x04,0x08,0x08,0x10};
  static const uint8_t g_colon[7] = {0x00,0x06,0x06,0x00,0x06,0x06,0x00};
  static const uint8_t g_lbr[7]   = {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E};
  static const uint8_t g_rbr[7]   = {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E};
  static const uint8_t g_gt[7]    = {0x10,0x08,0x04,0x02,0x04,0x08,0x10};
  static const uint8_t g_lt[7]    = {0x02,0x04,0x08,0x10,0x08,0x04,0x02};
  static const uint8_t g_eq[7]    = {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00};
  static const uint8_t g_pipe[7]  = {0x04,0x04,0x04,0x04,0x04,0x04,0x04};
  static const uint8_t g_star[7]  = {0x04,0x15,0x0E,0x1F,0x0E,0x15,0x04};
  static const uint8_t g_amp[7]   = {0x0C,0x12,0x14,0x08,0x15,0x12,0x0D};
  static const uint8_t g_dollar[7]= {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04};
  static const uint8_t g_digits[10][7] = {
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, // 0
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, // 1
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, // 2
    {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E}, // 3
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, // 4
    {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, // 5
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, // 6
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, // 7
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, // 8
    {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}  // 9
  };
  static const uint8_t g_alpha[26][7] = {
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, // A
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, // B
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, // C
    {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, // D
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, // E
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, // F
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, // G
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, // H
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, // I
    {0x07,0x02,0x02,0x02,0x12,0x12,0x0C}, // J
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, // K
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, // L
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, // M
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, // N
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, // O
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, // P
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, // Q
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, // R
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, // S
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, // T
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, // U
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, // V
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, // W
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, // X
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, // Y
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}  // Z
  };
  if (ch >= '0' && ch <= '9') return g_digits[ch - '0'];
  if (ch >= 'A' && ch <= 'Z') return g_alpha[ch - 'A'];
  switch (ch) {
    case '!': return g_bang; case '%': return g_pct; case '(': return g_lpar;
    case ')': return g_rpar; case '+': return g_plus; case ',': return g_comma;
    case '-': return g_minus; case '.': return g_dot; case '/': return g_slash;
    case ':': return g_colon; case '[': return g_lbr; case ']': return g_rbr;
    case '>': return g_gt; case '<': return g_lt; case '=': return g_eq;
    case '|': return g_pipe; case '*': return g_star; case '&': return g_amp; case '$': return g_dollar;
    default: return g_space;
  }
}

static inline uint32_t ui_next_utf8(const char **ps) {
  const unsigned char *s = (const unsigned char *)(*ps);
  if (!*s) return 0;
  uint32_t cp = 0;
  if (s[0] < 0x80) { cp = s[0]; *ps += 1; }
  else if ((s[0] & 0xE0) == 0xC0 && s[1]) { cp = ((s[0] & 0x1F) << 6) | (s[1] & 0x3F); *ps += 2; }
  else if ((s[0] & 0xF0) == 0xE0 && s[1] && s[2]) { cp = ((s[0] & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F); *ps += 3; }
  else if ((s[0] & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) { cp = ((s[0] & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F); *ps += 4; }
  else { *ps += 1; return 0; }
  return cp;
}

static int ui_text_width(const char *s, int scale) {
  int w = 0, maxW = 0;
  const char *p = s;
  while (*p) {
    uint32_t cp = ui_next_utf8(&p);
    if (cp == '\n') { if (w > maxW) maxW = w; w = 0; continue; }
    if (cp >= 0x80) w += ZH_GLYPH_W * scale;
    else w += 6 * scale;
  }
  return w > maxW ? w : maxW;
}

static void ui_text_scale(int x, int y, int scale, uint8_t r, uint8_t g, uint8_t b, int shadow, const char *s) {
  int cx = x;
  const char *p = s;
  // Detect whether string contains CJK so ASCII glyphs align smoothly on baseline inside a 12px line!
  int hasZh = 0;
  for (const unsigned char *q = (const unsigned char *)s; *q; q++) if (*q >= 0x80) { hasZh = 1; break; }
  int asciiYOff = hasZh ? (2 * scale) : 0;

  while (*p) {
    uint32_t cp = ui_next_utf8(&p);
    if (cp == '\n') { cx = x; y += (hasZh ? (ZH_GLYPH_H + 2) : 9) * scale; continue; }
    if (cp >= 0x80) {
      const ZhGlyph *zg = font_zh_find(cp);
      if (zg) {
        if (shadow) {
          for (int row = 0; row < ZH_GLYPH_H; row++) {
            uint16_t bits = zg->rows[row];
            for (int col = 0; col < ZH_GLYPH_W; col++) {
              if (bits & (1u << ((ZH_GLYPH_W - 1) - col))) {
                ui_rect(cx + col * scale + scale, y + row * scale + scale, scale, scale, 8, 10, 14);
              }
            }
          }
        }
        for (int row = 0; row < ZH_GLYPH_H; row++) {
          uint16_t bits = zg->rows[row];
          for (int col = 0; col < ZH_GLYPH_W; col++) {
            if (bits & (1u << ((ZH_GLYPH_W - 1) - col))) {
              ui_rect(cx + col * scale, y + row * scale, scale, scale, r, g, b);
            }
          }
        }
      }
      cx += ZH_GLYPH_W * scale;
    } else {
      const uint8_t *gl = font5x7_glyph((char)cp);
      if (shadow) {
        for (int row = 0; row < 7; row++) {
          uint8_t bits = gl[row];
          for (int col = 0; col < 5; col++) {
            if (bits & (16 >> col)) {
              ui_rect(cx + col * scale + scale, y + asciiYOff + row * scale + scale, scale, scale, 8, 10, 14);
            }
          }
        }
      }
      for (int row = 0; row < 7; row++) {
        uint8_t bits = gl[row];
        for (int col = 0; col < 5; col++) {
          if (bits & (16 >> col)) {
            ui_rect(cx + col * scale, y + asciiYOff + row * scale, scale, scale, r, g, b);
          }
        }
      }
      cx += 6 * scale;
    }
  }
}

static void ui_printf(int x, int y, uint8_t r, uint8_t g, uint8_t b, const char *fmt, ...) {
  char buf[256];
  va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
  ui_text_scale(x, y, 1, r, g, b, 1, buf);
}

static void ui_printf_scale(int x, int y, int scale, uint8_t r, uint8_t g, uint8_t b, const char *fmt, ...) {
  char buf[256];
  va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
  ui_text_scale(x, y, scale, r, g, b, 1, buf);
}

static void ui_printf_center(int cx, int y, int scale, uint8_t r, uint8_t g, uint8_t b, const char *fmt, ...) {
  char buf[256];
  va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
  int w = ui_text_width(buf, scale);
  ui_text_scale(cx - w / 2, y, scale, r, g, b, 1, buf);
}

static void ui_bar(int x, int y, int w, int h, float frac, uint8_t r, uint8_t g, uint8_t b) {
  frac = clampf(frac, 0.0f, 1.0f);
  ui_rect_alpha(x, y, w, h, 8, 10, 16, 200);
  int fw = (int)((w - 2) * frac + 0.5f);
  if (fw > 0) {
    ui_rect(x + 1, y + 1, fw, h - 2, r, g, b);
    // crisp top highlight line
    ui_rect(x + 1, y + 1, fw, 1, (uint8_t)minf(255, r + 50), (uint8_t)minf(255, g + 50), (uint8_t)minf(255, b + 50));
  }
  ui_frame(x, y, w, h, 70, 82, 98);
}

#endif // ENGINE_FONT_H
