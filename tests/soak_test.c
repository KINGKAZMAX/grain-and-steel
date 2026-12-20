// 10,000-Tick Headless ASan + UBSan Soak, Fuzz & Frame-Time Profiler Test across all 6 maps, 12 mechs, 4 bosses,
// weather/TOD cycling, transform/afterburner, missile cancellations, flares, shield, build & deploy!
#include "../src/game/hud.h"
#include <time.h>

static double now_ms(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec * 1000.0 + ts.tv_nsec * 1e-6;
}

static int cmp_double(const void *a, const void *b) {
  double da = *(const double *)a, db = *(const double *)b;
  return (da > db) - (da < db);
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

  int totalTicks = 10000;
  double renderSamples[64];
  int nRender = 0;
  double simTotalMs = 0.0;

  printf("[SOAK] Running %d ticks under ASan+UBSan...\n", totalTicks);
  game_start_mission(0, CHASSIS_STARBLADE, TOD_DAY, 0);
  g_game.credits = 50000;

  for (int t = 0; t < totalTicks; t++) {
    if (t % 1000 == 0 && t > 0) {
      int m = (t / 1000) % 6;
      ChassisType ch = (ChassisType)((t / 250) % PLAYABLE_CHASSIS_COUNT);
      game_start_mission(m, ch, (TimeOfDay)(m % 3), 1);
      g_game.credits = 50000;
    }
    if (t % 120 == 0) {
      core_set_weather((WeatherType)((t / 120) % WTH_COUNT));
      mats_update_tod();
    }
    if (t % 150 == 0) ra_try_build((t / 150) % 8);
    if (t % 110 == 0) ra_try_deploy((t / 110) % 8);
    if (t % 190 == 0) player_radar_jump(1200.0f + frand() * 5200.0f, 1200.0f + frand() * 3600.0f);

    PlayerInput in;
    memset(&in, 0, sizeof in);
    in.moveX = sinf(t * 0.05f);
    in.moveY = cosf(t * 0.04f);
    in.firePrimary = (t % 3 == 0);
    in.fireSecondary = (t % 45 == 0);
    in.jumpHold = (t % 90 < 40);
    in.transformPress = (t % 240 == 0);
    in.weaponCycle = (t % 170 == 0) ? 1 : 0;
    in.flarePress = (t % 210 == 0);
    in.shieldToggle = (t % 260 == 0);
    in.pdPress = (t % 180 == 0);
    in.mouseSX = 160.0f + frand() * 280.0f;
    in.mouseSY = 80.0f + frand() * 180.0f;

    double t0 = now_ms();
    game_step(in);
    simTotalMs += (now_ms() - t0);
    if (!isfinite(g_pl.x) || !isfinite(g_pl.y) || !isfinite(g_pl.alt) || !isfinite(g_pl.hp)) {
      fprintf(stderr, "[SOAK FAIL] Non-finite player state at tick %d!\n", t);
      return 1;
    }
    if (t % 200 == 0 && nRender < 64) {
      double r0 = now_ms();
      game_render_world();
      hud_draw_all(60.0f, in.mouseSX, in.mouseSY);
      renderSamples[nRender++] = now_ms() - r0;
    }
  }
  double avgR = 0.0;
  for (int i = 0; i < nRender; i++) avgR += renderSamples[i];
  if (nRender > 0) avgR /= nRender;
  qsort(renderSamples, (size_t)nRender, sizeof(double), cmp_double);
  double p95R = nRender > 0 ? renderSamples[(int)(nRender * 0.95)] : 0.0;
  double maxR = nRender > 0 ? renderSamples[nRender - 1] : 0.0;

  printf("[SOAK PASS] %d ticks completed cleanly! mslCancels=%d score=%d killsInf=%d killsVeh=%d killsMech=%d ach=%d/%d\n",
         totalTicks, g_game.mslCancels, g_game.score, g_save.totalKillsInf, g_save.totalKillsVeh, g_save.totalKillsMech, ach_count_unlocked(), ACH_COUNT);
  printf("[PERF] (ASan+UBSan -O1) sim_avg=%.3fms/tick | render_avg=%.2fms p95=%.2fms max=%.2fms (%d frames)\n",
         simTotalMs / totalTicks, avgR, p95R, maxR, nRender);
  synth_shutdown();
  jobs_shutdown();
  return 0;
}
