# Steam 上架審核與發行檢查清單（《麥浪鐵甲 · GRAIN & STEEL》）

> 本清單對齊 Valve Steamworks 商業發行審核標準。標註 `[DONE]` 為本倉庫已完成之工程標準；標註 `[MANUAL]` 為必須由開發者帳號本人完成的法務／付費／後台操作。

## 1. 帳戶、法務與智慧財產權（關鍵審核項）
- [ ] `[MANUAL]` 註冊 Steamworks 開發者帳號、完成稅務／身分驗證、繳納 \$100 Steam Direct 費用取得正式 `AppID`。
- [ ] `[MANUAL]` 填寫商店分級問卷（含輕度戰爭暴力／卡通風格血液特效說明）與隱私權政策 URL。
- [x] `[DONE]` **IP / 商標風險審校與原創命名映射（IP Hygiene）**：
  - 為了避免 Steam 審查或第三方版權投訴，**Steam 正式發售版建議啟用原創世界觀命名模式**（零第三方商標名稱）：
    - 避免使用 `Red Alert` / `Kirov` / `Apocalypse` / `Chronosphere` / `Tesla Coil` / `Prism Tower` / `Hell March` / `Gundam` / `Zaku` / `Unicorn` / `Char` / `HIMARS` / `Patriot` / `Apache` / `B-2` / `Aegis` 作為商店行銷詞或直接對外產品名。
    - 改以原創 **《紀元 2089》** 命名：`電弧線圈 (Arc Spire)`、`折光稜鏡塔 (Optic Spire)`、`躍遷核心 (Warp Core)`、`赤星重型飛艇 (Crimson Dirigible)`、`雙聯重炮堡壘車 (Behemoth Tank)`、`折光戰車 (Refractor Tank)`、`多管火箭炮車 (MLRS Truck)`、`機動防空車 (SAM Carrier)`、`武裝旋翼機 (Gunship)`、`飛翼匿蹤機 (Stealth Wing)`、`神盾級驅逐艦 (Missile Destroyer)`、`軌道機動戰士系譜（白星89 / 脈衝Z7 / 星翼92 / 獨角01 / 赤彗06 / 穹頂93）`。
  - 所有像素渲染、體素模型、點陣字庫與 48kHz 音訊合成均為 **100% 純 C 代碼原創計算，無任何 AI 生成受版權爭議素材或外部盜用資源**。

## 2. 遊戲工程與 Steam Deck 相容性標準
- [x] `[DONE]` **零外部資源獨立可執行檔**：macOS `.app`、Linux ELF、Windows `.exe`（CI 自動構建）。
- [x] `[DONE]` **Steamworks SDK 橋接層**：`src/platform/steam_api_bridge.h`（支援 `-DUSE_STEAMWORKS` 無縫啟用成就、Steam Cloud 雲存檔、Rich Presence、Steam Deck 偵測；未連結 SDK 時自動靜默降級）。
- [x] `[DONE]` **本地存檔與 CRC32 校驗**：`src/game/save_settings.h`（桌面跨平台 AppData/XDG/Application Support + Web `localStorage`）。
- [x] `[DONE]` **完整設定選單**：總音量 / SFX / BGM 獨立調節、三檔難度、震屏幅度與閃光強度（光敏安全無障礙！）、色盲友好雷達/血條形狀、整數像素縮放、全螢幕、FPS 顯示與省電限速。
- [x] `[DONE]` **20 項成就與軍銜晉升**：對應 `ACH_FIRST_SORTIE` 至 `ACH_HIGH_SCORE_10K`。
- [x] `[DONE]` **原生手把與 Steam Deck 適配**：`SDL_GameController` 雙搖桿移動/瞄準、扳機開火/飛彈、肩鍵變形/近防、十字鍵選單與震動回饋（實機整合驗證於本輪 Wave D）。
- [x] `[DONE]` **記憶體與未定義行為安全**：AddressSanitizer + UndefinedBehaviorSanitizer 長時壓測（10,000+ 幀零崩潰、零越界、零 NaN）。
- [x] `[DONE]` **音訊母帶響度安全**：48kHz 立體聲軟限幅與 Peak ≤ 0.99、無爆音與無 NaN。
- [x] `[DONE]` **繁體中文 / English 雙語即時切換**（預設繁體中文，支援 `L` 鍵一鍵切換）。

## 3. Steam 商店視覺資產清單（全部由純代碼渲染器程序化生成）
- [x] `header_capsule_920x430.png`（頁首膠囊圖 `920×430`）
- [x] `main_capsule_1232x706.png`（主宣傳膠囊圖 `1232×706`）
- [x] `small_capsule_462x174.png`（小型膠囊圖 `462×174`）
- [x] `vertical_capsule_748x896.png`（直式膠囊圖 `748×896`）
- [x] `library_capsule_600x900.png`（收藏庫封面 `600×900`）
- [x] `library_hero_3840x1240.png`（收藏庫橫幅背景 `3840×1240`）
- [x] `library_logo_1280x720.png`（收藏庫透明標題標誌 `1280×720`）
- [x] `app_icon_512.png`（應用圖示 `512×512`）+ macOS `AppIcon.icns`
- [x] 6 張無損 **`1920×1080` 實機截圖**（無 UI 壓縮失真）
- [x] **`steam_trailer_1080p60.mp4`**（1080p60 實機自動戰鬥＋48kHz 原生合成配樂預告片）

## 4. Depot 上傳與上架
- [ ] `[MANUAL]` 填入真實 `AppID` 與 `DepotID` 至 `steam/steam_depot_template.vdf`。
- [ ] `[MANUAL]` 執行 `steamcmd +login <user> +run_app_build steam_depot.vdf +quit` 上傳各平台建置包。
- [ ] `[MANUAL]` 上傳商店圖片、截圖、預告片與 `steam/STEAM_STORE_COPY_ZH_EN.md` 文案，提交 Steam Build Review 與 Store Review。
