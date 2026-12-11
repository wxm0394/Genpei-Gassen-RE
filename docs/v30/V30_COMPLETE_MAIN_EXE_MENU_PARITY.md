# V30: Complete `Main.exe` Menu Command Parity

## 1. Overview

V30 completes the remaining original `Main.exe` strategic, NPC, battlefield skill, and game-mode commands, achieving full menu-command parity across `turn.h/.c`, `kassen.h/.c`, and `main.c`:

1. **Coercion Diplomacy (`脅迫外交` / `服従要請`, `Main.exe @ 0x50c56`, `0x50c5f`, `0x51afc`, `0x51b06`)**:
   - `turn_coerce_vassal()` compares total faction troop ratio, officer `charm`/`politics`, and court `prestige` against target castle defense/morale. On success, the target castle and its garrisoned officers defect bloodlessly; on failure, pairwise relations drop `-15`.
2. **Delegation, Inspection & Troop Reorganization (`委任` `0x51aed`, `巡検` `0x51a76`, `編成` `0x51aad`)**:
   - `turn_set_castle_delegated()` / `turn_is_castle_delegated()` manage per-castle AI auto-govern flags (`TurnState::delegated[MAX_CASTLES]`).
   - `turn_run_inspection()` (`100G`) tours a castle, adding `+60` rice, `+6` defense, and `+5` morale.
   - `turn_reorganize_troops()` assigns personal officer troops (`ScenarioOfficer::troops`) from the castle garrison pool.
3. **Special NPC Commands (`白拍子` `0x51ad9`, `政子` `0x51ae2`, `狩猟` `0x511b4`)**:
   - `turn_run_npc_action()` supports all three special commands (`白拍子`: morale `+8`, loyalty `+6`; `政子`: court prestige `+20`, garrison loyalty `+5`; `狩猟`: officer `war +1`, castle `training +6`).
4. **Remaining 3 Battlefield Skills (`散兵` `0x4e3ca`, `誘兵` `0x4e3cf`, `落武者狩り` `0x4e3ae`)**:
   - Extended `KassenSkill` in `include/kassen.h` & `src/kassen.c` to all **6 original `Main.exe` battlefield skills** (`火計`, `虚報`, `扇動`, `散兵`, `誘兵`, `落武者狩り`), wired to hotkeys `1`–`6` in tactical grid mode (`src/main.c`).
5. **AI Watch Mode (`見る見るモード`, `0x51cde`) & 2-Player Hotseat (`棟梁を選択してください（最大２人）`, `0x509e8`)**:
   - Added `TurnState::mirumiru_mode` (`turn_set_mirumiru_mode()`) and `TurnState::player2_faction` (`turn_set_player2_faction()`).

## 2. Verification

- Build: `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v30-selftest`:
  - `[V30] coerce ok=1 target_faction=0`
  - `[V30] admin delegate=1 inspect_rice+60 org+120`
  - `[V30] npc shira=1 masako=1 hunt=1 prest=300->320`
  - `[V30] skills2 scatter=1 lure=1 hunt=1 u1=124->148 def=200->131`
  - `[V30] modes mirumiru=1 p2_faction=1`
  - `[V30-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **169/169 PASS**.
