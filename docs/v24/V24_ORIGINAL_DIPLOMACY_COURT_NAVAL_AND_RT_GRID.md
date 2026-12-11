# V24: Real-Time Textured Tactical Grid, Naval/Skills & Original `Main.exe` Diplomacy/Court Integration

## 1. Overview

V24 advances both the tactical battlefield (`kassen.c`) and strategic domestic/court logic (`turn.c`) toward 1:1 parity with KOEI's PC-98 *Genpei Gassen* (`Main.exe`):

1. **Real-Time Textured Tactical Grid (`Hchikei.gp` + `Hground.gp` + `Hunitpat.gp`)**:
   - Upgrades V23's 20×16 sector grid renderer into `kassen_grid_render_textured()`, sampling real `48×48` 4-plane terrain tiles from `Hground.gp` (99 tiles) per grid cell and blitting scaled `24×32` 4-plane faction unit sprites from `Hunitpat.gp` onto every live squad.
   - Adds continuous real-time tick progression via `kassen_grid_rt_tick()` (`R` key toggle in grid mode; advances `rt_tick` every frame and triggers `kassen_grid_ai_step()` every 12 frames).
2. **Naval Water Adaptation (`水軍`)**:
   - Adds `naval` flag to `KassenGridUnit` (assigned to naval detachments on both sides) and `kassen_terrain_move_cost_unit(tile, naval)`.
   - On water/river tiles (`tile == 4`), naval squads move at cost `1` instead of `3` and receive a `+15%` combat power modifier in `grid_resolve_clash()`.
3. **Original `Main.exe` Battlefield Skills (`0x4e3ae..0x4e408`)**:
   - Reverse-engineered the SJIS battlefield skill menu in `games/yphz/Main.exe`:
     - `0x4e3bb`: `火計` (`KASSEN_SKILL_FIRE`, hotkey `1` in grid mode) — intel-scaled fire damage, boosted on forest (`tile == 2`) and dampened on water (`tile == 4`).
     - `0x4e3c0`: `虚報` (`KASSEN_SKILL_FEINT`, hotkey `2`) — inflicts 2 turns of confusion (`confused_turns = 2`) immobilizing the target squad and dropping morale.
     - `0x4e3c5`: `扇動` (`KASSEN_SKILL_AGITATE`, hotkey `3`) — drops enemy morale/troops while boosting friendly squad morale.
4. **Original `Main.exe` Court Rank Table (`0x4ce50..0x4cedf`) & Diplomacy/Court Formulae**:
   - Extracted the 8-tier court rank table and 4-byte attribute records `(flags, tier, rank_sub, prestige_val)` directly from `Main.exe @ 0x4ce50..0x4cedf`:
     - `0`: `大納言` (`ff 2f 10 13`)
     - `1`: `内大臣` (`ff 30 10 14`)
     - `2`: `右大臣` (`50 30 11 14`)
     - `3`: `左大臣` (`ff 30 12 14`)
     - `4`: `朝日将軍` (`ff 31 14 11`)
     - `5`: `摂政` (`50 32 11 14`)
     - `6`: `太政大臣` (`ff 32 12 14`)
     - `7`: `征夷大将軍` (`ff 32 14 13`)
   - Added `turn_court_rank_def()`, `turn_court_rank_name_sjis()`, `turn_court_rank_ascii()`, `turn_court_rank_for_prestige()`, `turn_diplomacy_eval()` (`友好度`/`持参金`), and `turn_court_eval()` (`朝廷に奏上`).

## 2. Interactive Controls (Grid Mode)

- `G`: Toggle tactical grid overlay
- `WASD` / Arrow keys: Move selected squad (entering enemy cell triggers formation/flank clash)
- `Tab`: Cycle active friendly squad
- `F`: Cycle formation (`魚鱗` / `鶴翼` / `方円`)
- `R`: Toggle continuous real-time tick (`RT:ON` / `RT:OFF`)
- `1` / `2` / `3`: Execute `火計` / `虚報` / `扇動`
- `Enter` / `Space`: Manual round step

## 3. Verification

- Built cleanly with `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v24-selftest`:
  - `[V24] rt_grid ticks=12 stepped=1 round=1 hground=99 hunitpat=12661`
  - `[V24] skills fire=1 feint=1 agitate=1 uses=3 confused=1 def=200->148`
  - `[V24] naval water_cost=3->1 squad2_naval=1`
  - `[V24] court_diplo ranks=8 r0=Dainagon r7=Seii Taishogun rel=50->74 prest=750->822(rank=7)`
  - `[V24-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **144/144 PASS**.
