# V38: 全链路实装与可玩性收官（行军交互 + OPL2 实时混音 SE + 難易度月结 + 環境設定/年表 GUI + INI 持久化）

## 1. V38A — 交互与界面全贯通
- **行军面板全按钮实装（`turn_march_exec_action`）**：主循环接入 `hud_march_hit_btn` 鼠标点击与 `1–7` 快捷键，完整执行 `出陣 / 物見 / 管弦 / 兵施 / 調達 / 休養 / 帰還` 7 项野外行军指令。
- **武将资料卡 8 特技展示**：在武将界面直接渲染 8 项特技缩写徽章（`Ki/So/Bo/On/Ky/Wa/Ka/Mu`）、体力（`ST`）、风雅（`EL`）与 9 级身分。
- **環境設定 & 戦績年表弹窗**：
  - `S` 键打开環境設定弹窗（`hud_settings_render` / `hud_settings_hit_item` / `hud_settings_toggle`），支持鼠标与键盘实时切换 `難易度 / 表示時間 / アニメ / 効果音 / 静観する`。
  - `H` 键打开戦績年表弹窗（`hud_chronicle_render`），支持上下滚动浏览历史与战绩事件。

## 2. V38B — 音频、難易度与结局画面联动
- **OPL2 实时 SE 混音器（`fmdrv_play_se`）**：在 `FmdrvPlayer` 的 SDL2 音频回调（`fmdrv_render_samples`）中增加单次 OPL2 SE 实时混音通道（软限幅至 `int16_t`），出阵/操作/胜利时实时发声并严格受 `se_enabled` 开关控制。
- **難易度倍率与行军月结实装（`turn_end_with_settings`）**：月度金/米结算按初級（`115%/85%`）与上級（`90%/120%`）缩放，并自动扣除在野行军军团的 `月消費量`（实测 `easy_g=3868` vs `hard_g=3054`，`march_eaten=100`）。
- **多分支结局画面实装（`render_ending`）**：天下统一结局画面实时渲染 5 势力专属标题（`鎌倉幕府開創` 等）、总评分、`S / A / B / C` 评级、耗时月数与领城数。

## 3. V38C — 配置持久化与调试体验
- **INI 配置持久化（`turn_settings_save` / `turn_settings_load`）**：启动自动读取、修改即保存 `yphz_settings.ini`。
- **隐藏 `デバッグ` 菜单鼠标点击支持**：主循环接入 `hud_debug_hit_item`，点击即执行并记录至年表与触发点击音效。

## 4. 验证
- 自测命令：`./bin/yphz_engine --v38-selftest` → `[V38-SELFTEST] ALL PASS`
- 全量回归：`bash tools/run_regression.sh` → **193/193 PASS**
