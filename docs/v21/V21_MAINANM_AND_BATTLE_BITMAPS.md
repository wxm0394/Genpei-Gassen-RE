# V21: Mainanm.gp / Hground.gp / Hikuchi.gp / Hkei.gp 剩余裸位图接入

## 1. 逆向与格式确认

对 `games/yphz/` 下最后 4 个位图资源进行了字节自相关与平面解码分析，确认其中 3 个采用 **PC-98 3-plane**（每 8 像素 3 字节 `b0, b1, b2`，8 色索引 `0..7`），1 个采用 **PC-98 4-plane**（每 8 像素 4 字节，16 色索引 `0..15`）：

| 文件 | 大小 | 平面格式 | 解析尺寸 / 块数 | 用途 |
| :--- | :--- | :--- | :--- | :--- |
| `Hground.gp` | 114,048 B | 4-plane (`chunk8`, `stride=24 B`) | **99 块 48×48**（精确整除 `99×1152`） | 合战地形地面图块 |
| `Hikuchi.gp` | 51,840 B | 3-plane (`stride=30 B`) | **36 帧 80×48**（精确整除 `36×1440`） | 一騎打ち（单挑）武士动画帧 |
| `Hkei.gp` | 6,912 B | 3-plane (`stride=72 B`) | **192×96**（精确整除 `72×96`） | 合战计略/阵形徽章图集 |
| `Mainanm.gp` | 220,040 B | 3-plane (`stride=120 B`) | **320×1833** 动画条带 | 地图/政厅动画序列帧 |

## 2. 引擎实现

1. **3-plane 解码器扩展 (`include/raw_sprite.h`, `src/raw_sprite.c`)**：
   - 新增 `raw_sprite_decode_3plane()`、`raw_sprite_decode_tile_bank_3plane()`、`raw_sprite_load_tile_bank_3plane()` 与 `raw_sprite_load_sheet_width_3plane()`。
2. **合战与地图接入 (`src/main.c`)**：
   - **合战界面 (`render_battle`)**：
     - 将 `Hground.gp` 当前扇区地形对应的 `48×48` 图块渲染在 `Hchikei.gp` 缩略图左侧；
     - 在合战顶部绘制 `Hkei.gp` 的 `48×48` 计略徽章；
     - 在一騎打ち（`duel_active`）特写弹窗叠加 `Hikuchi.gp` 36 帧 `80×48` 透明色动画精灵。
   - **地图动画预览**：地图中按 `A` 键可开关 `Mainanm.gp` `320×48` 动画帧浏览器。
3. **自检与回归 (`--v21-selftest`, `tools/run_regression.sh`)**：
   - 校验 `Hground.gp` (`99×48×48`)、`Hikuchi.gp` (`36×80×48`)、`Hkei.gp` (`192×96`) 与 `Mainanm.gp` (`320×1833`) 全部解码成功且非零像素有效。
