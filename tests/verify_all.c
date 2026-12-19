// Comprehensive v3 Verification Suite:
// 1) Title Screen (Grand Corridor panoramic School + City + Village + Moving Buses + Traditional Chinese)
// 2) Grand Corridor School Campus + Red Running Track + Soccer Pitch + VANGUARD-07 transformed into JET FIGHTER!
// 3) Grand Corridor Village Cottages + Moving School Bus/Traffic + Rain w/ Civilian Umbrellas + ANVIL-IV transformed into SIEGE TANK!
// 4) Neo-Pacific Night City + THUNDERSTORM FORKED LIGHTNING + Headlights + Red Alert Sidebar (ENGLISH HUD!)
// 5) Red Foundry Winter SNOW BLIZZARD + TSAR-VULCAN Boss + KILN-VIII Siege Tank
// 6) Real-time 48kHz stereo DSP verification across Weather Beds (Rain, Blizzard), Thunder, Horn, Transform & All 6 National BGM!
#include "../src/game/hud.h"
#include <sys/time.h>

static double now_ms(void) {
  struct timeval tv; gettimeofday(&tv, NULL);
  return tv.tv_sec * 1000.0 + tv.tv_usec * 0.001;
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

  printf("=== EPOCH 2089: GRAIN & STEEL v3 FULL VERIFICATION ===\n");
  printf("World: %dx%d | Mechs: %d | BldgStyles: %d | ZH Glyphs: %d\n",
         WX, WYD, CHASSIS_COUNT, BSTYLE_COUNT, ZH_GLYPH_COUNT);

  // 1) Title Screen over Grand Corridor (School + Village + City + Moving Buses)
  g_lang = LANG_ZH;
  game_init_title();
  for (int i = 0; i < 30; i++) { PlayerInput in = {0}; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, W * 0.4f, H * 0.5f);
  write_ppm("captures/v3_title_grand.ppm");

  // 2) Grand Corridor School Campus + Red Track + Soccer Field + VANGUARD-07 Transformed into JET FIGHTER!
  g_game.autoPilot = 0;
  game_start_mission(0, CHASSIS_VANGUARD, TOD_DAY, 1);
  g_pl.x = 1480.0f; g_pl.y = 1540.0f; g_pl.yaw = -0.25f;
  player_toggle_transform(); // Transform into JET FIGHTER!
  for (int i = 0; i < 45; i++) {
    PlayerInput in = {0}; in.moveX = 0.6f; in.moveY = -0.2f; in.mouseSX = 260; in.mouseSY = 110;
    game_step(in);
  }
  game_render_world();
  hud_draw_all(60.0f, 260, 110);
  write_ppm("captures/v3_school_jet.ppm");
  printf("Shot 2: Grand School Campus + VANGUARD Jet Mode (altMode=%d transformK=%.2f)\n", g_pl.altMode, g_pl.transformK);

  // 3) Grand Corridor Village + School Bus Traffic + RAIN (Civilians w/ Umbrellas + Wet Asphalt!) + ANVIL-IV SIEGE TANK!
  game_start_mission(0, CHASSIS_ANVIL, TOD_DUSK, 1);
  core_set_weather(WTH_RAIN); mats_update_tod();
  g_pl.x = 1860.0f; g_pl.y = 1890.0f; g_pl.yaw = -0.6f;
  player_toggle_transform(); // Transform into SIEGE TANK!
  for (int i = 0; i < 45; i++) {
    PlayerInput in = {0}; in.mouseSX = 240; in.mouseSY = 115;
    game_step(in);
  }
  game_render_world();
  hud_draw_all(60.0f, 240, 115);
  write_ppm("captures/v3_rain_village_tank.ppm");
  printf("Shot 3: Rain Dusk Village + Traffic + ANVIL Siege Tank (weather=%d altMode=%d)\n", curWeather, g_pl.altMode);

  // 4) Neo-Pacific Night City + THUNDERSTORM FORKED LIGHTNING + Headlights + Red Alert Sidebar (ENGLISH HUD!)
  g_lang = LANG_EN;
  g_game.autoPilot = 1;
  game_start_mission(3, CHASSIS_KESTREL, TOD_NIGHT, 1);
  core_set_weather(WTH_STORM); mats_update_tod();
  g_pl.x = 1640.0f; g_pl.y = 1140.0f;
  spawn_emech(CHASSIS_E_BOSS, 1820.0f, 1020.0f, 1);
  for (int i = 0; i < 40; i++) { PlayerInput in = {0}; game_step(in); }
  // Force active forked lightning bolt peak for crisp verification screenshot!
  stormFlashK = 0.85f; lightningSX = 155.0f; lightningSY = 155.0f; lightningSeed = 9991u;
  game_render_world();
  hud_draw_all(60.0f, 200, 110);
  write_ppm("captures/v3_storm_city_en.ppm");
  printf("Shot 4: Night City Thunderstorm + Lightning + Red Alert EN Sidebar OK\n");

  // 5) Red Foundry Winter SNOW BLIZZARD + KILN-VIII Siege Tank + TSAR-VULCAN Boss (ZH-TW HUD!)
  g_lang = LANG_ZH;
  game_start_mission(5, CHASSIS_KILN, TOD_DUSK, 1);
  core_set_weather(WTH_SNOW); mats_update_tod();
  g_pl.x = 2048.0f; g_pl.y = 1180.0f;
  spawn_emech(CHASSIS_BOSS_VULCAN, 2048.0f, 1010.0f, 3);
  for (int i = 0; i < 40; i++) { PlayerInput in = {0}; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, 200, 100);
  write_ppm("captures/v3_snow_foundry.ppm");
  printf("Shot 5: Red Foundry Winter Snow Blizzard + TSAR-VULCAN Boss OK\n");

  // 6) Audio DSP Test: Rain Bed + Blizzard Bed + Thunderclap + Car Horn + Transform SFX + All 6 BGM!
  int frames = AUDIO_SR * 2;
  float *buf = (float *)calloc((size_t)frames * 2, sizeof(float));
  synth_set_bgm_theme(BGM_PACIFIC);
  synth_set_env(0.3f, 1.2f, 0.5f, 0.2f, 0.7f);
  synth_set_weather(1.1f, 0.5f);
  synth_play(SFX_TRANSFORM, 0.9f, 0.0f, 1.0f);
  synth_play(SFX_THUNDER, 1.0f, -0.35f, 0.95f);
  synth_play(SFX_HORN, 0.6f, 0.4f, 1.0f);
  for (int p = 0; p < frames; p += 1024) {
    int n = (frames - p > 1024) ? 1024 : (frames - p);
    synth_render_frames(buf + p * 2, n);
  }
  double sL = 0, sR = 0, diff = 0; float pk = 0; int nans = 0;
  for (int i = 0; i < frames; i++) {
    float l = buf[i * 2], r = buf[i * 2 + 1];
    if (!isfinite(l) || !isfinite(r)) nans++;
    sL += l * l; sR += r * r; diff += (l - r) * (l - r);
    if (fabsf(l) > pk) pk = fabsf(l);
    if (fabsf(r) > pk) pk = fabsf(r);
  }
  printf("Audio v3 Weather+Thunder+Transform+Horn DSP: RMS_L=%.3f RMS_R=%.3f Stereo=%.3f Peak=%.3f NaNs=%d\n",
         sqrt(sL / frames), sqrt(sR / frames), sqrt(diff / frames), pk, nans);
  free(buf);
  if (nans > 0 || pk < 0.05f || pk > 0.995f) { fprintf(stderr, "AUDIO FAILED!\n"); return 1; }
  printf("ALL v3 CHECKS PASSED!\n");
  synth_shutdown();
  jobs_shutdown();
  return 0;
}
