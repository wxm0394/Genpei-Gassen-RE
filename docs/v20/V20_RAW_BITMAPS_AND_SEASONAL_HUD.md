# V20: Maincmd.gp / Kisetsu.gp / Montage.gp 裸位图与季节 HUD 接入

## 1. 逆向与格式确认

对 `games/yphz/` 下剩余 3 个关键位图资源进行了字节流与 `Main.exe` 索引表逆向：

| 文件 | 大小 | 实际格式与结构 | 解码结果 |
| :--- | :--- | :--- | :--- |
| `Kisetsu.gp` | 66,428 B | **11 个连续 Kaodata `0x728` 3-bitplane RLE/LZ 压缩块**（无 mask 块），与 `Main.exe @ 0x50e1a` 偏移表逐字节对齐 | 11 帧 **160×128** 季节插画（0..10），全块字节和精确等于 `66,428` B |
| `Maincmd.gp` | 61,216 B | PC-98 4-plane (`chunk8`) 裸位图，`stride = 48 B` | **96×1275** 指令图标与界面边框图集（`16×16` 指令图标块） |
| `Montage.gp` | 239,072 B | PC-98 4-plane (`chunk8`) 裸图块库 | **51 块 96×96** 人物蒙太奇拼图部件 |

## 2. 引擎实现

1. **解码器扩展**：
   - `include/decompress.h` / `src/decompress.c`：新增 `kisetsu_decompress_block()`，复用 `decompress_kao_single_block()` 与 `kao_units_to_pixels()` 解码单块 `160×128` 季节插画。
   - `include/raw_sprite.h` / `src/raw_sprite.c`：新增 `raw_sprite_load_sheet_width()`（支持任意宽度 `stride = 4×⌈w/8⌉` 加载 `Maincmd.gp`）与 `raw_sprite_free()`。
2. **地图与季节 HUD 接入 (`include/hud.h`, `src/hud.c`, `src/main.c`)**：
   - **季节面板 (`Kisetsu.gp`)**：在战略地图右上角常驻 `80×64` 缩放季节徽章（按当前 `g_turn.month` 映射春/夏/秋/冬与对应插画帧），按 `K` 键或鼠标点击可切换 **160×128 原尺寸季节插画**。
   - **底部工具栏图标 (`Maincmd.gp`)**：通过 `hud_toolbar_set_maincmd()` 将 `Maincmd.gp` 的 `16×16` 按钮图标叠加到 8 枚底部工具栏按钮左侧。
   - **蒙太奇浏览器 (`Montage.gp`)**：按 `V` 键打开 `Montage.gp` 51 枚 `96×96` 部件浏览器，支持 `[` / `]` 与左右方向键切换。
3. **CLI 与自检**：
   - `--dump-kisetsu`：导出 `Kisetsu.gp` 11 帧尺寸、非零像素统计与 1–12 月季节映射。
   - `--v20-selftest`：校验 `Kisetsu.gp` (11× `160×128`)、`Maincmd.gp` (`96×1275`) 与 `Montage.gp` (51× `96×96`) 全量解码与映射不变量。
