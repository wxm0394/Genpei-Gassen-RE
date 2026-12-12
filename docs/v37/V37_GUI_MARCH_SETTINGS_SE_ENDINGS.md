# V37: 完整玩法与系统收官（行軍 GUI + 环境设定/難易度/勢力地図/OPL2 SE + 多分支结局/年表/隐藏デバッグ）

## 1. V37A — 「行軍戦略」GUI 面板与武将 8 项特技展示
- **行军面板（`R` 键，`hud_march_render` / `hud_march_hit_btn`）**：在战略地图上直接显示野外行军军团（`MarchCorps`）状态与 `月消費量`（`troops / 10`），提供 7 个可点按钮（`出陣 / 物見 / 管弦 / 兵施 / 調達 / 休養 / 帰還`）。
- **武将 8 项特技徽章（`hud_format_officer_skills_ascii`）**：在信息面板格式化输出 8 项特技缩写（`Ki/So/Bo/On/Ky/Wa/Ka/Mu`）、体力与 9 级身分。

## 2. V37B — 环境设定、難易度倍率、`勢力地図` 与 OPL2 効果音（SE）
- **环境设定（`GameSettings`）**：
  - `難易度`：`0 = 初級 (Easy)`（玩家收益 `115%`、AI `85%`） / `1 = 上級 (Hard)`（玩家收益 `90%`、AI `120%`）。
  - `表示時間`：`速い / 標準 / 遅い`；`アニメ`、`効果音` 开关；`静観する`（全自动观战模式）。
- **`勢力地図`（`W` 键，`hud_faction_map_render`）**：640×400 全日本势力总览图，按大名旗色绘制全部 39 城、72 街道及各势力领地柱状统计。
- **OPL2 硬件合成 SE（`opl2_render_se_pcm`）**：复用 YM3812 OPL2 芯片直接合成 5 种 PC-98 经典音效（`CLICK`、`HORN`、`SWORD`、`ARROW`、`FANFARE`），零外部音频依赖。

## 3. V37C — 多势力专属结局分支、战绩年表与隐藏 `デバッグ` 菜单
- **5 大多分支结局（`event_eval_ending_variant`）**：
  - 源氏（`#0`）→ `鎌倉幕府開創`（Kamakura Shogunate）
  - 平氏（`#1`）→ `平家栄華再興`（Heike Dynasty Restored）
  - 木曾源氏（`#2`）→ `朝日将軍入洛`（Asahi Shogun）
  - 奥州藤原氏（`#3`）→ `奥州黄金王国`（Oshu Golden Peace）
  - 其他大名 → `天下泰平`（Unified Realm）
  - 附带统一耗时与势力综合评分及 `S / A / B / C` 评级。
- **战绩年表（`CampaignChronicle`）**：最多记录 64 条带年月的重大历史/征服/登用/年次事件。
- **隐藏 `デバッグ` 菜单（`F12` 键，`hud_debug_menu_render` / `hud_debug_exec`）**：支持一键满资源、立即占城、年度推进（联动 V36 增龄）、切换观战、切换难度、预览结局评级。

## 4. 验证
- 自测命令：`./bin/yphz_engine --v37-selftest`
- 全量回归：`bash tools/run_regression.sh`（**188/188 PASS**）
