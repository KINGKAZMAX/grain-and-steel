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
  // 6 Supersonic Aircraft Forms & Red Alert Event Toasts
  STR_FORM_FIGHTER_0, STR_FORM_FIGHTER_1, STR_FORM_FIGHTER_2, STR_FORM_FIGHTER_3, STR_FORM_FIGHTER_4, STR_FORM_FIGHTER_5,
  STR_TOAST_KIROV_INBOUND, STR_TOAST_KIROV_DOWN, STR_TOAST_ORE_HARVEST, STR_TOAST_AFTERBURNER, STR_TOAST_TESLA_DOWN, STR_TOAST_PRISM_DOWN,
  // 6 New Gundam / Mobile Suit Playable Chassis (indices 6..11 in mechs)
  STR_MECH_6, STR_MECH_6_SHORT, STR_MECH_6_DESC,
  STR_MECH_7, STR_MECH_7_SHORT, STR_MECH_7_DESC,
  STR_MECH_8, STR_MECH_8_SHORT, STR_MECH_8_DESC,
  STR_MECH_9, STR_MECH_9_SHORT, STR_MECH_9_DESC,
  STR_MECH_10, STR_MECH_10_SHORT, STR_MECH_10_DESC,
  STR_MECH_11, STR_MECH_11_SHORT, STR_MECH_11_DESC,
  // 6 New Aircraft Form Labels (for mechs 6..11)
  STR_FORM_FIGHTER_6, STR_FORM_FIGHTER_7, STR_FORM_FIGHTER_8, STR_FORM_FIGHTER_9, STR_FORM_FIGHTER_10, STR_FORM_FIGHTER_11,
  // 4th Boss
  STR_BOSS_PSYCHO,
  // 4 Authentic Red Alert Sidebar Category Tabs
  STR_TAB_BUILD, STR_TAB_UNIT, STR_TAB_MECH, STR_TAB_SYS,
  // 8 Red Alert Build-Tab Tile Labels
  STR_BLD_TESLA, STR_BLD_PRISM, STR_BLD_SAM, STR_BLD_ORE, STR_BLD_BARR, STR_BLD_WARF, STR_BLD_HELI, STR_BLD_REPAIR,
  // 8 Red Alert Unit-Tab Tile Labels
  STR_UNT_APOC, STR_UNT_PRISM, STR_UNT_MLRS, STR_UNT_HELI, STR_UNT_KIROV, STR_UNT_HARV, STR_UNT_INF, STR_UNT_DRONE,
  // New Gameplay Toasts
  STR_TOAST_BUILD_OK, STR_TOAST_NO_FUNDS, STR_TOAST_UNIT_READY, STR_TOAST_SHIP_ENGAGE, STR_TOAST_CHRONO_PULSE, STR_TOAST_STEALTH_ALERT, STR_TOAST_PSYCHO_AWAKEN,
  // Short In-Game Mech Selector Labels
  STR_MECH_PREV, STR_MECH_NEXT, STR_RA_CODEX,
  // v6.1 Real-Physics Weapons, Active Defenses, Settings & Achievements
  STR_WPN_0, STR_WPN_1, STR_WPN_2, STR_WPN_3,
  STR_TOAST_WPN_0, STR_TOAST_WPN_1, STR_TOAST_WPN_2, STR_TOAST_WPN_3,
  STR_TOAST_MSL_CANCEL, STR_TOAST_FLARE, STR_TOAST_SHIELD_ON, STR_TOAST_SHIELD_OFF,
  STR_TOAST_NO_CANCEL_LASER, STR_TOAST_ACH_UNLOCK,
  STR_SET_TITLE, STR_SET_MASTER, STR_SET_SFX, STR_SET_BGM, STR_SET_DIFF,
  STR_SET_SHAKE, STR_SET_FLASH, STR_SET_COLORBLIND, STR_SET_SCALE, STR_SET_FPS,
  STR_DIFF_0, STR_DIFF_1, STR_DIFF_2,
  STR_ACH_TITLE, STR_CREDITS_TITLE, STR_RANK_LBL,
  // v7 Hong Kong Victoria Harbour — Pacific Rim Tribute
  STR_OP7_MENU, STR_OP7_TITLE, STR_BOSS_KAIJU, STR_TOAST_OP7_W1, STR_TOAST_OP7_KAIJU,
  STR_COUNT
} StrId;

static const char *I18N_ZH[STR_COUNT] = {
  "麥浪鐵甲",
  "紀元2089・紅警磁暴/光棱/基洛夫×超音速變形機甲戰",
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
  "變形回歸：人型戰鬥機甲形態", "機體變形：超音速飛行器形態！[空白鍵]音爆加力", "機體變形：重裝攻城坦克形態！",
  "變形", "近防", "天氣", "晝夜", "機甲", "戰區", "飛彈", "觀戰",
  "畫質：手機流暢", "畫質：標準均衡", "畫質：極致細節",
  "多國程序化配樂：開啟", "多國程序化配樂：關閉",

  "護甲", "噴射", "熱量",
  "飛彈", "近防", "就緒", "裝填",
  "雷達目標", "敵軍", "波次", "戰功",
  "AI觀戰", "繁體中文",
  "上下選擇・點擊/Enter出擊・[1-6]機甲・[L]中/EN",
  "點擊任務出擊・[1-6]機甲・[L]切換中英",
  "WASD移動 左鍵開火 Q武器 Z干擾彈 X力場 E近防 F飛行 空白鍵音爆 Tab分頁",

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
  "[ENTER / R] 重新出擊   [M] 主選單",

  "超音機", "飛艇機", "天狗機", "烈陽機", "女武神", "強擊機",
  "最高警報：基洛夫重型空艇已進入戰區上空！[F]變形攔截",
  "基洛夫重型空艇凌空擊墜！戰功 +1500",
  "採集紅警黃金礦脈！戰功 +250",
  "超音速加力全開！音爆衝破音障！",
  "敵軍磁暴線圈已摧毀！戰功 +400",
  "敵軍光棱防禦塔已摧毀！戰功 +400",

  /* STR_MECH_6..11 */
  "RX-89 白星・天刃 (聯邦宇宙軍)", "白星89", "光束步槍＋三色盾牌・核心戰機",
  "Z-07 蒼穹・脈衝 (軌道變形隊)", "脈衝Z7", "超長高能光束炮・全速三角波騎兵",
  "F-92 自由・星翼 (星環和平軍)", "星翼92", "展開式天使光翼・高速攔截陣列",
  "U-01 獨角・純白 (新人類計畫)", "獨角01", "精神感應赤紅骨架・光束麥格農",
  "MS-06S 赤彗・薩克 (火星前線)", "赤彗06", "獨眼指揮官角・重型火箭筒",
  "NU-93 浮遊・穹頂 (地球防衛圈)", "穹頂93", "非對稱浮遊炮陣列・光束屏障",

  /* STR_FORM_FIGHTER_6..11 */
  "核心機", "波騎兵", "星翼機", "感應機", "突擊艙", "浮遊機",

  /* STR_BOSS_PSYCHO */
  "終極首領：軌道魔裝 PSYCHO-ARCHON",

  /* STR_TAB_BUILD..SYS */
  "建造", "部隊", "機體", "戰術",

  /* STR_BLD_TESLA..REPAIR */
  "磁暴", "光棱", "防空", "礦廠", "兵營", "軍工", "停機", "修復",

  /* STR_UNT_APOC..DRONE */
  "天啟", "光棱", "火箭", "直昇", "基洛", "礦車", "步兵", "僚機",

  /* STR_TOAST_BUILD_OK..PSYCHO_AWAKEN */
  "建造指令已確認！生產線運轉中",
  "資金不足！需要更多紅警黃金礦脈",
  "部隊生產就緒！隨時聽候調遣",
  "海軍戰艦編隊已接敵交火！",
  "超時空傳送脈衝啟動：全軍瞬移！",
  "偵測到敵軍隱形單位潛入！",
  "最高警告：軌道魔裝 [PSYCHO-ARCHON] 降臨！",

  /* STR_MECH_PREV, STR_MECH_NEXT, STR_RA_CODEX */
  "上一台", "下一台", "紅警代碼",
  /* STR_WPN_0..3 */
  "主炮", "防空", "光束", "齊射",
  /* STR_TOAST_WPN_0..3 */
  "武器切換：機體專屬主炮（物理慣性繼承）",
  "武器切換：高射速防空霰彈（可攔截來襲飛彈！）",
  "武器切換：光速聚能雷射（無法被飛彈抵消！）",
  "武器切換：重型拋物線齊射（可與敵方飛彈對沖抵消！）",
  /* STR_TOAST_MSL_CANCEL .. NO_CANCEL_LASER .. ACH_UNLOCK */
  "飛彈物理對撞！雙方空中互爆抵消 +$120",
  "干擾箔條彈發射！成功破壞敵方飛彈雷達鎖定",
  "反應護盾／力場展開！動能與爆炸減傷 70%",
  "反應護盾／力場已解除",
  "物理提示：光速雷射無法被飛彈或對射光束抵消！",
  "成就解鎖：",
  /* Settings / Achievements / Credits */
  "系統與無障礙設定", "總音量", "音效音量", "配樂音量", "戰役難度",
  "震屏強度", "閃光強度(光敏)", "色盲圖形模式", "整數像素縮放", "顯示FPS",
  "新兵(0.75x)", "老兵(1.0x)", "指揮官(1.35x)",
  "成就徽章與軍銜", "製作資訊", "軍銜",
  /* v7 Hong Kong Victoria Harbour */
  "7. 香港維港・環太平洋 [霓虹雷暴]",
  "行動七：香港維港・環太平洋防衛戰",
  "五級巨獸：深海利維坦 LEVIATHAN-V",
  "警報：維港裂縫開啟！守護破碎穹頂基地與跨海大橋！",
  "最高警報：五級怪獸 [LEVIATHAN-V] 自維港裂縫登陸！"
};

static const char *I18N_EN[STR_COUNT] = {
  "GRAIN & STEEL",
  "EPOCH 2089 - RED ALERT TESLA/PRISM/KIROV & SUPERSONIC MECH WAR",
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
  "TRANSFORM: BIPED MECH MODE", "TRANSFORM: SUPERSONIC AIRCRAFT! [SPACE] AFTERBURNER", "TRANSFORM: ARMORED SIEGE TANK!",
  "XFORM", "PD", "WTH", "TOD", "MECH", "MAP", "MSL", "AI",
  "QUALITY: MOBILE FAST", "QUALITY: BALANCED", "QUALITY: ULTRA",
  "NATIONAL BGM MUSIC: ON", "NATIONAL BGM MUSIC: OFF",

  "ARM", "JET", "HT",
  "MSL", "PD", "RDY", "LDG",
  "RADAR", "FOES", "W", "SCR",
  "AI:ON", "ENGLISH",
  "[UP/DN] SELECT  [ENTER/CLICK] DEPLOY  [1-6] MECH  [L] ZH/EN",
  "TAP TO DEPLOY  |  [1-6] MECH  |  [L] ZH/EN",
  "WASD:MOVE Q:WPN Z:FLARE X:SHIELD E:PD F:FLY SPACE:MACH TAB:RA-BAR",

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
  "[ENTER / R] REDEPLOY     [M] MAIN MENU",

  "JET-07", "VTOL", "TENGU", "SOLAR", "VALK", "BOMBER",
  "WARNING! KIROV AIRSHIP REPORTING! PRESS [F] TO INTERCEPT!",
  "KIROV AIRSHIP SHOT DOWN! +1500 CREDITS",
  "GOLDEN ORE HARVESTED! +250 CREDITS",
  "AFTERBURNER OVERDRIVE! SONIC BOOM!",
  "ENEMY TESLA COIL DESTROYED! +400",
  "ENEMY PRISM TOWER DESTROYED! +400",

  /* STR_MECH_6..11 */
  "RX-89 WHITE STAR (SPACE FORCE)", "WHT-89", "BEAM RIFLE + TRIPLE SHIELD + CORE FIGHTER",
  "Z-07 PULSE RIDER (ORBITAL SQUAD)", "PLS-Z7", "LONG-RANGE HIGH-ENERGY BEAM + WAVE RIDER",
  "F-92 FREEDOM WING (PEACE FORCE)", "WING92", "DEPLOYED ANGEL WINGS + HIGH-SPEED INTERCEPT",
  "U-01 UNICORN WHITE (NEWTYPE PROJ)", "UNC-01", "PSYCHOFRAME RED GLOW + BEAM MAGNUM",
  "MS-06S RED COMET (MARS FRONT)", "COMET6", "COMMANDER HORN + HEAVY ROCKET BAZOOKA",
  "NU-93 FIN FUNNEL (EARTH DEFENSE)", "NU-93", "ASYMMETRIC FUNNEL ARRAY + I-FIELD BARRIER",

  /* STR_FORM_FIGHTER_6..11 */
  "CORE", "WAVE", "WING", "NT-D", "POD", "NUJET",

  /* STR_BOSS_PSYCHO */
  "BOSS: PSYCHO-ARCHON",

  /* STR_TAB_BUILD..SYS */
  "BLD", "UNT", "MS", "SYS",

  /* STR_BLD_TESLA..REPAIR */
  "TSLA", "PRSM", "SAM", "ORE", "BARR", "FACT", "HELI", "FIX",

  /* STR_UNT_APOC..DRONE */
  "APOC", "PRSM", "MLRS", "HELI", "KIRV", "HARV", "INF", "UAV",

  /* STR_TOAST_BUILD_OK..PSYCHO_AWAKEN */
  "BUILD ORDER CONFIRMED! PRODUCTION ACTIVE",
  "INSUFFICIENT FUNDS! HARVEST ORE REQUIRED",
  "UNIT READY! STANDING BY FOR DEPLOYMENT",
  "NAVAL BATTLEGROUP ENGAGING HOSTILES!",
  "CHRONO-SPHERE PULSE ACTIVE: UNITS TELEPORTED!",
  "STEALTH UNIT INFILTRATION DETECTED!",
  "MAXIMUM ALERT: ORBITAL ARCHON AWAKENED!",

  /* STR_MECH_PREV, STR_MECH_NEXT, STR_RA_CODEX */
  "PREV", "NEXT", "RA CODEX",
  /* STR_WPN_0..3 */
  "MAIN", "FLAK", "BEAM", "SALVO",
  /* STR_TOAST_WPN_0..3 */
  "WEAPON: CHASSIS PRIMARY (PLATFORM VELOCITY INHERITED)",
  "WEAPON: HIGH-RPM FLAK INTERCEPTOR (SHOOTS DOWN MISSILES!)",
  "WEAPON: LIGHT-SPEED LASER (CANNOT BE CANCELLED BY MISSILES!)",
  "WEAPON: BALLISTIC SALVO (CANCELS ENEMY MISSILES MID-AIR!)",
  /* STR_TOAST_MSL_CANCEL .. NO_CANCEL_LASER .. ACH_UNLOCK */
  "MISSILE COLLISION! MUTUAL MID-AIR INTERCEPT +$120",
  "CHAFF / FLARES DEPLOYED! ENEMY RADAR LOCK BROKEN",
  "REACTIVE SHIELD / I-FIELD ONLINE (-70% KINETIC DMG)",
  "REACTIVE SHIELD / I-FIELD OFFLINE",
  "PHYSICS NOTE: LASERS CANNOT BE CANCELLED BY MISSILES!",
  "ACHIEVEMENT UNLOCKED: ",
  /* Settings / Achievements / Credits */
  "SYSTEM & ACCESSIBILITY", "MASTER VOL", "SFX VOL", "BGM VOL", "DIFFICULTY",
  "CAM SHAKE", "FLASH LIMIT", "COLORBLIND SHAPES", "INTEGER SCALE", "SHOW FPS",
  "RECRUIT(0.75x)", "VETERAN(1.0x)", "COMMANDER(1.35x)",
  "ACHIEVEMENTS & RANK", "CREDITS", "RANK",
  /* v7 Hong Kong Victoria Harbour */
  "7. HONG KONG: VICTORIA HARBOUR [STORM]",
  "OP 7: HONG KONG - PACIFIC RIM HARBOUR",
  "CAT-V KAIJU: LEVIATHAN-V",
  "ALERT: HARBOUR BREACH ACTIVE! DEFEND THE SHATTERDOME!",
  "CODE RED: CAT-V KAIJU [LEVIATHAN-V] BREACHING VICTORIA HARBOUR!"
};

static inline const char *T(StrId id) {
  if (id < 0 || id >= STR_COUNT) return "";
  return (g_lang == LANG_ZH) ? I18N_ZH[id] : I18N_EN[id];
}

#endif // GAME_I18N_H
