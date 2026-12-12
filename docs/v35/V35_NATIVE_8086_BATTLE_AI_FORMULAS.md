# V35: `Main.exe` 原生 8086 层合战伤害、一骑讨与 AI/寻路核心公式 1:1 反编译

## 1. 背景与发现

在 V34 全量反编译全部 27 个 38CD P-Code 模块（2,118 函数）后，调用图统计显示 P-Code 还跨段调用了约 2,000 个 **原生 8086 机器码函数**（编译时未加 `-Oq`，主要分布在 `2078` / `28FD` / `3B1A` / `43B3` / `4C33` 段）。

本次 V35 使用 `objdump -D -b binary -m i8086 -M intel` 对高频战斗、一骑讨、数学库与 AI/寻路原生 8086 函数逐指令反汇编，提取出 1:1 精确公式并同步至 `src/kassen.c` 与 `src/ai.c`。

---

## 2. 原生 8086 核心数学与随机库（`3B1A` 段）

| 原版地址 | 符号 | 原生 8086 精确语义 |
|---|---|---|
| `3B1A:5C1C` | `rand_tri(n)` | 调用两次 `1055:0F64`（`rand()`），返回 `(rand() + rand()) % n`（三角分布，`n==0` 返回 `0`） |
| `3B1A:5C02` | `roll_percent(pct)` | `rand_tri(100) < pct ? 1 : 0` |
| `3B1A:5A0E` | `muldiv_u16(a, b, denom)` | `denom==0` 或结果 `>0xFFFF` 返回 `0xFFFF`，否则 `(uint16_t)(((uint32_t)a * b) / denom)` |
| `3B1A:5A38` | `pct_u16(val, pct)` | `muldiv_u16(val, pct, 100)`（即百分比乘法，非加法） |
| `3B1A:5A4A` | `weighted_avg_u16(v1, w1, v2, w2)` | `(uint16_t)(((uint32_t)v1*w1 + (uint32_t)v2*w2) / (w1 + w2))`（`w1+w2==0` 返回 `0`） |
| `3B1A:5BC8` | `ai_strength_ratio_pct(my, en)` | 双方皆 0 返回 `50`，否则 `muldiv_u16(my, 100, sat_add_u16(my, en, 0xFFFF))` |

---

## 3. 原生 8086 一骑讨（Duel）核心公式（`4C33` 段）

### 3.1 命中与伤害公式（`4C33:41FA` / `0x5052A`）
- **命中判定**（`4C33:422A..4276`）：
  ```c
  int hit_prob = (rand_tri(atk_luck) / 3) + (atk_war * (atk_stance == 0 ? 5 : 2)) / 5;
  if (rand_tri(100) >= hit_prob) return 0; // 未命中
  ```
- **二次方武力伤害公式**（`4C33:4279..4307`）：
  ```c
  uint32_t atk_w = (((uint32_t)atk_war * atk_war) >> 6) * (atk_stance == 0 ? 4 : 10);
  uint32_t def_w = (((uint32_t)def_war * def_war) >> 6) * (def_stance == 0 ? 10 : 4);
  uint32_t dmg   = ((uint32_t)(rand_tri(100) + 50) * atk_w * 2) / (atk_w + def_w) / 5;
  dmg = clamp(dmg, 1, min(48, def_hp)); // 单击上限 0x30 = 48
  ```

### 3.2 一骑讨 AI 行动选择（`4C33:3C74` / `0x4FFA4`）
- 根据 `war + 10 <= intel` 分为「智将型」与「猛将型」两支决策树，输出 `0`（防御）/ `1`（肉弾）/ `2`（反撃）/ `3`（弓矢・牽制）/ `4`（必殺）。

---

## 4. 合战全套计略精确伤害公式（`2078` + `3B1A:5A38`）

| 计略 | 原版地址 | 原版精确公式 |
|---|---|---|
| **火計** | `2078:656A` | 金/粮损 `pct_u16(val, rand_tri(16)+70)`（70–85%）；兵损 `pct_u16(troops, ((100-disc)>>1)+2)`；士气损 `pct_u16(morale, ((100-disc)>>2)+2)`；己方士气 `+(rand_tri(8)+3)` |
| **虚報** | `2078:67FC` | 兵损 `pct_u16(troops, ((120-disc)>>1)+2)`；士气损 `pct_u16(morale, ((100-disc)/3)+2)`；己方士气 `+(rand_tri(11)+5)` |
| **扇動** | `2078:686E` | 基础概率 `((stat_a + stat_b) >> 2) + (stat_c / 6)`；特技加成为 **`+ pct_u16(base, 15)`**（×1.15 乘算） |
| **散兵** | `2078:690A` / `6972` | 需 `gold >= 200`；概率 `(intel >> 2) + (charm / 5)`（奇略 ×1.10）；兵损 `(gold_spent >> 1) + intel * 3 + rand_tri(100)`；敌士气损 `pct_u16(morale, ((100-disc)>>2)+2)` |
| **誘兵** | `2078:6A22` / `6AA6` | 需 `gold >= 100`；概率 `(charm >> 2) + (stat / 5)`（奇略 ×1.10）；转投兵数 `(gold_spent >> 1) + charm * 2 + rand_tri(100)`，合兵训练度按 `weighted_avg_u16` 加权平均 |

---

## 5. 原生 8086 AI 实力评估、邻城进攻判定与前线寻路（`2078` / `28FD`）

1. **武将单人战力（`2078:303A` & `28FD:70F0`）**：
   - 城防排序累加（`28FD:70F0`）：`muldiv_u16(troops, war + discipline, 500)`（上限 `10000`）。
   - 野战军团评分（`2078:303A`）：`muldiv_u16(troops, (charm >> 2) + war + discipline, 50)`。
2. **城池综合守备战力（`28FD:71B8`）**：
   - 无将返回 `1`；取前 5 名主力武将之和 `top5_power`；第 6～25 名多余武将每人 `+150`（`min(extra, 20) * 150`）；城内守备预备兵 `min(reserve, 20000)` 乘以城防训练度 `/ 500`；总和饱和上限 **`30000`**（`0x7530`）。
3. **邻城进攻决策（`2078:307C`）**：
   - 遍历最多 7 条邻接街道（`43B3:20C6`），跳过空城/己方/同盟；
   - 计算 `ratio = ai_strength_ratio_pct(my_str, ai_castle_defense_strength(nb))`；
   - 任一敌城 `ratio >= 90` 立即返回 `1`（必攻）；全邻城最大 `best < 25` 返回 `0`（按兵不动）；`25..89` 按 `roll_percent(best)` 掷骰决定。
4. **前线增援/输送最优下一跳寻路（`2078:2130`）**：
   - 在 39 城街道图上计算各邻城到目标前线的最短跳数（`43B3:30FE`）；
   - 过滤武将数 `>= 15`（`0x0F`）的满员城，在己方/可通行邻城中按三层优先级择优：① 最短跳数严格更小 → ② 跳数相同时武将数更少 → ③ 再相同时守备/威胁比 `ai_strength_ratio_pct(def, threat)` 更低。

---

## 6. 引擎同步与自测（`--v35-selftest`）

- `include/kassen.h` / `src/kassen.c`：同步 `kassen_muldiv_u16`、`kassen_pct_u16`、`kassen_weighted_avg_u16`、`kassen_duel_hit_and_damage_native`、`kassen_duel_ai_action_native`、`kassen_fire_damage_native`、`kassen_feint_damage_native`、`kassen_scatter_damage_native`、`kassen_lure_transfer_native`，并修正 `kassen_agitate_prob_pcode` 为精确 `×1.15` 乘算。
- `include/ai.h` / `src/ai.c`：同步 `ai_strength_ratio_pct_native`、`ai_castle_defense_strength_native`、`ai_eval_neighbor_attack_native`、`ai_pick_reinforce_hop_native`（39 城 BFS 最短跳数寻路）。
- `tools/run_regression.sh`：新增 4 项 V35 回归检查（总计 **179/179 PASS**）。
