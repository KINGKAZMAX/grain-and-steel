// GRAIN & STEEL — 100% Pure-Code Procedural Voxel-Pixel 2.5D Mech Combat Game.
// Real-time SDL2 interactive host + Headless CLI mode for crisp screenshot & 1080p60 demo-reel rendering.
#include <SDL.h>
#include "game/hud.h"

static void sdl_audio_callback(void *userdata, Uint8 *stream, int len) {
  (void)userdata;
  int nframes = len / (int)(2 * sizeof(float));
  synth_render_frames((float *)stream, nframes);
}

static void write_wav_header(FILE *f, uint32_t totalFrames) {
  uint32_t dataBytes = totalFrames * 2 * sizeof(int16_t);
  uint32_t riffSize = 36 + dataBytes;
  uint16_t fmt = 1, ch = 2, align = 4, bits = 16;
  uint32_t sr = AUDIO_SR, byteRate = AUDIO_SR * 4, fmtSize = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&riffSize, 4, 1, f); fwrite("WAVE", 1, 4, f);
  fwrite("fmt ", 1, 4, f); fwrite(&fmtSize, 4, 1, f); fwrite(&fmt, 2, 1, f);
  fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&byteRate, 4, 1, f);
  fwrite(&align, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&dataBytes, 4, 1, f);
}

// Headless auto-battle video + live-synthesized audio export (for 1080p60 showcase trailer!)
static int run_headless_reel(const char *rawVideoPath, const char *wavPath, int totalFrames) {
  FILE *fv = fopen(rawVideoPath, "wb");
  FILE *fa = fopen(wavPath, "wb");
  if (!fv || !fa) { fprintf(stderr, "Failed to open output files\n"); return 1; }
  uint32_t audioPerFrame = AUDIO_SR / FPS; // 800 stereo frames per 60fps video frame
  write_wav_header(fa, (uint32_t)totalFrames * audioPerFrame);

  float audioBuf[800 * 2];
  int16_t pcmBuf[800 * 2];

  // Choreographed 5-act showcase: Base & Wheat + Supersonic SERAPHIM + Night Storm AETHER + Sunsea MONOCORN + Foundry Boss!
  int actLen = totalFrames / 5;
  if (actLen < 30) actLen = 30;

  g_lang = LANG_ZH;
  g_game.autoPilot = 1;
  g_game.hideHud = 0;
  g_game.showRadar = 1;
  game_start_mission(0, CHASSIS_STARBLADE, TOD_DAY, 1);
  g_game.raTab = 0;

  for (int f = 0; f < totalFrames; f++) {
    int act = f / actLen; if (act > 4) act = 4;
    int localF = f - act * actLen;
    if (localF == 0 && act > 0) {
      if (act == 1) {
        game_start_mission(0, CHASSIS_SERAPHIM, TOD_DAY, 1);
        g_game.raTab = 1;
        g_pl.x = 3580.0f; g_pl.y = 3380.0f; g_pl.yaw = -0.15f;
        player_toggle_transform();
      } else if (act == 2) {
        game_start_mission(6, CHASSIS_MONOCORN, TOD_NIGHT, 1);
        g_game.raTab = 0;
        g_pl.x = 3920.0f; g_pl.y = 2120.0f; g_pl.yaw = 1.57f;
        for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive && emechs[i].isBoss == 5) {
          emechs[i].x = 4040.0f; emechs[i].y = 2300.0f; break;
        }
      } else if (act == 3) {
        game_start_mission(4, CHASSIS_MONOCORN, TOD_DAY, 1);
        g_game.raTab = 3;
        g_pl.x = 4096.0f; g_pl.y = 3420.0f;
        spawn_emech(CHASSIS_BOSS_PHARAOH, 4320.0f, 3180.0f, 2);
      } else {
        game_start_mission(5, CHASSIS_COMET, TOD_DUSK, 1);
        g_game.raTab = 0;
        g_pl.x = 4096.0f; g_pl.y = 2480.0f;
        player_toggle_transform();
        spawn_emech(CHASSIS_BOSS_VULCAN, 4096.0f, 2180.0f, 3);
      }
      g_game.camFX = g_pl.x; g_game.camFY = g_pl.y - 24.0f;
    }
    fadeK = minf(1.0f, localF / 18.0f) * minf(1.0f, (actLen - localF) / 18.0f);

    PlayerInput in; memset(&in, 0, sizeof in);
    if (act == 1 || act == 4) in.jumpHold = 1;
    if (act == 0 && (localF == 45 || localF == 110)) {
      fx_tesla_arc(v3(3605, 3470, 52), v3(3880, 3410, 18));
      fx_prism_beam(v3(3760, 3470, 52), v3(3940, 3380, 18));
    }
    game_step(in);
    game_render_world();
    hud_draw_all(60.0f, W * 0.5f, H * 0.5f);
    fwrite(out8, 1, W * H * 3, fv);

    synth_render_frames(audioBuf, (int)audioPerFrame);
    for (int k = 0; k < (int)(audioPerFrame * 2); k++) {
      float s = clampf(audioBuf[k], -1.0f, 1.0f);
      pcmBuf[k] = (int16_t)(s * 32767.0f);
    }
    fwrite(pcmBuf, sizeof(int16_t), audioPerFrame * 2, fa);
    if ((f % 120) == 0) fprintf(stderr, "[reel] frame %d / %d\n", f, totalFrames);
  }
  fclose(fv); fclose(fa);
  fprintf(stderr, "[reel] complete: %s + %s\n", rawVideoPath, wavPath);
  return 0;
}

int main(int argc, char **argv) {
  core_init_luts();
  field_init();
  mats_init();
  jobs_init(0);
  mechs_build_all();
  units_models_build();
  props_models_build();
  buildings_models_build();
  synth_init();
  steam_init(0);
  save_load_disk();
  game_apply_settings();

  // Optional CLI Headless Reel / Demo Exporter: ./grain_and_steel --reel raw.rgb audio.wav [seconds]
  if (argc >= 4 && strcmp(argv[1], "--reel") == 0) {
    int secs = argc >= 5 ? atoi(argv[4]) : 18;
    if (secs < 3) secs = 3; if (secs > 60) secs = 60;
    int rc = run_headless_reel(argv[2], argv[3], secs * FPS);
    synth_shutdown(); jobs_shutdown();
    return rc;
  }

  // ---- Interactive SDL2 Game Host
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) < 0) {
    fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
    return 1;
  }
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0"); // Strict Nearest-Neighbor pixel crispness!

  SDL_Window *win = SDL_CreateWindow(
    "GRAIN & STEEL // 100% Procedural Voxel-Pixel Mech Combat",
    SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
    W * 2, H * 2,
    SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
  );
  if (!win) { fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError()); return 1; }

  SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
  SDL_RenderSetLogicalSize(ren, W, H);
  SDL_RenderSetIntegerScale(ren, SDL_FALSE);

  SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, W, H);

  // Open 48kHz Stereo Float32 Real-Time Procedural Audio Device
  SDL_AudioSpec want, have;
  SDL_zero(want);
  want.freq = AUDIO_SR;
  want.format = AUDIO_F32SYS;
  want.channels = 2;
  want.samples = 512; // ~10.6ms ultra-low latency
  want.callback = sdl_audio_callback;
  SDL_AudioDeviceID audioDev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
  if (audioDev != 0) SDL_PauseAudioDevice(audioDev, 0);

  SDL_GameController *pad = NULL;
  for (int i = 0; i < SDL_NumJoysticks(); i++) {
    if (SDL_IsGameController(i)) { pad = SDL_GameControllerOpen(i); break; }
  }
  game_init_title();

  int running = 1;
  int fullscreen = 0;
  int shotCounter = 1;
  float mouseSX = W * 0.5f, mouseSY = H * 0.5f;
  int lmb = 0, rmb = 0;
  Uint64 freq = SDL_GetPerformanceFrequency();
  Uint64 prevTick = SDL_GetPerformanceCounter();
  double accum = 0.0;
  float fpsSmooth = 60.0f;

  while (running) {
    int dashPress = 0, pdPress = 0, xformPress = 0, flarePress = 0, shieldToggle = 0, weaponCycle = 0;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
      if (ev.type == SDL_QUIT) { running = 0; }
      else if (ev.type == SDL_CONTROLLERDEVICEADDED && !pad && SDL_IsGameController(ev.cdevice.which)) {
        pad = SDL_GameControllerOpen(ev.cdevice.which);
      } else if (ev.type == SDL_CONTROLLERDEVICEREMOVED && pad) {
        if (SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pad)) == ev.cdevice.which) {
          SDL_GameControllerClose(pad); pad = NULL;
        }
      } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
        SDL_GameControllerButton b = (SDL_GameControllerButton)ev.cbutton.button;
        if (g_game.state == GS_TITLE) {
          if (b == SDL_CONTROLLER_BUTTON_DPAD_UP)   { g_game.titleSel = (g_game.titleSel + 6) % 7; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f); }
          if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) { g_game.titleSel = (g_game.titleSel + 1) % 7; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f); }
          if (b == SDL_CONTROLLER_BUTTON_A || b == SDL_CONTROLLER_BUTTON_START) game_start_mission(g_game.titleSel, g_pl.ch, TOD_DAY, 0);
        } else if (g_game.state == GS_PLAYING) {
          if (b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER)  xformPress = 1;
          if (b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) pdPress = 1;
          if (b == SDL_CONTROLLER_BUTTON_B) flarePress = 1;
          if (b == SDL_CONTROLLER_BUTTON_X) shieldToggle = 1;
          if (b == SDL_CONTROLLER_BUTTON_Y) weaponCycle = 1;
          if (b == SDL_CONTROLLER_BUTTON_DPAD_LEFT)  { int ci = ((int)g_pl.ch + PLAYABLE_CHASSIS_COUNT - 1) % PLAYABLE_CHASSIS_COUNT; player_set_chassis((ChassisType)ci); }
          if (b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) { int ci = ((int)g_pl.ch + 1) % PLAYABLE_CHASSIS_COUNT; player_set_chassis((ChassisType)ci); }
          if (b == SDL_CONTROLLER_BUTTON_DPAD_UP)    { g_game.raTab = (g_game.raTab + 1) % 4; }
          if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN)  { ra_try_deploy(0); }
          if (b == SDL_CONTROLLER_BUTTON_BACK)       { core_set_weather((WeatherType)((curWeather + 1) % WTH_COUNT)); mats_update_tod(); }
          if (b == SDL_CONTROLLER_BUTTON_START)      { g_game.state = GS_PAUSED; g_game.pauseSubMenu = 0; }
        } else if (g_game.state == GS_PAUSED) {
          if (b == SDL_CONTROLLER_BUTTON_START || b == SDL_CONTROLLER_BUTTON_B) {
            if (g_game.pauseSubMenu > 0) g_game.pauseSubMenu = 0;
            else g_game.state = GS_PLAYING;
          }
        }
      } else if (ev.type == SDL_MOUSEWHEEL && g_game.state == GS_PLAYING) {
        if (ev.wheel.y > 0) weaponCycle = 1;
        else if (ev.wheel.y < 0) weaponCycle = -1;
      } else if (ev.type == SDL_MOUSEMOTION) {
        mouseSX = clampf((float)ev.motion.x, 0.0f, (float)(W - 1));
        mouseSY = clampf((float)ev.motion.y, 0.0f, (float)(H - 1));
      } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
        if (ev.button.button == SDL_BUTTON_LEFT) {
          if (g_game.state == GS_TITLE) {
            int ty, tboxH, by, rowH;
            hud_title_menu_metrics(&ty, &tboxH, &by, &rowH);
            for (int i = 0; i < 7; i++) {
              int oy = by + 6 + i * rowH;
              if (mouseSY >= oy - 3 && mouseSY <= oy + rowH - 4) { g_game.titleSel = i; break; }
            }
            synth_play(SFX_UI_CLICK, 0.7f, 0.0f, 1.1f);
            game_start_mission(g_game.titleSel, g_pl.ch, TOD_DAY, 0);
          } else if (g_game.state == GS_PLAYING && hud_handle_sidebar_click((int)mouseSX, (int)mouseSY)) {
            // Consumed by Red Alert right sidebar!
          } else {
            lmb = 1;
          }
        }
        if (ev.button.button == SDL_BUTTON_RIGHT) rmb = 1;
      } else if (ev.type == SDL_MOUSEBUTTONUP) {
        if (ev.button.button == SDL_BUTTON_LEFT) lmb = 0;
        if (ev.button.button == SDL_BUTTON_RIGHT) rmb = 0;
      } else if (ev.type == SDL_KEYDOWN && !ev.key.repeat) {
        SDL_Keycode k = ev.key.keysym.sym;
        if (k == SDLK_F11) {
          fullscreen = !fullscreen;
          SDL_SetWindowFullscreen(win, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
        } else if (k == SDLK_F12) {
          char path[128];
          snprintf(path, sizeof path, "captures/screenshot_%03d_1080p.ppm", shotCounter++);
          write_ppm_scaled(path, 4);
          synth_play(SFX_UI_CLICK, 0.6f, 0.0f, 1.4f);
        } else if (k == SDLK_l) {
          g_lang = (g_lang == LANG_ZH) ? LANG_EN : LANG_ZH;
          g_save.cfg.lang = (g_lang == LANG_EN) ? 1 : 0; save_write_disk();
          game_toast_id(STR_TOAST_LANG_SWITCH, 1.8f);
          synth_play(SFX_UI_CLICK, 0.55f, 0.0f, 1.25f);
        } else if (k == SDLK_b) {
          g_synth.musicEnabled = !g_synth.musicEnabled;
          g_save.cfg.musicEnabled = g_synth.musicEnabled; save_write_disk();
          game_toast_id(g_synth.musicEnabled ? STR_BGM_ON : STR_BGM_OFF, 1.8f);
          synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.0f);
        } else if (k == SDLK_g && g_game.state == GS_PLAYING) {
          synth_set_bgm_theme((BgmTheme)((g_synth.bgmTheme + 1) % BGM_COUNT));
          synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.3f);
        } else if (k == SDLK_h) {
          g_game.hideHud = !g_game.hideHud;
        } else if (k == SDLK_TAB) {
          if (g_game.state == GS_PLAYING) {
            g_game.showRadar = 1;
            g_game.raTab = (g_game.raTab + 1) % 4;
            synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.05f + g_game.raTab * 0.06f);
          } else g_game.showRadar = !g_game.showRadar;
        } else if (k == SDLK_t) {
          core_set_tod((TimeOfDay)((curTod + 1) % TOD_COUNT));
          mats_update_tod();
          game_toast_id((StrId)(STR_TOD_TOAST_DAY + curTod), 1.8f);
          synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.15f);
        } else if (k == SDLK_v) {
          core_set_weather((WeatherType)((curWeather + 1) % WTH_COUNT));
          mats_update_tod();
          game_toast_id((StrId)(STR_WTH_TOAST_CLEAR + curWeather), 2.2f);
          synth_play(SFX_UI_CLICK, 0.55f, 0.0f, 1.15f);
        } else if (k == SDLK_f && g_game.state == GS_PLAYING) {
          xformPress = 1;
        } else if ((k >= SDLK_1 && k <= SDLK_6) || (k >= SDLK_7 && k <= SDLK_9) || k == SDLK_0 || k == SDLK_MINUS || k == SDLK_EQUALS) {
          int ci = (k >= SDLK_1 && k <= SDLK_9) ? (int)(k - SDLK_1) : (k == SDLK_0 ? 9 : (k == SDLK_MINUS ? 10 : 11));
          player_set_chassis((ChassisType)ci);
          game_toast_id(chassis_desc_id((ChassisType)ci), 2.4f);
          synth_play(SFX_UI_CLICK, 0.6f, 0.0f, 0.9f + (ci % 6) * 0.08f);
        } else if (k == SDLK_LEFTBRACKET || k == SDLK_RIGHTBRACKET) {
          int delta = (k == SDLK_LEFTBRACKET) ? (PLAYABLE_CHASSIS_COUNT - 1) : 1;
          int ci = ((int)g_pl.ch + delta) % PLAYABLE_CHASSIS_COUNT;
          player_set_chassis((ChassisType)ci);
          game_toast_id(chassis_desc_id((ChassisType)ci), 2.4f);
          synth_play(SFX_UI_CLICK, 0.6f, 0.0f, 0.95f + (ci % 6) * 0.06f);
        } else if (k == SDLK_o && g_game.state != GS_TITLE) {
          g_game.autoPilot = !g_game.autoPilot;
          game_toast_id(g_game.autoPilot ? STR_TOAST_AI_ON : STR_TOAST_AI_OFF, 2.2f);
          synth_play(SFX_UI_CLICK, 0.55f, 0.0f, 1.2f);
        }

        if (g_game.state == GS_TITLE) {
          if (k == SDLK_UP || k == SDLK_w)   { g_game.titleSel = (g_game.titleSel + 6) % 7; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f); }
          if (k == SDLK_DOWN || k == SDLK_s) { g_game.titleSel = (g_game.titleSel + 1) % 7; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.0f); }
          if (k == SDLK_RETURN || k == SDLK_SPACE) {
            synth_play(SFX_UI_CLICK, 0.7f, 0, 1.2f);
            game_start_mission(g_game.titleSel, g_pl.ch, TOD_DAY, 0);
          }
          if (k == SDLK_ESCAPE) running = 0;
        } else if (g_game.state == GS_PLAYING) {
          if (k == SDLK_ESCAPE || k == SDLK_p) { g_game.state = GS_PAUSED; g_game.pauseSubMenu = 0; synth_play(SFX_UI_CLICK, 0.5f, 0, 0.9f); }
          if (k == SDLK_LSHIFT || k == SDLK_RSHIFT) dashPress = 1;
          if (k == SDLK_e) pdPress = 1;
          if (k == SDLK_q) weaponCycle = 1;
          if (k == SDLK_z) flarePress = 1;
          if (k == SDLK_x) shieldToggle = 1;
          if (k == SDLK_n) ra_try_build(0);   // Quick-Build Arc/Tesla Coil!
          if (k == SDLK_j) ra_try_deploy(0);  // Quick-Deploy Behemoth/Apocalypse Tank!
          if (k == SDLK_k) ra_try_deploy(7);  // Quick-Deploy Recon UAV!
          if (k >= SDLK_F1 && k <= SDLK_F7) { game_start_mission((int)(k - SDLK_F1), g_pl.ch, TOD_DAY, 0); }
        } else if (g_game.state == GS_PAUSED) {
          if (g_game.pauseSubMenu == 1) {
            if (k == SDLK_ESCAPE || k == SDLK_p || k == SDLK_s) g_game.pauseSubMenu = 0;
            if (k == SDLK_UP || k == SDLK_w) g_game.settingsSel = (g_game.settingsSel + 7) % 8;
            if (k == SDLK_DOWN) g_game.settingsSel = (g_game.settingsSel + 1) % 8;
            int adj = (k == SDLK_RIGHT || k == SDLK_d ? 1 : (k == SDLK_LEFT || k == SDLK_a ? -1 : 0));
            if (adj != 0) {
              int r = g_game.settingsSel;
              if (r == 0) g_save.cfg.masterVol = (int)clampf(g_save.cfg.masterVol + adj * 10, 0, 100);
              else if (r == 1) g_save.cfg.sfxVol = (int)clampf(g_save.cfg.sfxVol + adj * 10, 0, 100);
              else if (r == 2) g_save.cfg.bgmVol = (int)clampf(g_save.cfg.bgmVol + adj * 10, 0, 100);
              else if (r == 3) g_save.cfg.difficulty = (g_save.cfg.difficulty + adj + 3) % 3;
              else if (r == 4) g_save.cfg.shakePct = (int)clampf(g_save.cfg.shakePct + adj * 10, 0, 100);
              else if (r == 5) g_save.cfg.flashPct = (int)clampf(g_save.cfg.flashPct + adj * 10, 0, 100);
              else if (r == 6) g_save.cfg.colorblindMode = !g_save.cfg.colorblindMode;
              else if (r == 7) g_save.cfg.showFps = !g_save.cfg.showFps;
              game_apply_settings(); save_write_disk();
              synth_play(SFX_UI_CLICK, 0.5f, 0.0f, 1.1f);
            }
          } else if (g_game.pauseSubMenu == 2 || g_game.pauseSubMenu == 3) {
            if (k == SDLK_ESCAPE || k == SDLK_p || k == SDLK_a || k == SDLK_k) g_game.pauseSubMenu = 0;
          } else {
            if (k == SDLK_ESCAPE || k == SDLK_p) { g_game.state = GS_PLAYING; synth_play(SFX_UI_CLICK, 0.5f, 0, 1.1f); }
            if (k == SDLK_s) { g_game.pauseSubMenu = 1; g_game.settingsSel = 0; }
            if (k == SDLK_a) g_game.pauseSubMenu = 2;
            if (k == SDLK_k) g_game.pauseSubMenu = 3;
            if (k == SDLK_r) game_start_mission(g_game.mission, g_pl.ch, curTod, 1);
            if (k == SDLK_m) game_init_title();
          }
        } else if (g_game.state == GS_VICTORY || g_game.state == GS_DEFEAT) {
          if (k == SDLK_RETURN) {
            int nextM = (g_game.state == GS_VICTORY && g_game.mission < 6) ? (g_game.mission + 1) : g_game.mission;
            game_start_mission(nextM, g_pl.ch, TOD_DAY, 0);
          }
          if (k == SDLK_r) game_start_mission(g_game.mission, g_pl.ch, curTod, 1);
          if (k == SDLK_m || k == SDLK_ESCAPE) game_init_title();
        }
      }
    }

    // Hide OS cursor during active manual gameplay so our crisp pixel targeting reticle shines!
    SDL_ShowCursor((g_game.state == GS_PLAYING && !g_game.autoPilot) ? SDL_DISABLE : SDL_ENABLE);

    const Uint8 *ks = SDL_GetKeyboardState(NULL);
    PlayerInput in;
    memset(&in, 0, sizeof in);
    in.moveX = (ks[SDL_SCANCODE_D] || ks[SDL_SCANCODE_RIGHT] ? 1 : 0) - (ks[SDL_SCANCODE_A] || ks[SDL_SCANCODE_LEFT] ? 1 : 0);
    in.moveY = (ks[SDL_SCANCODE_S] || ks[SDL_SCANCODE_DOWN]  ? 1 : 0) - (ks[SDL_SCANCODE_W] || ks[SDL_SCANCODE_UP]   ? 1 : 0);
    in.firePrimary = lmb;
    in.fireSecondary = rmb;
    in.jumpHold = ks[SDL_SCANCODE_SPACE] ? 1 : 0;
    // Merge SDL2 GameController / Steam Deck analog sticks & triggers!
    if (pad) {
      float lx = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX) / 32767.0f;
      float ly = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0f;
      float rx = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_RIGHTX) / 32767.0f;
      float ry = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_RIGHTY) / 32767.0f;
      if (fabsf(lx) > 0.16f) in.moveX = lx;
      if (fabsf(ly) > 0.16f) in.moveY = ly;
      if (fabsf(rx) > 0.18f || fabsf(ry) > 0.18f) {
        mouseSX = clampf(mouseSX + rx * 4.5f, 0.0f, (float)(W - 1));
        mouseSY = clampf(mouseSY + ry * 4.5f, 0.0f, (float)(H - 1));
      }
      if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 8000) in.firePrimary = 1;
      if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT)  > 8000) in.fireSecondary = 1;
      if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_A)) in.jumpHold = 1;
    }
    in.dashPress = dashPress;
    in.pdPress = pdPress;
    in.flarePress = flarePress;
    in.shieldToggle = shieldToggle;
    in.weaponCycle = weaponCycle;
    in.transformPress = xformPress;
    in.mouseSX = mouseSX;
    in.mouseSY = mouseSY;
    steam_run_callbacks();

    Uint64 nowTick = SDL_GetPerformanceCounter();
    double dtReal = (double)(nowTick - prevTick) / (double)freq;
    prevTick = nowTick;
    if (dtReal > 0.08) dtReal = 0.08;
    float timeScale = g_game.slowMoTimer > 0.0f ? 0.35f : 1.0f;
    accum += dtReal * timeScale;

    int steps = 0;
    while (accum >= DT && steps < 3) {
      game_step(in);
      in.dashPress = 0; in.pdPress = 0; in.flarePress = 0; in.shieldToggle = 0; in.weaponCycle = 0; in.transformPress = 0;
      accum -= DT; steps++;
    }
    if (pad && g_game.rumbleReq > 0) {
      Uint16 amp = (g_game.rumbleReq >= 2) ? 0xB000 : 0x4000;
      SDL_GameControllerRumble(pad, amp, amp, g_game.rumbleReq >= 2 ? 220 : 80);
      g_game.rumbleReq = 0;
    }
    if (steps == 0 && g_game.state == GS_TITLE) game_step(in);

    Uint64 r0 = SDL_GetPerformanceCounter();
    game_render_world();
    hud_draw_all(fpsSmooth, mouseSX, mouseSY);
    post_pack_rgba();
    double renderMs = (double)(SDL_GetPerformanceCounter() - r0) * 1000.0 / (double)freq;
    float instFps = (float)(1000.0 / maxf(1.0, renderMs));
    fpsSmooth = lerpf(fpsSmooth, minf(99.0f, instFps), 0.08f);

    SDL_UpdateTexture(tex, NULL, out32, W * (int)sizeof(uint32_t));
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, NULL, NULL);
    SDL_RenderPresent(ren);
  }

  if (pad) SDL_GameControllerClose(pad);
  if (audioDev != 0) SDL_CloseAudioDevice(audioDev);
  steam_shutdown();
  SDL_DestroyTexture(tex);
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  synth_shutdown();
  jobs_shutdown();
  return 0;
}
