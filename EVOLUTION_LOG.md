# 《麥浪鐵甲 · GRAIN & STEEL》自我進化與 Steam 上架標準迭代日誌

> 本檔案記錄每輪迭代的假設、改動、量化指標（編譯警告、體素/效能、音訊 RMS/Peak、ASan/UBSan、視覺截圖審查）與下一輪目標。

## Iteration 0 — Baseline (v4 live at `main: 8c83feb`)
- **狀態**：8192×6144 大陸級戰區、6 國機甲、動態天氣晝夜、活市民與雙向車流、紅警單欄指揮側邊欄。
- **短板**：機甲僅 6 型；缺少完整紅警建造部署經濟迴圈、高達系譜可變形機體、現代海陸空聯合作戰、存檔/設定/成就/手把/Steamworks 橋接層與商店發行資產。

## Iteration 1 — v6 整合編譯與實機審計（進行中）
- **改動**：整合 12 型超音速變形機甲、音爆加力、wingtip contrails、4 大首領（含 `PSYCHO-ARCHON`）、4 分頁紅警建造欄（`建造/部隊/機體/戰術`）、採礦經濟（`$2500` 起始、礦車自動採礦 `+$250`）、海陸空 AI（基洛夫、天啟、光棱、HIMARS、愛國者 SAM、阿帕契、匿蹤轟炸機、神盾驅逐艦、無人機）、9 首程序化 BGM、460 字繁中點陣字庫。

## Iteration 1 — v6 整合編譯與首次視覺審計（21:21）
- **結果**：原生+`verify_all` 零錯誤零警告；6 場景 PNG 產出；經濟測試 `$3000 -> $1300` 通過；9 BGM + 12 SFX `NaNs=0`。
- **視覺審查發現 6 項缺陷**：
  1. 側欄寬度 `104px` 使繁中 4 分頁 `建造/部隊/機體/戰術` 擁擠。
  2. `$800/$1000` 價格文字與 2×4 指令圖示重疊。
  3. `SERAPHIM-92` 在 `M5.4` 下飛出鏡頭右側。
  4. 標題畫面橫幅遮擋建造廠與磁暴線圈。
  5. 首領血條與左上任務條間距不足。
  6. 基地建築直接落在草皮/麥田上缺少混凝土地坪。

## Iteration 2 — v6.1 真實物理、擴充鍵盤、手把、無障礙與地圖優化（21:30）
- **核心升級**：
  - 精確 3D 掃掠線段距離 `seg_seg_dist2` 實現 **飛彈↔飛彈互相對撞抵消**（含動量火花、音爆環、+$120）；嚴格執行 **光速雷射不可被飛彈或對射光束抵消**。
  - 新增 4 種可切換武器（`Q`/滾輪：`MAIN/FLAK/BEAM/SALVO`）、2 套主動防禦（`Z` 干擾箔條彈破鎖、`X` 反應護盾/力場動能減傷 70%/雷射 35%）、`N/J/K` 快速建塔出兵、`7-0/-/=` 直選 6 型高達、`G` 切換 9 首 BGM、`Tab` 切換紅警四分頁。
  - 完整 `SDL_GameController` / Steam Deck 雙搖桿＋震動回饋＋十字鍵導航；`steam_api_bridge.h` 橋接層；CRC32 校驗存檔＋20 成就＋軍銜＋設定/無障礙選單（光敏閃光限制 `g_flashScale`、震屏比例、色盲雷達形狀）。
  - 地圖優化：所有紅警基地新增水泥地坪 (`T_PLAZA`)；6 大陸戰區自動化驗證全數通過（11 艘驅逐艦零擱淺）。
- **量化指標**：`Missile-vs-Missile Mutual Cancel=PASS` | `Laser-No-Cancel=PASS` | `Save CRC32=PASS` | `SERAPHIM-92 centered Mach=3.83` (`cam=(3928,3312) pl=(3954,3328)`)。
- **視覺審查再發現 4 項缺陷**：
  1. `save_settings.h` 與 `hud.h` 內新增的 52 個繁體字缺字（如 `獵亨師少折隕落崩熄右`）。
  2. 英文成就彈窗右側截斷（`ORE BARC`）。
  3. 左下 `Q:WPN Z:OK X:ON` 微章與底部廣播提示橫幅重疊。
  4. BGM 2..8 響度偏輕（`RMS ≈ 0.035..0.043`）。

## Iteration 3 — v6.2/v6.3 字庫補全、排版修復、音訊純母帶審計、10,000 幀 ASan/UBSan 壓測與 Steam 商店資產
- **改動**：
  - 重烘 `i18n.h + save_settings.h + hud.h` 全部 **571** 個繁中點陣字形；成就彈窗動態寬度自適應；廣播橫幅上移避開左下武器微章；BGM 總線增益 `×1.85`。
  - 修復 `save_settings.h` `EM_ASM_INT` 空字元警告（`''` → `""`，零編譯警告）；接入累計擊殺成就鉤子 `totalKillsInf/Veh/Mech`（`ACH_INFANTRY_SWEEP`/`ACH_TANK_BUSTER`，跳過踩踏友軍步兵）與 `MAP_HARVEST` 通關寫檔存分。
  - 更新 `web/index.html`、`web/app.js`、`README.md` 操作提示列與 5 幕新預告片腳本（`src/main.c`），並修正 `pack_steam_assets.sh` 全部 6 張 `1920×1080` 商店實機截圖為最新 v6.2/v6.3 排版。
- **量化驗證指標**：
  - `verify_all`（零警告零錯誤）：6 地圖全數通過（11 艘驅逐艦零擱淺）；`Missile-vs-Missile Mutual Cancel=PASS (cancels=1)`；`Laser-No-Cancel=PASS`；`Save CRC32 Integrity: valid=1 tamper_rejected=1`；`Achievement Hook Check=PASS`；`SERAPHIM-92 centered Mach=3.83`。
  - **9 首純 BGM 母帶審計**（清空佇列無殘留 SFX）：`BGM 0..8` 響度高度均衡（`RMS 0.052–0.079`，`Peak 0.289–0.527`，`NaNs=0`）。
  - **ASan + UBSan 10,000 幀全圖壓測**：`[SOAK PASS] 10000 ticks completed cleanly! killsInf=20 killsVeh=7 killsMech=1 ach=7/20`（`-O1` 插樁態 `sim_avg=9.075ms/tick`）。
  - **Steam 商店視覺資產**：`header/main/small/vertical/library_capsule/library_hero/library_logo/app_icon_512` + `AppIcon.icns` + 6× `1920×1080` PNG 視覺檢視通過（修正 `'G'` 字形與去 HUD 背景裁切）。

## Iteration 4 — v7.0/v7.2 香港維多利亞港・環太平洋防衛戰與微觀銳度精修
- **核心新增**：
  - 第 7 大陸級戰區 `MAP_HONGKONG`（8192×6144）：九龍旺角霓虹巷＋啟德貨櫃碼頭＋破碎穹頂 (`Shatterdome`) 基地＋維多利亞港（海岸浪花、兩岸霓虹倒影條紋、太平洋海底裂縫脈動＋2 艘神盾驅逐艦）＋跨海大橋＋中環雙塔中銀稜鏡大廈＋太平山翠松嶺。
  - 新增 14 種專屬材質（`M_COUNT=148/160`）、4 座地標建築（`BSTYLE_HK_NEON/HK_BOC/SHATTERDOME/HK_CRANE`，`BSTYLE_COUNT=23`）、貨櫃疊堆／跨街霓虹拱門道具、五級深海怪獸首領 **`LEVIATHAN-V`**（`CHASSIS_BOSS_KAIJU=19`，受擊電藍螢光飆血）、第 10 首原創 128 BPM 戰歌 `BGM_HONGKONG` 與紫荊花旗幟；重烘 **584** 個繁中點陣字形。
- **三輪視覺審計進化**：
  - v7.0 發現並修復：重複貼上 `MAP_HONGKONG` 導致雷達目標翻倍為 6／驅逐艦 0 艘、地面霓虹反光過大泛白泛粉、鏡頭構圖偏離基地與怪獸。
  - v7.1 修復後 `Map 6` 正確顯示 `ships=2 bldgs=54 props=62`，破碎穹頂／龍門吊／黑曜石暴雨維港就位；再檢出中銀斜桁架與霓虹招牌溢光偏強。
  - v7.2 收緊 `M_HK_NEON_*` / `M_KAIJU_BIO` 夜間發光 (`1.18–1.55`)、補加招牌暗鋼背框與銀藍反光 X 型斜桁架，最終視覺檢視達到銳利建築級微觀細節。
- **量化指標**：7 地圖全通、10 首純 BGM `RMS 0.052–0.080`、`Peak 0.289–0.531`、`NaNs=0`、`BGM 9`=`0.077/0.073`、`Missile Cancel=PASS`、`Laser-No-Cancel=PASS`、`Save CRC32=PASS`、`Achievement Hook=PASS`。
