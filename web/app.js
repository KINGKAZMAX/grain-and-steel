// GRAIN & STEEL v6 — Epoch 2089
// Red Alert Classic Architecture (Tesla Coil, Prism Tower, Chronosphere, Construction Yard, Ore Refinery, Harvester, Kirov Airship, Apocalypse Tank, Prism Tank),
// Modern Military (HIMARS, Patriot SAM, Apache, Stealth Bomber, Aegis Destroyer, Recon UAV),
// 8192x6144 Continental Mega-Worlds, 512x288 Panoramic Viewport, 12 Transforming Mechs (6 Nations + 6 Gundam/MS Archetypes),
// Worldview & Military Codex Drawer [C], Living Humans & Traffic, Rain/Snow/Storm Lightning, Red Alert 4-Tab Sidebar w/ Click-on-Radar Jump!
(() => {
  const canvas = document.getElementById('game');
  const ctx = canvas.getContext('2d', { alpha: false, desynchronized: true });
  const loadEl = document.getElementById('loading');
  const loadStatus = document.getElementById('load-status');
  const audioBanner = document.getElementById('audio-banner');
  const topbar = document.getElementById('topbar');
  const selMap = document.getElementById('tb-map');
  const selMech = document.getElementById('tb-mech');
  const deckMaps = document.getElementById('deck-maps');
  const deckMechs = document.getElementById('deck-mechs');
  const codexModal = document.getElementById('codex-modal');
  const codexTabsEl = document.getElementById('codex-tabs');
  const codexBodyEl = document.getElementById('codex-body');

  const isTouchDevice = ('ontouchstart' in window) || (navigator.maxTouchPoints > 0) || window.matchMedia('(pointer: coarse)').matches;
  if (isTouchDevice) document.body.classList.add('touch-on');

  const MECH_COUNT = 12;

  const UI_TEXT = {
    0: { // Traditional Chinese (LANG_ZH)
      title: '麥浪鐵甲 · GRAIN & STEEL — 紀元2089紅警×高達12機體超音速變形機甲戰',
      menu: '選單',
      langBtn: '繁/EN',
      codex: '檔案',
      xform: ['變形', '飛行器', '飛行器'],
      wth: ['晴朗', '降雨', '降雪', '雷暴'],
      tod: ['晴日', '黃昏', '夜戰'],
      ai: 'AI',
      sfx: '音效',
      bgm: '配樂',
      touch: '觸控',
      shot: '截圖',
      fs: '全螢幕',
      hint: 'WASD 移動 · 左鍵開火 · 右鍵副武 · Q/滾輪 武器 · Z 誘餌彈 · X 護盾 · E 近防 · F 變形 · 空白音爆 · Tab 分頁 · N/J/K 速建 · G 切歌 · C 檔案',
      audioBanner: '🔊 點擊螢幕任意位置開啟即時合成雨雪雷鳴、音爆變形音效與紅警風格六國配樂',
      move: '移動', fire: '主炮', msl: '副武', fly: '升空', flyJet: '音爆', xformLbl: '飛行', boostLbl: '加力', pd: '近防',
      maps: ['1 星野城鄉學園', '2 東境麥海農村', '3 北歐斷橋學鎮', '4 新太霓虹雷暴', '5 沙海烈日綠洲', '6 赤紅暴雪鋼城', '7 香港維港·環太平洋'],
      mapsShort: ['星野學園', '東境農村', '北歐雨橋', '新太雷暴', '沙海綠洲', '赤紅暴雪', '香港維港'],
      deckMapHdr: '七大大陸級戰區（8192×6144 · 含香港維港）',
      deckMechHdr: '十二型超音速變形機甲 · 六國 + 高達系譜（[ / ] 切換 · F 飛行）',
      deckTip: 'F 變形 · 空白音爆 · Q 武器 · Z 誘餌彈 · X 護盾 · Tab 分頁 · C 檔案',
      mechs: [
        '1 東境·蒼穹07[飛行器]',
        '2 北歐·鐵砧IV[飛行器]',
        '3 新太·赤隼IX[飛行器]',
        '4 沙海·烈陽V[飛行器]',
        '5 歐盟·聖騎12[飛行器]',
        '6 赤紅·雷錘8[飛行器]',
        '7 聯邦·白星89[核心機]',
        '8 軌道·脈衝Z7[波騎兵]',
        '9 星環·星翼92[星翼機]',
        '10 獨角·純白01[感應機]',
        '11 火星·赤彗06[突擊艙]',
        '12 地球·穹頂93[浮遊機]'
      ],
      mechsShort: ['蒼穹07','鐵砧IV','赤隼IX','烈陽V','聖騎12','雷錘8','白星89','脈衝Z7','星翼92','獨角01','赤彗06','穹頂93']
    },
    1: { // English (LANG_EN)
      title: 'GRAIN & STEEL — Epoch 2089 Red Alert x 12 Transforming Mechs & MS Lineage',
      menu: 'MENU',
      langBtn: 'EN/繁',
      codex: 'CODEX',
      xform: ['XFORM', 'AIRCRAFT', 'AIRCRAFT'],
      wth: ['CLEAR', 'RAIN', 'SNOW', 'STORM'],
      tod: ['DAY', 'DUSK', 'NIGHT'],
      ai: 'AI',
      sfx: 'SFX',
      bgm: 'BGM',
      touch: 'TOUCH',
      shot: 'SHOT',
      fs: 'FULL',
      hint: 'WASD Move · LMB Fire · RMB Alt · Q/Wheel Wpn · Z Flares · X Shield · E PD · F Flight · Space Boost · Tab Sidebar · N/J/K Build · G BGM · C Codex',
      audioBanner: '🔊 Tap anywhere to enable Sonic Boom / Tesla / Thunder SFX & Red Alert 6-Nation BGM',
      move: 'MOVE', fire: 'FIRE', msl: 'ALT', fly: 'HOVER', flyJet: 'MACH', xformLbl: 'FLY', boostLbl: 'BOOST', pd: 'PD',
      maps: ['1 Grand City/School', '2 Eastern Village', '3 Nordic Rain Town', '4 Pacific Storm', '5 Sunsea Oasis', '6 Foundry Blizzard', '7 Hong Kong Harbour'],
      mapsShort: ['Grand', 'Eastern', 'Nordic', 'Pacific', 'Sunsea', 'Foundry', 'HK Rim'],
      deckMapHdr: '7 CONTINENTAL THEATERS (8192x6144 · HK HARBOUR)',
      deckMechHdr: '12 TRANSFORMING MECHS · 6 NATIONS + MS LINEAGE ([ / ] CYCLE · F FLIGHT)',
      deckTip: 'F Flight · Space Boost · Q Wpn · Z Flares · X Shield · Tab · C Codex',
      mechs: [
        '1 VANGUARD [AIRCRAFT]',
        '2 ANVIL-IV [AIRCRAFT]',
        '3 KESTREL [AIRCRAFT]',
        '4 SOLARIS [AIRCRAFT]',
        '5 PALADIN [AIRCRAFT]',
        '6 KILN-8 [AIRCRAFT]',
        '7 STARBLADE-89 [CORE]',
        '8 ZEPHYR-Z7 [WAVE]',
        '9 SERAPHIM-92 [WING]',
        '10 MONOCORN-01 [NT-D]',
        '11 COMET-06S [POD]',
        '12 AETHER-93 [NUJET]'
      ],
      mechsShort: ['VANG','ANVL','KEST','SOLR','PLDN','KILN','RX89','Z-07','F-92','U-01','MS06','NU93']
    }
  };

  const CODEX_DATA = {
    0: {
      tag: 'EPOCH 2089 // 機密戰術檔案庫',
      title: '紀元 2089 世界觀與軍事檔案',
      tabs: [
        { id: 'all', label: '全部總覽' },
        { id: 'world', label: '紀元世界觀' },
        { id: 'mechs', label: '12型機甲系譜' },
        { id: 'arsenal', label: '現代/紅警軍械' },
        { id: 'ops', label: '操作與四分頁欄' }
      ],
      deploy: '立即出擊',
      deployed: '當前出擊機體',
      worldHdr: '紀元 2089 世界觀與三大科技樹',
      worldSub: '六大強國 × 軌道殖民聯邦 × 火星邊境公國',
      lore: '紀元 2089 年，高能礦脈與軌道電梯成為全球命脈。陸地六大強國在 8192×6144 大陸級戰區構築紅警式基地防線——融合「磁暴線圈 Tesla」、「光棱折射塔 Prism」與「超時空傳送儀 Chrono」。同時，軌道殖民聯邦與火星邊境公國將「NT-D 精神感應骨架 (Psycho-Frame)」導入可變形機動戰士，地球防線正式邁入超音速空地一體機甲時代。',
      factions: [
        { name: '陸地六大強國 (Terrestrial 6)', badge: 'EARTH COALITION', bCls: 'green', accent: 'modern-accent', meta: '東境 / 北歐 / 新太 / 沙海 / 歐盟 / 赤紅', desc: '掌控陸地糧倉、工業鋼城與深海航道。部署標準紅警建造廠、礦石精煉廠、愛國者防空陣與海馬斯火箭炮群。' },
        { name: '軌道殖民聯邦 (Orbital Fed)', badge: 'ORBITAL MS', bCls: 'gold', accent: 'gold-accent', meta: '白星89 · 脈衝Z7 · 星翼92 · 獨角01 · 穹頂93', desc: '駐紮拉格朗日點軌道環的精英試作部隊，主導核心戰機、波騎兵可變架構、星翼羽翼光束與浮遊感應炮。' },
        { name: '火星邊境公國 (Mars Principality)', badge: 'RED COMET', bCls: 'red', accent: 'ra-accent', meta: '赤彗06 [突擊艙] · 高機動降落突襲', desc: '以赤紅礦業與高重力殖民地為基地，擅長三倍速紅彗星突擊與大氣層突入艙奇襲戰術。' },
        { name: 'NT-D 精神感應骨架', badge: 'PSYCHO-FRAME', bCls: 'purple', accent: 'chrono-accent', meta: '獨角01 / 穹頂93 核心武裝', desc: '微米級精神感應金屬嵌入裝甲內壁，使機體反應接近神經反射速度，解鎖純白感應力場與浮遊炮聯動鎖定。' },
        { name: '紅警三大超級科技樹', badge: 'CHRONO · TESLA · PRISM', bCls: '', accent: 'prism-accent', meta: '超時空 / 磁暴電弧 / 聚能光棱', desc: '超時空傳送儀負責跨戰區突襲；磁暴線圈提供超高壓連鎖電擊；光棱塔群透過折射鏡陣列疊加毀滅性光束。' }
      ],
      mechsHdr: '12 型可變形機甲與高達系譜',
      mechsSub: '點擊「立即出擊」即時切換機體 (快捷鍵 [ / ])',
      mechs: [
        { name: '01 蒼穹07 · VANGUARD', fac: '東境聯合', mode: '超音速攔截機', ms: false, desc: '全天候雙形態均衡主戰機，高速變形掠地截擊，擅長麥海開闊戰線機動打擊。' },
        { name: '02 鐵砧IV · ANVIL-IV', fac: '北歐工聯', mode: '重裝傾轉飛艇', ms: false, desc: '重裝複合裝甲與破陣重炮，斷橋與雨霧守勢戰中的移動鋼鐵堡壘。' },
        { name: '03 赤隼IX · KESTREL', fac: '新太聯邦', mode: '高機動天狗機', ms: false, desc: '極致航向敏捷與連發追蹤彈，專精霓虹城市雷暴夜戰的繞背突襲。' },
        { name: '04 烈陽V · SOLARIS', fac: '沙海共和', mode: '熱能聚光翼機', ms: false, desc: '耐高溫折射塗層與高能熱束主炮，沙海烈日下具備強大遠程壓制力。' },
        { name: '05 聖騎12 · PALADIN', fac: '歐盟聖盾', mode: '女武神可變機', ms: false, desc: '防禦護盾與精準近防攔截兼具，可快速馳援友軍建造廠與精煉廠防線。' },
        { name: '06 雷錘8 · KILN-8', fac: '赤紅重工', mode: '重型強擊轟炸', ms: false, desc: '對地重轟與裝甲集群剋星，搭配天啟坦克與基洛夫空艇形成赤紅鋼鐵洪流。' },
        { name: '07 白星89 · STARBLADE-89', fac: '軌道聯邦', mode: '核心戰機 CORE', ms: true, desc: '初代經典元祖系譜！具備核心戰機分離突擊機構，白星塗裝、光束軍刀與高精度步槍均衡無雙。' },
        { name: '08 脈衝Z7 · ZEPHYR-Z7', fac: '軌道聯邦', mode: '波騎兵 WAVE', ms: true, desc: '大氣層突入型可變機動戰士，一鍵變形超音速波騎兵，音爆加力貫穿敵軍防空網。' },
        { name: '09 星環·星翼92 · SERAPHIM-92', fac: '星環陣線', mode: '星翼機 WING', ms: true, desc: '展開式雙聯光翼推進器，具備高空滯空壓制與高貫穿聚能光束連射火力。' },
        { name: '10 獨角·純白01 · MONOCORN-01', fac: '軌道特勤', mode: '感應機 NT-D', ms: true, desc: '搭載全框架精神感應骨架，NT-D 模式解鎖極限爆發機動與反感應力場護盾。' },
        { name: '11 火星·赤彗06 · COMET-06S', fac: '火星公國', mode: '突擊艙 POD', ms: true, desc: '赤紅指揮官專用塗裝！高速推進突擊艙形態具備驚人瞬時速度與側翼火箭齊射。' },
        { name: '12 地球·穹頂93 · AETHER-93', fac: '地球統合', mode: '浮遊機 NUJET', ms: true, desc: '新時代旗艦機體，搭載浮遊感應翼片與全向光束防禦幕，空地一體統御全圖戰場。' }
      ],
      arsenalHdr: '現代軍事與紅警經典軍械庫',
      arsenalSub: '15 項核心防禦建築、重裝載具與支援體系',
      arsenal: [
        { name: '磁暴線圈 Tesla Coil', cat: '紅警防禦', bCls: 'red', accent: 'ra-accent', desc: '經典赤紅高壓防禦塔，釋放連鎖閃電撕裂接近的坦克與機甲。' },
        { name: '光棱塔 Prism Tower', cat: '紅警防禦', bCls: '', accent: 'prism-accent', desc: '高能光學折射塔，多塔聯動可匯聚毀滅性光束打擊重裝目標。' },
        { name: '超時空傳送儀 Chronosphere', cat: '超級武器', bCls: 'purple', accent: 'chrono-accent', desc: '扭曲局部時空座標，執行跨區戰術投送與奇襲部署。' },
        { name: '建造廠 Construction Yard', cat: '基地核心', bCls: 'gold', accent: 'gold-accent', desc: '機動基地車 (MCV) 展開後的核心中樞，維持建築建造與科技解鎖。' },
        { name: '礦石精煉廠 Ore Refinery', cat: '經濟後勤', bCls: 'gold', accent: 'gold-accent', desc: '提煉戰區礦脈並持續轉化為軍費，支撐重型部隊量產。' },
        { name: '武裝採礦車 Harvester', cat: '經濟後勤', bCls: 'gold', accent: 'gold-accent', desc: '重裝採礦載具，自動往返礦區與精煉廠輸送戰略資源。' },
        { name: '基洛夫空艇 Kirov Airship', cat: '紅警王牌', bCls: 'red', accent: 'ra-accent', desc: '標誌性巨型重甲飛艇，具備超厚耐久與毀滅性地毯式重磅轟炸。' },
        { name: '天啟坦克 Apocalypse Tank', cat: '紅警王牌', bCls: 'red', accent: 'ra-accent', desc: '雙聯裝主炮加上防空飛彈的重型雙履帶陸戰霸主。' },
        { name: '光棱坦克 Prism Tank', cat: '紅警王牌', bCls: '', accent: 'prism-accent', desc: '遠距離高能光束散射炮車，擅長瓦解敵軍防線與集群目標。' },
        { name: '海馬斯火箭炮 HIMARS MLRS', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '高機動多管精準火箭系統，提供跨地形遠程面覆蓋火力支援。' },
        { name: '愛國者防空飛彈 Patriot SAM', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '全自動相控陣防空系統，高速攔截敵機、空艇與來襲導彈。' },
        { name: '阿帕契攻擊直升機 Apache', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '樹梢高度低空獵殺載具，配備鏈炮與反裝甲地獄火飛彈。' },
        { name: '幽靈匿蹤轟炸機 Stealth Bomber', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '低可探測飛翼轟炸機，高速突防精準投擲重型穿透彈藥。' },
        { name: '神盾級驅逐艦 Aegis Destroyer', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '海上區域防空與巡弋飛彈打擊平台，封鎖沿岸與水域航道。' },
        { name: '戰術偵察無人機 Recon UAV', cat: '現代軍武', bCls: 'green', accent: 'modern-accent', desc: '長航時高空偵察節點，擴大戰場視野並輔助雷達目標標定。' }
      ],
      opsHdr: '按鍵操作與紅警四分頁欄說明',
      opsSub: '右側經典紅警控制面板支援直接點擊與雷達跳躍',
      sidebar4: [
        { name: '建造 BUILD', badge: 'TAB 1', bCls: 'gold', accent: 'gold-accent', desc: '部署發電廠、礦石精煉廠、磁暴線圈、光棱塔、愛國者防空陣等防禦與基地建築。' },
        { name: '部隊 UNITS', badge: 'TAB 2', bCls: 'red', accent: 'ra-accent', desc: '生產天啟坦克、光棱坦克、海馬斯火箭炮、採礦車、基洛夫空艇與現代空海支援編隊。' },
        { name: '機體 MECH', badge: 'TAB 3', bCls: '', accent: 'prism-accent', desc: '檢視當前駕駛機甲武裝狀態、形態切換 (機甲/飛行器) 與十二型系譜快速調換。' },
        { name: '戰術 TACTICS', badge: 'TAB 4', bCls: 'purple', accent: 'chrono-accent', desc: '觸發偵察機、空襲支援、超時空投送與全域戰術指令，掌握大圖戰局主動權。' }
      ],
      keys: [
        { k: 'WASD', v: '機甲移動 / 飛行航向操控' },
        { k: '左鍵 / 右鍵', v: '主武器開火 / 副武飛彈齊射' },
        { k: 'F', v: '超音速飛行器 / 機甲形態變形' },
        { k: 'SPACE', v: '長按升空 / 音爆加力推進 (Sonic Boom)' },
        { k: 'SHIFT', v: '瞬時衝刺閃避 / 噴射加力' },
        { k: '[ / ]', v: '循環切換全部 12 型機甲' },
        { k: '1 - 6', v: '快速切換六國主力機甲' },
        { k: '點擊雷達', v: '小地圖瞬間跳躍視角與戰術定位' },
        { k: 'C', v: '開啟 / 關閉 紀元2089軍事檔案' },
        { k: 'ESC', v: '關閉檔案視窗 / 暫停遊戲' },
        { k: 'E / Q', v: '近防攔截脈衝 (PD)' },
        { k: 'V / T / L', v: '天氣切換 / 晝夜光影 / 繁英雙語' }
      ]
    },
    1: {
      tag: 'EPOCH 2089 // CLASSIFIED ARCHIVE',
      title: 'Epoch 2089 Worldview & Military Codex',
      tabs: [
        { id: 'all', label: 'Overview' },
        { id: 'world', label: 'Worldview' },
        { id: 'mechs', label: '12 Mechs' },
        { id: 'arsenal', label: 'Arsenal' },
        { id: 'ops', label: 'Controls & Sidebar' }
      ],
      deploy: 'DEPLOY',
      deployed: 'ACTIVE UNIT',
      worldHdr: 'Epoch 2089 Worldview & Core Tech Trees',
      worldSub: 'Six Terrestrial Nations × Orbital Colony Fed × Mars Principality',
      lore: 'In Epoch 2089, high-yield ore veins and orbital elevators drive global conflict. Six Terrestrial Nations fortify massive 8192×6144 continental theaters with Red Alert doctrines—Tesla Coils, Prism Towers, and Chronospheres—while the Orbital Colony Federation and Mars Frontier Principality deploy transforming Mobile Suits infused with NT-D Psycho-Frame technology, forging a supersonic combined-arms war.',
      factions: [
        { name: 'Six Terrestrial Nations', badge: 'EARTH COALITION', bCls: 'green', accent: 'modern-accent', meta: 'Eastern / Nordic / Pacific / Sunsea / Euro / Foundry', desc: 'Control continental breadbaskets, steel foundries, and sea lanes. Field classic ConYards, Ore Refineries, Patriot SAMs, and HIMARS batteries.' },
        { name: 'Orbital Colony Federation', badge: 'ORBITAL MS', bCls: 'gold', accent: 'gold-accent', meta: 'RX-89 · Z-07 · F-92 · U-01 · NU-93', desc: 'Elite prototype corps operating around Lagrange orbital rings—pioneers of Core Fighters, Wave Rider transforms, Wing thrusters, and Nu-Jet funnels.' },
        { name: 'Mars Frontier Principality', badge: 'RED COMET', bCls: 'red', accent: 'ra-accent', meta: 'COMET-06S [POD] · High-Speed Drop Raids', desc: 'Forged in crimson mining colonies, specializing in blazing red assault pods and aggressive atmospheric insertion tactics.' },
        { name: 'NT-D Psycho-Frame', badge: 'PSYCHO-FRAME', bCls: 'purple', accent: 'chrono-accent', meta: 'MONOCORN-01 / AETHER-93 Core Tech', desc: 'Microscopic psycho-reactive alloy woven into structural armor, boosting pilot response to near-instant reflexes and powering funnel barrier arrays.' },
        { name: 'Red Alert Tech Triad', badge: 'CHRONO · TESLA · PRISM', bCls: '', accent: 'prism-accent', meta: 'Chronosphere / Tesla Coil / Prism Array', desc: 'Chrono tech enables battlefield relocation; Tesla arcs fry armored columns; Prism Towers chain-refract concentrated solar beams.' }
      ],
      mechsHdr: '12 Transforming Mechs & MS Lineage',
      mechsSub: 'Click DEPLOY to switch instantly ([ / ] to cycle)',
      mechs: [
        { name: '01 VANGUARD-07', fac: 'Eastern Union', mode: 'Supersonic Jet', ms: false, desc: 'Balanced twin-form interceptor built for sweeping grainland flanks and rapid aerial interception.' },
        { name: '02 ANVIL-IV', fac: 'Nordic Guild', mode: 'Heavy VTOL', ms: false, desc: 'Thick composite plating and siege cannons; a flying fortress for rainy bridge chokepoints.' },
        { name: '03 KESTREL-IX', fac: 'Pacific Fed', mode: 'Tengu Striker', ms: false, desc: 'Razor-sharp turn rate with homing salvoes, dominating neon thunderstorm city dogfights.' },
        { name: '04 SOLARIS-V', fac: 'Sunsea Rep.', mode: 'Solar Wing', ms: false, desc: 'Thermal-reflective frame delivering searing long-range beam pressure across open deserts.' },
        { name: '05 PALADIN-12', fac: 'Euro Aegis', mode: 'Valkyrie', ms: false, desc: 'Strong point-defense and balanced armor to escort ConYards and Ore Refineries under fire.' },
        { name: '06 KILN-8', fac: 'Foundry Red', mode: 'Heavy Bomber', ms: false, desc: 'Anti-armor strike platform coordinating seamlessly with Apocalypse Tanks and Kirov Airships.' },
        { name: '07 STARBLADE-89', fac: 'Orbital Fed', mode: 'CORE FIGHTER', ms: true, desc: 'Iconic classic prototype lineage featuring a separable Core Fighter and razor-balanced beam rifle loadout.' },
        { name: '08 ZEPHYR-Z7', fac: 'Orbital Fed', mode: 'WAVE RIDER', ms: true, desc: 'Atmospheric-entry transformable MS; snaps into a supersonic Wave Rider to punch through SAM screens.' },
        { name: '09 SERAPHIM-92', fac: 'Star-Ring', mode: 'WING SYSTEM', ms: true, desc: 'Deployable luminous wing thrusters enabling high-altitude dominance and piercing twin-beam bursts.' },
        { name: '10 MONOCORN-01', fac: 'Orbital Spec', mode: 'NT-D PSYCHO', ms: true, desc: 'Full-body Psycho-Frame marvel; NT-D activation unleashes surge speed and reactive barrier control.' },
        { name: '11 COMET-06S', fac: 'Mars Princ.', mode: 'ASSAULT POD', ms: true, desc: 'Crimson commander custom engineered for blistering drop-pod dashes and flanking rocket barrages.' },
        { name: '12 AETHER-93', fac: 'Earth Unified', mode: 'NU-JET FUNNEL', ms: true, desc: 'Flagship next-gen frame pairing remote funnel emitters with omni-directional air-ground dominance.' }
      ],
      arsenalHdr: 'Modern Military & Red Alert Arsenal',
      arsenalSub: '15 Iconic Defenses, Vehicles, Aircraft & Naval Systems',
      arsenal: [
        { name: 'Tesla Coil', cat: 'RA Defense', bCls: 'red', accent: 'ra-accent', desc: 'High-voltage crimson spire discharging arcing lightning against approaching armor and mechs.' },
        { name: 'Prism Tower', cat: 'RA Defense', bCls: '', accent: 'prism-accent', desc: 'Refractive laser turret capable of chaining beams across towers for massive burst damage.' },
        { name: 'Chronosphere', cat: 'Superweapon', bCls: 'purple', accent: 'chrono-accent', desc: 'Space-time displacement apparatus powering rapid tactical relocation and surprise strikes.' },
        { name: 'Construction Yard', cat: 'Base Core', bCls: 'gold', accent: 'gold-accent', desc: 'Deployed MCV command hub sustaining base construction and higher-tier tech unlocks.' },
        { name: 'Ore Refinery', cat: 'Economy', bCls: 'gold', accent: 'gold-accent', desc: 'Processes harvested ore veins into continuous war credits to fuel heavy production.' },
        { name: 'Harvester', cat: 'Economy', bCls: 'gold', accent: 'gold-accent', desc: 'Armored ore hauler cycling between crystal fields and the Ore Refinery.' },
        { name: 'Kirov Airship', cat: 'RA Icon', bCls: 'red', accent: 'ra-accent', desc: 'Colossal armored dirigible delivering crushing carpet-bomb payloads over entrenched bases.' },
        { name: 'Apocalypse Tank', cat: 'RA Icon', bCls: 'red', accent: 'ra-accent', desc: 'Twin-cannon, AA-missile-equipped heavy tracked juggernaut built to smash frontlines.' },
        { name: 'Prism Tank', cat: 'RA Icon', bCls: '', accent: 'prism-accent', desc: 'Long-range beam artillery tank excelling at clearing defensive lines and tight formations.' },
        { name: 'HIMARS MLRS', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'Mobile precision rocket launcher providing cross-terrain long-range salvo support.' },
        { name: 'Patriot SAM', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'Phased-array air defense battery intercepting incoming jets, airships, and missiles.' },
        { name: 'Apache Attack Heli', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'Low-altitude gunship armed with chain cannons and anti-armor missiles.' },
        { name: 'Stealth Bomber', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'Low-observable flying wing delivering precision heavy ordnance deep behind enemy lines.' },
        { name: 'Aegis Destroyer', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'Naval air-defense and cruise-missile escort locking down coastal approaches.' },
        { name: 'Recon UAV', cat: 'Modern', bCls: 'green', accent: 'modern-accent', desc: 'High-endurance tactical drone extending battlefield vision and radar targeting.' }
      ],
      opsHdr: 'Controls & Red Alert 4-Tab Sidebar',
      opsSub: 'Right-hand command sidebar supports direct clicks & radar jumps',
      sidebar4: [
        { name: 'BUILD', badge: 'TAB 1', bCls: 'gold', accent: 'gold-accent', desc: 'Construct Power, Ore Refineries, Tesla Coils, Prism Towers, Patriot SAMs, and base defenses.' },
        { name: 'UNITS', badge: 'TAB 2', bCls: 'red', accent: 'ra-accent', desc: 'Deploy Apocalypse Tanks, Prism Tanks, HIMARS, Harvesters, Kirov Airships, and modern support.' },
        { name: 'MECH', badge: 'TAB 3', bCls: '', accent: 'prism-accent', desc: 'Monitor active mech systems, toggle aircraft/mech transformation, and switch among all 12 frames.' },
        { name: 'TACTICS', badge: 'TAB 4', bCls: 'purple', accent: 'chrono-accent', desc: 'Call Recon UAV sweeps, airstrikes, Chrono shifts, and theater-wide command orders.' }
      ],
      keys: [
        { k: 'WASD', v: 'Move mech / steer supersonic flight' },
        { k: 'LMB / RMB', v: 'Primary cannon / Missile salvo' },
        { k: 'F', v: 'Supersonic Flight / Mech transform' },
        { k: 'SPACE', v: 'Hold hover / Afterburner Sonic Boom' },
        { k: 'SHIFT', v: 'Instant dash / thruster burst' },
        { k: '[ / ]', v: 'Cycle through all 12 mechs' },
        { k: '1 - 6', v: 'Quick-select 6 nation mechs' },
        { k: 'RADAR', v: 'Click minimap radar to jump instantly' },
        { k: 'C', v: 'Toggle Epoch 2089 Codex drawer' },
        { k: 'ESC', v: 'Close Codex / Pause game' },
        { k: 'E / Q', v: 'Point-defense intercept pulse (PD)' },
        { k: 'V / T / L', v: 'Weather / Time of Day / ZH-EN Lang' }
      ]
    }
  };

  let mod = null;
  let fbImgData = null;
  let W = 512, H = 288;
  let audioCtx = null;
  let audioStarted = false;
  let hudHidden = false;
  let lastLangRendered = -1;
  let lastAltMode = -1;
  let codexOpen = false;
  let codexActiveTab = 'all';

  // Input state
  const keys = Object.create(null);
  let aimSX = 150, aimSY = 108;
  let mouseL = 0, mouseR = 0;
  let joyX = 0, joyY = 0;
  let tFire = 0, tMsl = 0, tFly = 0;
  let pendingDash = 0, pendingPD = 0, pendingXform = 0;

  function unlockAudio() {
    if (!mod) return;
    if (!audioCtx) {
      const AC = window.AudioContext || window.webkitAudioContext;
      if (!AC) return;
      audioCtx = new AC({ latencyHint: 'interactive' });
      if (mod._web_set_audio_sr) mod._web_set_audio_sr(audioCtx.sampleRate);
      const bufSize = isTouchDevice ? 2048 : 1024;
      const proc = audioCtx.createScriptProcessor(bufSize, 0, 2);
      proc.onaudioprocess = (ev) => {
        const outL = ev.outputBuffer.getChannelData(0);
        const outR = ev.outputBuffer.getChannelData(1);
        const n = outL.length;
        if (!mod || !audioStarted) {
          outL.fill(0); outR.fill(0);
          return;
        }
        const ptr = mod._web_render_audio(n);
        const f32 = mod.HEAPF32;
        const base = ptr >> 2;
        for (let i = 0; i < n; i++) {
          outL[i] = f32[base + i * 2];
          outR[i] = f32[base + i * 2 + 1];
        }
      };
      proc.connect(audioCtx.destination);
      audioStarted = true;
    }
    if (audioCtx && audioCtx.state === 'suspended') audioCtx.resume().catch(() => {});
    audioBanner.classList.add('hidden');
  }

  function clientToCanvas(clientX, clientY) {
    const r = canvas.getBoundingClientRect();
    const sx = ((clientX - r.left) / Math.max(1, r.width)) * W;
    const sy = ((clientY - r.top) / Math.max(1, r.height)) * H;
    return [Math.max(0, Math.min(W - 1, sx)), Math.max(0, Math.min(H - 1, sy))];
  }

  function rebuildSelectOptions(lang) {
    const dict = UI_TEXT[lang] || UI_TEXT[0];
    selMap.innerHTML = '';
    dict.maps.forEach((label, idx) => {
      const opt = document.createElement('option');
      opt.value = String(idx);
      opt.textContent = label;
      selMap.appendChild(opt);
    });
    selMech.innerHTML = '';
    dict.mechs.forEach((label, idx) => {
      const opt = document.createElement('option');
      opt.value = String(idx);
      opt.textContent = label;
      selMech.appendChild(opt);
    });
    if (deckMaps) {
      deckMaps.innerHTML = '';
      dict.mapsShort.forEach((label, idx) => {
        const b = document.createElement('button');
        b.className = 'deck-pill';
        b.dataset.idx = String(idx);
        b.textContent = label;
        b.addEventListener('click', (e) => {
          e.stopPropagation(); unlockAudio();
          if (mod) { mod._web_cmd(17, idx); syncToolbarUI(); }
        });
        deckMaps.appendChild(b);
      });
    }
    if (deckMechs) {
      deckMechs.innerHTML = '';
      dict.mechsShort.forEach((label, idx) => {
        const b = document.createElement('button');
        b.className = 'deck-pill';
        b.dataset.idx = String(idx);
        b.textContent = label;
        b.addEventListener('click', (e) => {
          e.stopPropagation(); unlockAudio();
          if (mod) { mod._web_cmd(2, idx); syncToolbarUI(); }
        });
        deckMechs.appendChild(b);
      });
    }
    const mh = document.getElementById('deck-map-hdr'); if (mh) mh.textContent = dict.deckMapHdr;
    const ch = document.getElementById('deck-mech-hdr'); if (ch) ch.textContent = dict.deckMechHdr;
    const dt = document.getElementById('deck-tip'); if (dt) dt.textContent = dict.deckTip;
  }

  function getCurLang() {
    return (mod && mod._web_get_lang) ? mod._web_get_lang() : 0;
  }

  function renderCodex() {
    if (!codexModal || !codexTabsEl || !codexBodyEl) return;
    const lang = getCurLang();
    const cd = CODEX_DATA[lang] || CODEX_DATA[0];
    const activeMech = mod ? mod._web_get_chassis() : 0;

    const tagEl = document.getElementById('codex-tag');
    const titleEl = document.getElementById('codex-title');
    const langBtnEl = document.getElementById('codex-lang-btn');
    if (tagEl) tagEl.textContent = cd.tag;
    if (titleEl) titleEl.textContent = cd.title;
    if (langBtnEl) langBtnEl.textContent = lang === 0 ? '繁/EN' : 'EN/繁';

    codexTabsEl.innerHTML = '';
    cd.tabs.forEach((t) => {
      const b = document.createElement('button');
      b.className = 'codex-tab' + (codexActiveTab === t.id ? ' active' : '');
      b.textContent = t.label;
      b.addEventListener('click', (e) => {
        e.stopPropagation();
        codexActiveTab = t.id;
        renderCodex();
        codexBodyEl.scrollTop = 0;
      });
      codexTabsEl.appendChild(b);
    });

    const parts = [];
    const show = (id) => codexActiveTab === 'all' || codexActiveTab === id;

    if (show('world')) {
      parts.push(`
        <section class="codex-section">
          <div class="codex-sec-hdr">
            <span class="codex-sec-title">${cd.worldHdr}</span>
            <span class="codex-sec-sub">${cd.worldSub}</span>
          </div>
          <div class="codex-lore-box">${cd.lore}</div>
          <div class="codex-grid factions">
            ${cd.factions.map((f) => `
              <div class="codex-card ${f.accent}">
                <div class="codex-card-top">
                  <span class="codex-card-name">${f.name}</span>
                  <span class="codex-badge ${f.bCls}">${f.badge}</span>
                </div>
                <div class="codex-card-meta">${f.meta}</div>
                <div class="codex-card-desc">${f.desc}</div>
              </div>
            `).join('')}
          </div>
        </section>
      `);
    }

    if (show('mechs')) {
      parts.push(`
        <section class="codex-section">
          <div class="codex-sec-hdr">
            <span class="codex-sec-title">${cd.mechsHdr}</span>
            <span class="codex-sec-sub">${cd.mechsSub}</span>
          </div>
          <div class="codex-grid">
            ${cd.mechs.map((m, idx) => {
              const isAct = idx === activeMech;
              return `
                <div class="codex-card ${m.ms ? 'ms-card gold-accent' : 'prism-accent'} ${isAct ? 'active-mech' : ''}">
                  <div class="codex-card-top">
                    <span class="codex-card-name">${m.name}</span>
                    <span class="codex-badge ${m.ms ? 'gold' : ''}">${m.mode}</span>
                  </div>
                  <div class="codex-card-meta">${m.fac}</div>
                  <div class="codex-card-desc">${m.desc}</div>
                  <button class="codex-deploy-btn ${isAct ? 'deployed' : ''}" data-deploy="${idx}">
                    ${isAct ? '✓ ' + cd.deployed : '▶ ' + cd.deploy}
                  </button>
                </div>
              `;
            }).join('')}
          </div>
        </section>
      `);
    }

    if (show('arsenal')) {
      parts.push(`
        <section class="codex-section">
          <div class="codex-sec-hdr">
            <span class="codex-sec-title">${cd.arsenalHdr}</span>
            <span class="codex-sec-sub">${cd.arsenalSub}</span>
          </div>
          <div class="codex-grid arsenal">
            ${cd.arsenal.map((a) => `
              <div class="codex-card ${a.accent}">
                <div class="codex-card-top">
                  <span class="codex-card-name">${a.name}</span>
                  <span class="codex-badge ${a.bCls}">${a.cat}</span>
                </div>
                <div class="codex-card-desc">${a.desc}</div>
              </div>
            `).join('')}
          </div>
        </section>
      `);
    }

    if (show('ops')) {
      parts.push(`
        <section class="codex-section">
          <div class="codex-sec-hdr">
            <span class="codex-sec-title">${cd.opsHdr}</span>
            <span class="codex-sec-sub">${cd.opsSub}</span>
          </div>
          <div class="codex-tabs-4">
            ${cd.sidebar4.map((s) => `
              <div class="codex-card ${s.accent}">
                <div class="codex-card-top">
                  <span class="codex-card-name">${s.name}</span>
                  <span class="codex-badge ${s.bCls}">${s.badge}</span>
                </div>
                <div class="codex-card-desc">${s.desc}</div>
              </div>
            `).join('')}
          </div>
          <div class="codex-keys-grid">
            ${cd.keys.map((k) => `
              <div class="codex-key-row">
                <span class="codex-kbd">${k.k}</span>
                <span>${k.v}</span>
              </div>
            `).join('')}
          </div>
        </section>
      `);
    }

    codexBodyEl.innerHTML = parts.join('');
    codexBodyEl.querySelectorAll('.codex-deploy-btn').forEach((btn) => {
      btn.addEventListener('click', (e) => {
        e.stopPropagation();
        unlockAudio();
        const idx = parseInt(btn.dataset.deploy, 10);
        if (mod && Number.isFinite(idx)) {
          mod._web_cmd(2, idx);
          syncToolbarUI();
          renderCodex();
        }
      });
    });
  }

  function setCodexOpen(open) {
    codexOpen = !!open;
    if (codexModal) {
      codexModal.classList.toggle('open', codexOpen);
      codexModal.setAttribute('aria-hidden', codexOpen ? 'false' : 'true');
    }
    const tbCodex = document.getElementById('tb-codex');
    if (tbCodex) tbCodex.classList.toggle('active', codexOpen);
    if (codexOpen) {
      mouseL = 0; mouseR = 0;
      renderCodex();
    }
  }

  function cycleMech(delta) {
    if (!mod) return;
    const cur = mod._web_get_chassis ? mod._web_get_chassis() : 0;
    const next = (cur + delta + MECH_COUNT) % MECH_COUNT;
    mod._web_cmd(2, next);
    syncToolbarUI();
    if (codexOpen) renderCodex();
  }

  function syncToolbarUI() {
    if (!mod) return;
    const lang = getCurLang();
    const dict = UI_TEXT[lang] || UI_TEXT[0];

    if (lang !== lastLangRendered) {
      lastLangRendered = lang;
      document.documentElement.lang = lang === 0 ? 'zh-Hant' : 'en';
      document.title = dict.title;
      rebuildSelectOptions(lang);
      document.getElementById('tb-menu').textContent = dict.menu;
      document.getElementById('tb-lang').textContent = dict.langBtn;
      const tbCodex = document.getElementById('tb-codex');
      if (tbCodex) tbCodex.textContent = dict.codex;
      document.getElementById('tb-ai').textContent = dict.ai;
      document.getElementById('tb-sfx').textContent = dict.sfx;
      document.getElementById('tb-bgm').textContent = dict.bgm;
      document.getElementById('tb-touch').textContent = dict.touch;
      document.getElementById('tb-shot').textContent = dict.shot;
      document.getElementById('tb-fs').textContent = dict.fs;
      document.getElementById('desktop-hint').textContent = dict.hint;
      audioBanner.textContent = dict.audioBanner;
      document.getElementById('lbl-move').textContent = dict.move;
      document.getElementById('lbl-fire').textContent = dict.fire;
      document.getElementById('lbl-msl').textContent = dict.msl;
      document.getElementById('lbl-fly').textContent = dict.fly;
      document.getElementById('lbl-xform').textContent = dict.xformLbl;
      document.getElementById('lbl-boost').textContent = dict.boostLbl;
      document.getElementById('lbl-pd').textContent = dict.pd;
      if (codexOpen) renderCodex();
    }

    const ch = mod._web_get_chassis();
    if (selMech.value !== String(ch)) selMech.value = String(ch);
    if (deckMechs) {
      for (const b of deckMechs.children) b.classList.toggle('active', b.dataset.idx === String(ch));
    }

    const mp = mod._web_get_map ? mod._web_get_map() : 0;
    if (selMap.value !== String(mp)) selMap.value = String(mp);
    if (deckMaps) {
      for (const b of deckMaps.children) b.classList.toggle('active', b.dataset.idx === String(mp));
    }

    const tod = mod._web_get_tod();
    document.getElementById('tb-tod').textContent = dict.tod[tod] || dict.tod[0];

    const wth = mod._web_get_weather ? mod._web_get_weather() : 0;
    const wthBtn = document.getElementById('tb-wth');
    wthBtn.textContent = dict.wth[wth] || dict.wth[0];
    wthBtn.classList.toggle('active', wth > 0);

    const am = mod._web_get_altmode ? mod._web_get_altmode() : 0;
    lastAltMode = am;
    const xfBtn = document.getElementById('tb-xform');
    xfBtn.textContent = dict.xform[am] || dict.xform[0];
    xfBtn.classList.toggle('active', am > 0);
    const lblFly = document.getElementById('lbl-fly');
    if (lblFly) lblFly.textContent = am > 0 ? dict.flyJet : dict.fly;
    const btnFly = document.getElementById('btn-fly');
    if (btnFly) btnFly.classList.toggle('afterburner', am > 0);

    document.getElementById('tb-ai').classList.toggle('active', !!mod._web_get_ai());
    document.getElementById('tb-bgm').classList.toggle('active', !!mod._web_get_music());
    document.getElementById('tb-sfx').classList.toggle('active', !mod._web_get_muted());
    document.getElementById('tb-touch').classList.toggle('active', document.body.classList.contains('touch-on'));
    const tbCodex = document.getElementById('tb-codex');
    if (tbCodex) tbCodex.classList.toggle('active', codexOpen);
  }

  function saveCrispScreenshot() {
    const off = document.createElement('canvas');
    off.width = W * 4; off.height = H * 4;
    const octx = off.getContext('2d');
    octx.imageSmoothingEnabled = false;
    octx.drawImage(canvas, 0, 0, off.width, off.height);
    const a = document.createElement('a');
    a.download = `grain_and_steel_${Date.now()}.png`;
    a.href = off.toDataURL('image/png');
    a.click();
  }

  // ---- Toolbar buttons & selects
  function bindBtn(id, fn) {
    const el = document.getElementById(id);
    if (!el) return;
    el.addEventListener('click', (e) => { e.stopPropagation(); unlockAudio(); fn(); syncToolbarUI(); });
  }
  bindBtn('tb-menu',  () => mod._web_cmd(11, 0));
  bindBtn('tb-xform', () => mod._web_cmd(20, 0));
  bindBtn('tb-codex', () => setCodexOpen(!codexOpen));
  bindBtn('tb-wth',   () => mod._web_cmd(19, -1));
  bindBtn('tb-tod',   () => mod._web_cmd(3, 0));
  bindBtn('tb-lang',  () => mod._web_cmd(18, 0));
  bindBtn('tb-ai',    () => mod._web_cmd(5, 0));
  bindBtn('tb-sfx',   () => mod._web_cmd(7, 0));
  bindBtn('tb-bgm',   () => mod._web_cmd(6, 0));
  bindBtn('tb-touch', () => document.body.classList.toggle('touch-on'));
  bindBtn('tb-shot',  () => saveCrispScreenshot());
  bindBtn('tb-fs', () => {
    const el = document.documentElement;
    if (!document.fullscreenElement) (el.requestFullscreen || el.webkitRequestFullscreen || (() => {})).call(el);
    else (document.exitFullscreen || document.webkitExitFullscreen || (() => {})).call(document);
  });
  const codexCloseBtn = document.getElementById('codex-close');
  const codexBackdrop = document.getElementById('codex-backdrop');
  const codexLangBtn = document.getElementById('codex-lang-btn');
  if (codexCloseBtn) codexCloseBtn.addEventListener('click', (e) => { e.stopPropagation(); setCodexOpen(false); });
  if (codexBackdrop) codexBackdrop.addEventListener('click', (e) => { e.stopPropagation(); setCodexOpen(false); });
  if (codexLangBtn) codexLangBtn.addEventListener('click', (e) => {
    e.stopPropagation(); unlockAudio();
    if (mod) { mod._web_cmd(18, 0); syncToolbarUI(); renderCodex(); }
  });
  selMap.addEventListener('change', (e) => {
    e.stopPropagation(); unlockAudio();
    if (mod) { mod._web_cmd(17, parseInt(selMap.value, 10) || 0); syncToolbarUI(); }
    selMap.blur();
  });
  selMech.addEventListener('change', (e) => {
    e.stopPropagation(); unlockAudio();
    if (mod) { mod._web_cmd(2, parseInt(selMech.value, 10) || 0); syncToolbarUI(); }
    selMech.blur();
  });
  audioBanner.addEventListener('click', unlockAudio);

  // ---- Desktop Mouse & Canvas Touch (supports BOTH battlefield aiming AND Red Alert Sidebar direct clicks!)
  canvas.addEventListener('contextmenu', (e) => e.preventDefault());
  canvas.addEventListener('mousedown', (e) => {
    unlockAudio();
    const [sx, sy] = clientToCanvas(e.clientX, e.clientY);
    aimSX = sx; aimSY = sy;
    if (e.button === 0) {
      const st = mod ? mod._web_get_state() : 0;
      if (st === 0 || st === 3 || st === 4) {
        mod._web_cmd(12, ((sx | 0) << 16) | (sy | 0));
        syncToolbarUI();
      } else if (st === 1 && mod._web_click_sidebar && mod._web_click_sidebar(sx | 0, sy | 0)) {
        syncToolbarUI();
      } else {
        mouseL = 1;
      }
    } else if (e.button === 2) {
      mouseR = 1;
    }
  });
  window.addEventListener('mousemove', (e) => {
    const [sx, sy] = clientToCanvas(e.clientX, e.clientY);
    aimSX = sx; aimSY = sy;
  });
  window.addEventListener('mouseup', (e) => {
    if (e.button === 0) mouseL = 0;
    if (e.button === 2) mouseR = 0;
  });

  let aimTouchId = null;
  canvas.addEventListener('touchstart', (e) => {
    e.preventDefault();
    unlockAudio();
    for (const t of e.changedTouches) {
      const [sx, sy] = clientToCanvas(t.clientX, t.clientY);
      aimSX = sx; aimSY = sy;
      const st = mod ? mod._web_get_state() : 0;
      if (st === 0 || st === 3 || st === 4) {
        mod._web_cmd(12, ((sx | 0) << 16) | (sy | 0));
        syncToolbarUI();
      } else if (st === 1 && mod._web_click_sidebar && mod._web_click_sidebar(sx | 0, sy | 0)) {
        syncToolbarUI();
      } else if (aimTouchId === null) {
        aimTouchId = t.identifier;
        mouseL = 1;
      }
    }
  }, { passive: false });
  canvas.addEventListener('touchmove', (e) => {
    e.preventDefault();
    for (const t of e.changedTouches) {
      if (t.identifier === aimTouchId) {
        const [sx, sy] = clientToCanvas(t.clientX, t.clientY);
        aimSX = sx; aimSY = sy;
      }
    }
  }, { passive: false });
  function endAimTouch(e) {
    for (const t of e.changedTouches) {
      if (t.identifier === aimTouchId) { aimTouchId = null; mouseL = 0; }
    }
  }
  canvas.addEventListener('touchend', endAimTouch, { passive: false });
  canvas.addEventListener('touchcancel', endAimTouch, { passive: false });

  // ---- Desktop Keyboard Controls
  window.addEventListener('keydown', (e) => {
    if (['Space', 'ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'Tab'].includes(e.code)) e.preventDefault();
    unlockAudio();
    const first = !keys[e.code];
    keys[e.code] = true;
    if (!first) return;
    if (e.code === 'KeyC') { setCodexOpen(!codexOpen); return; }
    if (e.code === 'Escape' && codexOpen) { setCodexOpen(false); return; }
    if (!mod) return;

    if (e.code === 'BracketLeft') { cycleMech(-1); return; }
    if (e.code === 'BracketRight') { cycleMech(1); return; }
    if (e.code === 'KeyL') { mod._web_cmd(18, 0); syncToolbarUI(); return; }
    if (codexOpen) return;

    const st = mod._web_get_state();
    if (e.code >= 'Digit1' && e.code <= 'Digit9') {
      mod._web_cmd(2, parseInt(e.code.slice(5), 10) - 1);
      syncToolbarUI();
    } else if (e.code === 'Digit0') { mod._web_cmd(2, 9); syncToolbarUI(); }
    else if (e.code === 'Minus')    { mod._web_cmd(2, 10); syncToolbarUI(); }
    else if (e.code === 'Equal')    { mod._web_cmd(2, 11); syncToolbarUI(); }
    else if (e.code === 'Tab' && st === 1) { mod._web_cmd(21, ((mod._web_get_tab ? mod._web_get_tab() : 0) + 1) % 4); }
    else if (e.code === 'KeyT')   { mod._web_cmd(3, 0); syncToolbarUI(); }
    else if (e.code === 'KeyV')   { mod._web_cmd(19, -1); syncToolbarUI(); }
    else if (e.code === 'KeyF' && st === 1) { pendingXform = 1; syncToolbarUI(); }
    else if (e.code === 'KeyO' || (e.code === 'KeyA' && e.altKey)) { mod._web_cmd(5, 0); syncToolbarUI(); }
    else if (e.code === 'KeyB')   { mod._web_cmd(6, 0); syncToolbarUI(); }
    else if (e.code === 'KeyG' && st === 1) { mod._web_cmd(28, 0); }
    else if (e.code === 'KeyH')   { hudHidden = !hudHidden; topbar.classList.toggle('hidden', hudHidden); mod._web_cmd(8, 0); }
    else if (e.code === 'F12')    { saveCrispScreenshot(); }
    else if (e.code >= 'F1' && e.code <= 'F7') { e.preventDefault(); mod._web_cmd(17, parseInt(e.code.slice(1), 10) - 1); syncToolbarUI(); }
    else if (st === 0) {
      if (e.code === 'ArrowUp' || e.code === 'KeyW') mod._web_cmd(15, -1);
      else if (e.code === 'ArrowDown' || e.code === 'KeyS') mod._web_cmd(15, 1);
      else if (e.code === 'Enter' || e.code === 'Space') { mod._web_cmd(16, 0); syncToolbarUI(); }
    } else if (st === 1) {
      if (e.code === 'ShiftLeft' || e.code === 'ShiftRight') pendingDash = 1;
      else if (e.code === 'KeyE') pendingPD = 1;
      else if (e.code === 'KeyQ') mod._web_cmd(22, 1);
      else if (e.code === 'KeyZ') mod._web_cmd(23, 0);
      else if (e.code === 'KeyX') mod._web_cmd(24, 0);
      else if (e.code === 'KeyN') mod._web_cmd(25, 0);
      else if (e.code === 'KeyJ') mod._web_cmd(26, 0);
      else if (e.code === 'KeyK') mod._web_cmd(27, 0);
      else if (e.code === 'Escape' || e.code === 'KeyP') mod._web_cmd(9, 0);
    } else if (st === 2) {
      if (e.code === 'Escape' || e.code === 'KeyP') mod._web_cmd(9, 0);
      else if (e.code === 'KeyR') mod._web_cmd(10, 0);
      else if (e.code === 'KeyM') { mod._web_cmd(11, 0); syncToolbarUI(); }
    } else if (st === 3 || st === 4) {
      if (e.code === 'Enter') { mod._web_cmd(13, 0); syncToolbarUI(); }
      else if (e.code === 'KeyR') mod._web_cmd(10, 0);
      else if (e.code === 'KeyM' || e.code === 'Escape') { mod._web_cmd(11, 0); syncToolbarUI(); }
    }
  });
  window.addEventListener('keyup', (e) => { keys[e.code] = false; });
  canvas.addEventListener('wheel', (e) => {
    if (!mod || codexOpen || mod._web_get_state() !== 1) return;
    e.preventDefault();
    mod._web_cmd(22, e.deltaY > 0 ? 1 : -1);
  }, { passive: false });

  // ---- Mobile Left Virtual Joystick
  const joyMove = document.getElementById('joy-move');
  const joyKnob = document.getElementById('joy-move-knob');
  let joyTouchId = null, joyCenterX = 0, joyCenterY = 0;

  function updateJoy(cx, cy) {
    const maxR = 44;
    let dx = cx - joyCenterX, dy = cy - joyCenterY;
    const dist = Math.hypot(dx, dy);
    if (dist > maxR) { dx = (dx / dist) * maxR; dy = (dy / dist) * maxR; }
    joyKnob.style.transform = `translate(${dx.toFixed(1)}px, ${dy.toFixed(1)}px)`;
    const nx = dx / maxR, ny = dy / maxR, dead = 0.14;
    joyX = Math.abs(nx) < dead ? 0 : nx;
    joyY = Math.abs(ny) < dead ? 0 : ny;
  }
  joyMove.addEventListener('touchstart', (e) => {
    e.preventDefault(); e.stopPropagation(); unlockAudio();
    const r = joyMove.getBoundingClientRect();
    joyCenterX = r.left + r.width * 0.5; joyCenterY = r.top + r.height * 0.5;
    const t = e.changedTouches[0]; joyTouchId = t.identifier;
    updateJoy(t.clientX, t.clientY);
  }, { passive: false });
  joyMove.addEventListener('touchmove', (e) => {
    e.preventDefault(); e.stopPropagation();
    for (const t of e.changedTouches) if (t.identifier === joyTouchId) updateJoy(t.clientX, t.clientY);
  }, { passive: false });
  function endJoy(e) {
    for (const t of e.changedTouches) if (t.identifier === joyTouchId) {
      joyTouchId = null; joyX = 0; joyY = 0; joyKnob.style.transform = 'translate(0px, 0px)';
    }
  }
  joyMove.addEventListener('touchend', endJoy, { passive: false });
  joyMove.addEventListener('touchcancel', endJoy, { passive: false });

  function bindHoldTouch(id, onChange) {
    const el = document.getElementById(id);
    if (!el) return;
    const down = (e) => { e.preventDefault(); e.stopPropagation(); unlockAudio(); el.classList.add('pressed'); onChange(1); };
    const up   = (e) => { e.preventDefault(); e.stopPropagation(); el.classList.remove('pressed'); onChange(0); };
    el.addEventListener('touchstart', down, { passive: false });
    el.addEventListener('touchend', up, { passive: false });
    el.addEventListener('touchcancel', up, { passive: false });
    el.addEventListener('mousedown', down);
    el.addEventListener('mouseup', up);
    el.addEventListener('mouseleave', up);
  }
  bindHoldTouch('btn-fire',  (v) => { tFire = v; });
  bindHoldTouch('btn-msl',   (v) => { tMsl = v; });
  bindHoldTouch('btn-fly',   (v) => { tFly = v; });
  bindHoldTouch('btn-xform', (v) => { if (v) pendingXform = 1; });
  bindHoldTouch('btn-pd',    (v) => { if (v) pendingPD = 1; });

  let boostInterval = null;
  const btnBoost = document.getElementById('btn-boost');
  if (btnBoost) {
    const boostDown = (e) => {
      e.preventDefault(); e.stopPropagation(); unlockAudio();
      btnBoost.classList.add('pressed');
      pendingDash = 1;
      if (!boostInterval) {
        boostInterval = setInterval(() => { pendingDash = 1; }, 120);
      }
    };
    const boostUp = (e) => {
      e.preventDefault(); e.stopPropagation();
      btnBoost.classList.remove('pressed');
      if (boostInterval) { clearInterval(boostInterval); boostInterval = null; }
    };
    btnBoost.addEventListener('touchstart', boostDown, { passive: false });
    btnBoost.addEventListener('touchend', boostUp, { passive: false });
    btnBoost.addEventListener('touchcancel', boostUp, { passive: false });
    btnBoost.addEventListener('mousedown', boostDown);
    btnBoost.addEventListener('mouseup', boostUp);
    btnBoost.addEventListener('mouseleave', boostUp);
  }

  async function boot() {
    try {
      loadStatus.textContent = '正在載入純 C11 編譯的 WebAssembly 體素核心...';
      mod = await createGrainAndSteel({ locateFile: (p) => './' + p + '?v=72' });
      loadStatus.textContent = '正在建構 8192×6144 紅警戰場：磁暴線圈/光棱塔/基洛夫空艇/天啟坦克與 12 型超音速變形機甲...';
      mod._web_init(isTouchDevice ? 1 : 0, 48000);
      W = mod._web_get_width();
      H = mod._web_get_height();
      canvas.width = W; canvas.height = H;
      fbImgData = ctx.createImageData(W, H);
      syncToolbarUI();
      loadEl.classList.add('done');

      let prev = performance.now();
      let fpsSmooth = 60.0;
      let frameCount = 0;

      function tick(now) {
        const dt = Math.min(0.065, Math.max(0.001, (now - prev) * 0.001));
        prev = now;
        fpsSmooth = fpsSmooth * 0.92 + Math.min(99, 1.0 / dt) * 0.08;

        let kbX = (keys['KeyD'] || keys['ArrowRight'] ? 1 : 0) - (keys['KeyA'] || keys['ArrowLeft'] ? 1 : 0);
        let kbY = (keys['KeyS'] || keys['ArrowDown']  ? 1 : 0) - (keys['KeyW'] || keys['ArrowUp']   ? 1 : 0);
        const mx = Math.abs(joyX) > 0.01 ? joyX : kbX;
        const my = Math.abs(joyY) > 0.01 ? joyY : kbY;

        if (isTouchDevice && aimTouchId === null && (Math.abs(joyX) > 0.2 || Math.abs(joyY) > 0.2)) {
          aimSX = W * 0.38 + joyX * 85;
          aimSY = H * 0.50 + joyY * 60;
        }

        if (codexOpen) {
          mod._web_set_input(0, 0, 0, 0, 0, 0, 0, 0, aimSX, aimSY);
        } else {
          mod._web_set_input(
            mx, my,
            (mouseL || tFire) ? 1 : 0,
            (mouseR || tMsl) ? 1 : 0,
            (keys['Space'] || tFly) ? 1 : 0,
            pendingDash,
            pendingPD,
            pendingXform,
            aimSX, aimSY
          );
        }
        pendingDash = 0; pendingPD = 0; pendingXform = 0;

        mod._web_step_and_render(dt, fpsSmooth);

        const fbPtr = mod._web_get_fb_ptr();
        fbImgData.data.set(mod.HEAPU8.subarray(fbPtr, fbPtr + W * H * 4));
        ctx.putImageData(fbImgData, 0, 0);

        const curAm = mod._web_get_altmode ? mod._web_get_altmode() : 0;
        if ((frameCount++ & 31) === 0 || curAm !== lastAltMode) {
          syncToolbarUI();
          window.__GS_DEBUG = {
            fps: Math.round(fpsSmooth), w: W, h: H,
            state: mod._web_get_state(), lang: mod._web_get_lang(),
            map: mod._web_get_map(), chassis: mod._web_get_chassis(),
            weather: mod._web_get_weather(), altmode: mod._web_get_altmode(),
            px: mod._web_get_px ? mod._web_get_px() : 0,
            py: mod._web_get_py ? mod._web_get_py() : 0,
            frames: frameCount
          };
        }
        requestAnimationFrame(tick);
      }
      requestAnimationFrame(tick);
    } catch (err) {
      console.error(err);
      loadStatus.textContent = '載入失敗：' + err.message;
    }
  }
  boot();
})();
