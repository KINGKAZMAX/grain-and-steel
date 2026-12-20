// WebAssembly Entrypoint for GRAIN & STEEL v4 — Epoch 2089
// (8192x6144 Continental Mega-Worlds, 512x288 Panoramic Viewport, 10x10 Crisp Traditional Chinese Font,
//  School/City/Village/Oasis, Living Humans & Traffic, Rain/Snow/Storm Lightning, 18-Part Transform,
//  Red Alert Right Sidebar w/ Click-on-Radar Quick-Jump, 6-Nation BGM, Bilingual ZH-TW/EN).
#include <emscripten.h>
#include "game/hud.h"

static PlayerInput g_web_in;
static float g_web_accum = 0.0f;
static float g_web_audio_buf[4096 * 2];

EMSCRIPTEN_KEEPALIVE
void web_init(int isMobile, int audioSampleRate) {
  g_quality = isMobile ? 0 : 1;
  g_lang = LANG_ZH; // Default: Traditional Chinese!
  core_init_luts();
  field_init();
  mats_init();
  jobs_init(1);
  mechs_build_all();
  units_models_build();
  props_models_build();
  buildings_models_build();
  synth_init_sr(audioSampleRate > 0 ? audioSampleRate : 48000);
  game_init_title();
  save_load_disk();
  game_apply_settings();
  memset(&g_web_in, 0, sizeof g_web_in);
  g_web_in.mouseSX = W * 0.4f;
  g_web_in.mouseSY = H * 0.5f;
  g_web_accum = 0.0f;
}

EMSCRIPTEN_KEEPALIVE
void web_set_input(float mx, float my, int fire1, int fire2, int jump, int dash, int pd, int xform, float aimX, float aimY) {
  g_web_in.moveX = mx; g_web_in.moveY = my;
  g_web_in.firePrimary = fire1; g_web_in.fireSecondary = fire2; g_web_in.jumpHold = jump;
  if (dash)  g_web_in.dashPress = 1;
  if (pd)    g_web_in.pdPress = 1;
  if (xform) g_web_in.transformPress = 1;
  g_web_in.mouseSX = clampf(aimX, 0.0f, (float)(W - 1));
  g_web_in.mouseSY = clampf(aimY, 0.0f, (float)(H - 1));
}

EMSCRIPTEN_KEEPALIVE
void web_step_and_render(float dtSec, float fpsNow) {
  if (dtSec > 0.065f) dtSec = 0.065f;
  if (dtSec < 0.001f) dtSec = 0.016f;
  float timeScale = g_game.slowMoTimer > 0.0f ? 0.35f : 1.0f;
  g_web_accum += dtSec * timeScale;
  int steps = 0;
  while (g_web_accum >= DT && steps < 2) {
    game_step(g_web_in);
    g_web_in.dashPress = 0; g_web_in.pdPress = 0; g_web_in.transformPress = 0;
    g_web_accum -= DT; steps++;
  }
  if (steps == 0 && g_game.state == GS_TITLE) game_step(g_web_in);
  game_render_world();
  hud_draw_all(fpsNow, g_web_in.mouseSX, g_web_in.mouseSY);
  post_pack_rgba();
}

EMSCRIPTEN_KEEPALIVE
void web_set_audio_sr(int sr) {
  if (sr >= 22050 && sr <= 96000 && sr != g_audio_sr) {
    int prevMusic = g_synth.musicEnabled, prevMuted = g_synth.muted;
    BgmTheme prevBgm = g_synth.bgmTheme;
    synth_init_sr(sr);
    g_synth.musicEnabled = prevMusic; g_synth.muted = prevMuted; g_synth.bgmTheme = prevBgm;
  }
}

EMSCRIPTEN_KEEPALIVE
float *web_render_audio(int nframes) {
  if (nframes > 4096) nframes = 4096;
  if (nframes < 1) return g_web_audio_buf;
  synth_render_frames(g_web_audio_buf, nframes);
  return g_web_audio_buf;
}

// Returns 1 if click was consumed by Red Alert right sidebar during GS_PLAYING
EMSCRIPTEN_KEEPALIVE
int web_click_sidebar(int sx, int sy) {
  if (g_game.state != GS_PLAYING) return 0;
  return hud_handle_sidebar_click(sx, sy);
}

EMSCRIPTEN_KEEPALIVE uint8_t *web_get_fb_ptr(void) { return (uint8_t *)out32; }
EMSCRIPTEN_KEEPALIVE int web_get_width(void)   { return W; }
EMSCRIPTEN_KEEPALIVE int web_get_height(void)  { return H; }
EMSCRIPTEN_KEEPALIVE int web_get_state(void)   { return (int)g_game.state; }
EMSCRIPTEN_KEEPALIVE int web_get_chassis(void) { return (int)g_pl.ch; }
EMSCRIPTEN_KEEPALIVE int web_get_tod(void)     { return (int)curTod; }
EMSCRIPTEN_KEEPALIVE int web_get_weather(void) { return (int)curWeather; }
EMSCRIPTEN_KEEPALIVE int web_get_altmode(void) { return g_pl.altMode ? (CHASSIS_SPECS[g_pl.ch].altForm + 1) : 0; }
EMSCRIPTEN_KEEPALIVE int web_get_quality(void) { return g_quality; }
EMSCRIPTEN_KEEPALIVE int web_get_ai(void)      { return g_game.autoPilot; }
EMSCRIPTEN_KEEPALIVE int web_get_music(void)   { return g_synth.musicEnabled; }
EMSCRIPTEN_KEEPALIVE int web_get_muted(void)   { return g_synth.muted; }
EMSCRIPTEN_KEEPALIVE int web_get_lang(void)    { return (int)g_lang; }
EMSCRIPTEN_KEEPALIVE int web_get_map(void)     { return g_game.mission; }
EMSCRIPTEN_KEEPALIVE int web_get_px(void)      { return (int)g_pl.x; }
EMSCRIPTEN_KEEPALIVE int web_get_py(void)      { return (int)g_pl.y; }
EMSCRIPTEN_KEEPALIVE int web_get_credits(void) { return g_game.credits; }
EMSCRIPTEN_KEEPALIVE int web_get_tab(void)     { return g_game.raTab; }

EMSCRIPTEN_KEEPALIVE
void web_cmd(int cmd, int arg) {
  switch (cmd) {
    case 1:
      synth_play(SFX_UI_CLICK, 0.7f, 0, 1.15f);
      game_start_mission(arg, g_pl.ch, TOD_DAY, 0);
      break;
    case 2: {
      int ci = ((arg % PLAYABLE_CHASSIS_COUNT) + PLAYABLE_CHASSIS_COUNT) % PLAYABLE_CHASSIS_COUNT;
      player_set_chassis((ChassisType)ci);
      game_toast_id(chassis_desc_id((ChassisType)ci), 2.4f);
      synth_play(SFX_UI_CLICK, 0.6f, 0, 0.9f + (ci % 6) * 0.08f);
    } break;
    case 3:
      core_set_tod((TimeOfDay)((curTod + 1) % TOD_COUNT));
      mats_update_tod();
      game_toast_id((StrId)(STR_TOD_TOAST_DAY + curTod), 1.8f);
      synth_play(SFX_UI_CLICK, 0.5f, 0, 1.15f);
      break;
    case 4:
      g_quality = (g_quality + 1) % 3;
      game_toast_id((StrId)(STR_QUAL_LOW + g_quality), 1.8f);
      synth_play(SFX_UI_CLICK, 0.5f, 0, 1.1f);
      break;
    case 5:
      g_game.autoPilot = !g_game.autoPilot;
      game_toast_id(g_game.autoPilot ? STR_TOAST_AI_ON : STR_TOAST_AI_OFF, 2.0f);
      synth_play(SFX_UI_CLICK, 0.55f, 0, 1.2f);
      break;
    case 6:
      g_synth.musicEnabled = !g_synth.musicEnabled;
      game_toast_id(g_synth.musicEnabled ? STR_BGM_ON : STR_BGM_OFF, 1.8f);
      synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f);
      break;
    case 7:
      g_synth.muted = !g_synth.muted;
      break;
    case 8:
      g_game.hideHud = !g_game.hideHud;
      break;
    case 9:
      if (g_game.state == GS_PLAYING) { g_game.state = GS_PAUSED; synth_play(SFX_UI_CLICK, 0.5f, 0, 0.9f); }
      else if (g_game.state == GS_PAUSED) { g_game.state = GS_PLAYING; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.1f); }
      break;
    case 10:
      if (g_game.state != GS_TITLE) game_start_mission(g_game.mission, g_pl.ch, curTod, 1);
      break;
    case 11:
      game_init_title();
  save_load_disk();
  game_apply_settings();
      break;
    case 12: {
      int cy = arg & 0xFFFF;
      if (g_game.state == GS_TITLE) {
        int ty, tboxH, by, rowH;
        hud_title_menu_metrics(&ty, &tboxH, &by, &rowH);
        int hit = -1;
        for (int i = 0; i < 7; i++) {
          int oy = by + 6 + i * rowH;
          if (cy >= oy - 3 && cy <= oy + rowH - 4) { hit = i; break; }
        }
        if (hit >= 0) {
          g_game.titleSel = hit;
          synth_play(SFX_UI_CLICK, 0.7f, 0, 1.15f);
          game_start_mission(hit, g_pl.ch, TOD_DAY, 0);
        }
      } else if (g_game.state == GS_VICTORY || g_game.state == GS_DEFEAT) {
        int nextM = (g_game.state == GS_VICTORY && g_game.mission < 6) ? (g_game.mission + 1) : g_game.mission;
        game_start_mission(nextM, g_pl.ch, TOD_DAY, 0);
      }
    } break;
    case 13:
      if (g_game.state == GS_VICTORY || g_game.state == GS_DEFEAT) {
        int nextM = (g_game.state == GS_VICTORY && g_game.mission < 6) ? (g_game.mission + 1) : g_game.mission;
        game_start_mission(nextM, g_pl.ch, TOD_DAY, 0);
      }
      break;
    case 14:
      if (g_game.state == GS_PLAYING) { g_game.wave++; spawn_mission_wave(g_game.mission, g_game.wave); }
      break;
    case 15:
      if (g_game.state == GS_TITLE) {
        g_game.titleSel = (g_game.titleSel + (arg < 0 ? 6 : 1)) % 7;
        synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f);
      }
      break;
    case 16:
      if (g_game.state == GS_TITLE) {
        synth_play(SFX_UI_CLICK, 0.7f, 0, 1.2f);
        game_start_mission(g_game.titleSel, g_pl.ch, TOD_DAY, 0);
      }
      break;
    case 17: {
      int m = ((arg % 7) + 7) % 7;
      game_start_mission(m, g_pl.ch, TOD_DAY, 0);
    } break;
    case 18:
      g_lang = (g_lang == LANG_ZH) ? LANG_EN : LANG_ZH;
      game_toast_id(STR_TOAST_LANG_SWITCH, 1.8f);
      synth_play(SFX_UI_CLICK, 0.55f, 0, 1.25f);
      break;
    case 19:
      // Cycle or set weather (Clear / Rain / Snow / Storm)!
      if (arg < 0) core_set_weather((WeatherType)((curWeather + 1) % WTH_COUNT));
      else core_set_weather((WeatherType)(arg % WTH_COUNT));
      mats_update_tod();
      game_toast_id((StrId)(STR_WTH_TOAST_CLEAR + curWeather), 2.2f);
      synth_play(SFX_UI_CLICK, 0.55f, 0, 1.15f);
      break;
    case 20:
      // Toggle 18-part Mech Transformation (Biped <-> Supersonic Aircraft)!
      if (g_game.state == GS_PLAYING) player_toggle_transform();
      break;
    case 21:
      // Switch Red Alert 4-Tab Sidebar (0=BUILD, 1=UNIT, 2=MECH, 3=SYS)!
      g_game.raTab = ((arg % 4) + 4) % 4;
      synth_play(SFX_UI_CLICK, 0.5f, 0, 1.05f + g_game.raTab * 0.08f);
      break;
    case 22: // Cycle 4 Weapons (Q / Wheel)
      if (g_game.state == GS_PLAYING) player_cycle_weapon(arg < 0 ? -1 : 1);
      break;
    case 23: // Trigger Chaff / Flare Decoys (Z)
      if (g_game.state == GS_PLAYING) player_trigger_flares();
      break;
    case 24: // Toggle Reactive Shield / I-Field Dome (X)
      if (g_game.state == GS_PLAYING) player_toggle_shield();
      break;
    case 25: // Quick-Build Arc/Tesla Coil (N)
      if (g_game.state == GS_PLAYING) ra_try_build(0);
      break;
    case 26: // Quick-Deploy Behemoth/Apocalypse Tank (J)
      if (g_game.state == GS_PLAYING) ra_try_deploy(0);
      break;
    case 27: // Quick-Deploy Recon UAV (K)
      if (g_game.state == GS_PLAYING) ra_try_deploy(7);
      break;
    case 28: // Cycle all 9 BGM themes (G)
      synth_set_bgm_theme((BgmTheme)((g_synth.bgmTheme + 1) % BGM_COUNT));
      synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.3f);
      break;
    default: break;
  }
}
