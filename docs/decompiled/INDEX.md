# `Main.exe` 全量 38CD P-Code 反编译索引（27 模块 / 2,118 函数）

本目录由 `tools/vm38cd_decompile.py` 从 `games/yphz/Main.exe` 自动无损解包并反编译生成，覆盖全部 **27 个 P-Code 模块、2,118 个函数、61,283 条 P-Code 指令**。

## 模块总表

| Mod | 段地址 | 反编译文件 | 函数数 | 指令数 | 代表性字符串 |
|---:|---|---|---:|---:|---|
| 00 | `1055` | `mod00_seg1055.c` | 199 | 5,032 | 命  令  選  択 / ｳC宝物を選んでください / 宝物を見ますか |
| 01 | `1055` | `mod01_seg1055.c` | 18 | 699 | 拠点を選択してください / 官位を選んでください |
| 02 | `18A6` | `mod02_seg18A6.c` | 76 | 2,152 |  勢力情報一覧  / 軍団を選んでください / --- |
| 03 | `18A6` | `mod03_seg18A6.c` | 70 | 2,467 | ｳC宝物を選んでください / C宝物を選んでください / --- |
| 04 | `18A6` | `mod04_seg18A6.c` | 111 | 3,189 | どの軍団を見ますか / ｳC宝物を選んでください / どの軍団に命令しますか? |
| 05 | `18A6` | `mod05_seg18A6.c` | 97 | 2,599 | 勢力を選んでください / ｳC宝物を選んでください / 何を見ますか? |
| 06 | `18A6` | `mod06_seg18A6.c` | 5 | 114 | — |
| 07 | `2078` | `mod07_seg2078.c` | 96 | 3,148 | 撃 / 団に命令しますか? / ﾁ費量 %u |
| 08 | `2078` | `mod08_seg2078.c` | 71 | 2,338 | ません / %s / R事型 |
| 09 | `2078` | `mod09_seg2078.c` | 96 | 3,333 | 武者 / 撃 / 3;8; |
| 10 | `2078` | `mod10_seg2078.c` | 79 | 2,623 | 撃 / 、入京を果たす      / 行軍しますか |
| 11 | `28FD` | `mod11_seg28FD.c` | 75 | 2,451 | 3u / 、入京を果たす      / 1184年 10月 平氏、西海で再建を図る  |
| 12 | `28FD` | `mod12_seg28FD.c` | 69 | 2,570 | 軍しますか /  1185年 10月 義経、兄頼朝と敵対す    / 1185年 10月 義経、兄頼朝と敵対す    |
| 13 | `28FD` | `mod13_seg28FD.c` | 84 | 2,808 | 3u / か? / 、入京を果たす      |
| 14 | `28FD` | `mod14_seg28FD.c` | 80 | 2,601 | ｽ氏、西海で再建を図る  / 、西海で再建を図る  / A西海で再建を図る  |
| 15 | `28FD` | `mod15_seg28FD.c` | 84 | 2,354 | 、入京を果たす      / ｵた / 氏、西海で再建を図る  |
| 16 | `28FD` | `mod16_seg28FD.c` | 20 | 746 | ｺ糧 / 糧 |
| 17 | `31CA` | `mod17_seg31CA.c` | 88 | 3,715 | 5u / 武者 / ｳC宝物を選んでください |
| 18 | `31CA` | `mod18_seg31CA.c` | 105 | 4,235 | t'ｳCﾔ&ｳC開墾 / 〟A入京を果たす      / 武者 |
| 19 | `31CA` | `mod19_seg31CA.c` | 93 | 3,286 | 3u / 武者 / 〟A入京を果たす      |
| 20 | `31CA` | `mod20_seg31CA.c` | 33 | 992 | 錘ﾒ / 3u / 令  選  択 |
| 21 | `3B1A` | `mod21_seg3B1A.c` | 140 | 2,155 | 撃 / 令  選  択 |
| 22 | `3B1A` | `mod22_seg3B1A.c` | 107 | 1,505 | C:MUSIC.GP / 令  選  択 |
| 23 | `43B3` | `mod23_seg43B3.c` | 70 | 1,187 | 武者 / 錘ﾒ / 令  選  択 |
| 24 | `43B3` | `mod24_seg43B3.c` | 48 | 582 | 錘ﾒ / 令  選  択 |
| 25 | `4C33` | `mod25_seg4C33.c` | 29 | 612 | %s軍 合戦前行動 / 令  選  択 / 武将を選んでください |
| 26 | `544F` | `mod26_seg544F.c` | 75 | 1,790 | 4年 10月 平氏、西海で再建を図る  / U撃 |

## 已知核心符号速查

| 函数名 | 线性地址 | 所属模块 | 签名 |
|---|---|---|---|
| `evt_kisegawa_check` | `0x1CED8` (18A6:4478) | `mod03_seg18A6.c` | `int16_t evt_kisegawa_check(void)` |
| `evt_return_kyoto_check` | `0x1D04C` (18A6:45EC) | `mod03_seg18A6.c` | `int16_t evt_return_kyoto_check(void)` |
| `evt_kiyomori_death_check` | `0x1D150` (18A6:46F0) | `mod03_seg18A6.c` | `int16_t evt_kiyomori_death_check(void)` |
| `evt_yoshinaka_kyoto_check` | `0x1D366` (18A6:4906) | `mod03_seg18A6.c` | `int16_t evt_yoshinaka_kyoto_check(void)` |
| `evt_fujikawa_check` | `0x1D4EE` (18A6:4A8E) | `mod03_seg18A6.c` | `int16_t evt_fujikawa_check(int16_t arg0, int16_t arg1)` |
| `evt_fire_oxen_check` | `0x1D58C` (18A6:4B2C) | `mod02_seg18A6.c` | `int16_t evt_fire_oxen_check(int16_t arg0, int16_t arg1)` |
| `evt_ichinotani_check` | `0x1D61C` (18A6:4BBC) | `mod06_seg18A6.c` | `int16_t evt_ichinotani_check(int16_t arg0, int16_t arg1)` |
| `evt_yashima_fan_check` | `0x1D752` (18A6:4CF2) | `mod04_seg18A6.c` | `int16_t evt_yashima_fan_check(int16_t arg0, int16_t arg1)` |
| `evt_asari_arrow_check` | `0x1D832` (18A6:4DD2) | `mod05_seg18A6.c` | `int16_t evt_asari_arrow_check(int16_t arg0, int16_t arg1)` |
| `kassen_agitate_prob` | `0x26FEE` (2078:686E) | `mod10_seg2078.c` | `int16_t kassen_agitate_prob(int16_t arg0, int16_t arg1)` |
| `kassen_field_recruit` | `0x27766` (2078:6FE6) | `mod08_seg2078.c` | `int16_t kassen_field_recruit(int16_t arg0)` |
| `kassen_supply_desertion` | `0x27A0A` (2078:728A) | `mod07_seg2078.c` | `int16_t kassen_supply_desertion(int16_t arg0)` |
| `cmd_yabusame_train` | `0x330FA` (31CA:145A) | `mod17_seg31CA.c` | `int16_t cmd_yabusame_train(int16_t arg0, int16_t arg1, int16_t arg2)` |
| `cmd_shrine_pilgrimage` | `0x33BF2` (31CA:1F52) | `mod19_seg31CA.c` | `int16_t cmd_shrine_pilgrimage(int16_t arg0, int16_t arg1, int16_t arg2)` |
| `cmd_waka_banquet` | `0x35230` (31CA:3590) | `mod18_seg31CA.c` | `int16_t cmd_waka_banquet(int16_t arg0, int16_t arg1)` |
