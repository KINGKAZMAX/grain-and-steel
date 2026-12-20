// Build-time Traditional Chinese 12x12 pixel bitmap font baker using macOS CoreText/CoreGraphics.
// Scans src/game/i18n.h for every unique non-ASCII UTF-8 Traditional Chinese codepoint and bakes
// razor-sharp monochrome 12x12 pixel bitmaps directly into a pure C header src/engine/font_zh.h!
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static int cmp_u32(const void *a, const void *b) {
  uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
  return (x > y) - (x < y);
}

static uint32_t next_utf8(const unsigned char **p) {
  const unsigned char *s = *p;
  if (!*s) return 0;
  uint32_t cp = 0;
  if (s[0] < 0x80) { cp = s[0]; *p += 1; }
  else if ((s[0] & 0xE0) == 0xC0 && s[1]) { cp = ((s[0] & 0x1F) << 6) | (s[1] & 0x3F); *p += 2; }
  else if ((s[0] & 0xF0) == 0xE0 && s[1] && s[2]) { cp = ((s[0] & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F); *p += 3; }
  else if ((s[0] & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) { cp = ((s[0] & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F); *p += 4; }
  else { *p += 1; return 0; }
  return cp;
}

int main(int argc, char **argv) {
  const char *inPath = argc > 1 ? argv[1] : "src/game/i18n.h";
  const char *outPath = argc > 2 ? argv[2] : "src/engine/font_zh.h";

  FILE *fi = fopen(inPath, "rb");
  if (!fi) { fprintf(stderr, "Cannot open %s\n", inPath); return 1; }
  fseek(fi, 0, SEEK_END); long sz = ftell(fi); fseek(fi, 0, SEEK_SET);
  unsigned char *buf = (unsigned char *)calloc((size_t)sz + 1, 1);
  fread(buf, 1, (size_t)sz, fi); fclose(fi);

  uint32_t cps[4096]; int ncp = 0;
  const unsigned char *p = buf;
  while (*p) {
    uint32_t cp = next_utf8(&p);
    if (cp >= 0x80) {
      int dup = 0;
      for (int i = 0; i < ncp; i++) if (cps[i] == cp) { dup = 1; break; }
      if (!dup && ncp < 4096) cps[ncp++] = cp;
    }
  }
  free(buf);
  qsort(cps, (size_t)ncp, sizeof(uint32_t), cmp_u32);
  fprintf(stderr, "Found %d unique Traditional Chinese / CJK glyphs in %s\n", ncp, inPath);

  // Pick crisp macOS Traditional Chinese font: 11.4pt PingFangTC-Regular inside 12x12 cell (10px ink height, 100% intact razor-thin strokes!)
  CTFontRef font = CTFontCreateWithName(CFSTR("PingFangTC-Regular"), 11.4, NULL);
  if (!font) font = CTFontCreateWithName(CFSTR("STHeitiTC-Light"), 11.4, NULL);
  if (!font) { fprintf(stderr, "Failed to load macOS TC font!\n"); return 1; }

  enum { GW = 12, GH = 12 };
  uint8_t pix[GH][GW];
  CGColorSpaceRef cs = CGColorSpaceCreateDeviceGray();
  CGContextRef ctx = CGBitmapContextCreate(pix, GW, GH, 8, GW, cs, kCGImageAlphaNone);
  CGContextSetAllowsAntialiasing(ctx, true);
  CGContextSetShouldAntialias(ctx, true);
  CGContextSetShouldSmoothFonts(ctx, false);

  FILE *fo = fopen(outPath, "wb");
  fprintf(fo, "// Auto-generated 100%% pure-code 12x12 crisp compact Traditional Chinese pixel bitmap font (%d glyphs).\n", ncp);
  fprintf(fo, "// Zero runtime external font files required!\n");
  fprintf(fo, "#ifndef ENGINE_FONT_ZH_H\n#define ENGINE_FONT_ZH_H\n#include <stdint.h>\n\n");
  fprintf(fo, "#define ZH_GLYPH_W 12\n#define ZH_GLYPH_H 12\n#define ZH_GLYPH_COUNT %d\n\n", ncp);
  fprintf(fo, "typedef struct { uint32_t cp; uint16_t rows[12]; } ZhGlyph;\n\n");
  fprintf(fo, "static const ZhGlyph ZH_GLYPHS[ZH_GLYPH_COUNT] = {\n");

  for (int i = 0; i < ncp; i++) {
    uint32_t cp = cps[i];
    UniChar uc = (UniChar)cp;
    CGGlyph gl = 0;
    CTFontGetGlyphsForCharacters(font, &uc, &gl, 1);

    memset(pix, 0, sizeof pix);
    CGContextSetGrayFillColor(ctx, 1.0, 1.0);
    // Center glyph inside 12x12 cell with slight 0.5px crisp alignment so thin strokes never split & vanish
    CGRect bbox;
    CTFontGetBoundingRectsForGlyphs(font, kCTFontOrientationDefault, &gl, &bbox, 1);
    CGPoint pos;
    pos.x = floor((GW - bbox.size.width) * 0.5 - bbox.origin.x + 0.5);
    pos.y = floor((GH - bbox.size.height) * 0.5 - bbox.origin.y + 0.5);
    if (bbox.size.width < 1.0) { pos.x = 1.0; pos.y = 2.0; }
    CTFontDrawGlyphs(font, &gl, &pos, 1, ctx);

    fprintf(fo, "  {0x%04X, {", cp);
    for (int r = 0; r < GH; r++) {
      uint16_t bits = 0;
      for (int c = 0; c < GW; c++) {
        if (pix[r][c] >= 96) bits |= (uint16_t)(1u << ((GW - 1) - c));
      }
      fprintf(fo, "0x%03X%s", bits, r < GH - 1 ? "," : "");
    }
    fprintf(fo, "}}%s\n", i < ncp - 1 ? "," : "");
  }

  fprintf(fo, "};\n\n");
  fprintf(fo, "static inline const ZhGlyph *font_zh_find(uint32_t cp) {\n");
  fprintf(fo, "  int lo = 0, hi = ZH_GLYPH_COUNT - 1;\n");
  fprintf(fo, "  while (lo <= hi) {\n");
  fprintf(fo, "    int mid = (lo + hi) >> 1;\n");
  fprintf(fo, "    if (ZH_GLYPHS[mid].cp == cp) return &ZH_GLYPHS[mid];\n");
  fprintf(fo, "    if (ZH_GLYPHS[mid].cp < cp) lo = mid + 1; else hi = mid - 1;\n");
  fprintf(fo, "  }\n");
  fprintf(fo, "  return NULL;\n");
  fprintf(fo, "}\n\n#endif // ENGINE_FONT_ZH_H\n");
  fclose(fo);

  CGContextRelease(ctx);
  CGColorSpaceRelease(cs);
  CFRelease(font);
  fprintf(stderr, "Wrote pure-code C pixel font header: %s\n", outPath);
  return 0;
}
