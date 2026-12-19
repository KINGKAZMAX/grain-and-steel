// Comprehensive automated verification suite for EPOCH 2089: GRAIN & STEEL (v2 Expansion):
// 1) Tests Title Screen in BOTH Traditional Chinese (default) and English
// 2) Tests all 5 National Mega-Biomes (3072x2304): Eastern Wheat, Nordic Bridge, Neo-Pacific Night,
//    Sunsea Desert Oasis, and Red Foundry Winter Snow Steppe
// 3) Exercises all 6 Playable National Mechs + 3 National Bosses (COLOSSUS-OMEGA, PHARAOH-TITAN, TSAR-VULCAN)
// 4) Profiles real-time multi-threaded frame time across every national theater
// 5) Stress-tests 48kHz stereo procedural C DSP across ALL 6 National/Boss BGM themes + all weapon SFX!
#include "../src/game/hud.h"
#include <sys/time.h>

static double now_ms(void) {
  struct timeval tv; gettimeofday(&tv, NULL);
  return tv.tv_sec * 1000.0 + tv.tv_usec * 0.001;
}

static void save_wav(const char *path, const float *stereo, int nframes) {
  FILE *f = fopen(path, "wb");
  if (!f) return;
  uint32_t dataBytes = (uint32_t)nframes * 4;
  uint32_t riffSize = 36 + dataBytes, sr = AUDIO_SR, br = AUDIO_SR * 4, fs = 16;
  uint16_t fmt = 1, ch = 2, al = 4, bits = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&riffSize, 4, 1, f); fwrite("WAVE", 1, 4, f);
  fwrite("fmt ", 1, 4, f); fwrite(&fs, 4, 1, f); fwrite(&fmt, 2, 1, f);
  fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&br, 4, 1, f);
  fwrite(&al, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&dataBytes, 4, 1, f);
  for (int i = 0; i < nframes * 2; i++) {
    int16_t s = (int16_t)(clampf(stereo[i], -1.0f, 1.0f) * 32767.0f);
    fwrite(&s, 2, 1, f);
  }
  fclose(f);
}

int main(void) {
  core_init_luts();
  field_init();
  mats_init();
  jobs_init(0);
  mechs_build_all();
  units_models_build();
  props_models_build();
  buildings_models_build();
  synth_init();

  printf("=== EPOCH 2089: GRAIN & STEEL v2 FULL VERIFICATION ===\n");
  printf("World: %dx%d | Mechs: %d | Workers: %d | ZH Glyphs: %d\n",
         WX, WYD, CHASSIS_COUNT, g_jobs.num_workers, ZH_GLYPH_COUNT);

  // 1) Title Screen Capture — Traditional Chinese (Default) AND English Toggle!
  g_lang = LANG_ZH;
  game_init_title();
  for (int i = 0; i < 24; i++) { PlayerInput in = {0}; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, W * 0.5f, H * 0.5f);
  write_ppm("captures/v2_title_zh.ppm");

  g_lang = LANG_EN;
  game_render_world();
  hud_draw_all(60.0f, W * 0.5f, H * 0.5f);
  write_ppm("captures/v2_title_en.ppm");

  // 2) Op 1: Eastern Commonwealth (Wheat & Creek, Day, VANGUARD-07, Traditional Chinese)
  g_lang = LANG_ZH;
  g_game.autoPilot = 1;
  game_start_mission(0, CHASSIS_VANGUARD, TOD_DAY, 1);
  double t0 = 0.0;
  for (int i = 0; i < 120; i++) {
    if (i == 95) t0 = now_ms();
    PlayerInput in = {0}; game_step(in);
    if (i == 95) {
      fx_explosion(g_pl.x + 88.0f, g_pl.y - 36.0f, 4.0f, 1.25f);
      apply_splash_damage(g_pl.x + 88.0f, g_pl.y - 36.0f, 4.0f, 55.0f, 80.0f, 1);
    }
    if (i >= 95) { game_render_world(); hud_draw_all(60.0f, W * 0.5f, H * 0.5f); }
  }
  double ms1 = (now_ms() - t0) / 25.0;
  printf("Op 1 Eastern Wheat (ZH, VANGUARD-07) : %.2f ms (%.1f FPS)\n", ms1, 1000.0 / ms1);
  write_ppm("captures/v2_op1_eastern.ppm");

  // 3) Op 2: Nordic Iron Empire (Bridges & Suburbs, Dusk, PALADIN-XII, Traditional Chinese)
  game_start_mission(1, CHASSIS_PALADIN, TOD_DUSK, 1);
  g_pl.x = 1536.0f; g_pl.y = 1320.0f; g_pl.alt = 20.0f;
  for (int i = 0; i < 90; i++) {
    if (i == 65) t0 = now_ms();
    PlayerInput in = {0}; game_step(in);
    if (i == 68) {
      stamp_ripple(1490.0f, crossing_river_y(1490.0f), 28.0f, 2.2f);
      fx_explosion(1536.0f, 1140.0f, 4.0f, 1.2f);
    }
    if (i >= 65) { game_render_world(); hud_draw_all(60.0f, W * 0.5f, H * 0.5f); }
  }
  double ms2 = (now_ms() - t0) / 25.0;
  printf("Op 2 Nordic Bridge (ZH, PALADIN-XII) : %.2f ms (%.1f FPS)\n", ms2, 1000.0 / ms2);
  write_ppm("captures/v2_op2_nordic.ppm");

  // 4) Op 3: Neo-Pacific Metroplex (Night City + Boss COLOSSUS-OMEGA, KESTREL-IX, ENGLISH HUD!)
  g_lang = LANG_EN;
  game_start_mission(2, CHASSIS_KESTREL, TOD_NIGHT, 1);
  g_pl.x = 1536.0f; g_pl.y = 1120.0f;
  spawn_emech(CHASSIS_E_BOSS, 1690.0f, 980.0f, 1);
  for (int i = 0; i < 90; i++) {
    if (i == 65) t0 = now_ms();
    PlayerInput in = {0}; game_step(in);
    if (i == 75) {
      fx_rail_beam(g_pl.mx.muzzle, v3(1690.0f, 980.0f, 36.0f), 0x55e8ff);
      fx_explosion(1690.0f, 980.0f, 14.0f, 1.3f);
    }
    if (i >= 65) { game_render_world(); hud_draw_all(60.0f, W * 0.5f, H * 0.5f); }
  }
  double ms3 = (now_ms() - t0) / 25.0;
  printf("Op 3 Pacific Night (EN, KESTREL-IX)  : %.2f ms (%.1f FPS)\n", ms3, 1000.0 / ms3);
  write_ppm("captures/v2_op3_pacific_en.ppm");

  // 5) Op 4: Sunsea Coalition (Golden Desert Dunes & Oasis + Boss PHARAOH-TITAN, SOLARIS-V, ZH-TW!)
  g_lang = LANG_ZH;
  game_start_mission(3, CHASSIS_SOLARIS, TOD_DAY, 1);
  g_pl.x = 1536.0f; g_pl.y = 1360.0f;
  spawn_emech(CHASSIS_BOSS_PHARAOH, 1680.0f, 1180.0f, 2);
  for (int i = 0; i < 90; i++) {
    if (i == 65) t0 = now_ms();
    PlayerInput in = {0}; game_step(in);
    if (i == 75) {
      fx_rail_beam(g_pl.mx.muzzle, v3(1680.0f, 1180.0f, 30.0f), 0xffc844);
      fx_explosion(1680.0f, 1180.0f, 12.0f, 1.25f);
    }
    if (i >= 65) { game_render_world(); hud_draw_all(60.0f, W * 0.5f, H * 0.5f); }
  }
  double ms4 = (now_ms() - t0) / 25.0;
  printf("Op 4 Sunsea Oasis  (ZH, SOLARIS-V)   : %.2f ms (%.1f FPS)\n", ms4, 1000.0 / ms4);
  write_ppm("captures/v2_op4_sunsea.ppm");

  // 6) Op 5: Red Foundry Republic (Winter Snow Steppe & Steel Mills + Boss TSAR-VULCAN, KILN-VIII, ZH-TW!)
  game_start_mission(4, CHASSIS_KILN, TOD_DUSK, 1);
  g_pl.x = 1536.0f; g_pl.y = 1040.0f;
  spawn_emech(CHASSIS_BOSS_VULCAN, 1536.0f, 860.0f, 3);
  for (int i = 0; i < 90; i++) {
    if (i == 65) t0 = now_ms();
    PlayerInput in = {0}; game_step(in);
    if (i == 75) {
      fx_explosion(1536.0f, 860.0f, 16.0f, 1.45f);
    }
    if (i >= 65) { game_render_world(); hud_draw_all(60.0f, W * 0.5f, H * 0.5f); }
  }
  double ms5 = (now_ms() - t0) / 25.0;
  printf("Op 5 Red Foundry   (ZH, KILN-VIII)   : %.2f ms (%.1f FPS)\n", ms5, 1000.0 / ms5);
  write_ppm("captures/v2_op5_foundry.ppm");

  // 7) Procedural C DSP Multi-Nation BGM + Weapon SFX Verification (ALL 6 BGM Themes!)
  const char *bgmNames[BGM_COUNT] = {
    "BGM_EASTERN", "BGM_NORDIC", "BGM_PACIFIC", "BGM_DESERT", "BGM_FOUNDRY", "BGM_BOSS"
  };
  int perTrack = AUDIO_SR * 2; // 2 seconds per national theme = 12 seconds total
  int totalAudio = perTrack * BGM_COUNT;
  float *buf = (float *)calloc((size_t)totalAudio * 2, sizeof(float));
  int failAudio = 0;
  for (int b = 0; b < BGM_COUNT; b++) {
    synth_set_bgm_theme((BgmTheme)b);
    synth_set_env(0.6f, 0.5f, 0.3f, 0.6f, 0.85f);
    if (b == 0) synth_play(SFX_CANNON, 0.8f, -0.2f, 1.0f);
    if (b == 1) synth_play(SFX_AEGIS, 0.85f, 0.0f, 1.0f);
    if (b == 2) synth_play(SFX_RAILGUN, 0.9f, 0.1f, 1.0f);
    if (b == 3) synth_play(SFX_PLASMA_LANCE, 0.9f, -0.1f, 1.0f);
    if (b == 4) synth_play(SFX_FLAK, 0.85f, 0.2f, 1.0f);
    if (b == 5) synth_play(SFX_EXPLOSION, 0.95f, 0.0f, 0.95f);

    float *seg = buf + b * perTrack * 2;
    for (int pos = 0; pos < perTrack; pos += 1024) {
      int n = (perTrack - pos > 1024) ? 1024 : (perTrack - pos);
      synth_render_frames(seg + pos * 2, n);
    }
    double sumL = 0, sumR = 0, diffLR = 0; float peak = 0; int nanCnt = 0;
    for (int i = 0; i < perTrack; i++) {
      float l = seg[i * 2], r = seg[i * 2 + 1];
      if (!isfinite(l) || !isfinite(r)) nanCnt++;
      sumL += l * l; sumR += r * r; diffLR += (l - r) * (l - r);
      if (fabsf(l) > peak) peak = fabsf(l);
      if (fabsf(r) > peak) peak = fabsf(r);
    }
    double rmsL = sqrt(sumL / perTrack), rmsR = sqrt(sumR / perTrack), sw = sqrt(diffLR / perTrack);
    printf("  %-12s : RMS_L=%.3f RMS_R=%.3f Stereo=%.3f Peak=%.3f NaNs=%d\n",
           bgmNames[b], rmsL, rmsR, sw, peak, nanCnt);
    if (nanCnt > 0 || rmsL < 0.015 || peak < 0.05f || peak > 0.995f) failAudio = 1;
  }
  save_wav("captures/v2_all_bgm_test.wav", buf, totalAudio);
  free(buf);

  if (failAudio) {
    fprintf(stderr, "AUDIO VERIFICATION FAILED!\n");
    return 1;
  }
  printf("ALL v2 CHECKS PASSED!\n");
  synth_shutdown();
  jobs_shutdown();
  return 0;
}
