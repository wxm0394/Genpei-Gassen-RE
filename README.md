# 『源平合戦』リバースエンジニアリング & Linux ネイティブ移植

> **Genpei Kassen（源平合戦, KOEI, 1994, PC-98 / DOS/V）** — バイナリ解析・逆アセンブル検証および Linux/SDL2 ネイティブ再実装プロジェクト  
> Language: **日本語** | [中文 (詳細履歴版)](docs/README_zh.md)

本リポジトリは、コーエー（KOEI）が 1994 年に発売した歴史シミュレーションゲーム『源平合戦』を対象とした**リバースエンジニアリング**および **Linux ネイティブ（C11 + SDL2）移植**プロジェクトです。オリジナル版（`games/yphz/`）の画像・テキスト・パレット・シナリオ・セーブデータをバイト単位で解析し、軽量な SDL2 エンジン上でゲームループを再現するとともに、`Main.exe` の AI・スクリプト VM 構造を静的・動的の両面から解明しています。

現在の到達点：
- **Linux ネイティブ移植エンジン**：タイトル／シナリオ・大名選択 → 1696×360 全景戦略マップ（39 城・72 街道）→ 政庁評定（内政・人事・外交・計略・軍事）→ 家宝 → 合戦（攻城・守城・一騎討）→ 歴史イベント CG → 天下統一エンディング動画 → ネイティブ v3 ＆ 原版 DOS `Savedata.gp` 双方向セーブまで**プレイ可能な閉ループを構築済み**（`-Wall -Wextra` 警告ゼロ、ヘッドレス回帰 **109/109 PASS**）。
- **`Main.exe` バイナリ解析（V2 → V16）**：静的構造検証 **155/155 PASS** に加え、`dosbox-debug` 上で原版 `Main.exe` の実機動的トレースを実施し、**V14 懸案の `DS:0x9212` 書込元（スクリプト VM `0x38CD:12E0`）**および **V16 懸案の `ctx`/`gate`/`act4` の VM 呼出元（`0x38CD:0A23` / `0A45` / `066F`）を Grade A で確定**。
- **未実装の主要領域**：音声（`Fmdrv.com` / `Music.gp` / `Opmusic.gp` / `Edmusic.gp`）、原版戦術マップ合戦ロジック、`Mainevt.gp` の原版発火条件、および V16 動的トレース結果に基づく `src/ai.c` の再実装。

---

## 免責事項

オリジナルゲームデータ（`games/yphz/` 配下の `.gp` / `.exe` / `.com` 等）および画像・文章・音楽の著作権はすべて **株式会社コーエーテクモゲームス（旧・光栄 / KOEI）** に帰属します。本リポジトリは技術研究・互換性解析・教育目的のみを対象としており、違法コピーや著作権侵害を意図するものではありません。必ず正規版を所有のうえ、法令の範囲内でご利用ください。

---

## クイックスタート

### 依存環境

| 依存 | バージョン / 備考 |
|---|---|
| C コンパイラ | GCC または Clang（C11） |
| ビルドツール | Make または CMake ≥ 3.16 |
| SDL2 | システム導入版、またはリポジトリ同梱 `third_party/`（デフォルト利用可能） |
| SDL3 | オプション（`-DYPHZ_USE_SDL3=ON`、検出のみ対応） |
| Python 3 + Pillow | `tools/` 配下の解析・抽出スクリプト実行時のみ必要 |

### ビルド

```bash
# 方法 1: Make（同梱 third_party/libSDL2.so を使用・外部依存なし）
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
./bin/yphz_engine --map                  # 直接戦略マップへ
./bin/yphz_engine --scenario 1           # シナリオ 1 武将立絵ブラウザ
./bin/yphz_engine --map --lang zh        # 簡体字中国語表示モード

# ヘッドレス環境でのスクリーンショット取得
SDL_VIDEODRIVER=dummy ./bin/yphz_engine --select-castle 30 --frames 5 --screenshot /tmp/shot.bmp

# 全 109 項目の自動ヘッドレス回帰テスト
bash tools/run_regression.sh
```

---

## ディレクトリ構成

```text
.
├── CMakeLists.txt / Makefile            # ビルド定義（-Wall -Wextra 警告ゼロ）
├── include/                             # エンジン公開ヘッダ（21 ファイル）
├── src/                                 # C11 ネイティブエンジン実装（20 ファイル、約 14,930 行）
│   ├── main.c                           #   CLI・リソース読込・描画＆入力メインループ
│   ├── hal_video.c / input.c            #   640×400 ソフト VRAM・PLD パレット・JIS フォント・統一入力
│   ├── decompress.c / npk.c / raw_sprite.c # NPK016/NUP4・Kaodata 0x728・LS11・裸 4bpp スプライト
│   ├── scenario.c / message.c / encoding.c # Sndata.gp（39 城・401 武将）・Message.gp・CP932/UTF-8
│   ├── turn.c / kassen.c / ai.c         #   ターン・内政/外交/計略・合戦・勢力 AI
│   ├── opening.c / movie.c / event.c    #   片頭・Opendat/Enddat 連続動画・歴史イベント CG
│   ├── treasure.c / hud.c               #   19 種家宝システム・HUD ツールバー・F1 案内・F2 試験台
│   └── save.c / dos_save.c              #   ネイティブ v3 セーブ ＆ 原版 Savedata.gp（10 スロット）双方向 I/O
├── docs/
│   ├── README_zh.md                     #   中国語版詳細ドキュメント（サブタスク 1–19 全履歴）
│   ├── MAIN_EXE_ARCHITECTURE.md         #   Main.exe 構造・セグメント・テーブル・AI 連鎖総合仕様書
│   ├── v12/ v13/ v14/ v15/              #   各フェーズの静的解析レポート・勘誤表
│   └── v16/
│       ├── V16_AI_CHAIN_AND_VM.md       #   V16 静的定稿（AI 段 0x2078 / VM 0x38CD / 6 路分派）
│       ├── V16_DYNAMIC_TRACING_PLAN.md  #   15 箇所のブレークポイント／ウォッチポイント計画
│       └── V16_DYNAMIC_TRACING_RESULTS.md # V16 実機動的トレース確定結果（Grade A、201 ヒット）
├── tools/                               # 逆向解析・抽出・検証スクリプト群
│   ├── run_regression.sh                #   109 項目ヘッドレス回帰スイート
│   ├── v16_ai_chain_vm.py               #   V16 静的構造バリデータ（155 項目）
│   ├── v16_gdb_script.gdb / v16_trace_setup.txt / v16_trace_analyzer.py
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
| `--attack <from,to>` / `--defend <from,to>` / `--battle-plan <charge\|volley\|duel\|retreat\|hold,...>` | 攻城戦・守城戦の自動シミュレーション |
| `--ai-step` / `--ai-original` | 非プレイヤー勢力 AI を 1 ヶ月分実行（プロトタイプ AI / 原版 V10・V13 移植パイプライン切替） |
| `--save <path>` / `--load <path>` / `--dump-state` | ネイティブ v3 セーブの保存・読込と FNV-1a 状態ハッシュ検証 |
| `--import-dos-save <0..9>` / `--export-dos-save <0..9>` | 原版 `Savedata.gp` 10 スロット（各 43,403 B）のインポート／エクスポート |
| `--preview-npk <file> <blk>` / `--preview-raw <file>` / `--movie <open\|end>` | NPK016 ブロック・裸 4bpp スプライト・序章／終章動画の単体確認 |
| `--v9-selftest` / `--v10-selftest` | V9 城フィールド上限式・V10 39×39 BFS 距離行列＆隣接選択器の単体自己診断 |

**基本操作（マップ画面）**：左クリックで城選択／ドラッグ・矢印キー・画面端でマップスクロール／右クリックまたは `ESC` で閉じる／`B` 家宝パネル／`F1` 初心者ガイド／`F2` クイック試験台／`F5` 保存／`F9` 読込／`L` 画像ギャラリー。

---

## リバースエンジニアリング進捗（V2 → V16）

### 確定済みモジュール・セグメント配置（正規スナップショット基準）

| モジュール | 実行時セグメント | リニア基底 | 役割 |
|---|---|---|---|
| Core | `0x1055` | `0x10550` | 起動・C ランタイム・補助関数 |
| **AI / イベント** | **`0x2078`** | `0x20780` | ネイティブ AI 判定（`ctx`/`sel`/`gate`/`dispatcher`/`act0..5`）・バイトコード |
| Order Overlay | `0x31CA` | `0x31CA0` | 6 種の行動実行トランポリン（`0x320EA..0x330FA`）と 3 本の共有メインスクリプト |
| **Script VM** | **`0x38CD`** | `0x38CD0` | 256 項目オペコード表（`0x38CD:0000`）、本体（`0x38CD:0810`）、UI 輪詢入口（`0x38CD:0820`） |
| Graphics | `0x544F` | `0x544F0` | グラフィックドライバ（`cs:0x5789` は 41 項目のドライバ関数表） |
| DGROUP | `0x619F` | `0x619F0` | グローバル変数（`DS:0x9202+` AI コンテキスト、表 A `0x427A`・表 B `0x7B0E`） |

### V16 実機動的トレースで確定した Grade-A 結論（2026-12-10）

`dosbox-debug` 上で原版 `Main.exe`（Save Slot 0、1180 年 10 月）の AI ターンを実走検証し、以下を実測確定しました（詳細は [`docs/v16/V16_DYNAMIC_TRACING_RESULTS.md`](docs/v16/V16_DYNAMIC_TRACING_RESULTS.md)）：

- **V14 `DS:0x9212` 書込元の特定**：ハードウェア変更監視（`BPM`）により、スクリプト VM **`0x38CD:12E0`**（`36 8f 05` = `pop word ptr ss:[di]`、`DI=0x9212`、`SS=DGROUP`、`DS:SI=0x2078:1D6F`）が `0x0000 → 0x0001` を書き込むことを確認。V13/V14 で静的 `mov [0x9212]` がゼロだった謎が解消。
- **`ctx (0x226E0)` / `gate (0x22F60)` / `act4 (0x2337E)` の到達性確定**：静的参照ゼロだった 3 関数はいずれも死コードではなく、AI ターン中にスクリプト VM から直接遠呼出されることを確認。
  - `ctx (0x226E0)` ← VM **`0x38CD:0A23`**（戻り先 `0x38CD:0A26`）
  - `gate (0x22F60)`・`act4 (0x2337E)` ← VM **`0x38CD:0A45`**（戻り先 `0x38CD:0A48`）
  - `act0`/`act3`/`act4_wrap`/`act5_wrap` ← VM **`0x38CD:066F`**（`call far [bp-0x10]`、戻り先 `0x38CD:0672`）
- **完全な実走 AI ディスパッチ連鎖**：`VM 0x38CD:12E0 (DS:9212 書込)` → `ctx` → `gate` → `act5/act0/act1/act3/act4` → `dispatcher (0x2303C)` → `check (0x227BA)` → `6 路表 jmp (0x23112)` → `exec0/2/3 (0x320EA/0x32114/0x32C9C)`。

---

## 今後の重点開発ロードマップ

1. **VM ネイティブ呼出テーブルの全量復元と `src/ai.c` の原版準拠リライト**
   - `0x38CD:066F` / `0A23` / `0A45` が参照する関数テーブルと 3 本の共有メインスクリプト（`0x6D8E` / `0x692E` / `0x6476`）を完全にデコードし、V13 仮説ベースの `ai_run_turn_original()` を V16 実測アーキテクチャへ刷新。
2. **音声サブシステムの新規解析・実装**
   - `Fmdrv.com` および `Music.gp` / `Opmusic.gp` / `Edmusic.gp` の FM 音源データ構造を解析し、SDL オーディオ出力（OPL/OPN エミュレーションまたは MIDI 変換）を統合。
3. **合戦戦術マップと歴史イベント原版トリガーの復元**
   - `Hchikei.gp`（100×100 地形グリッド＋60 B 布陣表）と `Main.exe` の合戦ユニット AI（`8eba` / `8c70` / `c07e`）を接続し、`Mainevt.gp` の原版イベント発火スクリプトを特定・再現。
