# V17: Script VM Native Dispatch, Live Action Diff & Original AI Pipeline Upgrade

**Date**: 2026-12-11  
**Evidence Grade**: Grade A (Live `dosbox-debug` 0.74-3 execution + 640 KB RAM disassembly on original `Main.exe`)  
**Engine Verification**: `make clean && make -j` (`-Wall -Wextra -O2`, 0 warnings) + `tools/run_regression.sh` (**114/114 PASS**)

---

## 1. Live Segment Mapping (`Main.exe` under `dosbox-debug`)

Verified byte-for-byte against the 640 KB live RAM dump (`/tmp/yphz_memdump.bin`, Save Slot 0, 1180/10 平清盛). Every segment exhibits a uniform shift of `Δseg = -0x06C2` (`-1730` paragraphs / `-0x6C20` linear bytes) relative to the canonical V10–V16 snapshot:

| Region | Canonical Segment | Live Segment (`dosbox-debug`) | Notes |
| --- | --- | --- | --- |
| Core (`Main.exe`) | `0x1055` | `0x0993` | Base load segment |
| AI / Event Overlay | `0x2078` | `0x19B6` | `DISPATCHER` live at `19B6:28BC`..`19B6:2A01` |
| Order Overlay | `0x31CA` | `0x2B08` | 6-way action handlers (`0x32C0C..0x32EB8`) |
| Script VM | `0x38CD` | `0x320B` | Native call & return trampolines |
| Castle Table (39 × 76 B) | `0x5C72` | `0x55B0` | Indexed by `castle_id * 0x4C` |
| DGROUP (`SS` / `DS`) | `0x619F` | `0x5ADD` | `DS:0x9202..0x9220` decision context |

---

## 2. Script VM Native-Call & Store Disassembly (Grade A)

### 2.1 `DS:0x9212` Writer (`0x38CD:12CF..12F7`)
The V14 mystery writer to `DS:0x9212` is the Script VM's global store opcode:
- `0x38CD:12DD`: `mov di, [di+4]` (loads global offset `0x9212` from bytecode operand)
- `0x38CD:12E0`: `36 8f 05` (`pop word ptr ss:[di]`)
- `0x38CD:12E3`: `lodsb` (fetches next VM opcode)

Observed live writing `0x0000 -> 0x0001` into `5ADD:9212` with bytecode cursor `DS:SI = 0x2078:1D6F`.

### 2.2 VM Native Call Site #1 (`0x38CD:065E..067A`)
Pops a far pointer from the VM stack into `[bp-0x10]`, restores `DS = SS`, executes `lcall *-0x10(%bp)` at `0x38CD:066F` (return address `0x38CD:0672`), and dispatches the next opcode via `%cs:0x4fa(%bx)`.

Live native call targets captured at `0x38CD:066F` during a single AI month:
- `3B1A:32C6` (4×), `4C33:205C` (3×), `3B1A:3FB6` (2×), `3B1A:2866` (2×), `3B1A:3188` (1×)
- `2078:1B62` (1×), `2078:1BC6` (1×), `2078:2EB8` (1×)
- Action wrappers: `act0`, `act3`, `act4_wrap`, `act5_wrap`

### 2.3 VM Return Trampolines #2 & #3 (`0x38CD:0A26` & `0x38CD:0A48`)
- `0x38CD:0A26` (`void` native return): `add %di, %sp`, reloads bytecode `DS = %cs:0x1ecc(%bx)`, continues VM fetch. Confirmed live calling `ctx (0x226E0)` for `castle_id = 0x12, 0x1C`.
- `0x38CD:0A48` (`uint16` native return): `add %di, %sp`, `push %ax`, reloads bytecode `DS = %cs:0x1ecc(%bx)`. Confirmed live calling `gate (0x22F60)` and `act4 (0x2337E)`, refuting earlier static speculation that `act4` was dead code.

---

## 3. Live 76-Byte Castle Memory Diffs Across `DISPATCHER`

Snapshots of `55B0:(castle_id * 0x4C)` taken immediately before `19B6:28BC` and after `19B6:2A01` confirmed Action 3 (`EXEC3 0x32C9C`, Military Drill):

| Castle ID | Action | Runtime Offset | Before | After | Interpretation |
| --- | --- | --- | --- | --- | --- |
| `18` | `3` (Drill) | `+0x3C` | `40` | `64` | First drill order |
| `18` | `3` (Drill) | `+0x3C` | `64` | `65` | Second drill order |
| `28` | `3` (Drill) | `+0x3C` | `45` | `74` | First drill order |
| `28` | `3` (Drill) | `+0x3C` | `74` | `100` | Second drill order, **capped at 100** |

---

## 4. Root Causes Found in Previous `src/ai.c` & V17 Engine Upgrade

Auditing `ai_run_turn_original()` and `ai_domestic_eval_and_act_2303c()` against the live V16/V17 trace revealed three concrete defects:
1. **Zero offensive attacks in `--ai-original`**: `ai_dispatch_army_22d82()` only transfers officers/troops between *friendly* castles (`src->faction_id == dst->faction_id`), yet `ai_run_turn_original()` counted it as `report->attacks++` and never invoked `kassen_auto_resolve()` or queued player defense battles (`pending[]`), producing `domestic=67 attacks=0 captures=0 pending=0`.
2. **Action 3 (Drill) wrong field**: Branch 3 in `ai_domestic_eval_and_act_2303c()` mistakenly incremented `cs->morale` instead of `cs->training`.
3. **Branch-1 starvation**: Checking `cs->defense < 1000` unconditionally at Branch 1 prevented Branches 2–5 from firing in normal early-game turns.

### V17 Changes Implemented
- **`include/ai.h` & `src/ai.c`**:
  - Added `AiContext9202` and `ai_build_context_226e0()` mirroring `DS:0x9202..0x9220`.
  - Added `ai_dispatch_action_2303c()` implementing the 6-way action dispatcher (`0: Charity`, `1: Repair`, `2: Develop`, `3: Drill` updating `cs->training` capped at `100`, `4: Recruit`, `5: Reward`), while keeping `ai_domestic_eval_and_act_2303c()` backward-compatible for V13 tests.
  - Upgraded `ai_run_turn_original()` to execute the full pipeline: `0x226E0` context -> `0x22F60` strategic gate (real offensive attacks via `kassen_auto_resolve` / `pending[]` + separate `REINFORCE` via `0x22856` & `0x22D82`) -> balanced 6-way domestic dispatch without repeating the same action unnecessarily on the second order.
- **`src/main.c` & `tools/run_regression.sh`**:
  - Added `--v17-selftest` and 5 new regression checks (`sub-task 19 (V17)`).
  - Verified `--ai-step --ai-original` now executes balanced domestic orders + live offensive captures (`[AI] date=1180/10 domestic=63 attacks=1 captures=1 pending=0`).
