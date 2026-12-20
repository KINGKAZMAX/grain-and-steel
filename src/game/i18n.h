// Bilingual localization table: Default Traditional Chinese (繁體中文) + Instant English (EN) toggle.
#ifndef GAME_I18N_H
#define GAME_I18N_H

typedef enum { LANG_ZH = 0, LANG_EN = 1 } GameLang;
static GameLang g_lang = LANG_ZH; // Default: Traditional Chinese!

typedef enum {
  STR_GAME_TITLE = 0,
  STR_GAME_SUBTITLE,
  STR_GAME_TAGLINE,
  STR_WORLD_LORE_BANNER,
  // 5 Nations
  STR_NAT_EASTERN,
  STR_NAT_NORDIC,
  STR_NAT_PACIFIC,
  STR_NAT_SUNSEA,
  STR_NAT_FOUNDRY,
  STR_NAT_EUROPA,
  // 6 Campaign / Sandbox Menu Items
  STR_OP1_MENU,
  STR_OP2_MENU,
  STR_OP3_MENU,
  STR_OP4_MENU,
  STR_OP5_MENU,
  STR_OP6_MENU,
  // Operation HUD Titles
  STR_OP1_TITLE,
  STR_OP2_TITLE,
  STR_OP3_TITLE,
  STR_OP4_TITLE,
  STR_OP5_TITLE,
  STR_OP6_TITLE,
  // 6 Playable National Mechs
  STR_MECH_0, STR_MECH_0_SHORT, STR_MECH_0_DESC,
  STR_MECH_1, STR_MECH_1_SHORT, STR_MECH_1_DESC,
  STR_MECH_2, STR_MECH_2_SHORT, STR_MECH_2_DESC,
  STR_MECH_3, STR_MECH_3_SHORT, STR_MECH_3_DESC,
  STR_MECH_4, STR_MECH_4_SHORT, STR_MECH_4_DESC,
  STR_MECH_5, STR_MECH_5_SHORT, STR_MECH_5_DESC,
  // 3 National Bosses
  STR_BOSS_COLOSSUS,
  STR_BOSS_PHARAOH,
  STR_BOSS_VULCAN,
  // Time of Day, Weather, Transformation, Quality & BGM
  STR_TOD_DAY, STR_TOD_DUSK, STR_TOD_NIGHT,
  STR_TOD_TOAST_DAY, STR_TOD_TOAST_DUSK, STR_TOD_TOAST_NIGHT,
  STR_WTH_CLEAR, STR_WTH_RAIN, STR_WTH_SNOW, STR_WTH_STORM,
  STR_WTH_TOAST_CLEAR, STR_WTH_TOAST_RAIN, STR_WTH_TOAST_SNOW, STR_WTH_TOAST_STORM,
  STR_FORM_MECH, STR_FORM_JET, STR_FORM_TANK,
  STR_TOAST_FORM_MECH, STR_TOAST_FORM_JET, STR_TOAST_FORM_TANK,
  STR_RA_XFORM, STR_RA_PD, STR_RA_WTH, STR_RA_TOD, STR_RA_MECH, STR_RA_MAP, STR_RA_MSL, STR_RA_AI,
  STR_QUAL_LOW, STR_QUAL_MED, STR_QUAL_HIGH,
  STR_BGM_ON, STR_BGM_OFF,
  // HUD Telemetry
  STR_HUD_ARM, STR_HUD_JET, STR_HUD_HEAT,
  STR_HUD_MSL, STR_HUD_PD, STR_HUD_RDY, STR_HUD_LDG,
  STR_HUD_RADAR_TGT, STR_HUD_HOSTILES, STR_HUD_WAVE, STR_HUD_SCORE,
  STR_HUD_AI_ON, STR_HUD_LANG_NAME,
  STR_TITLE_HINT_FULL, STR_TITLE_HINT_COMPACT,
  STR_CTRL_STRIP,
  // Radio Toasts
  STR_TOAST_OP1_W1, STR_TOAST_OP1_W2, STR_TOAST_OP1_W3,
  STR_TOAST_OP2_W1, STR_TOAST_OP2_W2,
  STR_TOAST_OP3_W1, STR_TOAST_OP3_W2,
  STR_TOAST_OP4_W1, STR_TOAST_OP4_W2,
  STR_TOAST_OP5_W1, STR_TOAST_OP5_W2,
  STR_TOAST_SANDBOX,
  STR_TOAST_RADAR_DOWN, STR_TOAST_BOSS_DOWN, STR_TOAST_PD_INTERCEPT,
  STR_TOAST_OVERHEAT, STR_TOAST_REPAIR,
  STR_TOAST_AI_ON, STR_TOAST_AI_OFF,
  STR_TOAST_LANG_SWITCH,
  STR_TOAST_RADAR_JUMP,
  // Pause / Victory / Defeat
  STR_PAUSED,
  STR_PAUSE_L1, STR_PAUSE_L2, STR_PAUSE_L3, STR_PAUSE_L4,
  STR_VICTORY, STR_DEFEAT,
  STR_FINAL_SCORE,
  STR_STAT_INF, STR_STAT_VEH_MECH, STR_STAT_BLDG, STR_STAT_RPG,
  STR_END_NEXT, STR_END_REDEPLOY,
  STR_COUNT
} StrId;

static const char *I18N_ZH[STR_COUNT] = {
  "麥浪鐵甲",
  "紀元2089・六國純代碼體素像素機甲戰爭",
  "全畫幅與多國程序化配樂皆由代碼即時運算",
  "六大政權爭奪跨洲糧倉與核心礦脈",

  "東境聯邦", "北歐寒鐵帝國", "新太平洋自治都", "沙海王國聯盟", "赤紅工團共和國", "歐羅巴神盾同盟",

  "1. 星野大戰場・都市/校園/鄉村 [全生態]",
  "2. 東境聯邦・麥海農村 [廣袤麥田]",
  "3. 北歐寒鐵・斷橋學鎮 [雨夜跨河]",
  "4. 新太平洋・霓虹雷暴 [摩天都會]",
  "5. 沙海聯盟・烈日綠洲 [沙漠堡壘]",
  "6. 赤紅工團・暴雪鋼城 [極地工廠]",

  "行動一：星野・城鄉學園大戰場",
  "行動二：東境・麥海農村",
  "行動三：北歐・斷橋學鎮",
  "行動四：新太・霓虹雷暴",
  "行動五：沙海・烈日綠洲",
  "行動六：赤紅・暴雪鋼城",

  "蒼穹-07 (東境聯邦)", "蒼穹07", "東境均衡機：雙聯機炮＋追蹤飛彈",
  "鐵砧-IV (北歐寒鐵)", "鐵砧IV", "北歐重甲機：貫穿電磁炮＋攻城迫擊炮",
  "赤隼-IX (新太平洋)", "赤隼IX", "新太空戰機：高速脈衝炮＋蜂群微彈",
  "烈陽-V (沙海聯盟)",  "烈陽V",  "沙海狙擊機：灼熱電漿槍＋燃燒集束彈",
  "聖騎-XII (歐羅巴)",  "聖騎12", "歐羅巴盾衛：五聯防空霰彈＋神盾脈衝",
  "雷錘-VIII (赤紅工團)","雷錘8", "赤紅砲擊機：雙聯高爆炮＋覆蓋火箭雨",

  "首領：北歐巨像 OMEGA",
  "首領：沙海法老 TITAN",
  "首領：赤紅沙皇 VULCAN",

  "晴日", "黃昏", "夜戰",
  "光照切換：晴日金秋", "光照切換：血色黃昏", "光照切換：霓虹夜戰",
  "晴朗", "降雨", "降雪", "雷暴",
  "天氣切換：晴朗微風", "天氣切換：細雨連綿（市民撐傘）", "天氣切換：漫天飛雪", "天氣切換：狂風雷暴（閃電轟鳴）",
  "機甲", "戰機", "坦克",
  "變形回歸：人型戰鬥機甲形態", "機體變形：高速噴射戰機形態！", "機體變形：重裝攻城坦克形態！",
  "變形", "近防", "天氣", "晝夜", "機甲", "戰區", "飛彈", "觀戰",
  "畫質：手機流暢", "畫質：標準均衡", "畫質：極致細節",
  "多國程序化配樂：開啟", "多國程序化配樂：關閉",

  "護甲", "噴射", "熱量",
  "飛彈", "近防", "就緒", "裝填",
  "雷達目標", "敵軍", "波次", "戰功",
  "AI觀戰", "繁體中文",
  "上下選擇・點擊/Enter出擊・[1-6]機甲・[L]中/EN",
  "點擊任務出擊・[1-6]機甲・[L]切換中英",
  "WASD移動 左鍵開火 右鍵飛彈 F變形 V天氣 T晝夜 點擊雷達空降 L中英",

  "第一波：東境麥海遭遇敵方步兵與裝甲車！",
  "第二波：敵軍主力坦克群與偵察機甲壓境！",
  "最終波：重裝突擊機甲降臨麥田前線！",
  "行動目標：強渡北歐雙橋，摧毀北岸兩座雷達塔！",
  "警戒：北歐寒鐵重甲中隊發動反撲！",
  "行動目標：突入新太平洋都會，摧毀三座指揮雷達！",
  "最高警報：北歐巨像 [OMEGA] 降臨中央公園！",
  "行動目標：突破沙海綠洲防線，摧毀三座沙漠雷達！",
  "最高警報：沙海霸主 [PHARAOH-TITAN] 現身綠洲！",
  "行動目標：攻入赤紅雪原鋼廠，摧毀三座核心塔！",
  "終極警報：赤紅熔爐 [TSAR-VULCAN] 全面覺醒！",
  "星野8192超大戰區！[F]變形 [V]天氣 點擊雷達空降",
  "目標雷達塔已摧毀！戰功 +600",
  "敵軍超級首領已殲滅！戰功 +2500",
  "近防脈衝凌空擊爆來襲火箭！戰功 +120",
  "武器過熱！按 [E] 緊急排熱冷卻",
  "拾取奈米修復箱！護甲與燃料恢復",
  "自動影院戰鬥 AI：已啟動",
  "已切回手動駕駛模式",
  "語言已切換：繁體中文",
  "雷達空降：已重新部署目標戰區！",

  "戰術暫停",
  "[ESC / P] 繼續作戰",
  "[1-6] 切換六國機甲  [T] 切換晝夜",
  "[B] 開關配樂  [L] 切換繁中/EN",
  "[R] 重新部署  [M] 返回主選單",
  "戰役勝利", "機甲損毀",
  "最終戰功",
  "殲滅敵軍步兵", "摧毀載具 / 機甲", "夷平城市建築", "近防空爆攔截",
  "[ENTER] 下一戰役   [R] 重玩   [M] 主選單",
  "[ENTER / R] 重新出擊   [M] 主選單"
};

static const char *I18N_EN[STR_COUNT] = {
  "GRAIN & STEEL",
  "EPOCH 2089 - 6-NATION PROCEDURAL VOXEL MECH WAR",
  "EVERY PIXEL & NATIONAL BGM COMPUTED LIVE IN CODE",
  "SIX SUPERPOWERS CLASH OVER THE TRANS-CONTINENTAL CORRIDOR",

  "EASTERN COMMONWEALTH", "NORDIC IRON EMPIRE", "NEO-PACIFIC METROPLEX", "SUNSEA COALITION", "RED FOUNDRY REPUBLIC", "EUROPA AEGIS UNION",

  "1. GRAND CORRIDOR: CITY/SCHOOL/VILLAGE",
  "2. EASTERN: GOLDEN HARVEST [VILLAGE]",
  "3. NORDIC:  FROST BRIDGE [RAIN TOWN]",
  "4. PACIFIC: NEON STORM [METROPLEX]",
  "5. SUNSEA:  OASIS SIEGE [DESERT]",
  "6. FOUNDRY: BLIZZARD MILL [SNOW]",

  "OP 1: GRAND CORRIDOR - CITY/SCHOOL",
  "OP 2: EASTERN - GOLDEN VILLAGE",
  "OP 3: NORDIC - RAINY BRIDGE TOWN",
  "OP 4: PACIFIC - NEON THUNDERSTORM",
  "OP 5: SUNSEA - DESERT OASIS",
  "OP 6: FOUNDRY - BLIZZARD MILL",

  "VANGUARD-07 (EASTERN)", "VANG-07", "EASTERN BALANCED: TWIN AUTOCANNON + MISSILES",
  "ANVIL-IV (NORDIC)",     "ANVL-IV", "NORDIC HEAVY: PIERCING RAILGUN + SIEGE MORTAR",
  "KESTREL-IX (PACIFIC)",  "KEST-IX", "PACIFIC AERIAL: RAPID PULSE + MICRO-SWARM",
  "SOLARIS-V (SUNSEA)",    "SOLR-V",  "SUNSEA SNIPER: PLASMA LANCE + THERMAL CLUSTER",
  "PALADIN-XII (EUROPA)",  "PLDN-12", "EUROPA SHIELD: FLAK SCATTER + AEGIS BARRIER",
  "KILN-VIII (FOUNDRY)",   "KILN-8",  "FOUNDRY ARTILLERY: HE SHELLS + ROCKET BARRAGE",

  "BOSS: COLOSSUS-OMEGA",
  "BOSS: PHARAOH-TITAN",
  "BOSS: TSAR-VULCAN",

  "DAY", "DUSK", "NIGHT",
  "LIGHTING: GOLDEN DAY", "LIGHTING: CRIMSON DUSK", "LIGHTING: CYBER NIGHT",
  "CLEAR", "RAIN", "SNOW", "STORM",
  "WEATHER: CLEAR SKIES", "WEATHER: STEADY RAIN (UMBRELLAS)", "WEATHER: SNOWFALL BLIZZARD", "WEATHER: THUNDERSTORM & LIGHTNING!",
  "MECH", "JET", "TANK",
  "TRANSFORM: BIPED MECH MODE", "TRANSFORM: HIGH-SPEED JET MODE!", "TRANSFORM: ARMORED SIEGE TANK!",
  "XFORM", "PD", "WTH", "TOD", "MECH", "MAP", "MSL", "AI",
  "QUALITY: MOBILE FAST", "QUALITY: BALANCED", "QUALITY: ULTRA",
  "NATIONAL BGM MUSIC: ON", "NATIONAL BGM MUSIC: OFF",

  "ARM", "JET", "HT",
  "MSL", "PD", "RDY", "LDG",
  "RADAR", "FOES", "W", "SCR",
  "AI:ON", "ENGLISH",
  "[UP/DN] SELECT  [ENTER/CLICK] DEPLOY  [1-6] MECH  [L] ZH/EN",
  "TAP TO DEPLOY  |  [1-6] MECH  |  [L] ZH/EN",
  "WASD:MOVE LMB:FIRE RMB:MSL F:XFORM V:WTH T:TOD CLICK RADAR:JUMP L:ZH/EN",

  "WAVE 1: ENEMY INFANTRY & APC IN EASTERN WHEAT!",
  "WAVE 2: ARMORED TANK CONVOY & SCOUT MECH INBOUND!",
  "FINAL WAVE: HEAVY ASSAULT MECH DEPLOYED!",
  "OBJECTIVE: CROSS NORDIC BRIDGES & DESTROY 2 RADARS!",
  "ALERT: NORDIC IRON MECH SQUADRON COUNTERATTACK!",
  "OBJECTIVE: BREACH METROPLEX & DESTROY 3 RADARS!",
  "WARNING! BOSS [COLOSSUS-OMEGA] IN CENTRAL PARK!",
  "OBJECTIVE: ASSAULT DESERT OASIS & DESTROY 3 RADARS!",
  "WARNING! DESERT BOSS [PHARAOH-TITAN] DETECTED!",
  "OBJECTIVE: STORM WINTER FOUNDRY & DESTROY 3 CORES!",
  "ULTIMATE ALERT: BOSS [TSAR-VULCAN] AWAKENED!",
  "8192x6144 GRAND CONTINENT! [F]XFORM [V]WEATHER CLICK RADAR TO JUMP",
  "OBJECTIVE RADAR TOWER DEMOLISHED! +600",
  "NATIONAL SUPER-BOSS DESTROYED! +2500",
  "POINT-DEFENSE AIRBURST INTERCEPT! +120",
  "WEAPON OVERHEAT! PRESS [E] TO VENT HEAT",
  "REPAIR NANITES COLLECTED! +ARMOR & FUEL",
  "AUTO-CINEMA BATTLE AI: ENGAGED",
  "MANUAL PILOT CONTROL: RESTORED",
  "LANGUAGE SWITCHED: ENGLISH",
  "RADAR AIRDROP: REDEPLOYED TO SECTOR!",

  "PAUSED",
  "[ESC / P] RESUME BATTLE",
  "[1-6] SWITCH 6 MECHS   [T] TIME OF DAY",
  "[B] TOGGLE BGM   [L] TOGGLE ZH/EN",
  "[R] RESTART   [M] MAIN MENU",
  "OPERATION VICTORY", "MECH DESTROYED",
  "FINAL SCORE",
  "INFANTRY ELIMINATED", "VEHICLES / MECHS", "BUILDINGS DEMOLISHED", "RPGS INTERCEPTED",
  "[ENTER] NEXT OPERATION   [R] REPLAY   [M] MENU",
  "[ENTER / R] REDEPLOY     [M] MAIN MENU"
};

static inline const char *T(StrId id) {
  if (id < 0 || id >= STR_COUNT) return "";
  return (g_lang == LANG_ZH) ? I18N_ZH[id] : I18N_EN[id];
}

#endif // GAME_I18N_H
