# V26: `Main.exe` 1:1 Subsystem Verification — Domestic 4-Way Dev, Rice Market, Training & POW

## 1. Overview

V26 verifies and implements four additional `Main.exe` subsystems (`games/yphz/Main.exe @ 0x519fe..0x51d45`) in `turn.c`, `kassen.c`, and `main.c`:

1. **4-Branch Domestic Development (`Main.exe @ 0x51d08..0x51d45`)**:
   - Extracted the exact 4 domestic sub-commands from `Main.exe`:
     - `0x51d08`: `開墾` (`TURN_DEV_FARM`, `農業値`) — politics/intel-scaled rice growth.
     - `0x51d15`: `商業奨励` (`TURN_DEV_COMMERCE`, `商業値`) — balanced rice + treasury return.
     - `0x51d1e`: `治安活動` (`TURN_DEV_SECURITY`, `治安度`) — defense + morale boost.
     - `0x51d27`: `金山開発` (`TURN_DEV_GOLDMINE`) — higher upfront cost (`+100G`) for large intel/politics-scaled gold yield.
   - Added `turn_develop_kind_name()`, `turn_develop_kind_ascii()`, and `turn_run_develop_kind()`.

2. **Seasonal Rice Market (`米売` / `米買`, `Main.exe @ 0x51a55..0x51a5a`, `0x51b61..0x51b66`)**:
   - Added `turn_rice_market_rate(int month)` returning seasonal gold-per-100-koku rates (`80` in autumn harvest month 9 up to `120` in spring scarcity month 4).
   - Added `turn_rice_trade()` enforcing treasury bounds (`castle_set_gold_bounded()`) and action consumption.

3. **Troop Training (`雑兵訓練` / `流鏑馬`, `Main.exe @ 0x51a99..0x51ab2`) & Battle Power Integration**:
   - Added `turn_train_troops()` supporting standard `雑兵訓練` and `流鏑馬` (higher training gain + morale boost, capped at `100` matching V17 `ai.c`).
   - Wired `ScenarioCastle::training` (`0..100`) into `kassen_command()` (`att_power` / `def_power` `0..+20%` modifier).

4. **Post-Battle Prisoner Disposition (`捕虜`, `Main.exe @ 0x519fe..0x51a10`, `0x51acf`, `0x51b37..0x51b49`)**:
   - Added `KassenPrisonerAction` (`KASSEN_POW_RECRUIT` `登用する`, `KASSEN_POW_RELEASE` `釈放する`, `KASSEN_POW_EXECUTE` `首を切る`) and `kassen_resolve_prisoner()`:
     - `登用する`: recruits defeated officer if `loyalty < 92`, setting `loyalty = 60` and reassigning castle/faction.
     - `釈放する`: releases officer and grants `+10` court prestige.
     - `首を切る`: deactivates officer (`is_active = false`, `castle_id = -1`) and deducts `-15` court prestige.

## 2. Verification

- Build: `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v26-selftest`:
  - `[V26] dom_4way ok=1 farm_rice+477 sec_def+27 mine_net+272`
  - `[V26] rice_market rate_4=120 rate_9=80 buy+200 sell+160G`
  - `[V26] train yabusame=1 training=50->64 morale+4`
  - `[V26] pow recruit=1 release=1 execute=1 prestige=100->95 active=0`
  - `[V26-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **153/153 PASS**.
