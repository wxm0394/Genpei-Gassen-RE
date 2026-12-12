# V39: 完整 12 月战役闭环、战斗 OPL2 音效全覆盖与年表持久化

## 1. V39A — 战斗与结局 OPL2 实时音效全覆盖
- **战斗指令音效路由（`kassen_se_for_command`）**：
  - `KASSEN_CMD_CHARGE`（突撃） / `KASSEN_CMD_DUEL`（一騎討）→ `OPL2_SE_SWORD`（2）
  - `KASSEN_CMD_VOLLEY`（斉射）→ `OPL2_SE_ARROW`（3）
  - `KASSEN_CMD_RETREAT`（退却）→ `OPL2_SE_HORN`（1）
  - `KASSEN_CMD_HOLD`（籠城）→ `OPL2_SE_CLICK`（0）
- **主循环联动**：`battle_apply_command` 实时触发战斗音效；`battle_leave` 胜出与 `enter_ending` 统一时触发 `OPL2_SE_FANFARE` 并自动写入战绩年表。

## 2. V39B — 权威月度战役周期与年表持久化
- **月度周期总控（`turn_run_month_cycle`）**：
  1. 执行难度缩放月结与在野行军军粮扣除（`turn_end_with_settings`）。
  2. 逢 1 月自动执行全体武将年次加龄与寿命判定（`turn_officer_annual_aging`），写入年表。
  3. 自动检查 38CD P-Code 战略历史事件（`event_check_strategic_pcode`），触发后写入年表。
- **年表文本持久化（`event_chronicle_save` / `event_chronicle_load`）**：支持将带年月的战绩年表保存与回读。

## 3. V39C — 12 个月全自动无头战役闭环仿真
- 从剧本 1（`1180/09`）连续推演至 `1181/09`（含 `ai_run_turn_original`、在野行军、1 月加龄、历史事件与年表持久化）：
  - `aged=389`、`eaten=1200`（100/月 × 12 月）、`evts=0x0005`（黄瀬川対面 + 清盛死去）、`ai_dom=722`、`ai_atk=18`、`chron=4`、`sizeof(Scenario)=71274`。

## 4. 验证
- 自测命令：`./bin/yphz_engine --v39-selftest` → `[V39-SELFTEST] ALL PASS`
- 全量回归：`bash tools/run_regression.sh` → **198/198 PASS**
