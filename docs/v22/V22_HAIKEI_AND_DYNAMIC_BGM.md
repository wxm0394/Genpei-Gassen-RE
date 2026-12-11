# V22: Haikei.gp 100% 资产收官、全场景动态 BGM 与全工程零告警

## 1. `Haikei.gp` 逆向与 100% 资产覆盖
- **文件大小**：`47,680` B（`0xba40`）
- **格式确认**：PC-98 **3-plane**（每 8 像素 3 字节，`stride = 48 B` = `128 px` 宽），前 `46,080` B 精确划分为 **10 帧 `128×96`** 风景/城郭背景画（末尾 `1,600` B 为遮罩尾块）。
- **引擎接入**：
  - 启动时通过 `raw_sprite_load_tile_bank_3plane("Haikei.gp", 128, 96, 16, &s_haikei_bank)` 加载；
  - 地图城池详报弹窗（`show_castle_card`）右下角自动渲染当前城池对应的 `128×96` 风景画；
  - 地图界面按 `B` 键可打开/关闭 `Haikei.gp` 10 帧背景浏览器（`[` / `]` 或左右方向键切换）。
- 至此 `games/yphz/` 全部 **34/34** 个核心数据资产已 100% 完成解析与接入。

## 2. 全场景动态 FM BGM 自动切换 (`include/fmdrv.h`, `src/fmdrv.c`, `src/main.c`)
新增 `FmdrvScene` 枚举与 `fmdrv_scene_track()` / `fmdrv_map_scene_for_month()` / `fmdrv_player_sync_scene()`，在未通过 `--play-music <n>` 锁定单曲时自动随当前画面无缝切歌（同曲目去重不重播）：

| 场景 (`FmdrvScene`) | 曲目索引 | 来源文件 |
| :--- | :--- | :--- |
| 开场片头 / 标题界面 | `23` | `Opmusic.gp[1]` |
| 战略地图（春 / 夏 / 秋 / 冬） | `0 / 1 / 2 / 3` | `Music.gp[0..3]` |
| 政庁 / 評定 | `4` | `Music.gp[4]` |
| 历史事件 | `6` | `Music.gp[6]` |
| 合战野战 | `8` | `Music.gp[8]` |
| 一騎打ち（单挑） | `10` | `Music.gp[10]` |
| 统一结局 / 结尾动画 | `24` | `Edmusic.gp[0]` |

## 3. 全工程零告警清理
- 修正 `src/fmdrv.c` 中 5 处 `uint16_t + 2` 与 `uint32_t` 比较导致的 `-Wsign-compare` 告警，全工程 22 个 `.c` 文件在 `-Wall -Wextra -O2` 下实现 **0 warnings** 编译。
