# V19: `Hchikei.gp` 100×100 Tactical Terrain Integration in `kassen.c`

**Date**: 2026-12-11  
**Evidence Grade**: Grade A (`Hchikei.gp` 10,060-byte binary verification + live battle engine integration)  
**Engine Verification**: `make clean && make -j` (`-Wall -Wextra -O2`, 0 warnings) + `tools/run_regression.sh` (**124/124 PASS**)

---

## 1. `Hchikei.gp` Binary Layout (10,060 Bytes)

- **Bytes `0..9999` (`100 × 100` Grid)**: One-byte terrain tile IDs (`0..12`):
  - `0` (Plain, 4,279 cells): `0%` defense bonus
  - `1` (Hill / Slope, 1,886 cells): `+8%` defense bonus
  - `2` (Forest, 1,284 cells): `+15%` defense bonus
  - `3` (Mountain, 1,027 cells): `+22%` defense bonus
  - `4` (Water / River Crossing, 581 cells): `+12%` defense bonus
  - `5..12` (Fortress / Castle / Pass, 974 cells): `+25%` defense bonus
- **Bytes `10000..10059` (`60 B` Formation Table)**:
  - Contains **12 active 3-byte formation records** (`KassenFormationSlot { a, b, c }`, starting with `(3, 0, 2)`, `(3, 5, 0)`, `(3, 11, 9)`, `(3, 12, 2)`, followed by 8 `(2, y, 4)` flank slots) plus 24 zero-padded trailing bytes.

---

## 2. `kassen.c` & Battle UI Integration

- **Sector Mapping & Frontline Progression (`kassen_terrain_sector`, `kassen_get_battle_terrain`)**:
  - Deterministically maps each `(from_castle, to_castle)` siege pair to a `20 × 16` tactical sector inside the `100 × 100` `Hchikei.gp` grid.
  - Advances the battle frontline across the sector each turn (`tx = x0 + 1 + min(turn * 2, 18)`), sampling the active tile ID and defense bonus.
- **Tactical Combat Modifier (`kassen_command`)**:
  - When `kassen_terrain_loaded()` is active (for non-duel actions), scales defender casualties by `(100 - bonus / 2)%` and attacker casualties by `(100 + bonus / 3)%`.
- **Battlefield Minimap (`kassen_terrain_draw_minimap` & `render_battle`)**:
  - Renders a color-coded `60 × 48` (`20 × 16` at 3×3 px) tactical terrain minimap in the battle HUD (`290, 210`), overlaying the 12 formation markers from the 60-byte table, the advancing frontline cursor, and the Shift-JIS terrain name + bonus percentage.
- **Lifecycle & Self-Test**:
  - `battle_enter()` loads `Hchikei.gp` and `battle_leave()` frees it.
  - Added `--v19-selftest` and 4 regression checks (`sub-task 21 (V19)`).
