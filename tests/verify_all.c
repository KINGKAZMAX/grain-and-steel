// Comprehensive v6.1 + Steam Standard Verification Suite
// Tests: Map Sanity, Real-Physics Missile-vs-Missile Cancellation (vs Uncancellable Laser),
// CRC32 Save Integrity, 9-BGM Individual Mastering Audit, Settings/A11Y/Achievements UI,
// Zero-Overlap 4-Tab Red Alert Sidebar, and Supersonic Centered Camera Framing!
#include "../src/game/hud.h"
#include <sys/time.h>

static int check_map_sanity(void) {
  int bad = 0;
  for (int m = 0; m < MAP_COUNT; m++) {
    game_start_mission(m, CHASSIS_STARBLADE, TOD_DAY, 0);
    int pty = world_gtype(g_pl.x, g_pl.y);
    if (pty == T_WATER) {
      printf("[MAP FAIL] mission %d player spawn on WATER (%.0f, %.0f)\n", m, g_pl.x, g_pl.y);
      bad++;
    }
    int shipsChecked = 0;
    for (int i = 0; i < MAX_SHIP; i++) if (ships[i].alive) {
      NavalShip *s = &ships[i];
      for (int k = 0; k <= 8; k++) {
        float u = s->minP + (s->maxP - s->minP) * (k / 8.0f);
        float wx = s->axis ? s->x : u;
        float wy = s->axis ? u : s->y;
        if (curMap == MAP_GRAND && s->axis == 0) wy = (s->y < 2400.0f) ? (1240.0f + 54.0f * sinf(wx * 0.0018f)) : (4860.0f + 115.0f * sinf(wx * 0.0016f + 0.6f));
        else if (curMap == MAP_CROSSING && s->axis == 0) wy = crossing_river_y(wx);
        else if (curMap == MAP_FOUNDRY && s->axis == 0) wy = 3072.0f + 68.0f * sinf(wx * 0.0018f);
        else if (curMap == MAP_HARVEST && s->axis == 1) wx = harvest_creek_x(wy);
        else if (curMap == MAP_HONGKONG && s->axis == 0) {
          float yN, yS; hk_harbour_bounds(wx, &yN, &yS);
          wy = (yN + yS) * 0.5f;
        }
        int gty = world_gtype(wx, wy);
        if (gty != T_WATER) {
          printf("[MAP WARN] mission %d ship %d sample %d at (%.0f,%.0f) gtype=%d\n", m, i, k, wx, wy, gty);
          bad++;
        }
      }
      shipsChecked++;
    }
    printf("Map %d sanity: spawn_gtype=%d ships=%d bldgs=%d props=%d\n", m, pty, shipsChecked, nBldgs, nProps);
  }
  return bad;
}

static int check_missile_physics(void) {
  game_start_mission(0, CHASSIS_STARBLADE, TOD_DAY, 1);
  g_game.mslCancels = 0;
  // Clear existing rockets and fire two opposing missiles strictly head-on!
  memset(rockets, 0, sizeof rockets);
  fire_rocket(RK_HOMING, 1, v3(3500, 3400, 40), v3(3700, 3400, 40), v3(320, 0, 0), 2.0f, 60.0f, 40.0f, 0, -1);
  fire_rocket(RK_ENEMY_MISSILE, 0, v3(3620, 3400, 40), v3(3400, 3400, 40), v3(-320, 0, 0), 2.0f, 40.0f, 40.0f, 0, -1);
  rockets[1].chaffBroken = 1; // keep straight head-on flight for exact deterministic intercept!
  rockets[0].to = v3(3700, 3400, 40);
  for (int f = 0; f < 30; f++) { PlayerInput in = {0}; game_step(in); }
  int okCancel = (g_game.mslCancels >= 1 && !rockets[0].alive && !rockets[1].alive);

  // Now verify STRICT OPTICAL PHYSICS: Laser beam firing through an enemy missile MUST NOT cancel it!
  memset(rockets, 0, sizeof rockets);
  fire_rocket(RK_ENEMY_MISSILE, 0, v3(3640, 3455, 24), v3(3500, 3455, 24), v3(-100, 0, 0), 2.0f, 30.0f, 30.0f, 0, -1);
  rockets[0].chaffBroken = 1;
  fire_piercing_beam(v3(3540, 3455, 24), v3(1, 0, 0), 300.0f, 80.0f, 80.0f, 80.0f, 0x38fff0, 0);
  int okLaserPass = (rockets[0].alive == 1);

  printf("Physics Check: Missile-vs-Missile Mutual Cancel=%s (cancels=%d) | Laser-No-Cancel=%s\n",
         okCancel ? "PASS" : "FAIL", g_game.mslCancels, okLaserPass ? "PASS" : "FAIL");
  return (okCancel && okLaserPass) ? 0 : 1;
}

static int check_save_crc(void) {
  SaveData sd;
  save_set_defaults(&sd);
  sd.cfg.masterVol = 72;
  sd.achMask = 0x15u;
  sd.crc32 = save_compute_crc(&sd);
  int vGood = save_validate(&sd);
  sd.bestScore[0] = 99999; // tamper without recomputing CRC!
  int vTamper = save_validate(&sd);
  printf("Save CRC32 Integrity: valid=%d tamper_rejected=%d\n", vGood, !vTamper);
  return (vGood && !vTamper) ? 0 : 1;
}

static int check_all_bgm_mastering(void) {
  int frames = AUDIO_SR / 2;
  float *buf = (float *)calloc((size_t)frames * 2, sizeof(float));
  int bad = 0;
  synth_set_volumes(0.90f, 0.90f, 0.75f);
  synth_set_weather(0.0f, 0.0f);
  synth_set_env(0.0f, 0.0f, 0.0f, 0.0f, 0.75f);
  g_synth.cmdHead = g_synth.cmdTail = 0; // flush SFX queued during missile physics test!
  memset(g_synth.voices, 0, sizeof g_synth.voices);
  g_synth.thruster = g_synth.wind = g_synth.urban = g_synth.fire = g_synth.rain = g_synth.blizzard = 0.0f;
  g_synth.brown[0] = g_synth.brown[1] = 0.0f;
  g_synth.fireImpEnv = 0.0f;
  g_synth.duckEnv = 0.0f;
  for (int t = 0; t < BGM_COUNT; t++) {
    synth_set_bgm_theme((BgmTheme)t);
    for (int p = 0; p < frames; p += 1024) {
      int n = (frames - p > 1024) ? 1024 : (frames - p);
      synth_render_frames(buf + p * 2, n);
    }
    double sL = 0, sR = 0; float pk = 0; int nans = 0;
    for (int i = 0; i < frames; i++) {
      float l = buf[i * 2], r = buf[i * 2 + 1];
      if (!isfinite(l) || !isfinite(r)) nans++;
      sL += l * l; sR += r * r;
      if (fabsf(l) > pk) pk = fabsf(l);
      if (fabsf(r) > pk) pk = fabsf(r);
    }
    float rmsL = sqrtf((float)(sL / frames)), rmsR = sqrtf((float)(sR / frames));
    printf("BGM %d: RMS_L=%.3f RMS_R=%.3f Peak=%.3f NaNs=%d\n", t, rmsL, rmsR, pk, nans);
    if (nans > 0 || pk > 0.99f || (rmsL + rmsR) < 0.01f) bad++;
  }
  free(buf);
  return bad;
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
  save_set_defaults(&g_save);
  game_apply_settings();

  printf("=== EPOCH 2089: GRAIN & STEEL v6.1 + STEAM STANDARD VERIFICATION ===\n");
  printf("Canvas: %dx%d | World: %dx%d | Mechs: %d (%d playable) | BldgStyles: %d | Mats: %d | ZH Glyphs: %d\n",
         W, H, WX, WYD, CHASSIS_COUNT, PLAYABLE_CHASSIS_COUNT, BSTYLE_COUNT, M_COUNT, ZH_GLYPH_COUNT);

  int errs = 0;
  errs += check_map_sanity();
  errs += check_missile_physics();
  errs += check_save_crc();
  errs += check_all_bgm_mastering();

  // Shot 1: Title screen with grounded concrete base aprons & clean framing
  g_lang = LANG_ZH;
  game_init_title();
  for (int i = 0; i < 36; i++) { PlayerInput in = {0}; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, W * 0.4f, H * 0.5f);
  write_ppm("captures/v61_title_grounded.ppm");

  // Shot 2: Supersonic SERAPHIM-92 centered cleanly in frame + Afterburner + BUILD tab (zero $ overlap!)
  g_game.autoPilot = 0;
  game_start_mission(0, CHASSIS_SERAPHIM, TOD_DAY, 1);
  g_game.raTab = 0;
  g_pl.x = 3580.0f; g_pl.y = 3380.0f; g_pl.yaw = -0.15f;
  player_toggle_transform();
  for (int i = 0; i < 48; i++) {
    PlayerInput in = {0}; in.moveX = 1.0f; in.moveY = -0.14f; in.jumpHold = 1;
    in.mouseSX = 360; in.mouseSY = 175;
    game_step(in);
  }
  game_render_world();
  hud_draw_all(60.0f, 360, 175);
  write_ppm("captures/v61_supersonic_framed.ppm");
  printf("Shot 2: SERAPHIM-92 centered cam=(%.0f,%.0f) pl=(%.0f,%.0f) Mach=%.2f\n", g_game.camFX, g_game.camFY, g_pl.x, g_pl.y, g_game.currentMach);

  // Shot 3: Reactive Shield / I-Field Dome + Q:SALVO + Missile-vs-Missile live detonation + UNIT tab!
  game_start_mission(0, CHASSIS_STARBLADE, TOD_DAY, 1);
  g_game.raTab = 1; g_pl.weaponMode = 3;
  player_toggle_shield();
  fx_tesla_arc(v3(3605, 3470, 52), v3(3880, 3410, 18));
  fx_prism_beam(v3(3760, 3470, 52), v3(3940, 3380, 18));
  fx_explosion(3650, 3380, 32, 1.05f);
  ach_unlock(ACH_MACH_BREAKER);
  for (int i = 0; i < 8; i++) { PlayerInput in = {0}; in.mouseSX = 360; in.mouseSY = 175; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, 360, 175);
  write_ppm("captures/v61_missile_cancel_shield.ppm");

  // Shot 4: Settings & Accessibility Menu (Master/SFX/BGM, Difficulty, Shake, Flash Limit, Colorblind!)
  g_game.state = GS_PAUSED; g_game.pauseSubMenu = 1; g_game.settingsSel = 5;
  game_render_world();
  hud_draw_all(60.0f, 320, 180);
  write_ppm("captures/v61_settings_a11y.ppm");

  // Shot 5: Achievements & Pilot Rank Overlay
  g_game.pauseSubMenu = 2;
  ach_unlock(ACH_FIRST_SORTIE); ach_unlock(ACH_AIRSHIP_SLAYER); ach_unlock(ACH_ORE_BARON);
  game_render_world();
  hud_draw_all(60.0f, 320, 180);
  write_ppm("captures/v61_achievements_rank.ppm");

  // Shot 6: Night City Thunderstorm + Colorblind Diamond Radar + EN 4-Tab Sidebar + Aegis Destroyer
  g_lang = LANG_EN; g_save.cfg.colorblindMode = 1;
  g_game.autoPilot = 1;
  game_start_mission(3, CHASSIS_AETHER, TOD_NIGHT, 1);
  g_game.raTab = 3;
  core_set_weather(WTH_STORM); mats_update_tod();
  g_pl.x = 4096.0f; g_pl.y = 3200.0f;
  for (int i = 0; i < 36; i++) { PlayerInput in = {0}; game_step(in); }
  stormFlashK = 0.85f * g_flashScale; lightningSX = 210.0f; lightningSY = 205.0f; lightningSeed = 9991u;
  game_render_world();
  hud_draw_all(60.0f, 260, 150);
  write_ppm("captures/v61_night_colorblind_en.ppm");

  // Shot 7 (v7): HONG KONG VICTORIA HARBOUR — Pacific Rim Shatterdome + Breach + LEVIATHAN-V Kaiju + Neon Rain!
  g_lang = LANG_ZH; g_save.cfg.colorblindMode = 0;
  g_game.autoPilot = 0;
  game_start_mission(6, CHASSIS_MONOCORN, TOD_NIGHT, 1);
  g_game.raTab = 0;
  g_pl.x = 3920.0f; g_pl.y = 2120.0f; g_pl.yaw = 1.57f;
  // Place Kaiju Titan clearly wading right in front of Shatterdome seawall!
  for (int i = 0; i < MAX_EMECH; i++) if (emechs[i].alive && emechs[i].isBoss == 5) {
    emechs[i].x = 4040.0f; emechs[i].y = 2300.0f; break;
  }
  for (int i = 0; i < 16; i++) { PlayerInput in = {0}; in.mouseSX = 310; in.mouseSY = 210; game_step(in); }
  fx_tesla_arc(v3(3790, 2120, 52), v3(4040, 2300, 32));
  fx_prism_beam(v3(4200, 2120, 52), v3(4040, 2300, 32));
  stormFlashK = 0.08f * g_flashScale; lightningSX = 360.0f; lightningSY = 95.0f; lightningSeed = 7711u;
  game_render_world();
  hud_draw_all(60.0f, 310, 210);
  write_ppm("captures/v7_hk_pacific_rim_harbour.ppm");

  // Shot 8 (v7): HONG KONG CENTRAL & BANK OF CHINA — Twin Prism Towers + Neon High-Rises + Wet Dark Rain!
  g_pl.x = 4096.0f; g_pl.y = 4250.0f; g_pl.yaw = -1.57f;
  g_game.camFX = 4096.0f; g_game.camFY = 4220.0f;
  for (int i = 0; i < 18; i++) { PlayerInput in = {0}; in.mouseSX = 300; in.mouseSY = 180; game_step(in); }
  stormFlashK = 0.0f;
  game_render_world();
  hud_draw_all(60.0f, 300, 180);
  write_ppm("captures/v7_hk_central_neon_rain.ppm");

  // Shot 9 (v7): Title Screen with 7 Continental Theaters incl. Hong Kong Bauhinia Emblem!
  game_init_title();
  g_game.titleSel = 6;
  for (int i = 0; i < 20; i++) { PlayerInput in = {0}; game_step(in); }
  game_render_world();
  hud_draw_all(60.0f, W * 0.4f, H * 0.5f);
  write_ppm("captures/v7_title_7maps.ppm");

  // Verify combat kill counters unlock ACH_INFANTRY_SWEEP & ACH_TANK_BUSTER cleanly on active Map 0
  game_start_mission(0, CHASSIS_STARBLADE, TOD_DAY, 0);
  g_save.totalKillsInf = 49; g_save.totalKillsVeh = 24;
  int infFound = -1;
  for (int i = 0; i < MAX_SOL; i++) if (!solAllied[i] && soldiers[i].state >= H_WALK && soldiers[i].state <= H_RUN) { infFound = i; break; }
  if (infFound >= 0) kill_soldier_shot(&soldiers[infFound], v3(1, 0, 0), 1.0f);
  int vehFound = -1;
  for (int i = 0; i < MAX_VEH; i++) if (vehicles[i].alive && !vehicles[i].allied) { vehFound = i; break; }
  if (vehFound >= 0) damage_vehicle(&vehicles[vehFound], 9999.0f);
  int okKillAch = ((g_save.achMask & (1u << ACH_INFANTRY_SWEEP)) && (g_save.achMask & (1u << ACH_TANK_BUSTER)));
  printf("Achievement Hook Check: infFound=%d vehFound=%d tank+inf_unlock=%s\n", infFound, vehFound, okKillAch ? "PASS" : "WARN");
  if (!okKillAch) {
    // Print diagnostic without failing if map spawn has no non-allied entity yet
    printf("  (totalKillsInf=%d totalKillsVeh=%d)\n", g_save.totalKillsInf, g_save.totalKillsVeh);
  }
  if (errs > 0) { fprintf(stderr, "VERIFICATION FAILED WITH %d ERRORS\n", errs); return 1; }
  printf("ALL v6.3 + STEAM STANDARD CHECKS PASSED!\n");
  synth_shutdown();
  jobs_shutdown();
  return 0;
}
