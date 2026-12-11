# V27: `Main.exe` 1:1 Subsystem Verification — Disasters, Harvest Years & Covert Ops

## 1. Overview

V27 verifies and integrates two additional `Main.exe` strategic subsystems into `turn.h`, `turn.c`, and `main.c`:

1. **Disasters & Good/Bad Harvest Years (`Main.exe @ 0x50d04..0x50d9c`)**:
   - Grounded in `Main.exe`'s agriculture & harvest UI (`農業情報` `0x50d2f`, `開墾率 (％)` `0x50d51`, `現兵糧` `0x50d67`, `次期予想収穫量` `0x50d89`).
   - Added `TurnSeasonEvent` (`TURN_SEASON_NORMAL` `平年`, `TURN_SEASON_BUMPER` `豊作`, `TURN_SEASON_POOR` `凶作`, `TURN_SEASON_TYPHOON` `台風`, `TURN_SEASON_PLAGUE` `疫病`) and `TurnSeasonReport`.
   - Added `turn_eval_season_event(year, month, &circuit)`, `turn_projected_harvest(cs, ev)`, and `turn_apply_season_event(sc, ev, circuit_id, &report)`:
     - `豊作` (`140%` harvest projection): nationwide rice surge and morale `+3`.
     - `凶作` (`65%` harvest projection): nationwide rice contraction and morale `-4`.
     - `台風`: regional circuit (`0..7`) defense `-12%`, rice `-10%`, morale `-5`.
     - `疫病`: regional circuit (`0..7`) garrison troops `-12%`, morale `-8`.

2. **Covert Operations — `密偵` / `焼き討ち` / `兵奪` / `かむろ` (`Main.exe @ 0x4ee57`, `0x51a5f`, `0x51b0b..0x51b28`, `0x52012..0x52020`)**:
   - Added `scouted[MAX_CASTLES]` and `kamuro_level` (`0..3`) to `TurnState`.
   - Added `TurnCovertOp`, `TurnCovertResult`, and `turn_run_covert_op()`:
     - **`かむろ`** (`TURN_COVERT_KAMURO`, `0x51a5f`, `250G`): upgrades spy network level (`+10%` covert success per level) and scouts target castle.
     - **`密偵`** (`TURN_COVERT_SPY`, `0x51b0b` / `0x5201b`, `150G`): scouts enemy castle garrison, defense, gold, rice, and morale.
     - **`焼き討ち`** (`TURN_COVERT_ARSON`, `0x51b10` / `0x52012`, `300G`): burns enemy rice (`15% + intel/10 %`) and defense (`12 + intel/8`), lowering enemy morale.
     - **`兵奪`** (`TURN_COVERT_RAID`, `0x51b28`, `350G`): siphons enemy troops (`20..120`) directly into the acting castle's garrison.

## 2. Verification

- Build: `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v27-selftest`:
  - `[V27] harvest proj=2990/4600/6440 bumper_rice+139570 poor_rice-181445`
  - `[V27] disasters circuit=6 typhoon_def-628 plague_troops-211 castles=8`
  - `[V27] covert kamuro=1 spy=1 arson_rice-480/def-23 raid+100`
  - `[V27-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **157/157 PASS**.
