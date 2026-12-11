# V31: GUI 政庁（評定）メニューへの V24–V30 サブシステム統合

## 概要

V24〜V30 で `turn.c` に実装した全 15 種の新規政庁サブシステムコマンドを、SDL2 GUI の政庁・評定画面（`HudCouncil`）の 5 タブメニューおよび城郭ステータス情報パネルへ直接接続しました。これにより、既存の 14 ボタン（コマンド配置・番号互換を維持）に加えて計 **29 ボタン** がキーボード・マウス両方から操作可能になっています。

## 変更ファイル

- **`include/hud.h`**
  - `HudCouncilExtAction` 列挙型（15 拡張アクション）を追加。
  - `hud_council_ext_action(HudCouncilTab tab, int index)` および `hud_council_ext_ascii(HudCouncilExtAction act)` を公開。
- **`src/hud.c`**
  - 政庁ボタン最大数を `CO_MAX_ITEMS = 6`、開始位置を `CO_ITEM_Y = 72`、行高を `CO_ITEM_H = 24`（`6 × 24 = 144px`、`CO_INFO_Y = 226` の上方に収まる配置）へ拡張。
  - `hud_council_hit_item()` が 6 項目目のクリック判定を正確に返すよう更新。
  - `hud_council_render()` の城郭ステータス欄に `訓練`、`turn_court_rank_name_sjis(court_rank)`（原版 8 階官位）、`加護`（参拝残りターン）、`かむろ`（諜報網レベル）、`委任`（ON/OFF）を追加し、既存行（`隣国友好`・操作ガイド）と重複しないよう行間隔を再配置。
- **`src/main.c`**
  - `council_dispatch_ext()` を新設し、15 種の `HudCouncilExtAction` を各 V26〜V30 `turn.c` API へディスパッチ（実行結果は既存の `show_turn_result()` ダイアログと `[COUNCIL-EXT]` ログへ出力）。
  - `g_council.visible` 入力ハンドラに `ext != HUD_CO_EXT_NONE` 分岐を追加。
  - `--v31-selftest`（`v31_selftest_run()`）を追加し、全 29 ボタン登録・6 項目目のマウス当たり判定・各タブ代表的な拡張コマンド 6 種の実行を検証。
- **`tools/run_regression.sh`**
  - V31 回帰テスト 2 項目を追加（計 **171/171 PASS**）。

## 政庁 5 タブ × 29 ボタン対応表

| タブ | 既存ボタン (0..N) | 新規接続ボタン (V26–V30) | 対応する `turn.c` API |
|---|---|---|---|
| **0: 内政 (6)** | 0:開発, 1:徴兵, 2:徴税, 3:施し | 4:`米市(売買)` (`HUD_CO_EXT_RICE_TRADE`)<br>5:`巡検・金山` (`HUD_CO_EXT_INSPECT_MINE`) | `turn_rice_market()`<br>`turn_inspect_castle()` / `turn_develop_sub()` |
| **1: 人事 (6)** | 0:登用, 1:褒美, 2:移動 | 3:`歌会を開く` (`HUD_CO_EXT_WAKA_BANQUET`)<br>4:`白拍子・政子` (`HUD_CO_EXT_NPC_COURT`)<br>5:`商人(珍宝)` (`HUD_CO_EXT_MERCHANT`) | `turn_waka_banquet()`<br>`turn_visit_shirabyoshi()` / `turn_masako_counsel()`<br>`turn_merchant_buy()` |
| **2: 外交・朝廷 (5)** | 0:親善, 1:朝廷献金 | 2:`脅迫(服従)` (`HUD_CO_EXT_COERCE`)<br>3:`参拝(加護)` (`HUD_CO_EXT_PILGRIMAGE`)<br>4:`委任切替` (`HUD_CO_EXT_DELEGATE`) | `turn_coerce_faction()`<br>`turn_shrine_pilgrimage()`<br>`turn_set_castle_delegate()` |
| **3: 計略 (6)** | 0:調略, 1:流言 | 2:`密偵` (`HUD_CO_EXT_SPY`)<br>3:`焼き討ち` (`HUD_CO_EXT_ARSON`)<br>4:`兵奪` (`HUD_CO_EXT_RAID`)<br>5:`かむろ配置` (`HUD_CO_EXT_KAMURO`) | `turn_covert_spy()`<br>`turn_covert_arson()`<br>`turn_covert_raid()`<br>`turn_covert_kamuro()` |
| **4: 軍事 (6)** | 0:出陣, 1:武将一覧, 2:評定終了 | 3:`訓練・流鏑馬` (`HUD_CO_EXT_TRAIN`)<br>4:`輸送(兵糧)` (`HUD_CO_EXT_TRANSPORT`)<br>5:`狩猟` (`HUD_CO_EXT_HUNT`) | `turn_train_troops()`<br>`turn_transport_supplies()`<br>`turn_royal_hunt()` |

## 検証結果

- ビルド：`make clean && make -j$(nproc)`（`-Wall -Wextra -O2` **警告ゼロ**）
- 単体自測：`./bin/yphz_engine --v31-selftest`
  - `[V31] council_gui btns=29 hit5=5 exec=1,1,1,1,1,1`
  - `[V31-SELFTEST] ALL PASS`
- 全回帰スイート：`bash tools/run_regression.sh` → **171/171 PASS**
