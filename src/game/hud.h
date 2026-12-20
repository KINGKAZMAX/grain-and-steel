// 100% Pure-Code Classic Command & Conquer: Red Alert Inspired Tactical HUD:
// - Right-Side Beveled Metallic Command Sidebar (Radar w/ Scanline, Vertical Power Bar, Amber $ Credits LCD,
//   2x4 Clickable Pure-Code Pixel Command Icons w/ Cooldown Sweep, Selected Unit Card + National Flag)
// - Wide Unobstructed Left Panoramic Battlefield with Classic Green Selection Brackets & On-Unit Segmented HP Pips!
// - Full Bilingual Traditional Chinese (Default) / English Live Switching!
#ifndef GAME_HUD_H
#define GAME_HUD_H

#include "../engine/font.h"
#include "game.h"

static StrId chassis_desc_id(ChassisType ch) {
  int i = (int)ch;
  if (i >= 6 && i < PLAYABLE_CHASSIS_COUNT) return (StrId)(STR_MECH_6_DESC + (i - 6) * 3);
  if (i < 0 || i >= 6) i = 0;
  return (StrId)(STR_MECH_0_DESC + i * 3);
}
static const char *chassis_name_full(ChassisType ch) {
  int i = (int)ch;
  if (i >= 6 && i < PLAYABLE_CHASSIS_COUNT) return T((StrId)(STR_MECH_6 + (i - 6) * 3));
  if (i < 0 || i >= 6) i = 0;
  return T((StrId)(STR_MECH_0 + i * 3));
}
static const char *chassis_name_short(ChassisType ch) {
  int i = (int)ch;
  if (i >= 6 && i < PLAYABLE_CHASSIS_COUNT) return T((StrId)(STR_MECH_6_SHORT + (i - 6) * 3));
  if (i < 0 || i >= 6) i = 0;
  return T((StrId)(STR_MECH_0_SHORT + i * 3));
}
static const char *tod_label(TimeOfDay tod) {
  return tod == TOD_DAY ? T(STR_TOD_DAY) : (tod == TOD_DUSK ? T(STR_TOD_DUSK) : T(STR_TOD_NIGHT));
}
static const char *weather_label(WeatherType w) {
  return T((StrId)(STR_WTH_CLEAR + ((int)w % WTH_COUNT)));
}
static const char *form_label(void) {
  if (!g_pl.altMode) return T(STR_FORM_MECH);
  int i = (int)g_pl.ch;
  if (i >= 0 && i < 6) return T((StrId)(STR_FORM_FIGHTER_0 + i));
  if (i >= 6 && i < PLAYABLE_CHASSIS_COUNT) return T((StrId)(STR_FORM_FIGHTER_6 + (i - 6)));
  return T(STR_FORM_JET);
}
static const char *mission_label(int m) {
  if (m == 6) return T(STR_OP7_TITLE);
  if (m < 0 || m > 5) m = 0;
  return T((StrId)(STR_OP1_TITLE + m));
}

// 100% pure-code 12x8 pixel National & Orbital Mobile Suit Flag Emblems
static void hud_draw_flag(int x, int y, int nationIdx) {
  ui_frame(x - 1, y - 1, 14, 10, 175, 190, 205);
  if (nationIdx == 0) {
    ui_rect(x, y, 12, 8, 36, 62, 108); ui_rect(x, y + 5, 12, 3, 232, 180, 48); ui_rect(x + 2, y + 1, 3, 3, 224, 56, 36);
  } else if (nationIdx == 1) {
    ui_rect(x, y, 12, 8, 56, 72, 60); ui_rect(x + 3, y, 2, 8, 238, 182, 36); ui_rect(x, y + 3, 12, 2, 238, 182, 36);
  } else if (nationIdx == 2) {
    ui_rect(x, y, 12, 8, 22, 28, 46); ui_rect(x, y + 5, 12, 2, 76, 238, 255); ui_rect(x + 4, y + 1, 4, 4, 218, 42, 62);
  } else if (nationIdx == 3) {
    ui_rect(x, y, 12, 8, 218, 168, 86); ui_rect(x, y, 12, 2, 32, 84, 142); ui_rect(x, y + 6, 12, 2, 32, 84, 142); ui_rect(x + 4, y + 2, 4, 4, 255, 136, 40);
  } else if (nationIdx == 4) {
    ui_rect(x, y, 12, 8, 162, 38, 28); ui_rect(x, y + 5, 12, 3, 40, 44, 50); ui_rect(x + 4, y + 1, 4, 3, 226, 174, 56);
  } else if (nationIdx == 5) {
    ui_rect(x, y, 12, 8, 30, 58, 126); ui_rect(x + 5, y, 2, 8, 240, 236, 224); ui_rect(x, y + 3, 12, 2, 240, 236, 224); ui_rect(x + 5, y + 3, 2, 2, 76, 240, 164);
  } else if (nationIdx == 6) {
    ui_rect(x, y, 12, 8, 24, 58, 145); ui_rect(x + 1, y + 1, 10, 6, 242, 244, 250); ui_rect(x + 4, y + 2, 4, 4, 226, 44, 44); ui_rect(x + 5, y + 3, 2, 2, 252, 214, 52);
  } else if (nationIdx == 7) {
    ui_rect(x, y, 12, 8, 26, 34, 52); ui_line(x + 2, y + 6, x + 6, y + 1, 80, 242, 180); ui_line(x + 6, y + 1, x + 10, y + 6, 250, 210, 64);
  } else if (nationIdx == 8) {
    ui_rect(x, y, 12, 8, 20, 42, 86); ui_line(x + 1, y + 2, x + 5, y + 5, 246, 248, 255); ui_line(x + 10, y + 2, x + 6, y + 5, 246, 248, 255); ui_rect(x + 5, y + 4, 2, 2, 248, 198, 62);
  } else if (nationIdx == 9) {
    ui_rect(x, y, 12, 8, 238, 238, 242); ui_rect(x + 2, y + 1, 8, 1, 238, 36, 68); ui_rect(x + 5, y + 2, 2, 5, 238, 36, 68);
  } else if (nationIdx == 10) {
    ui_rect(x, y, 12, 8, 152, 24, 28); ui_rect(x + 4, y + 1, 4, 6, 22, 22, 26); ui_rect(x + 5, y + 3, 2, 2, 255, 198, 56);
  } else if (nationIdx == 12) {
    // Hong Kong crimson Bauhinia 5-petal star emblem!
    ui_rect(x, y, 12, 8, 206, 26, 38);
    ui_rect(x + 5, y + 2, 2, 4, 250, 250, 252); ui_rect(x + 4, y + 3, 4, 2, 250, 250, 252);
    ui_px(x + 5, y + 1, 252, 252, 255); ui_px(x + 6, y + 6, 252, 252, 255);
  } else {
    ui_rect(x, y, 12, 8, 18, 22, 32); ui_line(x + 2, y + 6, x + 5, y + 1, 250, 214, 72); ui_rect(x + 7, y + 2, 3, 4, 240, 242, 248);
  }
}

// Beveled Red Alert metallic steel panel helper
static void ui_bevel_box(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b, int pressed) {
  ui_rect(x, y, w, h, r, g, b);
  uint8_t hi = pressed ? 32 : 128, lo = pressed ? 115 : 22;
  ui_line(x, y, x + w - 1, y, hi, hi + 8, hi + 14);
  ui_line(x, y, x, y + h - 1, hi, hi + 8, hi + 14);
  ui_line(x, y + h - 1, x + w - 1, y + h - 1, lo, lo + 4, lo + 8);
  ui_line(x + w - 1, y, x + w - 1, y + h - 1, lo, lo + 4, lo + 8);
}

// Classic Red Alert segmented green/yellow/red pixel health pips!
static void ui_ra_pips(int x, int y, int w, int h, float frac) {
  frac = clampf(frac, 0.0f, 1.0f);
  ui_rect(x - 1, y - 1, w + 2, h + 2, 10, 12, 14);
  uint8_t cr = frac > 0.55f ? 52  : (frac > 0.25f ? 245 : 240);
  uint8_t cg = frac > 0.55f ? 235 : (frac > 0.25f ? 210 : 48);
  uint8_t cb = frac > 0.55f ? 82  : 38;
  int fill = (int)(frac * w + 0.5f);
  for (int i = 0; i < w; i++) {
    if (i < fill) {
      int seg = ((i % 3) == 2 && w >= 16);
      ui_rect(x + i, y, 1, h, seg ? cr / 2 : cr, seg ? cg / 2 : cg, seg ? cb / 2 : cb);
    } else {
      ui_rect(x + i, y, 1, h, 28, 32, 38);
    }
  }
}

static inline int hud_sidebar_width(void) {
  if (g_game.state != GS_PLAYING || g_game.hideHud || !g_game.showRadar) return 0;
  return (W < 560) ? 100 : 116;
}

static inline void hud_title_menu_metrics(int *ty, int *tboxH, int *by, int *rowH) {
  int compact = (W < 560);
  *ty = compact ? 8 : 14;
  *tboxH = compact ? 42 : 52;
  *by = *ty + *tboxH + (compact ? 6 : 8);
  *rowH = compact ? 17 : 19;
}

static inline void hud_radar_rect(int *rx, int *ry, int *rw, int *rh) {
  int compact = (W < 560);
  int sbW = compact ? 100 : 116;
  int sbX = W - sbW;
  int lcdH = compact ? 12 : 14;
  *rx = sbX + 11;
  *ry = 4 + lcdH + 3;
  *rw = sbW - 14;
  *rh = compact ? 52 : 66;
}

static inline void hud_tab_rect(int tabIdx, int *tx, int *ty, int *tw, int *th) {
  int compact = (W < 560);
  int rx, ry, rw, rh;
  hud_radar_rect(&rx, &ry, &rw, &rh);
  *ty = ry + rh + 2;
  *th = compact ? 14 : 16;
  int segW = rw / 4;
  *tx = rx + tabIdx * segW;
  *tw = (tabIdx == 3) ? (rw - 3 * segW) : segW;
}

// Classic Red Alert On-Unit Green Selection Brackets & Segmented Health Pips directly on the battlefield!
static void hud_draw_unit_pips(int viewW) {
  // 1) Player Mech green selection box + health bar
  if (g_pl.hp > 0.0f) {
    int sx, sy; float d;
    proj(g_pl.x, g_pl.y, g_pl.alt + 3.0f, &sx, &sy, &d);
    if (sx > 10 && sx < viewW - 10 && sy > 12 && sy < H - 10) {
      int bw = 10, bh = 12;
      uint8_t r = g_pl.altMode ? 90 : 72, g = 248, b = g_pl.altMode ? 255 : 112;
      // 4 crisp corner RTS selection brackets
      ui_line(sx - bw, sy - bh - 10, sx - bw + 3, sy - bh - 10, r, g, b);
      ui_line(sx - bw, sy - bh - 10, sx - bw, sy - bh - 7, r, g, b);
      ui_line(sx + bw - 3, sy - bh - 10, sx + bw, sy - bh - 10, r, g, b);
      ui_line(sx + bw, sy - bh - 10, sx + bw, sy - bh - 7, r, g, b);
      ui_line(sx - bw, sy + 3, sx - bw + 3, sy + 3, r, g, b);
      ui_line(sx - bw, sy, sx - bw, sy + 3, r, g, b);
      ui_line(sx + bw - 3, sy + 3, sx + bw, sy + 3, r, g, b);
      ui_line(sx + bw, sy, sx + bw, sy + 3, r, g, b);
      ui_ra_pips(sx - 9, sy - bh - 14, 18, 2, g_pl.hp / maxf(1.0f, g_pl.maxHp));
    }
  }
  // 2) Enemy Mechs health pips
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    int sx, sy; float d;
    proj(emechs[i].x, emechs[i].y, emechs[i].alt + (emechs[i].isBoss ? 44.0f : 26.0f), &sx, &sy, &d);
    if (sx > 14 && sx < viewW - 14 && sy > 12 && sy < H - 8) {
      int pw = emechs[i].isBoss ? 26 : 15;
      ui_ra_pips(sx - pw / 2, sy - 3, pw, 2, emechs[i].hp / maxf(1.0f, emechs[i].maxHp));
    }
  }
  // 3) Vehicles, Kirovs, AirUnits, Destroyers health pips
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) {
    int sx, sy; float d;
    proj(vehicles[i].x, vehicles[i].y, 16.0f, &sx, &sy, &d);
    if (sx > 12 && sx < viewW - 12 && sy > 12 && sy < H - 8) {
      ui_ra_pips(sx - 7, sy - 3, 14, 2, vehicles[i].hp / maxf(1.0f, vehicles[i].maxHp));
    }
  }
  for (int i = 0; i < MAX_KIROV; i++) if (kirovs[i].alive) {
    int sx, sy; float d;
    proj(kirovs[i].x, kirovs[i].y, kirovs[i].z + 24.0f, &sx, &sy, &d);
    if (sx > 16 && sx < viewW - 16 && sy > 12 && sy < H - 8) {
      ui_ra_pips(sx - 12, sy - 3, 24, 2, kirovs[i].hp / maxf(1.0f, kirovs[i].maxHp));
    }
  }
  for (int i = 0; i < MAX_AIR; i++) if (airUnits[i].alive) {
    int sx, sy; float d;
    proj(airUnits[i].x, airUnits[i].y, airUnits[i].z + 14.0f, &sx, &sy, &d);
    if (sx > 12 && sx < viewW - 12 && sy > 12 && sy < H - 8) {
      ui_ra_pips(sx - 6, sy - 3, 12, 2, airUnits[i].hp / maxf(1.0f, airUnits[i].maxHp));
    }
  }
  for (int i = 0; i < MAX_SHIP; i++) if (ships[i].alive) {
    int sx, sy; float d;
    proj(ships[i].x, ships[i].y, 26.0f, &sx, &sy, &d);
    if (sx > 16 && sx < viewW - 16 && sy > 12 && sy < H - 8) {
      ui_ra_pips(sx - 11, sy - 3, 22, 2, ships[i].hp / maxf(1.0f, ships[i].maxHp));
    }
  }
  // 4) Objective Radar Towers & Enemy Tesla/Prism pulsing target pips
  for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && !bldgs[i].allied && (bldgs[i].isObjective || bldgs[i].style == BSTYLE_TESLA || bldgs[i].style == BSTYLE_PRISM) && bldgs[i].state < BSTATE_COLLAPSING) {
    int sx, sy; float d;
    proj(bldgs[i].x, bldgs[i].y, bldgs[i].h + 6.0f, &sx, &sy, &d);
    if (sx > 16 && sx < viewW - 16 && sy > 12 && sy < H - 8) {
      ui_ra_pips(sx - 10, sy - 3, 20, 2, bldgs[i].hp / maxf(1.0f, bldgs[i].maxHp));
    }
  }
}

// Pure-code miniature pixel icons for all 4 Red Alert Sidebar Tabs!
static void hud_draw_tab_icon(int tab, int idx, int cx, int cy) {
  if (tab == 0) {
    if (idx == 0) { ui_line(cx, cy - 4, cx, cy + 4, 80, 232, 255); ui_line(cx - 3, cy - 1, cx + 3, cy - 1, 210, 245, 255); ui_rect(cx - 2, cy - 5, 4, 2, 255, 255, 255); }
    else if (idx == 1) { ui_line(cx - 2, cy + 3, cx, cy - 4, 245, 240, 200); ui_line(cx + 2, cy + 3, cx, cy - 4, 245, 240, 200); ui_rect(cx - 1, cy - 5, 3, 3, 255, 238, 120); }
    else if (idx == 2) { ui_line(cx - 3, cy + 3, cx + 3, cy - 3, 100, 248, 140); ui_line(cx - 1, cy + 3, cx + 4, cy - 2, 255, 92, 60); ui_rect(cx - 4, cy + 1, 8, 3, 160, 175, 190); }
    else if (idx == 3) { ui_rect(cx - 4, cy - 2, 8, 5, 195, 145, 42); ui_rect(cx - 2, cy - 4, 4, 3, 255, 224, 72); }
    else if (idx == 4) { ui_rect(cx - 5, cy - 2, 10, 5, 130, 142, 152); ui_rect(cx - 2, cy, 4, 3, 255, 198, 92); }
    else if (idx == 5) { ui_rect(cx - 5, cy - 2, 10, 5, 118, 126, 138); ui_line(cx - 5, cy - 2, cx + 5, cy - 2, 248, 198, 52); }
    else if (idx == 6) { ui_frame(cx - 4, cy - 3, 9, 7, 235, 196, 64); ui_line(cx - 2, cy - 1, cx - 2, cy + 2, 255, 224, 80); ui_line(cx + 2, cy - 1, cx + 2, cy + 2, 255, 224, 80); ui_line(cx - 2, cy, cx + 2, cy, 255, 224, 80); }
    else { ui_rect(cx - 1, cy - 4, 3, 8, 72, 248, 132); ui_rect(cx - 4, cy - 1, 8, 3, 72, 248, 132); }
    return;
  }
  if (tab == 1) {
    if (idx == 0) { ui_rect(cx - 5, cy - 1, 10, 4, 175, 52, 46); ui_rect(cx - 3, cy - 3, 6, 3, 215, 68, 58); ui_line(cx + 2, cy - 3, cx + 6, cy - 3, 255, 224, 140); ui_line(cx + 2, cy - 1, cx + 6, cy - 1, 255, 224, 140); }
    else if (idx == 1) { ui_rect(cx - 5, cy - 1, 10, 4, 52, 118, 215); ui_rect(cx - 2, cy - 4, 4, 3, 255, 246, 150); }
    else if (idx == 2) { ui_rect(cx - 5, cy, 10, 3, 128, 142, 110); ui_line(cx - 2, cy, cx + 4, cy - 4, 245, 200, 72); ui_line(cx - 1, cy + 1, cx + 5, cy - 3, 255, 95, 50); }
    else if (idx == 3) { ui_line(cx - 5, cy - 3, cx + 5, cy - 3, 210, 230, 245); ui_rect(cx - 3, cy - 1, 7, 3, 112, 132, 108); ui_line(cx - 5, cy, cx - 2, cy, 160, 175, 160); }
    else if (idx == 4) { ui_rect(cx - 5, cy - 3, 10, 5, 185, 42, 38); ui_rect(cx - 3, cy - 2, 6, 3, 242, 198, 58); ui_rect(cx - 2, cy + 2, 4, 2, 120, 125, 135); }
    else if (idx == 5) { ui_rect(cx - 5, cy - 1, 10, 4, 228, 176, 48); ui_rect(cx - 4, cy - 3, 4, 2, 255, 228, 100); }
    else if (idx == 6) { ui_rect(cx - 4, cy - 2, 2, 5, 115, 225, 145); ui_rect(cx, cy - 3, 2, 6, 155, 245, 175); ui_rect(cx + 3, cy - 1, 2, 4, 115, 225, 145); }
    else { ui_line(cx - 5, cy, cx + 5, cy, 90, 245, 185); ui_rect(cx - 1, cy - 2, 3, 4, 185, 255, 220); }
    return;
  }
  if (tab == 2) {
    if (idx == 0) { ui_line(cx + 2, cy - 3, cx - 2, cy, 135, 232, 255); ui_line(cx - 2, cy, cx + 2, cy + 3, 135, 232, 255); }
    else if (idx == 1) { ui_line(cx - 2, cy - 3, cx + 2, cy, 135, 232, 255); ui_line(cx + 2, cy, cx - 2, cy + 3, 135, 232, 255); }
    else {
      int mIdx = idx + 4;
      uint8_t cr = (mIdx == 10) ? 235 : (mIdx == 9 ? 255 : (mIdx == 11 ? 252 : 110));
      uint8_t cg = (mIdx == 10) ? 62  : (mIdx == 9 ? 72  : (mIdx == 11 ? 214 : 215));
      uint8_t cb = (mIdx == 10) ? 62  : (mIdx == 9 ? 110 : (mIdx == 11 ? 68  : 255));
      ui_line(cx - 4, cy - 3, cx, cy, 252, 214, 72);
      ui_line(cx + 4, cy - 3, cx, cy, 252, 214, 72);
      ui_rect(cx - 2, cy - 1, 5, 4, cr, cg, cb);
    }
    return;
  }
  if (idx == 0) {
    ui_line(cx, cy - 4, cx, cy + 4, 110, 242, 255); ui_line(cx - 5, cy + 1, cx + 5, cy + 1, 110, 242, 255); ui_line(cx - 3, cy - 1, cx + 3, cy - 1, 255, 224, 120);
  } else if (idx == 1) {
    ui_frame(cx - 4, cy - 3, 9, 7, 100, 248, 165); ui_line(cx, cy - 2, cx, cy + 2, 180, 255, 215); ui_line(cx - 2, cy, cx + 2, cy, 180, 255, 215);
  } else if (idx == 2) {
    if (curWeather == WTH_CLEAR) ui_rect(cx - 2, cy - 2, 5, 5, 255, 215, 72);
    else if (curWeather == WTH_RAIN) { ui_rect(cx - 4, cy - 3, 8, 3, 155, 185, 210); ui_line(cx - 2, cy + 1, cx - 3, cy + 3, 115, 215, 255); ui_line(cx + 2, cy + 1, cx + 1, cy + 3, 115, 215, 255); }
    else if (curWeather == WTH_SNOW) { ui_line(cx - 3, cy, cx + 3, cy, 225, 242, 255); ui_line(cx, cy - 3, cx, cy + 3, 225, 242, 255); }
    else { ui_line(cx + 1, cy - 4, cx - 2, cy, 255, 238, 105); ui_line(cx - 2, cy, cx + 2, cy, 255, 238, 105); ui_line(cx + 2, cy, cx - 1, cy + 4, 255, 238, 105); }
  } else if (idx == 3) {
    uint8_t cr = curTod == TOD_DAY ? 255 : (curTod == TOD_DUSK ? 255 : 135);
    uint8_t cg = curTod == TOD_DAY ? 225 : (curTod == TOD_DUSK ? 132 : 185);
    uint8_t cb = curTod == TOD_DAY ? 95  : (curTod == TOD_DUSK ? 68  : 255);
    ui_rect(cx - 3, cy - 3, 6, 6, cr, cg, cb);
    if (curTod == TOD_NIGHT) ui_rect(cx - 1, cy - 3, 4, 4, 28, 34, 42);
  } else if (idx == 4) {
    ui_rect(cx - 3, cy - 3, 6, 4, 125, 228, 255); ui_rect(cx - 4, cy + 1, 3, 3, 195, 215, 230); ui_rect(cx + 1, cy + 1, 3, 3, 195, 215, 230);
  } else if (idx == 5) {
    ui_frame(cx - 4, cy - 3, 8, 7, 130, 215, 145); ui_line(cx - 3, cy, cx + 3, cy, 110, 195, 235); ui_line(cx, cy - 2, cx, cy + 2, 110, 195, 235);
  } else if (idx == 6) {
    ui_line(cx - 4, cy + 3, cx + 3, cy - 3, 255, 196, 68); ui_px(cx + 3, cy - 3, 255, 80, 50); ui_line(cx - 1, cy + 3, cx + 4, cy - 1, 255, 145, 50);
  } else {
    ui_frame(cx - 5, cy - 2, 10, 5, 255, 210, 90); ui_rect(cx - 1, cy - 1, 3, 3, g_game.autoPilot ? 90 : 180, g_game.autoPilot ? 255 : 190, g_game.autoPilot ? 140 : 200);
  }
}

// Compute exact layout of the 8 Red Alert Sidebar Command Buttons (shared between draw & click hit-test!)
static void hud_sidebar_btn_rect(int idx, int *bx, int *by, int *bw, int *bh) {
  int compact = (W < 560);
  int sbW = compact ? 100 : 116;
  int sbX = W - sbW;
  int gx0 = sbX + 11;
  int cw = (sbW - 16) / 2;
  int ch = compact ? 30 : 39;
  int tx, ty, tw, th;
  hud_tab_rect(0, &tx, &ty, &tw, &th);
  int gy0 = ty + th + 2;
  int col = idx & 1, row = idx >> 1;
  *bx = gx0 + col * (cw + 2);
  *by = gy0 + row * (ch + (compact ? 2 : 3));
  *bw = cw;
  *bh = ch;
}

// Handle direct click/tap inside the Red Alert 4-Tab Right Sidebar (returns 1 if consumed!)
static int hud_handle_sidebar_click(int sx, int sy) {
  int sbW = hud_sidebar_width();
  if (sbW <= 0 || sx < W - sbW) return 0;

  int rx, ry, rw, rh;
  hud_radar_rect(&rx, &ry, &rw, &rh);
  if (sx >= rx && sx < rx + rw && sy >= ry && sy < ry + rh) {
    float wx = ((sx - rx) + 0.5f) / (float)rw * (float)WX;
    float wy = ((sy - ry) + 0.5f) / (float)rh * (float)WYD;
    player_radar_jump(wx, wy);
    return 1;
  }

  for (int t = 0; t < 4; t++) {
    int tx, ty, tw, th;
    hud_tab_rect(t, &tx, &ty, &tw, &th);
    if (sx >= tx && sx < tx + tw && sy >= ty && sy < ty + th) {
      g_game.raTab = t;
      synth_play(SFX_UI_CLICK, 0.55f, 0.0f, 1.05f + t * 0.08f);
      return 1;
    }
  }

  for (int i = 0; i < 8; i++) {
    int bx, by, bw, bh;
    hud_sidebar_btn_rect(i, &bx, &by, &bw, &bh);
    if (sx >= bx && sx <= bx + bw && sy >= by && sy <= by + bh) {
      if (g_game.raTab == 0) ra_try_build(i);
      else if (g_game.raTab == 1) ra_try_deploy(i);
      else if (g_game.raTab == 2) {
        int ci = (i == 0) ? (((int)g_pl.ch + PLAYABLE_CHASSIS_COUNT - 1) % PLAYABLE_CHASSIS_COUNT)
               : (i == 1) ? (((int)g_pl.ch + 1) % PLAYABLE_CHASSIS_COUNT)
               : (i + 4);
        player_set_chassis((ChassisType)ci);
        game_toast_id(chassis_desc_id((ChassisType)ci), 2.4f);
        synth_play(SFX_UI_CLICK, 0.6f, 0.0f, 0.9f + (ci % 6) * 0.08f);
      } else {
        if (i == 0) player_toggle_transform();
        else if (i == 1) player_trigger_point_defense();
        else if (i == 2) { core_set_weather((WeatherType)((curWeather + 1) % WTH_COUNT)); mats_update_tod(); game_toast_id((StrId)(STR_WTH_TOAST_CLEAR + curWeather), 2.2f); synth_play(SFX_UI_CLICK, 0.55f, 0, 1.15f); }
        else if (i == 3) { core_set_tod((TimeOfDay)((curTod + 1) % TOD_COUNT)); mats_update_tod(); game_toast_id((StrId)(STR_TOD_TOAST_DAY + curTod), 1.8f); synth_play(SFX_UI_CLICK, 0.55f, 0, 1.1f); }
        else if (i == 4) { int ci = ((int)g_pl.ch + 1) % PLAYABLE_CHASSIS_COUNT; player_set_chassis((ChassisType)ci); game_toast_id(chassis_desc_id((ChassisType)ci), 2.4f); synth_play(SFX_UI_CLICK, 0.6f, 0, 0.95f); }
        else if (i == 5) { game_start_mission((g_game.mission + 1) % 7, g_pl.ch, TOD_DAY, 0); }
        else if (i == 6) {
          if (g_pl.missileCD <= 0.0f && g_pl.missileSalvoLeft <= 0) {
            if (g_pl.ch == CHASSIS_PALADIN) player_trigger_aegis_pulse();
            else {
              g_pl.missileSalvoLeft = (g_pl.ch == CHASSIS_KILN || g_pl.ch == CHASSIS_COMET) ? 6 : (g_pl.ch == CHASSIS_KESTREL || g_pl.ch == CHASSIS_SERAPHIM ? 5 : 3);
              g_pl.missileCD = 2.6f; g_pl.missileSalvoCD = 0.0f;
            }
          }
        } else { g_game.autoPilot = !g_game.autoPilot; game_toast_id(g_game.autoPilot ? STR_TOAST_AI_ON : STR_TOAST_AI_OFF, 2.0f); synth_play(SFX_UI_CLICK, 0.55f, 0, 1.2f); }
      }
      return 1;
    }
  }
  return 1;
}

static void hud_draw_red_alert_sidebar(float fpsNow) {
  int compact = (W < 560);
  int zh = (g_lang == LANG_ZH);
  int sbW = hud_sidebar_width();
  if (sbW <= 0) return;
  int sbX = W - sbW;

  // Metallic gunmetal Red Alert sidebar body + crimson top command stripe
  ui_bevel_box(sbX, 0, sbW, H, 22, 27, 34, 0);
  ui_rect(sbX + 1, 1, sbW - 2, 2, 198, 42, 34); // Iconic Red Alert crimson trim bar!

  // ---- 1) Classic Red Alert Amber LIVE Credits LCD at Top!
  int lcdX = sbX + 10, lcdY = 4, lcdW = sbW - 13, lcdH = compact ? 12 : 14;
  ui_bevel_box(lcdX, lcdY, lcdW, lcdH, 8, 12, 10, 1);
  ui_printf(lcdX + 4, lcdY + (compact ? 2 : 3), 255, 208, 68, "$%06d", g_game.credits);

  // ---- 2) Left Vertical Segmented Power/Energy Bar (Classic Red Alert Power Meter!)
  int pbX = sbX + 3, pbY = lcdY + 1, pbW = 5, pbH = H - 8;
  ui_bevel_box(pbX, pbY, pbW, pbH, 10, 13, 16, 1);
  float eFrac = clampf(g_pl.energy / maxf(1.0f, g_pl.maxEnergy), 0.0f, 1.0f);
  int totalSegs = (pbH - 4) / 3;
  int litSegs = (int)(eFrac * totalSegs + 0.5f);
  for (int s = 0; s < totalSegs; s++) {
    int sy = pbY + pbH - 4 - s * 3;
    if (s < litSegs) {
      float f = (float)s / (float)maxf(1, totalSegs);
      uint8_t r = f < 0.25f ? 245 : (f < 0.55f ? 245 : 70);
      uint8_t g = f < 0.25f ? 62  : (f < 0.55f ? 205 : 238);
      uint8_t b = f < 0.25f ? 42  : (f < 0.55f ? 52  : 112);
      ui_rect(pbX + 1, sy, pbW - 2, 2, r, g, b);
    } else {
      ui_rect(pbX + 1, sy, pbW - 2, 2, 24, 30, 36);
    }
  }

  // ---- 3) Live Color Biome Minimap Radar w/ Animated Scanline & Click-to-Jump!
  int rx, ry, rw, rh;
  hud_radar_rect(&rx, &ry, &rw, &rh);
  ui_bevel_box(rx - 1, ry - 1, rw + 2, rh + 2, 8, 12, 16, 1);
  int scanRow = (frameN / 2) % rh;
  for (int j = 0; j < rh; j++) {
    float wy = (j + 0.5f) * (WYD / (float)rh);
    int isScan = (j == scanRow);
    for (int i = 0; i < rw; i++) {
      float wx = (i + 0.5f) * (WX / (float)rw);
      int ty = world_gtype(wx, wy);
      uint8_t r = 114, g = 90, b = 36;
      if (ty == T_WATER)                            { if (curMap == MAP_HONGKONG) { r = 18; g = 68; b = 98; } else { r = 34; g = 104; b = 142; } }
      else if (ty == T_SAND)                        { r = 174; g = 136; b = 72;  }
      else if (ty == T_SNOW)                        { r = 178; g = 194; b = 208; }
      else if (ty == T_TRACK)                       { r = 172; g = 70;  b = 52;  }
      else if (ty == T_SOCCER || ty == T_PARK_GRASS){ r = 46;  g = 132; b = 56;  }
      else if (ty == T_ASPHALT || ty == T_BRIDGE)   { r = 48;  g = 52;  b = 60;  }
      else if (ty == T_SIDEWALK || ty == T_PLAZA)   { r = 74;  g = 78;  b = 84;  }
      else if (ty == T_CORN)                        { r = 42;  g = 102; b = 46;  }
      else if (ty == T_ROAD || ty == T_DIRT_PAD)    { r = 104; g = 84;  b = 58;  }
      if (isScan) { r = (uint8_t)minf(255, r + 28); g = (uint8_t)minf(255, g + 52); b = (uint8_t)minf(255, b + 30); }
      ui_px(rx + i, ry + j, r, g, b);
    }
  }
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (!b->active || b->state == BSTATE_RUBBLE) continue;
    int bx = rx + (int)(b->x / WX * rw), by = ry + (int)(b->y / WYD * rh);
    if (b->isObjective) {
      int pulse = ((frameN / 10) & 1);
      ui_rect(bx - 1, by - 1, 3, 3, pulse ? 255 : 220, pulse ? 70 : 30, 30);
    } else if (b->allied) ui_rect(bx - 1, by - 1, 2, 2, 72, 240, 128);
    else if (b->style == BSTYLE_TESLA || b->style == BSTYLE_PRISM) ui_rect(bx - 1, by - 1, 2, 2, 255, 118, 52);
    else if (b->style == BSTYLE_HK_NEON) ui_px(bx, by, (i & 1) ? 255 : 40, (i & 1) ? 55 : 242, (i & 1) ? 148 : 176);
    else if (b->style == BSTYLE_HK_BOC) ui_rect(bx - 1, by - 1, 2, 2, 88, 208, 255);
    else if (b->style == BSTYLE_SHATTERDOME) ui_rect(bx - 1, by - 1, 3, 3, 255, 178, 48);
    else if (b->style == BSTYLE_SCHOOL) ui_rect(bx - 1, by - 1, 2, 2, 255, 224, 110);
    else ui_px(bx, by, 155, 162, 172);
  }
  for (int i = 0; i < nProps; i++) if (props[i].alive && (props[i].kind == PROP_ORE_GOLD || props[i].kind == PROP_ORE_RUBY)) {
    ui_px(rx + (int)(props[i].p.x / WX * rw), ry + (int)(props[i].p.y / WYD * rh), props[i].kind == PROP_ORE_RUBY ? 255 : 252, props[i].kind == PROP_ORE_RUBY ? 70 : 210, 56);
  }
  for (int i = 0; i < MAX_HARV; i++) if (harvesters[i].alive)
    ui_rect(rx + (int)(harvesters[i].x / WX * rw), ry + (int)(harvesters[i].y / WYD * rh), 2, 2, 252, 224, 88);
  for (int i = 0; i < MAX_SHIP; i++) if (ships[i].alive)
    ui_rect(rx + (int)(ships[i].x / WX * rw), ry + (int)(ships[i].y / WYD * rh), 2, 2, shipAllied[i] ? 105 : 255, shipAllied[i] ? 215 : 95, shipAllied[i] ? 255 : 70);
  for (int i = 0; i < MAX_TRAFFIC; i++) if (traffic[i].active && !traffic[i].burnt)
    ui_px(rx + (int)(traffic[i].x / WX * rw), ry + (int)(traffic[i].y / WYD * rh), 255, 232, 95);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive)
    ui_rect(rx + (int)(vehicles[i].x / WX * rw), ry + (int)(vehicles[i].y / WYD * rh), 2, 2, vehicles[i].allied ? 80 : 255, vehicles[i].allied ? 248 : 130, vehicles[i].allied ? 132 : 40);
  for (int i = 0; i < MAX_AIR; i++) if (airUnits[i].alive)
    ui_px(rx + (int)(airUnits[i].x / WX * rw), ry + (int)(airUnits[i].y / WYD * rh), airAllied[i] ? 120 : 255, airAllied[i] ? 255 : 155, airAllied[i] ? 210 : 75);
  for (int i = 0; i < MAX_KIROV; i++) if (kirovs[i].alive)
    ui_rect(rx + (int)(kirovs[i].x / WX * rw) - 1, ry + (int)(kirovs[i].y / WYD * rh) - 1, 3, 3, kirovAllied[i] ? 110 : 255, kirovAllied[i] ? 245 : 72, kirovAllied[i] ? 140 : 48);
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    int ex = rx + (int)(emechs[i].x / WX * rw), ey = ry + (int)(emechs[i].y / WYD * rh);
    if (g_save.cfg.colorblindMode) {
      // High-contrast diamond/cross glyph for enemies in colorblind mode!
      ui_px(ex, ey - 2, 255, 160, 40); ui_px(ex - 2, ey, 255, 160, 40);
      ui_px(ex + 2, ey, 255, 160, 40); ui_px(ex, ey + 2, 255, 160, 40);
      ui_rect(ex - 1, ey - 1, 3, 3, 255, 224, 64);
    } else {
      int sz = emechs[i].isBoss ? 3 : 2;
      ui_rect(ex - 1, ey - 1, sz, sz, 255, 42, 48);
    }
  }
  int ppx = rx + (int)(g_pl.x / WX * rw), ppy = ry + (int)(g_pl.y / WYD * rh);
  ui_rect(ppx - 1, ppy - 1, 3, 3, 100, 248, 255);
  int vx0 = rx + (int)(camX / WX * rw), vy0 = ry + (int)((camY / SY) / WYD * rh);
  int vw = maxf(4, (int)((W - sbW) / (float)WX * rw)), vh = maxf(3, (int)((H / SY) / (float)WYD * rh));
  ui_frame(vx0, vy0, vw, vh, 130, 235, 255);

  // ---- 4) Authentic 4-Tab Red Alert Command Selector Bar (BUILD | UNIT | MECH | SYS)!
  static const StrId tabIds[4] = { STR_TAB_BUILD, STR_TAB_UNIT, STR_TAB_MECH, STR_TAB_SYS };
  for (int t = 0; t < 4; t++) {
    int tx, ty, tw, th;
    hud_tab_rect(t, &tx, &ty, &tw, &th);
    int on = (g_game.raTab == t);
    ui_bevel_box(tx, ty, tw, th, on ? 146 : 32, on ? 38 : 38, on ? 34 : 46, on);
    if (on) ui_frame(tx, ty, tw, th, 255, 204, 82);
    ui_printf_center(tx + tw / 2, ty + (zh ? 1 : 3), 1, on ? 255 : 190, on ? 236 : 204, on ? 145 : 215, "%s", T(tabIds[t]));
  }

  // ---- 5) 2x4 Classic Red Alert Interactive Command Icon Grid for Active Tab!
  static const StrId sysLabels[8] = { STR_RA_XFORM, STR_RA_PD, STR_RA_WTH, STR_RA_TOD, STR_RA_MECH, STR_RA_MAP, STR_RA_MSL, STR_RA_AI };
  static const StrId bldLabels[8] = { STR_BLD_TESLA, STR_BLD_PRISM, STR_BLD_SAM, STR_BLD_ORE, STR_BLD_BARR, STR_BLD_WARF, STR_BLD_HELI, STR_BLD_REPAIR };
  static const StrId untLabels[8] = { STR_UNT_APOC, STR_UNT_PRISM, STR_UNT_MLRS, STR_UNT_HELI, STR_UNT_KIROV, STR_UNT_HARV, STR_UNT_INF, STR_UNT_DRONE };
  for (int i = 0; i < 8; i++) {
    int bx, by, bw, bh;
    hud_sidebar_btn_rect(i, &bx, &by, &bw, &bh);
    int affordable = 1;
    int active = 0;
    const char *lbl = "";
    if (g_game.raTab == 0) {
      affordable = (g_game.credits >= RA_BUILD_COSTS[i]);
      lbl = T(bldLabels[i]);
    } else if (g_game.raTab == 1) {
      affordable = (g_game.credits >= RA_UNIT_COSTS[i]);
      lbl = T(untLabels[i]);
    } else if (g_game.raTab == 2) {
      active = (i >= 2 && (int)g_pl.ch == i + 4);
      lbl = (i == 0) ? T(STR_MECH_PREV) : (i == 1 ? T(STR_MECH_NEXT) : chassis_name_short((ChassisType)(i + 4)));
    } else {
      active = (i == 0 && g_pl.altMode) || (i == 7 && g_game.autoPilot) || (i == 2 && curWeather != WTH_CLEAR);
      lbl = (i == 0 && g_pl.altMode) ? form_label() : (i == 2 ? weather_label(curWeather) : (i == 3 ? tod_label(curTod) : T(sysLabels[i])));
    }
    ui_bevel_box(bx, by, bw, bh, active ? 52 : (affordable ? 34 : 24), active ? 68 : (affordable ? 41 : 26), active ? 84 : (affordable ? 50 : 30), active);
    if (active) ui_frame(bx, by, bw, bh, 248, 196, 68);
    int hasPrice = (!compact && (g_game.raTab == 0 || g_game.raTab == 1));
    if (hasPrice) {
      int cost = (g_game.raTab == 0) ? RA_BUILD_COSTS[i] : RA_UNIT_COSTS[i];
      ui_printf_center(bx + bw / 2, by + 1, 1, affordable ? 255 : 210, affordable ? 216 : 95, affordable ? 84 : 85, "$%d", cost);
      hud_draw_tab_icon(g_game.raTab, i, bx + bw / 2, by + 17);
    } else {
      hud_draw_tab_icon(g_game.raTab, i, bx + bw / 2, by + (compact ? 8 : 13));
    }
    ui_printf_center(bx + bw / 2, by + bh - (zh ? 13 : 10), 1, active ? 255 : (affordable ? 215 : 120), active ? 236 : (affordable ? 225 : 125), active ? 130 : (affordable ? 235 : 135), "%s", lbl);
    float cdFrac = 0.0f;
    if (g_game.raTab == 3 && i == 1 && g_pl.pdCD > 0.0f) cdFrac = clampf(g_pl.pdCD / 3.2f, 0.0f, 1.0f);
    if (g_game.raTab == 3 && i == 6 && g_pl.missileCD > 0.0f) cdFrac = clampf(g_pl.missileCD / 3.2f, 0.0f, 1.0f);
    if (cdFrac > 0.02f) ui_rect_alpha(bx + 1, by + 1, bw - 2, (int)(bh * cdFrac), 8, 12, 18, 165);
  }

  // ---- 6) Bottom Selected Unit Telemetry Card (Flag + 12-Mech Name + HP Pips + Mach Readout + Coords + FPS)
  int uy = compact ? 220 : 280;
  int uh = H - uy - 3;
  ui_bevel_box(sbX + 11, uy, sbW - 14, uh, 14, 18, 24, 1);
  static const int CHASSIS_FLAG[12] = {0, 1, 2, 3, 5, 4, 6, 7, 8, 9, 10, 11};
  hud_draw_flag(sbX + 14, uy + 5, CHASSIS_FLAG[((int)g_pl.ch >= 0 && (int)g_pl.ch < 12) ? (int)g_pl.ch : 0]);
  ui_printf(sbX + 30, uy + (zh ? 4 : 5), 130, 238, 255, "%s", chassis_name_short(g_pl.ch));
  ui_ra_pips(sbX + 15, uy + (compact ? 18 : 21), sbW - 22, compact ? 4 : 5, g_pl.hp / maxf(1.0f, g_pl.maxHp));
  int hy = uy + (compact ? 26 : 30);
  ui_bar(sbX + 14, hy, sbW - 20, 4, g_pl.heat / 100.0f, g_pl.overheated ? 255 : 245, g_pl.overheated ? 55 : 155, 48);
  if (g_game.currentMach > 0.25f) {
    ui_printf(sbX + 14, hy + 7, g_game.afterburnerOn ? 255 : 115, g_game.afterburnerOn ? 185 : 242, g_game.afterburnerOn ? 68 : 255, "M%.1f", g_game.currentMach);
  } else {
    ui_printf(sbX + 14, hy + 7, 255, 224, 120, "%s", form_label());
  }
  if (g_save.cfg.showFps)
    ui_printf(sbX + sbW - (compact ? 27 : 30), hy + (zh ? 8 : 7), 155, 225, 175, "%2.0fF", fpsNow);
  if (uh >= 54) {
    ui_printf(sbX + 14, uy + uh - (zh ? 13 : 11), 130, 210, 235, "%s", T((StrId)(STR_WPN_0 + (g_pl.weaponMode & 3))));
    ui_printf(sbX + sbW - (compact ? 42 : 48), uy + uh - 11, 130, 168, 195, "%04d,%04d", (int)g_pl.x, (int)g_pl.y);
  }
}

static void hud_draw_crosshair(float mx, float my) {
  int sbW = hud_sidebar_width();
  int cx = (int)mx, cy = (int)my;
  if (sbW > 0 && cx >= W - sbW) return;
  int locked = (g_pl.lockType > 0);
  uint8_t r = locked ? 255 : 140, g = locked ? 82 : 245, b = locked ? 60 : 255;
  int gap = locked ? 4 : 5;
  ui_line(cx - gap - 4, cy, cx - gap, cy, r, g, b);
  ui_line(cx + gap, cy, cx + gap + 4, cy, r, g, b);
  ui_line(cx, cy - gap - 4, cx, cy - gap, r, g, b);
  ui_line(cx, cy + gap, cx, cy + gap + 4, r, g, b);
  ui_px(cx, cy, 255, 255, 240);
  if (locked) {
    int sx, sy; float d; proj(g_pl.aimWorld.x, g_pl.aimWorld.y, g_pl.aimWorld.z, &sx, &sy, &d);
    if (sx < W - sbW) {
      int br = (g_pl.lockType == 3 || g_pl.lockType == 4) ? 11 : 7;
      ui_line(sx - br, sy - br, sx - br + 4, sy - br, 255, 90, 60);
      ui_line(sx - br, sy - br, sx - br, sy - br + 4, 255, 90, 60);
      ui_line(sx + br - 4, sy - br, sx + br, sy - br, 255, 90, 60);
      ui_line(sx + br, sy - br, sx + br, sy - br + 4, 255, 90, 60);
      ui_line(sx - br, sy + br, sx - br + 4, sy + br, 255, 90, 60);
      ui_line(sx - br, sy + br - 4, sx - br, sy + br, 255, 90, 60);
      ui_line(sx + br - 4, sy + br, sx + br, sy + br, 255, 90, 60);
      ui_line(sx + br, sy + br - 4, sx + br, sy + br, 255, 90, 60);
    }
  }
}

static void hud_draw_all(float fpsNow, float mouseSX, float mouseSY) {
  int compact = (W < 560);
  int zh = (g_lang == LANG_ZH);

  if (g_game.state == GS_TITLE) {
    ui_rect_alpha(0, 0, W, compact ? 12 : 16, 8, 12, 18, 165);
    ui_rect_alpha(0, H - (compact ? 16 : 18), W, compact ? 16 : 18, 8, 12, 18, 195);

    int ty, tboxH, by, rowH;
    hud_title_menu_metrics(&ty, &tboxH, &by, &rowH);
    int tboxW = compact ? 296 : 332;
    ui_rect_alpha(W / 2 - tboxW / 2, ty, tboxW, tboxH, 10, 14, 20, 195);
    ui_frame(W / 2 - tboxW / 2, ty, tboxW, tboxH, 198, 62, 48); // Red Alert crimson accent!
    ui_printf_center(W / 2, ty + (compact ? 5 : 6), 2, 255, 224, 120, "%s", T(STR_GAME_TITLE));
    ui_printf_center(W / 2, ty + (compact ? 30 : 30), 1, 145, 232, 255, "%s", T(STR_GAME_SUBTITLE));
    if (!compact) ui_printf_center(W / 2, ty + 43, 1, 205, 215, 228, "%s", T(STR_WORLD_LORE_BANNER));

    int bw = compact ? 296 : 332;
    int bh = 10 + 7 * rowH;
    int bx = W / 2 - bw / 2;
    ui_rect_alpha(bx, by, bw, bh, 10, 14, 22, 218);
    ui_frame(bx, by, bw, bh, 120, 165, 195);

    static const int MENU_FLAGS[7] = {5, 0, 1, 2, 3, 4, 12};
    for (int i = 0; i < 7; i++) {
      int oy = by + 6 + i * rowH;
      int sel = (g_game.titleSel == i);
      if (sel) ui_rect_alpha(bx + 5, oy - 2, bw - 10, rowH - 3, i == 6 ? 18 : 122, i == 6 ? 88 : 34, i == 6 ? 112 : 30, 225);
      hud_draw_flag(bx + 10, oy + (zh ? 1 : 0), MENU_FLAGS[i]);
      ui_printf(bx + 28, oy, sel ? 255 : 195, sel ? 236 : 205, sel ? 130 : 218,
                "%s%s", sel ? ">" : " ", i == 6 ? T(STR_OP7_MENU) : T((StrId)(STR_OP1_MENU + i)));
    }
    ui_printf_center(W / 2, H - (compact ? 13 : 14), 1, 175, 215, 235,
                     compact ? "%s | %s" : "%s  [%s]",
                     compact ? T(STR_TITLE_HINT_COMPACT) : T(STR_TITLE_HINT_FULL),
                     chassis_name_short(g_pl.ch));
    return;
  }

  if (g_game.hideHud && g_game.state == GS_PLAYING) return;

  int sbW = hud_sidebar_width();
  int viewW = W - sbW;

  // ---- On-Unit Red Alert Selection Brackets & Segmented Health Pips!
  hud_draw_unit_pips(viewW);

  // ---- Ultra-Slim Top-Left Mission & Tactical Strip (keeps entire left panoramic battlefield wide open!)
  int objsLeft = 0, enemiesLeft = 0;
  for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && bldgs[i].isObjective && bldgs[i].state < BSTATE_COLLAPSING) objsLeft++;
  for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) enemiesLeft++;
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) enemiesLeft++;
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) enemiesLeft++;

  int mw = minf((float)(viewW - 12), (float)(compact ? 228 : 252));
  int mh = zh ? 26 : 19;
  ui_rect_alpha(4, 4, mw, mh, 10, 14, 20, 180);
  ui_frame(4, 4, mw, mh, 155, 52, 46);
  ui_printf(8, 5, 255, 224, 125, "%s", mission_label(g_game.mission));
  if (objsLeft > 0) {
    ui_printf(8, zh ? 17 : 13, 255, 118, 95,
              "%s:%d %s:%d [%s/%s]", T(STR_HUD_RADAR_TGT), objsLeft, T(STR_HUD_HOSTILES), enemiesLeft,
              weather_label(curWeather), tod_label(curTod));
  } else {
    ui_printf(8, zh ? 17 : 13, 165, 232, 255,
              "%s%d %s:%d [%s/%s]", T(STR_HUD_WAVE), g_game.wave, T(STR_HUD_HOSTILES), enemiesLeft,
              weather_label(curWeather), tod_label(curTod));
  }

  // Boss Health Bar centered in the left battlefield viewport (clean margin below mission box!)
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive && emechs[i].isBoss) {
    int bbw = minf((float)(viewW - 16), (float)(compact ? 185 : 230));
    int bby = 4 + mh + 6;
    StrId bossStr = emechs[i].isBoss == 1 ? STR_BOSS_COLOSSUS : (emechs[i].isBoss == 2 ? STR_BOSS_PHARAOH : (emechs[i].isBoss == 3 ? STR_BOSS_VULCAN : (emechs[i].isBoss == 5 ? STR_BOSS_KAIJU : STR_BOSS_PSYCHO)));
    ui_rect_alpha(viewW / 2 - bbw / 2, bby, bbw, zh ? 22 : 17, emechs[i].isBoss == 5 ? 6 : 28, emechs[i].isBoss == 5 ? 24 : 8, emechs[i].isBoss == 5 ? 34 : 10, 225);
    ui_frame(viewW / 2 - bbw / 2, bby, bbw, zh ? 22 : 17, emechs[i].isBoss == 5 ? 38 : 245, emechs[i].isBoss == 5 ? 238 : 78, emechs[i].isBoss == 5 ? 255 : 62);
    ui_printf_center(viewW / 2, bby + 2, 1, emechs[i].isBoss == 5 ? 92 : 255, emechs[i].isBoss == 5 ? 248 : 110, emechs[i].isBoss == 5 ? 255 : 88, "%s", T(bossStr));
    ui_bar(viewW / 2 - (bbw - 10) / 2, bby + (zh ? 15 : 10), bbw - 10, 4, emechs[i].hp / emechs[i].maxHp, emechs[i].isBoss == 5 ? 36 : 245, emechs[i].isBoss == 5 ? 236 : 52, emechs[i].isBoss == 5 ? 255 : 42);
    break;
  }

  // Weapon & Defense micro-badges in bottom-left above control strip (Q:WPN | Z:FLR | X:SHD)
  if (g_game.state == GS_PLAYING) {
    int wx = 6, wy = H - (compact ? 29 : 28);
    ui_rect_alpha(wx, wy, zh ? 168 : 148, zh ? 14 : 12, 10, 14, 20, 195);
    ui_frame(wx, wy, zh ? 168 : 148, zh ? 14 : 12, g_pl.shieldActive ? 68 : 98, g_pl.shieldActive ? 236 : 138, g_pl.shieldActive ? 255 : 168);
    ui_printf(wx + 4, wy + 2, 130, 238, 255, "Q:%s", T((StrId)(STR_WPN_0 + (g_pl.weaponMode & 3))));
    ui_printf(wx + (zh ? 52 : 48), wy + 2, g_pl.flareCD > 0.0f ? 140 : 255, g_pl.flareCD > 0.0f ? 145 : 220, 92,
              "Z:%s", g_pl.flareCD > 0.0f ? "CD" : "OK");
    ui_printf(wx + (zh ? 104 : 96), wy + 2, g_pl.shieldActive ? 80 : 185, g_pl.shieldActive ? 252 : 210, g_pl.shieldActive ? 255 : 225,
              "X:%s", g_pl.shieldActive ? "ON" : "OFF");
  }

  // Steam Achievement Unlock Toast Banner (auto-sized width, zero clipping!)
  if (g_achToastTimer > 0.0f && g_achToastId >= 0 && g_achToastId < ACH_COUNT) {
    const AchDef *ad = &ACH_DEFS[g_achToastId];
    char l1[128], l2[128];
    snprintf(l1, sizeof l1, "%s%s", T(STR_TOAST_ACH_UNLOCK), zh ? ad->zhName : ad->enName);
    snprintf(l2, sizeof l2, "%s", zh ? ad->zhDesc : ad->enDesc);
    int tw1 = ui_text_width(l1, 1), tw2 = ui_text_width(l2, 1);
    int aw = minf((float)(viewW - 14), maxf(168.0f, (float)(tw1 > tw2 ? tw1 : tw2) + 14.0f));
    int ah = zh ? 26 : 22;
    int ax = viewW - aw - 6, ay = 6;
    ui_rect_alpha(ax, ay, aw, ah, 18, 22, 14, 232);
    ui_frame(ax, ay, aw, ah, 255, 212, 72);
    ui_printf(ax + 6, ay + 2, 255, 224, 90, "%s", l1);
    ui_printf(ax + 6, ay + (zh ? 14 : 11), 210, 230, 195, "%s", l2);
  }

  // Radio Toast Notification centered in the left battlefield viewport
  if (g_game.toastTimer > 0.0f) {
    const char *msg = g_game.toastCustom[0] ? g_game.toastCustom : T(g_game.toastId);
    int tw = minf((float)(viewW - 10), (float)(ui_text_width(msg, 1) + 14));
    int th = zh ? 14 : 12;
    int ty = H - (compact ? 32 : 44);
    ui_rect_alpha(viewW / 2 - tw / 2, ty, tw, th, 14, 20, 30, 212);
    ui_frame(viewW / 2 - tw / 2, ty, tw, th, 240, 192, 84);
    ui_printf_center(viewW / 2, ty + 2, 1, 255, 235, 145, "%s", msg);
  }

  if (!compact) {
    ui_rect_alpha(0, H - (zh ? 13 : 10), viewW, zh ? 13 : 10, 6, 10, 14, 165);
    ui_printf_center(viewW / 2, H - (zh ? 11 : 8), 1, 175, 195, 210, "%s", T(STR_CTRL_STRIP));
  }

  // ---- Iconic Right-Side Red Alert Tactical Command Sidebar!
  hud_draw_red_alert_sidebar(fpsNow);

  if (g_game.state == GS_PLAYING && !g_game.autoPilot) hud_draw_crosshair(mouseSX, mouseSY);

  // ---- Pause / Settings / Achievements / Credits / Victory / Defeat Overlays
  if (g_game.state == GS_PAUSED) {
    ui_rect_alpha(0, 0, W, H, 6, 10, 16, 175);
    if (g_game.pauseSubMenu == 1) {
      int bw = compact ? 276 : 330, bh = zh ? 186 : 168;
      int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
      ui_rect_alpha(bx, by, bw, bh, 12, 16, 24, 240);
      ui_frame(bx, by, bw, bh, 110, 225, 255);
      ui_printf_center(W / 2, by + 6, 1, 255, 228, 125, "%s", T(STR_SET_TITLE));
      const char *names[8] = { T(STR_SET_MASTER), T(STR_SET_SFX), T(STR_SET_BGM), T(STR_SET_DIFF),
                               T(STR_SET_SHAKE), T(STR_SET_FLASH), T(STR_SET_COLORBLIND), T(STR_SET_FPS) };
      int vals[8] = { g_save.cfg.masterVol, g_save.cfg.sfxVol, g_save.cfg.bgmVol, g_save.cfg.difficulty,
                      g_save.cfg.shakePct, g_save.cfg.flashPct, g_save.cfg.colorblindMode, g_save.cfg.showFps };
      for (int i = 0; i < 8; i++) {
        int ry = by + 24 + i * (zh ? 16 : 15);
        int sel = (g_game.settingsSel == i);
        if (sel) ui_rect_alpha(bx + 8, ry - 2, bw - 16, 14, 48, 72, 96, 220);
        ui_printf(bx + 14, ry, sel ? 255 : 195, sel ? 236 : 210, sel ? 120 : 225, "%s %s", sel ? ">" : " ", names[i]);
        if (i == 3) ui_printf(bx + bw - 92, ry, 255, 220, 120, "< %s >", T((StrId)(STR_DIFF_0 + vals[i])));
        else if (i >= 6) ui_printf(bx + bw - 56, ry, vals[i] ? 100 : 190, vals[i] ? 248 : 130, vals[i] ? 145 : 120, "%s", vals[i] ? "ON" : "OFF");
        else ui_printf(bx + bw - 56, ry, 140, 238, 255, "< %3d%% >", vals[i]);
      }
      ui_printf_center(W / 2, by + bh - 16, 1, 175, 210, 228, zh ? "[上下]選擇 [左右]調整 [ESC]返回" : "[UP/DN] SEL [LT/RT] ADJ [ESC] BACK");
    } else if (g_game.pauseSubMenu == 2) {
      int bw = compact ? 290 : 380, bh = 210;
      int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
      ui_rect_alpha(bx, by, bw, bh, 12, 16, 24, 242);
      ui_frame(bx, by, bw, bh, 252, 208, 72);
      ui_printf_center(W / 2, by + 6, 1, 255, 228, 125, "%s (%d/%d) | %s: %s",
                       T(STR_ACH_TITLE), ach_count_unlocked(), ACH_COUNT, T(STR_RANK_LBL), save_rank_title(zh));
      for (int i = 0; i < 12; i++) {
        int col = i & 1, row = i >> 1;
        int ax = bx + 10 + col * ((bw - 20) / 2);
        int ay = by + 26 + row * 24;
        int ok = (g_save.achMask & (1u << i)) != 0;
        ui_printf(ax, ay, ok ? 255 : 125, ok ? 226 : 132, ok ? 92 : 142, "%s %s", ok ? "*" : ".", zh ? ACH_DEFS[i].zhName : ACH_DEFS[i].enName);
      }
      ui_printf_center(W / 2, by + bh - 15, 1, 175, 210, 228, zh ? "[ESC / A] 返回暫停選單" : "[ESC / A] BACK");
    } else if (g_game.pauseSubMenu == 3) {
      int bw = compact ? 276 : 340, bh = 156;
      int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
      ui_rect_alpha(bx, by, bw, bh, 12, 16, 24, 242);
      ui_frame(bx, by, bw, bh, 198, 62, 48);
      ui_printf_center(W / 2, by + 8, 1, 255, 228, 125, "%s", T(STR_CREDITS_TITLE));
      ui_printf_center(W / 2, by + 30, 1, 145, 232, 255, "GRAIN & STEEL // EPOCH 2089");
      ui_printf_center(W / 2, by + 50, 1, 220, 228, 235, zh ? "100% 純 C11 代碼體素渲染與 48kHz 音訊合成" : "100% Pure C11 Voxel Render & 48kHz Audio Synth");
      ui_printf_center(W / 2, by + 70, 1, 200, 215, 225, zh ? "渲染靈感: voxel-pixel-film / @BeyondTheBoxCN" : "Render Architecture: voxel-pixel-film");
      ui_printf_center(W / 2, by + 90, 1, 200, 215, 225, zh ? "跨平台: SDL2 + WebAssembly + Steamworks Bridge" : "Platforms: SDL2 + WASM + Steamworks Bridge");
      ui_printf_center(W / 2, by + bh - 16, 1, 175, 210, 228, zh ? "[ESC] 返回" : "[ESC] BACK");
    } else {
      int bw = compact ? 246 : 290, bh = zh ? 148 : 134;
      int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
      ui_rect_alpha(bx, by, bw, bh, 12, 16, 24, 235);
      ui_frame(bx, by, bw, bh, 198, 62, 48);
      ui_printf_center(W / 2, by + 8, 2, 255, 228, 125, "%s", T(STR_PAUSED));
      int y0 = by + (zh ? 38 : 34), sp = zh ? 16 : 14;
      ui_printf_center(W / 2, y0 + 0 * sp, 1, 210, 225, 235, "%s", T(STR_PAUSE_L1));
      ui_printf_center(W / 2, y0 + 1 * sp, 1, 185, 225, 245, "%s", zh ? "[S] 系統設定/無障礙  [A] 成就/軍銜" : "[S] SETTINGS/A11Y  [A] ACHIEVEMENTS");
      ui_printf_center(W / 2, y0 + 2 * sp, 1, 185, 225, 245, "%s", zh ? "[K] 製作資訊  [L] 繁/EN  [B] 配樂" : "[K] CREDITS  [L] ZH/EN  [B] BGM");
      ui_printf_center(W / 2, y0 + 3 * sp, 1, 255, 210, 120, "%s", zh ? "[Q] 武器  [Z] 干擾彈  [X] 力場  [E] 近防" : "[Q] WPN  [Z] FLARE  [X] SHIELD  [E] PD");
      ui_printf_center(W / 2, y0 + 4 * sp, 1, 255, 190, 120, "%s", T(STR_PAUSE_L4));
    }
  } else if (g_game.state == GS_VICTORY || g_game.state == GS_DEFEAT) {
    ui_rect_alpha(0, 0, W, H, 6, 10, 16, 158);
    int bw = compact ? 268 : 300, bh = zh ? 136 : 124;
    int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
    ui_rect_alpha(bx, by, bw, bh, 10, 14, 22, 238);
    int win = (g_game.state == GS_VICTORY);
    ui_frame(bx, by, bw, bh, win ? 110 : 245, win ? 235 : 85, win ? 145 : 70);
    ui_printf_center(W / 2, by + 8, 2, win ? 130 : 255, win ? 248 : 88, win ? 155 : 72,
                     "%s", T(win ? STR_VICTORY : STR_DEFEAT));
    ui_printf_center(W / 2, by + 36, 1, 255, 226, 130, "%s: %d", T(STR_FINAL_SCORE), g_game.score);
    int sy0 = by + 52, sp = zh ? 15 : 13;
    ui_printf(bx + 18, sy0 + 0 * sp, 200, 215, 225, "%s : %d", T(STR_STAT_INF), g_game.killsInf);
    ui_printf(bx + 18, sy0 + 1 * sp, 200, 215, 225, "%s : %d / %d", T(STR_STAT_VEH_MECH), g_game.killsVeh, g_game.killsMech);
    ui_printf(bx + 18, sy0 + 2 * sp, 200, 215, 225, "%s : %d", T(STR_STAT_BLDG), g_game.bldgsCollapsed);
    ui_printf(bx + 18, sy0 + 3 * sp, 200, 215, 225, "%s : %d", T(STR_STAT_RPG), g_game.rpgsIntercepted);
    ui_printf_center(W / 2, by + bh - 18, 1, 145, 232, 255, "%s",
                     (win && g_game.mission < 5) ? T(STR_END_NEXT) : T(STR_END_REDEPLOY));
  }
}

#endif // GAME_HUD_H
