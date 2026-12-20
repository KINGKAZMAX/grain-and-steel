// Persistent Save System (CRC32 verified), User Settings, Accessibility Controls & 20 Achievements.
// Desktop: native binary save file under user AppData / Application Support / XDG_DATA_HOME (+ optional Steam Cloud).
// WebAssembly: hex-encoded localStorage persistence (zero external dependencies).
#ifndef GAME_SAVE_SETTINGS_H
#define GAME_SAVE_SETTINGS_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../platform/steam_api_bridge.h"

#ifdef _WIN32
  #include <direct.h>
#else
  #include <sys/stat.h>
#endif

#ifdef __EMSCRIPTEN__
  #include <emscripten.h>
#endif

#define SAVE_MAGIC 0x36534E47u // "GNS6"
#define SAVE_VERSION 7u
#define ACH_COUNT 20

typedef enum {
  ACH_FIRST_SORTIE = 0,
  ACH_MACH_BREAKER,
  ACH_AIRSHIP_SLAYER,
  ACH_ORE_BARON,
  ACH_BASE_ARCHITECT,
  ACH_ARMADA_COMMANDER,
  ACH_ARC_SHUTDOWN,
  ACH_OPTIC_BREAKER,
  ACH_POINT_DEFENSE_ACE,
  ACH_COLOSSUS_FALL,
  ACH_PHARAOH_FALL,
  ACH_VULCAN_FALL,
  ACH_ARCHON_FALL,
  ACH_ORBITAL_ACE,
  ACH_WORLD_TRAVELER,
  ACH_WEATHER_WARRIOR,
  ACH_TANK_BUSTER,
  ACH_INFANTRY_SWEEP,
  ACH_COMMANDER_CLEAR,
  ACH_HIGH_SCORE_10K
} AchId;

typedef struct {
  const char *apiName;
  const char *zhName;
  const char *enName;
  const char *zhDesc;
  const char *enDesc;
} AchDef;

static const AchDef ACH_DEFS[ACH_COUNT] = {
  {"ACH_FIRST_SORTIE",     "首度出擊",   "First Sortie",       "完成首次戰區出擊部署",          "Deploy into any continental theater"},
  {"ACH_MACH_BREAKER",     "突破音障",   "Mach Breaker",       "變形飛行器並啟動音爆加力",      "Engage Afterburner Sonic Boom in flight"},
  {"ACH_AIRSHIP_SLAYER",   "巨艇獵手",   "Airship Slayer",     "擊墜重型裝甲飛艇",              "Shoot down an enemy heavy airship"},
  {"ACH_ORE_BARON",        "礦脈大亨",   "Ore Baron",          "累計完成 5 次採礦卸貨",         "Complete 5 harvester ore deliveries"},
  {"ACH_BASE_ARCHITECT",   "前線工程師", "Base Architect",     "於戰場建造 3 座防禦或基地設施", "Construct 3 allied base structures"},
  {"ACH_ARMADA_COMMANDER", "鋼鐵指揮官", "Armada Commander",   "生產部署 5 支增援部隊",         "Deploy 5 allied reinforcement units"},
  {"ACH_ARC_SHUTDOWN",     "斷電行動",   "Arc Shutdown",       "摧毀敵軍電弧線圈塔",            "Destroy an enemy Arc Spire tower"},
  {"ACH_OPTIC_BREAKER",    "折光破陣",   "Optic Breaker",      "摧毀敵軍折光稜鏡塔",            "Destroy an enemy Optic Spire tower"},
  {"ACH_POINT_DEFENSE_ACE","空爆神盾",   "Point-Defense Ace",  "近防脈衝攔截 10 枚來襲飛彈",    "Intercept 10 incoming rockets via PD"},
  {"ACH_COLOSSUS_FALL",    "巨像隕落",   "Colossus Fallen",    "擊破首領 COLOSSUS-OMEGA",       "Defeat boss COLOSSUS-OMEGA"},
  {"ACH_PHARAOH_FALL",     "法老崩毀",   "Pharaoh Fallen",     "擊破首領 PHARAOH-TITAN",        "Defeat boss PHARAOH-TITAN"},
  {"ACH_VULCAN_FALL",      "熔爐熄滅",   "Vulcan Fallen",      "擊破首領 TSAR-VULCAN",          "Defeat boss TSAR-VULCAN"},
  {"ACH_ARCHON_FALL",      "軌道封神",   "Archon Fallen",      "擊破終極首領 PSYCHO-ARCHON",    "Defeat final boss PSYCHO-ARCHON"},
  {"ACH_ORBITAL_ACE",      "軌道王牌",   "Orbital Ace",        "駕駛全部 6 型軌道機動戰士",     "Pilot all 6 orbital mobile suit frames"},
  {"ACH_WORLD_TRAVELER",   "洲際遠征",   "World Traveler",     "涉足全部 6 大大陸戰區",         "Visit all 6 continental theaters"},
  {"ACH_WEATHER_WARRIOR",  "風雪雷行",   "Storm Warrior",      "在雨雪雷暴四種天候下作戰",      "Fight across Clear, Rain, Snow & Storm"},
  {"ACH_TANK_BUSTER",      "裝甲剋星",   "Armor Buster",       "累計摧毀 25 輛敵軍載具",        "Destroy 25 enemy armored vehicles"},
  {"ACH_INFANTRY_SWEEP",   "麥浪掃蕩",   "Field Sweep",        "累計殲滅 50 名敵軍步兵",        "Eliminate 50 hostile infantry"},
  {"ACH_COMMANDER_CLEAR",  "指揮官勳章", "Commander Medal",    "在指揮官難度下通關任意戰役",    "Clear any operation on Commander difficulty"},
  {"ACH_HIGH_SCORE_10K",   "萬分傳奇",   "10K Legend",         "單局戰功突破 10,000 分",        "Reach 10,000 score in a single sortie"}
};

typedef struct {
  int masterVol;      // 0..100
  int sfxVol;         // 0..100
  int bgmVol;         // 0..100
  int difficulty;     // 0=Recruit (0.75x enemy dmg), 1=Veteran (1.0x), 2=Commander (1.35x)
  int shakePct;       // 0..100 accessibility camera shake scaler
  int flashPct;       // 0..100 photosensitivity flash scaler
  int colorblindMode; // 0/1 distinct radar & pip shapes (friend circle / enemy diamond)
  int integerScale;   // 0/1 SDL integer pixel scaling
  int fullscreen;     // 0/1
  int showFps;        // 0/1
  int fpsCap;         // 0=60/vsync, 1=30 (battery saver)
  int musicEnabled;   // 0/1
  int lang;           // 0=ZH-TW, 1=EN
  int onboardDone;    // 0/1 first-time tutorial dismissed
} GameSettings;

typedef struct {
  uint32_t magic;
  uint32_t version;
  uint32_t crc32;
  GameSettings cfg;
  uint32_t achMask;
  uint32_t visitedMapsMask;
  uint32_t pilotedMsMask;
  uint32_t weatherSeenMask;
  int bestScore[7];
  uint8_t missionStars[7];
  int totalKillsInf;
  int totalKillsVeh;
  int totalKillsMech;
  int totalOreDeliveries;
  int totalBuilds;
  int totalDeploys;
  int totalPdIntercepts;
  int totalSonicBooms;
  int totalKirovsDown;
  int totalBossesDown;
} SaveData;

static SaveData g_save;
static int g_achToastId = -1;
static float g_achToastTimer = 0.0f;

static inline uint32_t gs_crc32(const uint8_t *buf, size_t len) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; i++) {
    crc ^= buf[i];
    for (int b = 0; b < 8; b++) {
      uint32_t mask = -(int)(crc & 1u);
      crc = (crc >> 1) ^ (0xEDB88320u & mask);
    }
  }
  return ~crc;
}

static inline uint32_t save_compute_crc(const SaveData *sd) {
  SaveData tmp = *sd;
  tmp.crc32 = 0;
  return gs_crc32((const uint8_t *)&tmp, sizeof(tmp));
}

static inline void save_set_defaults(SaveData *sd) {
  memset(sd, 0, sizeof *sd);
  sd->magic = SAVE_MAGIC;
  sd->version = SAVE_VERSION;
  sd->cfg.masterVol = 90;
  sd->cfg.sfxVol = 90;
  sd->cfg.bgmVol = 75;
  sd->cfg.difficulty = 1;
  sd->cfg.shakePct = 100;
  sd->cfg.flashPct = 80;
  sd->cfg.colorblindMode = 0;
  sd->cfg.integerScale = 0;
  sd->cfg.fullscreen = 0;
  sd->cfg.showFps = 1;
  sd->cfg.fpsCap = 0;
  sd->cfg.musicEnabled = 1;
  sd->cfg.lang = 0;
  sd->cfg.onboardDone = 0;
  sd->crc32 = save_compute_crc(sd);
}

static inline int save_validate(const SaveData *sd) {
  if (sd->magic != SAVE_MAGIC || sd->version != SAVE_VERSION) return 0;
  if (sd->crc32 != save_compute_crc(sd)) return 0;
  if (sd->cfg.masterVol < 0 || sd->cfg.masterVol > 100) return 0;
  if (sd->cfg.sfxVol < 0 || sd->cfg.sfxVol > 100) return 0;
  if (sd->cfg.bgmVol < 0 || sd->cfg.bgmVol > 100) return 0;
  if (sd->cfg.difficulty < 0 || sd->cfg.difficulty > 2) return 0;
  if (sd->cfg.shakePct < 0 || sd->cfg.shakePct > 100) return 0;
  if (sd->cfg.flashPct < 0 || sd->cfg.flashPct > 100) return 0;
  return 1;
}

static inline void save_get_path(char *out, size_t outSz) {
#ifdef __EMSCRIPTEN__
  snprintf(out, outSz, "localStorage://grain_and_steel_v6");
#elif defined(_WIN32)
  const char *app = getenv("APPDATA");
  char dir[256];
  snprintf(dir, sizeof dir, "%s\\GrainAndSteel", app ? app : ".");
  _mkdir(dir);
  snprintf(out, outSz, "%s\\save_v6.bin", dir);
#elif defined(__APPLE__)
  const char *home = getenv("HOME");
  char dir[256];
  snprintf(dir, sizeof dir, "%s/Library/Application Support/GrainAndSteel", home ? home : ".");
  mkdir(dir, 0755);
  snprintf(out, outSz, "%s/save_v6.bin", dir);
#else
  const char *xdg = getenv("XDG_DATA_HOME");
  const char *home = getenv("HOME");
  char dir[256];
  if (xdg && xdg[0]) snprintf(dir, sizeof dir, "%s/grain_and_steel", xdg);
  else snprintf(dir, sizeof dir, "%s/.local/share/grain_and_steel", home ? home : ".");
  mkdir(dir, 0755);
  snprintf(out, outSz, "%s/save_v6.bin", dir);
#endif
}

static inline int save_write_disk(void) {
  g_save.magic = SAVE_MAGIC;
  g_save.version = SAVE_VERSION;
  g_save.crc32 = save_compute_crc(&g_save);
  steam_cloud_write("save_v6.bin", &g_save, sizeof(g_save));
#ifdef __EMSCRIPTEN__
  char hex[sizeof(SaveData) * 2 + 1];
  const uint8_t *p = (const uint8_t *)&g_save;
  static const char hx[] = "0123456789abcdef";
  for (size_t i = 0; i < sizeof(SaveData); i++) {
    hex[i * 2] = hx[p[i] >> 4];
    hex[i * 2 + 1] = hx[p[i] & 15];
  }
  hex[sizeof(SaveData) * 2] = '\0';
  EM_ASM({
    try { localStorage.setItem('grain_and_steel_v6', UTF8ToString($0)); } catch(e) {}
  }, hex);
  return 1;
#else
  char path[320];
  save_get_path(path, sizeof path);
  FILE *f = fopen(path, "wb");
  if (!f) return 0;
  size_t wr = fwrite(&g_save, 1, sizeof(SaveData), f);
  fclose(f);
  return wr == sizeof(SaveData);
#endif
}

static inline int save_load_disk(void) {
  SaveData tmp;
  size_t got = 0;
  if (steam_cloud_read("save_v6.bin", &tmp, sizeof(tmp), &got) && got == sizeof(tmp) && save_validate(&tmp)) {
    g_save = tmp;
    return 1;
  }
#ifdef __EMSCRIPTEN__
  char hex[sizeof(SaveData) * 2 + 4];
  memset(hex, 0, sizeof hex);
  int len = EM_ASM_INT({
    try {
      var s = localStorage.getItem('grain_and_steel_v6') || "";
      if (s.length > $1) return 0;
      stringToUTF8(s, $0, $1 + 1);
      return s.length;
    } catch(e) { return 0; }
  }, hex, (int)(sizeof(SaveData) * 2));
  if (len == (int)(sizeof(SaveData) * 2)) {
    uint8_t *dst = (uint8_t *)&tmp;
    int ok = 1;
    for (size_t i = 0; i < sizeof(SaveData); i++) {
      int hi = (hex[i*2] >= '0' && hex[i*2] <= '9') ? (hex[i*2]-'0') : (hex[i*2]>='a' && hex[i*2]<='f' ? hex[i*2]-'a'+10 : -1);
      int lo = (hex[i*2+1] >= '0' && hex[i*2+1] <= '9') ? (hex[i*2+1]-'0') : (hex[i*2+1]>='a' && hex[i*2+1]<='f' ? hex[i*2+1]-'a'+10 : -1);
      if (hi < 0 || lo < 0) { ok = 0; break; }
      dst[i] = (uint8_t)((hi << 4) | lo);
    }
    if (ok && save_validate(&tmp)) { g_save = tmp; return 1; }
  }
#else
  char path[320];
  save_get_path(path, sizeof path);
  FILE *f = fopen(path, "rb");
  if (f) {
    size_t rd = fread(&tmp, 1, sizeof(SaveData), f);
    fclose(f);
    if (rd == sizeof(SaveData) && save_validate(&tmp)) { g_save = tmp; return 1; }
  }
#endif
  save_set_defaults(&g_save);
  return 0;
}

static inline void ach_unlock(AchId id) {
  int i = (int)id;
  if (i < 0 || i >= ACH_COUNT) return;
  uint32_t bit = 1u << i;
  if (g_save.achMask & bit) return;
  g_save.achMask |= bit;
  g_achToastId = i;
  g_achToastTimer = 3.8f;
  steam_unlock_achievement(ACH_DEFS[i].apiName);
  save_write_disk();
}

static inline int ach_count_unlocked(void) {
  int c = 0;
  for (int i = 0; i < ACH_COUNT; i++) if (g_save.achMask & (1u << i)) c++;
  return c;
}

static inline const char *save_rank_title(int zh) {
  int u = ach_count_unlocked();
  if (u >= 18) return zh ? "星海元帥" : "GRAND MARSHAL";
  if (u >= 13) return zh ? "大陸上將" : "HIGH COMMANDER";
  if (u >= 8)  return zh ? "軌道上校" : "ORBITAL COLONEL";
  if (u >= 4)  return zh ? "王牌少校" : "ACE MAJOR";
  if (u >= 1)  return zh ? "突擊中尉" : "LIEUTENANT";
  return zh ? "新銳駕駛" : "CADET PILOT";
}

#endif // GAME_SAVE_SETTINGS_H
