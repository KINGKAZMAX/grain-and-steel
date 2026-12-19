// 100% Pure-Code Bilingual Pixel HUD (Default: Traditional Chinese 12x12 bitmap + Instant EN Switch),
// National Pixel Flags, Expanded 3072x2304 Biome Radar Minimap, 6-Operation Title & Debrief Screens.
#ifndef GAME_HUD_H
#define GAME_HUD_H

#include "../engine/font.h"
#include "game.h"

static const char *chassis_name_full(ChassisType ch) {
  int i = (int)ch; if (i < 0 || i >= 6) i = 0;
  return T((StrId)(STR_MECH_0 + i * 3));
}
static const char *chassis_name_short(ChassisType ch) {
  int i = (int)ch; if (i < 0 || i >= 6) i = 0;
  return T((StrId)(STR_MECH_0_SHORT + i * 3));
}
static const char *tod_label(TimeOfDay tod) {
  return tod == TOD_DAY ? T(STR_TOD_DAY) : (tod == TOD_DUSK ? T(STR_TOD_DUSK) : T(STR_TOD_NIGHT));
}
static const char *mission_label(int m) {
  if (m < 0 || m > 5) m = 5;
  return T((StrId)(STR_OP1_TITLE + m));
}

// 100% pure-code 12x8 pixel National Flag Emblems!
static void hud_draw_flag(int x, int y, int nationIdx) {
  ui_frame(x - 1, y - 1, 14, 10, 180, 195, 210);
  if (nationIdx == 0) {
    // Eastern Commonwealth: Deep Blue + Golden Wheat Bar + Crimson Star
    ui_rect(x, y, 12, 8, 36, 62, 108);
    ui_rect(x, y + 5, 12, 3, 232, 180, 48);
    ui_rect(x + 2, y + 1, 3, 3, 224, 56, 36);
  } else if (nationIdx == 1) {
    // Nordic Iron Empire: Steel Slate + Hazard Gold Nordic Cross
    ui_rect(x, y, 12, 8, 56, 72, 60);
    ui_rect(x + 3, y, 2, 8, 238, 182, 36);
    ui_rect(x, y + 3, 12, 2, 238, 182, 36);
  } else if (nationIdx == 2) {
    // Neo-Pacific Metroplex: Midnight Navy + Cyan Neon Rising Horizon + Crimson Core
    ui_rect(x, y, 12, 8, 22, 28, 46);
    ui_rect(x, y + 5, 12, 2, 76, 238, 255);
    ui_rect(x + 4, y + 1, 4, 4, 218, 42, 62);
  } else if (nationIdx == 3) {
    // Sunsea Desert Coalition: Ochre Gold + Cobalt Bands + Blazing Sun
    ui_rect(x, y, 12, 8, 218, 168, 86);
    ui_rect(x, y, 12, 2, 32, 84, 142);
    ui_rect(x, y + 6, 12, 2, 32, 84, 142);
    ui_rect(x + 4, y + 2, 4, 4, 255, 136, 40);
  } else if (nationIdx == 4) {
    // Red Foundry Republic: Rust Crimson + Charcoal Industrial Chevron + Brass Gear
    ui_rect(x, y, 12, 8, 162, 38, 28);
    ui_rect(x, y + 5, 12, 3, 40, 44, 50);
    ui_rect(x + 4, y + 1, 4, 3, 226, 174, 56);
  } else {
    // Europa Aegis Union: Royal Blue + Ivory Cross + Emerald Crest
    ui_rect(x, y, 12, 8, 30, 58, 126);
    ui_rect(x + 5, y, 2, 8, 240, 236, 224);
    ui_rect(x, y + 3, 12, 2, 240, 236, 224);
    ui_rect(x + 5, y + 3, 2, 2, 76, 240, 164);
  }
}

static void hud_draw_radar(void) {
  const int compact = (W < 420);
  const int rw = compact ? 58 : 74, rh = compact ? 44 : 55;
  const int rx = W - rw - 5, ry = 5;
  ui_rect_alpha(rx - 1, ry - 1, rw + 2, rh + 2, 6, 10, 14, 220);
  for (int j = 0; j < rh; j++) {
    float wy = (j + 0.5f) * (WYD / (float)rh);
    for (int i = 0; i < rw; i++) {
      float wx = (i + 0.5f) * (WX / (float)rw);
      int ty = world_gtype(wx, wy);
      uint8_t r = 114, g = 90, b = 36;
      if (ty == T_WATER)                                { r = 34;  g = 104; b = 142; }
      else if (ty == T_SAND)                            { r = 174; g = 136; b = 72;  }
      else if (ty == T_SNOW)                            { r = 178; g = 194; b = 208; }
      else if (ty == T_ASPHALT || ty == T_BRIDGE)       { r = 48;  g = 52;  b = 60;  }
      else if (ty == T_SIDEWALK || ty == T_PLAZA)       { r = 74;  g = 78;  b = 84;  }
      else if (ty == T_CORN || ty == T_PARK_GRASS)      { r = 42;  g = 102; b = 46;  }
      else if (ty == T_ROAD || ty == T_DIRT_PAD)        { r = 104; g = 84;  b = 58;  }
      ui_px_alpha(rx + i, ry + j, r, g, b, 215);
    }
  }
  for (int i = 0; i < nBldgs; i++) {
    const Building *b = &bldgs[i];
    if (!b->active || b->state == BSTATE_RUBBLE) continue;
    int bx = rx + (int)(b->x / WX * rw), by = ry + (int)(b->y / WYD * rh);
    if (b->isObjective) {
      int pulse = ((frameN / 10) & 1);
      ui_rect(bx - 2, by - 2, 5, 5, pulse ? 255 : 220, pulse ? 70 : 30, 30);
    } else ui_rect(bx - 1, by - 1, 2, 2, 155, 162, 172);
  }
  for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN)
    ui_px(rx + (int)(soldiers[i].pos.x / WX * rw), ry + (int)(soldiers[i].pos.y / WYD * rh), 255, 110, 70);
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) {
    int vx = rx + (int)(vehicles[i].x / WX * rw), vy = ry + (int)(vehicles[i].y / WYD * rh);
    ui_rect(vx - 1, vy - 1, 2, 2, 255, 165, 45);
  }
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) {
    int ex = rx + (int)(emechs[i].x / WX * rw), ey = ry + (int)(emechs[i].y / WYD * rh);
    int sz = emechs[i].isBoss ? 4 : 3;
    ui_rect(ex - 1, ey - 1, sz, sz, 255, 45, 55);
  }
  int px = rx + (int)(g_pl.x / WX * rw), py = ry + (int)(g_pl.y / WYD * rh);
  ui_rect(px - 1, py - 1, 3, 3, 110, 245, 255);
  int vx0 = rx + (int)(camX / WX * rw), vy0 = ry + (int)((camY / SY) / WYD * rh);
  int vw = (int)(W / (float)WX * rw), vh = (int)((H / SY) / (float)WYD * rh);
  ui_frame(vx0, vy0, vw, vh, 130, 215, 235);
  ui_frame(rx - 1, ry - 1, rw + 2, rh + 2, 95, 125, 148);
}

static void hud_draw_crosshair(float mx, float my) {
  int cx = (int)mx, cy = (int)my;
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
    int br = (g_pl.lockType == 3 || g_pl.lockType == 4) ? 13 : 9;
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

static void hud_draw_all(float fpsNow, float mouseSX, float mouseSY) {
  int compact = (W < 420);
  int zh = (g_lang == LANG_ZH);

  if (g_game.state == GS_TITLE) {
    ui_rect_alpha(0, 0, W, compact ? 14 : 20, 8, 12, 18, 185);
    ui_rect_alpha(0, H - (compact ? 18 : 22), W, compact ? 18 : 22, 8, 12, 18, 210);

    // Hero Title Header Box
    int ty = compact ? 4 : 12;
    int tboxW = compact ? 328 : 380;
    int tboxH = compact ? 48 : 62;
    ui_rect_alpha(W / 2 - tboxW / 2, ty, tboxW, tboxH, 8, 12, 18, 195);
    ui_frame(W / 2 - tboxW / 2, ty, tboxW, tboxH, 115, 160, 190);
    ui_printf_center(W / 2, ty + (compact ? 4 : 6), (zh && compact) ? 2 : (zh ? 2 : (compact ? 2 : 3)),
                     255, 224, 120, "%s", T(STR_GAME_TITLE));
    ui_printf_center(W / 2, ty + (compact ? 32 : 33), 1, 145, 232, 255, "%s", T(STR_GAME_SUBTITLE));
    if (!compact) ui_printf_center(W / 2, ty + 47, 1, 205, 215, 228, "%s", T(STR_WORLD_LORE_BANNER));

    // 6-Operation National Campaign Selector Box (with pixel national flags!)
    int bw = compact ? 328 : 380;
    int rowH = compact ? 20 : 23;
    int bh = 10 + 6 * rowH;
    int bx = W / 2 - bw / 2;
    int by = ty + tboxH + (compact ? 4 : 8);
    ui_rect_alpha(bx, by, bw, bh, 10, 14, 22, 228);
    ui_frame(bx, by, bw, bh, 120, 165, 195);

    for (int i = 0; i < 6; i++) {
      int oy = by + 6 + i * rowH;
      int sel = (g_game.titleSel == i);
      if (sel) ui_rect_alpha(bx + 5, oy - 2, bw - 10, rowH - 3, 42, 86, 118, 225);
      hud_draw_flag(bx + 10, oy + (zh ? 2 : 0), i);
      ui_printf(bx + 28, oy, sel ? 255 : 195, sel ? 236 : 205, sel ? 130 : 218,
                "%s%s", sel ? ">" : " ", T((StrId)(STR_OP1_MENU + i)));
    }
    ui_printf_center(W / 2, H - (compact ? 15 : 17), 1, 175, 215, 235,
                     compact ? "%s | %s" : "%s  [%s]",
                     compact ? T(STR_TITLE_HINT_COMPACT) : T(STR_TITLE_HINT_FULL),
                     chassis_name_short(g_pl.ch));
    return;
  }

  if (g_game.hideHud && g_game.state == GS_PLAYING) return;

  // ---- Top-Left Mech Telemetry Panel
  int pw = compact ? (zh ? 124 : 112) : 138;
  int ph = zh ? 56 : 48;
  ui_rect_alpha(5, 5, pw, ph, 8, 12, 18, 195);
  ui_frame(5, 5, pw, ph, 82, 106, 126);
  static const int CHASSIS_FLAG[6] = {0, 1, 2, 3, 5, 4};
  hud_draw_flag(9, 8, CHASSIS_FLAG[((int)g_pl.ch >= 0 && (int)g_pl.ch < 6) ? (int)g_pl.ch : 0]);
  ui_printf(25, zh ? 6 : 8, 130, 238, 255, "%s", chassis_name_short(g_pl.ch));
  ui_printf(pw - (zh ? 26 : 30), zh ? 6 : 8, 190, 205, 218, "%s", tod_label(curTod));

  float hpF = clampf(g_pl.hp / maxf(1.0f, g_pl.maxHp), 0.0f, 1.0f);
  uint8_t hr = hpF > 0.5f ? 76 : (hpF > 0.25f ? 240 : 245);
  uint8_t hg = hpF > 0.5f ? 215 : (hpF > 0.25f ? 175 : 58);
  uint8_t hb = hpF > 0.5f ? 115 : 52;
  int lx = 9, bxBar = zh ? 38 : 30, bwBar = pw - bxBar - 5;
  int r1 = zh ? 20 : 19, r2 = zh ? 32 : 29, r3 = zh ? 44 : 39;
  ui_printf(lx, r1 - (zh ? 2 : 0), 195, 205, 215, "%s", T(STR_HUD_ARM));  ui_bar(bxBar, r1, bwBar, 7, hpF, hr, hg, hb);
  ui_printf(lx, r2 - (zh ? 2 : 0), 155, 215, 240, "%s", T(STR_HUD_JET));  ui_bar(bxBar, r2, bwBar, 7, g_pl.energy / g_pl.maxEnergy, 70, 205, 245);
  uint8_t tr = g_pl.overheated ? 255 : 245, tg = g_pl.overheated ? 55 : 155;
  ui_printf(lx, r3 - (zh ? 2 : 0), 245, 190, 120, "%s", T(STR_HUD_HEAT)); ui_bar(bxBar, r3, bwBar, 7, g_pl.heat / 100.0f, tr, tg, 48);

  int swW = (compact && zh) ? 132 : pw;
  ui_rect_alpha(5, 5 + ph + 2, swW, zh ? 15 : 12, 8, 12, 18, 185);
  ui_printf(8, 5 + ph + 3, g_pl.missileCD <= 0 ? 255 : 125, g_pl.missileCD <= 0 ? 220 : 130, g_pl.missileCD <= 0 ? 95 : 140,
            "%s:%s", T(STR_HUD_MSL), g_pl.missileCD <= 0 ? T(STR_HUD_RDY) : T(STR_HUD_LDG));
  ui_printf(5 + swW / 2 + 4, 5 + ph + 3, g_pl.pdCD <= 0 ? 110 : 125, g_pl.pdCD <= 0 ? 245 : 130, g_pl.pdCD <= 0 ? 170 : 140,
            "%s:%s", T(STR_HUD_PD), g_pl.pdCD <= 0 ? T(STR_HUD_RDY) : T(STR_HUD_LDG));

  // ---- Top-Center Operation & National Flag + Boss Bar
  int objsLeft = 0, enemiesLeft = 0;
  for (int i = 0; i < nBldgs; i++) if (bldgs[i].active && bldgs[i].isObjective && bldgs[i].state < BSTATE_COLLAPSING) objsLeft++;
  for (int i = 0; i < MAX_SOL; i++) if (soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) enemiesLeft++;
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive) enemiesLeft++;
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive) enemiesLeft++;

  int mw = compact ? 180 : 230;
  int mh = zh ? 29 : 22;
  int mx = compact ? (5 + pw + 4 + (W - (5 + pw + 4) - 64 - mw) / 2) : (W / 2 - mw / 2);
  if (mx < 5 + pw + 3) mx = 5 + pw + 3;
  ui_rect_alpha(mx, 5, mw, mh, 8, 12, 18, 198);
  ui_frame(mx, 5, mw, mh, 82, 106, 126);
  ui_printf_center(mx + mw / 2, 7, 1, 255, 224, 125, "%s", mission_label(g_game.mission));
  if (objsLeft > 0) {
    ui_printf_center(mx + mw / 2, zh ? 19 : 16, 1, 255, 115, 95,
                     "%s:%d  %s:%d", T(STR_HUD_RADAR_TGT), objsLeft, T(STR_HUD_HOSTILES), enemiesLeft);
  } else {
    ui_printf_center(mx + mw / 2, zh ? 19 : 16, 1, 165, 232, 255,
                     "%s%d | %s:%d | %s:%d", T(STR_HUD_WAVE), g_game.wave, T(STR_HUD_HOSTILES), enemiesLeft, T(STR_HUD_SCORE), g_game.score);
  }

  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive && emechs[i].isBoss) {
    int bbw = compact ? 176 : 216;
    int bby = 5 + mh + 3;
    StrId bossStr = emechs[i].isBoss == 1 ? STR_BOSS_COLOSSUS : (emechs[i].isBoss == 2 ? STR_BOSS_PHARAOH : STR_BOSS_VULCAN);
    ui_rect_alpha(W / 2 - bbw / 2, bby, bbw, zh ? 22 : 17, 24, 8, 10, 215);
    ui_printf_center(W / 2, bby + 1, 1, 255, 95, 75, "%s", T(bossStr));
    ui_bar(W / 2 - (bbw - 10) / 2, bby + (zh ? 14 : 10), bbw - 10, 6, emechs[i].hp / emechs[i].maxHp, 245, 52, 42);
    break;
  }

  // Radio Toast Notification
  if (g_game.toastTimer > 0.0f) {
    const char *msg = g_game.toastCustom[0] ? g_game.toastCustom : T(g_game.toastId);
    int tw = minf((float)(W - 12), (float)(ui_text_width(msg, 1) + 16));
    int th = zh ? 16 : 13;
    int ty = H - (compact ? 26 : 38);
    ui_rect_alpha(W / 2 - tw / 2, ty, tw, th, 14, 20, 30, 215);
    ui_frame(W / 2 - tw / 2, ty, tw, th, 240, 192, 84);
    ui_printf_center(W / 2, ty + 2, 1, 255, 235, 145, "%s", msg);
  }

  // ---- Top-Right Radar & FPS
  if (g_game.showRadar) hud_draw_radar();
  int rBot = g_game.showRadar ? (compact ? 52 : 64) : 8;
  ui_printf(W - (compact ? 62 : 78), rBot, 165, 220, 185, "FPS:%2.0f", fpsNow);
  if (g_game.autoPilot) ui_printf(W - (compact ? 62 : 78), rBot + 10, 255, 215, 85, "%s", T(STR_HUD_AI_ON));

  if (!compact) {
    ui_rect_alpha(0, H - (zh ? 15 : 12), W, zh ? 15 : 12, 6, 10, 14, 190);
    ui_printf_center(W / 2, H - (zh ? 13 : 9), 1, 175, 195, 210, "%s", T(STR_CTRL_STRIP));
  }

  if (g_game.state == GS_PLAYING && !g_game.autoPilot) hud_draw_crosshair(mouseSX, mouseSY);

  // ---- Pause / Victory / Defeat Overlays
  if (g_game.state == GS_PAUSED) {
    ui_rect_alpha(0, 0, W, H, 6, 10, 16, 150);
    int bw = compact ? 230 : 260, bh = zh ? 114 : 104;
    int bx = W / 2 - bw / 2, by = H / 2 - bh / 2;
    ui_rect_alpha(bx, by, bw, bh, 12, 16, 24, 235);
    ui_frame(bx, by, bw, bh, 130, 195, 235);
    ui_printf_center(W / 2, by + 8, 2, 255, 228, 125, "%s", T(STR_PAUSED));
    int y0 = by + (zh ? 38 : 34), sp = zh ? 17 : 15;
    ui_printf_center(W / 2, y0 + 0 * sp, 1, 210, 225, 235, "%s", T(STR_PAUSE_L1));
    ui_printf_center(W / 2, y0 + 1 * sp, 1, 185, 225, 245, "%s", T(STR_PAUSE_L2));
    ui_printf_center(W / 2, y0 + 2 * sp, 1, 185, 225, 245, "%s", T(STR_PAUSE_L3));
    ui_printf_center(W / 2, y0 + 3 * sp, 1, 255, 190, 120, "%s", T(STR_PAUSE_L4));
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
                     (win && g_game.mission < 4) ? T(STR_END_NEXT) : T(STR_END_REDEPLOY));
  }
}

#endif // GAME_HUD_H
