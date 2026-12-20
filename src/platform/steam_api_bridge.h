// Optional Steamworks SDK C-API Bridge for 《麥浪鐵甲 · GRAIN & STEEL》
// Compiles cleanly with zero external dependencies by default.
// Define -DUSE_STEAMWORKS and link libsteam_api64 / libsteam_api.dylib when building the Steam Depot!
#ifndef PLATFORM_STEAM_API_BRIDGE_H
#define PLATFORM_STEAM_API_BRIDGE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef USE_STEAMWORKS
  #include <steam/steam_api_flat.h>
#endif

typedef struct {
  int active;
  int steamDeck;
  int overlayOpen;
  uint32_t appId;
  char lastPresence[128];
} SteamBridgeState;

static SteamBridgeState g_steam;

static inline int steam_detect_deck_env(void) {
#ifndef __EMSCRIPTEN__
  const char *sd = getenv("SteamDeck");
  if (sd && sd[0] == '1') return 1;
#endif
  return 0;
}

static inline int steam_init(uint32_t appId) {
  memset(&g_steam, 0, sizeof g_steam);
  g_steam.appId = appId;
  g_steam.steamDeck = steam_detect_deck_env();
#ifdef USE_STEAMWORKS
  if (SteamAPI_Init()) {
    g_steam.active = 1;
    ISteamUtils *utils = SteamAPI_SteamUtils_v010();
    if (utils && SteamAPI_ISteamUtils_IsSteamRunningOnSteamDeck(utils)) {
      g_steam.steamDeck = 1;
    }
    return 1;
  }
  return 0;
#else
  return 0;
#endif
}

static inline void steam_shutdown(void) {
#ifdef USE_STEAMWORKS
  if (g_steam.active) {
    ISteamUserStats *stats = SteamAPI_SteamUserStats_v012();
    if (stats) SteamAPI_ISteamUserStats_StoreStats(stats);
    SteamAPI_Shutdown();
  }
#endif
  g_steam.active = 0;
}

static inline void steam_run_callbacks(void) {
#ifdef USE_STEAMWORKS
  if (g_steam.active) SteamAPI_RunCallbacks();
#endif
}

static inline int steam_is_active(void)     { return g_steam.active; }
static inline int steam_is_steam_deck(void) { return g_steam.steamDeck; }

static inline int steam_unlock_achievement(const char *apiName) {
  if (!apiName || !apiName[0]) return 0;
#ifdef USE_STEAMWORKS
  if (g_steam.active) {
    ISteamUserStats *stats = SteamAPI_SteamUserStats_v012();
    if (stats) {
      SteamAPI_ISteamUserStats_SetAchievement(stats, apiName);
      SteamAPI_ISteamUserStats_StoreStats(stats);
      return 1;
    }
  }
#else
  (void)apiName;
#endif
  return 0;
}

static inline void steam_set_rich_presence(const char *display) {
  if (!display) return;
  snprintf(g_steam.lastPresence, sizeof g_steam.lastPresence, "%s", display);
#ifdef USE_STEAMWORKS
  if (g_steam.active) {
    ISteamFriends *fr = SteamAPI_SteamFriends_v017();
    if (fr) {
      SteamAPI_ISteamFriends_SetRichPresence(fr, "steam_display", "#Status_Playing");
      SteamAPI_ISteamFriends_SetRichPresence(fr, "status", display);
    }
  }
#endif
}

static inline int steam_cloud_write(const char *name, const void *data, size_t size) {
  if (!name || !data || size == 0) return 0;
#ifdef USE_STEAMWORKS
  if (g_steam.active) {
    ISteamRemoteStorage *rs = SteamAPI_SteamRemoteStorage_v016();
    if (rs) return SteamAPI_ISteamRemoteStorage_FileWrite(rs, name, data, (int32_t)size) ? 1 : 0;
  }
#else
  (void)name; (void)data; (void)size;
#endif
  return 0;
}

static inline int steam_cloud_read(const char *name, void *buf, size_t maxSize, size_t *outSize) {
  if (outSize) *outSize = 0;
  if (!name || !buf || maxSize == 0) return 0;
#ifdef USE_STEAMWORKS
  if (g_steam.active) {
    ISteamRemoteStorage *rs = SteamAPI_SteamRemoteStorage_v016();
    if (rs && SteamAPI_ISteamRemoteStorage_FileExists(rs, name)) {
      int32_t n = SteamAPI_ISteamRemoteStorage_FileRead(rs, name, buf, (int32_t)maxSize);
      if (n > 0) { if (outSize) *outSize = (size_t)n; return 1; }
    }
  }
#else
  (void)name; (void)buf; (void)maxSize;
#endif
  return 0;
}

#endif // PLATFORM_STEAM_API_BRIDGE_H
