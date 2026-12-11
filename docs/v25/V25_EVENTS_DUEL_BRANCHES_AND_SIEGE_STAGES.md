# V25: Original `Main.exe` Historical Events, Duel Animation Branches & Multi-Stage Siege Defense

## 1. Overview

V25 integrates three original `Main.exe` gameplay systems across `event.c`, `kassen.c`, and `main.c`:

1. **Expanded `Main.exe` Historical Events & Gameplay Effects (`include/event.h`, `src/event.c`)**:
   - Extended the chronological event book from 8 to **12 events** (`Mainevt.gp` blocks `0..11`), adding 4 historical NPC/court events grounded in `games/yphz/Main.exe @ 0x4a8d2..0x4a939` & `0x4ee57..0x4ee88`:
     - `8` (`1181/2`, block 8): `後白河法皇` (`GO-SHIRAKAWA-EDICT`, `Main.exe @ 0x4a924`) — player morale `+8`, court prestige `+35`.
     - `9` (`1181/3`, block 9): `平清盛薨去` (`KIYOMORI-DEATH`) — opposing castles morale `-8`.
     - `10` (`1182/6`, block 10): `白拍子吉次` (`KICHIIJI-SHIRABYOSHI`, `Main.exe @ 0x4a8eb, 0x4ee65`) — capital gold `+400`, player morale `+5`.
     - `11` (`1183/7`, block 11): `琵琶法師` (`BIWA-HOSHI`, `Main.exe @ 0x4a907, 0x4ee7e`) — player morale `+4`, court prestige `+25`.
   - Added `event_apply_effect(event_index, sc, player_faction, &prestige, &result)` to apply deterministic scenario mutations whenever an event triggers.

2. **`Main.exe` 4-Branch Duel State Machine & `Hikuchi.gp` 36-Frame Choreography (`include/kassen.h`, `src/kassen.c`, `src/main.c`)**:
   - Grounded in the original `Main.exe @ 0x5236c..0x5237b` combat stance table (`肉弾`, `弓矢`, `特殊`, `防御`) and `0x521c7` (`将一騎で先駆ける`):
     - `KASSEN_DUEL_MELEE` (`肉弾`): `Hikuchi.gp` frames `0..8`
     - `KASSEN_DUEL_ARCHERY` (`弓矢`): `Hikuchi.gp` frames `9..17`
     - `KASSEN_DUEL_SPECIAL` (`特殊`): `Hikuchi.gp` frames `18..26`
     - `KASSEN_DUEL_GUARD` (`防御`): `Hikuchi.gp` frames `27..35`
   - Added `KassenDuelState`, `kassen_duel_init()`, `kassen_duel_step()` (3-exchange rock-paper-scissors resolution), and `kassen_duel_anim_frame()` driving the live duel overlay in `render_battle()`.

3. **Multi-Stage Siege Defense (`外郭` → `城門` → `本丸`) (`include/kassen.h`, `src/kassen.c`, `src/main.c`)**:
   - Added `KassenSiegeStage` (`KASSEN_STAGE_OUTER_WALL`, `KASSEN_STAGE_GATE`, `KASSEN_STAGE_INNER_KEEP`) and `kassen_siege_stage_eval()` tracking castle defense breaches at `66%` (`城門突破`) and `33%` (`本丸決戦`).
   - Entering `本丸` triggers a defender morale rally (`+10`) and boosts `籠城` (`KASSEN_CMD_HOLD`) defense repair from `+6` to `+10`.
   - The active siege stage is rendered directly in the battle HUD banner (`src/main.c`).

## 2. Verification

- Build: `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v25-selftest`:
  - `[V25] events count=12 edict=8 kichi=10 prestige=100->135 gold+400 castles=4`
  - `[V25] duel_branches slices=0,9,18,27 exchanges=3 winner=0 hp=17:0`
  - `[V25] siege_stages OUTER-WALL->CASTLE-GATE->INNER-KEEP transitions=2 rally_morale=200->210`
  - `[V25-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **148/148 PASS**.
