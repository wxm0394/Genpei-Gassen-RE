# 『源平合戦』リバースエンジニアリング & Linux ネイティブ移植

> **Genpei Kassen（源平合戦, KOEI, 1994, PC-98 / DOS/V）** — バイナリ解析・逆アセンブル検証および Linux/SDL2 ネイティブ再実装プロジェクト  
> Language: **日本語** | [中文 (詳細履歴版)](docs/README_zh.md)

本リポジトリは、コーエー（KOEI）が 1994 年に発売した歴史シミュレーションゲーム『源平合戦』を対象とした**リバースエンジニアリング**および **Linux ネイティブ（C11 + SDL2）移植**プロジェクトです。オリジナル版（`games/yphz/`）の全 34 アセット（画像・テキスト・パレット・シナリオ・戦術地形・FM 音源・セーブデータ）を解析し、外部依存なしの軽量 SDL2 エンジン上で完全なゲームループを再実装するとともに、`Main.exe` の AI・スクリプト VM・合戦・内政・外交・朝廷・災害・諜報サブシステムを静的・動的の両面から 1:1 検証しています。

現在の到達点（**V40**）：
- **全アセット 34/34（100%）対応**：NPK016 / NUP4 / Kaodata `0x728` / 裸 4-plane ＆ 3-plane スプライト（`Hunitpat.gp`・`Hground.gp`・`Hikuchi.gp`・`Hkei.gp`・`Mainanm.gp`・`Haikei.gp`・`Kisetsu.gp`・`Maincmd.gp`・`Montage.gp`）、`Hchikei.gp` 100×100 野戦地形、および **`Fmdrv.com` + OPL2 (YM3812) FM 音源全 26 曲**（`Music.gp` / `Opmusic.gp` / `Edmusic.gp`）のシーン連動自動切替・WAV 出力まで完全実装。
- **Linux ネイティブ移植エンジン**：C11 + SDL2（22 ソースファイル、`-Wall -Wextra -O2` **警告ゼロ**）、タイトル／シナリオ選択 → 1696×360 全景戦略マップ（39 城・72 街道・季節 HUD）→ 政庁評定（内政 4 分岐・米市・訓練/流鏑馬・人事・外交・朝廷 8 階官位・密偵/焼き討ち/兵奪/かむろ）→ 災害・豊凶年 → 家宝 → リアルタイム貼図 100×100 戦術グリッド合戦（陣形・挟撃・水軍・火計/虚報/扇動）＆ 三段階攻城守城（外郭→城門→本丸）＆ 一騎討 4 分岐アニメーション → 捕虜処置 → 歴史イベント 12 種 → 天下統一エンディング → ネイティブ v3 ＆ 原版 `Savedata.gp` 双方向セーブまで**完全動作**（ヘッドレス回帰 **203/203 PASS**）。
- **`Main.exe` バイナリ解析（V2 → V40）**：静的構造検証 **155/155 PASS** に加え、`dosbox-debug` 実機動的トレースにより `DS:0x9212` 書込元（VM `0x38CD:12E0`）と `ctx`/`gate`/`act4` 遠呼出元（`0x38CD:0A23` / `0A45` / `066F`）を Grade A で確定し、原版 AI パイプライン・官位表（`0x4ce50..0x4cedf`）・戦場特技（`0x4e3ae..0x4e408`）・一騎討分岐（`0x5236c..0x5237b`）・内政/米市/捕虜/諜報テーブルを実装へ統合済み。

---

## 免責事項

オリジナルゲームデータ（`games/yphz/` 配下の `.gp` / `.exe` / `.com` 等）および画像・文章・音楽の著作権はすべて **株式会社コーエーテクモゲームス（旧・光栄 / KOEI）** に帰属します。本リポジトリは技術研究・互換性解析・教育目的のみを対象としており、違法コピーや著作権侵害を意図するものではありません。必ず正規版を所有のうえ、法令の範囲内でご利用ください。

---

## クイックスタート

### 依存環境

| 依存 | バージョン / 備考 |
|---|---|
| C コンパイラ | GCC または Clang（C11、`-Wall -Wextra -O2` 警告ゼロ） |
| ビルドツール | Make または CMake ≥ 3.16 |
| SDL2 | システム導入版、またはリポジトリ同梱 `third_party/lib/libSDL2.so`（デフォルト利用可能） |
| SDL3 | オプション（`-DYPHZ_USE_SDL3=ON`、検出のみ対応） |
| Python 3 + Pillow | `tools/` 配下の解析・抽出スクリプト実行時のみ必要 |

### ビルド

```bash
# 方法 1: Make（同梱 third_party/lib/libSDL2.so を使用・外部依存なし）
make -j$(nproc)

# 方法 2: CMake
cmake -S . -B build
cmake --build build -j
```

ビルドオプション（CMake）：`YPHZ_ARCH=native|32|64`、`YPHZ_USE_SDL3=ON|OFF`、`YPHZ_PREFER_BUNDLED_SDL2=ON|OFF`、`CMAKE_BUILD_TYPE=Debug|Release|RelWithDebInfo`。全ソースで `-Wall -Wextra` を有効化し、DOS 16-bit 構造体は `#pragma pack(push, 1)` でアライメントを厳密再現しています。

### 実行と回帰テスト

```bash
# リポジトリルートで実行（デフォルトのデータ参照先: games/yphz）
./bin/yphz_engine                        # 序章動画 → タイトル → シナリオ・大名選択 → 戦略マップ
./bin/yphz_engine --map                  # 直接戦略マップへ（シーン BGM 自動切替対応）
./bin/yphz_engine --scenario 1           # シナリオ 1 武将立絵ブラウザ
./bin/yphz_engine --map --lang zh        # 簡体字中国語表示モード

# FM 音源（Fmdrv.com + Music.gp / Opmusic.gp / Edmusic.gp 全 26 曲）
./bin/yphz_engine --dump-music           # 全 26 曲のトラック一覧を表示
./bin/yphz_engine --play-music 0 --map   # 指定曲で SDL2 リアルタイム FM 再生
./bin/yphz_engine --render-wav 0 /tmp/t0.wav  # オフライン WAV 書き出し

# ヘッドレス環境でのスクリーンショット取得
SDL_VIDEODRIVER=dummy ./bin/yphz_engine --select-castle 30 --frames 5 --screenshot /tmp/shot.bmp

# 全 203 項目の自動ヘッドレス回帰テスト
bash tools/run_regression.sh
```

### Linux ポータブル配布パッケージ作成（V28）

同梱 `libSDL2.so` と起動スクリプト `run_genpei.sh`・`.desktop` をまとめたポータブル配布アーカイブ（`dist/genpei-gassen-linux-<arch>-<version>.tar.gz` ＋ `.sha256`）をワンコマンドで生成できます：

```bash
# ビルド → 全回帰テスト実行 → dist/ へ tar.gz + SHA256 生成（原版データ除外のクリーン配布）
make dist
# または直接スクリプトを実行
bash tools/package_linux_release.sh

# テスト省略／個人バックアップ用にローカル games/yphz/ を同梱する場合
bash tools/package_linux_release.sh --skip-tests --include-assets
```

---

## ディレクトリ構成

```text
.
├── CMakeLists.txt / Makefile            # ビルド定義（make / make dist、-Wall -Wextra 警告ゼロ）
├── include/                             # エンジン公開ヘッダ（23 ファイル）
├── src/                                 # C11 ネイティブエンジン実装（22 ファイル）
│   ├── main.c                           #   CLI・リソース読込・描画＆入力メインループ・自己診断
│   ├── hal_video.c / input.c            #   640×400 ソフト VRAM・PLD パレット・JIS フォント・統一入力
│   ├── opl2.c / fmdrv.c                 #   YM3812 (OPL2) FM シンセ・Fmdrv.com 全 26 曲・10 シーン BGM 切替
│   ├── decompress.c / npk.c / raw_sprite.c # NPK016/NUP4・Kaodata 0x728・LS11・裸 4bpp/3bpp スプライト
│   ├── scenario.c / message.c / encoding.c # Sndata.gp（39 城・401 武将）・Message.gp・CP932/UTF-8
│   ├── turn.c / ai.c                    #   内政 4 分岐・米市・訓練・朝廷 8 階・外交・災害・諜報・原版 AI
│   ├── kassen.c                         #   100×100 リアルタイム貼図戦術グリッド・水軍・特技・一騎討 4 分岐・多段階攻城・捕虜
│   ├── opening.c / movie.c / event.c    #   片頭・Opendat/Enddat 連続動画・歴史イベント 12 種＋実戦効果
│   ├── treasure.c / hud.c               #   19 種家宝システム・HUD ツールバー・F1 案内・F2 試験台
│   └── save.c / dos_save.c              #   ネイティブ v3 セーブ ＆ 原版 Savedata.gp（10 スロット）双方向 I/O
├── docs/
│   ├── README_zh.md                     #   中国語版詳細ドキュメント
│   ├── MAIN_EXE_ARCHITECTURE.md         #   Main.exe 構造・セグメント・テーブル・AI 連鎖総合仕様書
│   ├── decompiled/                      #   V34 Main.exe 全 27 モジュール・2,118 関数 C 擬似コード出力
│   └── v12/ .. v40/                     #   V12〜V40 各マイルストーン解析レポート・検証記録
├── tools/                               # 逆向解析・抽出・検証・配布パッケージングスクリプト群
│   ├── run_regression.sh                #   203 項目ヘッドレス回帰スイート
│   ├── vm38cd_disasm.py                 #   V32 Main.exe 38CD P-Code 逆アセンブラ＆メモリ展開器
│   ├── package_linux_release.sh         #   V28 Linux ワンクリック配布パッケージャ
│   ├── v16_ai_chain_vm.py               #   V16 静的構造バリデータ（155 項目）
│   └── extractor/                       #   NPK016 / Kaodata / LS11 / PLD の Python 参照実装
├── games/yphz/                          # オリジナルゲームデータ（不変・読取専用）
├── third_party/                         # 同梱 SDL2 ヘッダ・libSDL2.so・OpenCC 変換表
└── Plugins/                             # 文字コード表（koei.txt / GBK.txt / Big5.txt）
```

---

## 主な CLI オプションと操作

| オプション | 用途 |
|---|---|
| `--map` / `--select-castle <0..38>` | 戦略マップ起動／指定城を選択して情報カード表示 |
| `--do-cmd <develop\|recruit\|tax\|charity\|appoint\|reward\|diplomacy\|court\|entice\|rumor\|end>` | 内政・人事・外交・計略コマンドをヘッドレス実行 |
| `--attack <from,to>` / `--defend <from,to>` / `--battle-plan <...>` | 攻城戦・守城戦の自動シミュレーション |
| `--ai-step` / `--ai-original` | 非プレイヤー勢力 AI を 1 ヶ月分実行（V17 原版パイプライン対応） |
| `--dump-music` / `--play-music <0..25>` / `--render-wav <id> <out.wav>` | OPL2 FM 音源 26 曲の一覧・SDL2 再生・WAV 出力 |
| `--save <path>` / `--load <path>` / `--dump-state` | ネイティブ v3 セーブの保存・読込と FNV-1a 状態ハッシュ検証 |
| `--import-dos-save <0..9>` / `--export-dos-save <0..9>` | 原版 `Savedata.gp` 10 スロット（各 43,403 B）の双方向 I/O |
| `--v9-selftest` .. `--v40-selftest` | 各マイルストーン単体自己診断（AI・FM・地形・戦術グリッド・官位・イベント・一騎討・内政・災害・諜報） |

**基本操作**：
- **戦略マップ**：左クリックで城選択／ドラッグ・矢印キー・画面端でマップスクロール／右クリックまたは `ESC` で閉じる／`B` 家宝パネル／`F1` ガイド／`F2` 試験台／`F5` 保存／`F9` 読込／`L` 画像ギャラリー。
- **合戦 100×100 戦術グリッド**：`G` グリッド切替／`WASD`・矢印で小隊移動＆交戦／`Tab` 小隊切替／`F` 陣形切替（魚鱗・鶴翼・方円）／`R` リアルタイム自動進行トグル／`1` 火計・`2` 虚報・`3` 扇動・`4` 散兵・`5` 誘兵・`6` 落武者狩り／`Enter`・`Space` 手動ターン進行。

---

## 開発・リバースエンジニアリング進捗（V16 → V40）

| バージョン | 主な達成内容 |
|---|---|
| **V16** | `dosbox-debug` 実機動的トレースで `DS:0x9212` 書込元（VM `0x38CD:12E0`）および `ctx`/`gate`/`act4` 遠呼出元を Grade A で確定（静的検証 155/155 PASS） |
| **V17** | 原版 AI パイプライン（`AiContext9202`・6 路 `ai_dispatch_action_2303c()`・訓練上限 100・進攻判定）を `src/ai.c` へ統合 |
| **V18** | `Fmdrv.com` 逆解析＋YM3812 (OPL2) FM シンセ（`opl2.c`/`fmdrv.c`）実装、全 26 曲の SDL2 再生＆WAV 出力 |
| **V19** | `Hchikei.gp` 100×100 野戦地形グリッド＋60 B 布陣表・ミニマップ・地形防御補正を `kassen.c` へ統合 |
| **V20** | `Kisetsu.gp`（季節 11 フレーム）・`Maincmd.gp`（コマンドアイコン）・`Montage.gp`（51 タイル）を戦略マップ HUD へ統合 |
| **V21** | PC-98 3-plane デコーダ追加、`Hground.gp`・`Hikuchi.gp`（一騎討 36 枚）・`Hkei.gp`・`Mainanm.gp` 統合 |
| **V22** | 最終アセット `Haikei.gp` 統合で **34/34（100%）アセット対応**達成、10 シーン動的 FM BGM 自動切替、全ソース警告ゼロ化 |
| **V23** | 100×100 戦術グリッド移動・陣形（魚鱗/鶴翼/方円）・挟撃・AI 自動進軍（`KassenGridState`）実装 |
| **V24** | `Hground.gp`＋`Hunitpat.gp` リアルタイム貼図グリッド（`R` キー自動進行）、水軍補正、戦場特技（火計/虚報/扇動）、`Main.exe @ 0x4ce50` 朝廷 8 階官位表＆外交/奏上式統合 |
| **V25** | `Main.exe` 歴史イベント 12 種＋実戦効果、一騎討 4 分岐（肉弾/弓矢/特殊/防御）＆ `Hikuchi.gp` 36 枚分岐アニメ、三段階攻城守城（外郭→城門→本丸）統合 |
| **V26** | `Main.exe @ 0x519fe..0x51d45` 内政 4 分岐（開墾/商業奨励/治安活動/金山開発）・季節米市（米売/米買）・訓練/流鏑馬・戦後捕虜処置（登用/釈放/処刑）1:1 検証＆実装 |
| **V27** | `Main.exe @ 0x50d04..0x52020` 災害/豊凶年（豊作/凶作/台風/疫病）および諜報工作（かむろ/密偵/焼き討ち/兵奪）1:1 検証＆実装（回帰 **169/169 PASS**） |
| **V28** | Linux ワンクリックポータブル配布パッケージャ（`tools/package_linux_release.sh`・`make dist`）追加、日本語 `README.md` 全面刷新 |
| **V29** | `Main.exe @ 0x51563..0x51f90` 輸送・歌会・参拝（加護）・商人珍宝＆宝物没収・武将任免（任命/解雇）1:1 検証＆実装 |
| **V30** | 残存原版メニュー全網羅：脅迫/服従要請・委任・巡検・編成・白拍子/政子/狩猟・戦場特技全 6 種（散兵/誘兵/落武者狩り）・見る見るモード＆2 人対戦（回帰 **169/169 PASS**） |
| **V31** | V24〜V30 の全 15 サブシステムを GUI 政庁評定（5 タブ・29 ボタン）および城情報パネル（官位・訓練・加護・かむろ・委任）へ統合（回帰 **171/171 PASS**） |
| **V32** | `tools/vm38cd_disasm.py` 作成：`Main.exe` の `5440:0001` 後方 RLE 展開＋リロケーションを再現し、Microsoft C 7.0 38CD P-Code（全 27 モジュール・2,118 関数）を逆アセンブルして歴史イベント・内政・合戦の数式を抽出 |
| **V33** | V32 で逆コンパイルした `Main.exe` 38CD P-Code の 1:1 厳密数式（9 ビット歴史イベント条件・流鏑馬/歌会/参拝コスト＆確率・合戦扇動/戦場徴募/逃兵損耗）を `event.c`/`turn.c`/`kassen.c` へ同期（回帰 **175/175 PASS**） |
| **V34** | `tools/vm38cd_decompile.py` 作成：全 27 モジュール・2,118 関数・61,283 命令の 38CD P-Code を C 擬似コード（38,618 行）へ一括逆コンパイル（`docs/decompiled/`） |
| **V35** | 原生 8086 層（`3B1A`/`4C33`/`2078`/`28FD`）の一騎討命中＆二次武力ダメージ（`4C33:41FA`）・一騎討 AI（`4C33:3C74`）・火計/虚報/散兵/誘兵ダメージ・城防戦力（`28FD:71B8`）・隣接進攻判定（`2078:307C`）・前線増援 BFS 経路探索（`2078:2130`）を 1:1 同期（回帰 **179/179 PASS**） |
| **V36** | 「行軍戦略」野外指令体系（`2078:6CA2..71AE`：出陣・月消費量・物見・管弦・兵施・調達・休養・帰還）および `Sndata.gp` 武将 8 種特技ビットマスク（`+60`）・9 階身分・年次加齢/寿命/在野登用/勲功昇進を実装（回帰 **183/183 PASS**） |
| **V37** | 「行軍戦略」GUI パネル（`R` キー）・武将 8 特技バッジ・環境設定/難易度倍率（初級/上級）・640×400 `勢力地図`（`W` キー）・YM3812 OPL2 効果音合成（5 種）・5 勢力別エンディング評価＆年表・隠し `デバッグ` メニュー（`F12`）を実装（回帰 **188/188 PASS**） |
| **V38** | 行軍 7 指令マウス/キー実装・武将詳細カード 8 特技表示・`環境設定`（`S`）＆`戦績年表`（`H`）モーダル・`FmdrvPlayer` リアルタイム OPL2 SE ミキサ・難易度別月次決算・5 勢力別エンディング画面統合・`settings.ini` 永続化を実装（回帰 **193/193 PASS**） |
| **V39** | 合戦/勝利/エンディング OPL2 効果音自動連携・月次サイクル統括（`turn_run_month_cycle`：難易度決算＋行軍兵糧＋1 月自動加齢＋38CD 歴史イベント＋年表記録）・戦績年表ファイル永続化・12 か月連続キャンペーン実戦シミュレーション検証を実装（回帰 **198/198 PASS**） |
| **V40** | PC-98 640×400 原版二重枠 UI（`hud_pc98_draw_frame`）・`Message.gp` 制御コード浄化＆`%s/%u/%B1/%B2` 書式展開・Entry 4 全 23 シーン（開局軍議 14＋歴史イベント 9）複数ページ＆`はい/いいえ` 分岐付きタイプライタ演出（`StoryPlayer`）を実装（回帰 **203/203 PASS**） |
