# V16 Dynamic Tracing Results — Live `Main.exe` Execution (DOSBox Debugger)

**Date**: 2026-12-10  
**Environment**: `dosbox-debug` 0.74-3 (`machine=svga_s3`, DOS/V via `Play.bat` → `DOSJP` + `genpei` → `Main.exe`), Save Slot 0 (`1180年10月 平清盛 統治`), triggered by clicking `終了` → `決定`.  
**Live Segment Shift vs. Canonical Snapshot**: uniform `Δseg = -0x06C2` (`-1730` paragraphs, `-0x6C20` linear bytes), verified byte-for-byte against `MEMDUMP.BIN`:

| Module | Canonical Segment | Live Segment | Verification |
|---|---|---|---|
| Core | `0x1055` | `0x0993` | `Δseg = -0x06C2` |
| AI / Event | `0x2078` | `0x19B6` | H0 @ `0x1C503`, six-way table @ `0x1C4F7` = `[29a3,29b3,29c0,29cd,29de,29ef]` |
| Order Overlay | `0x31CA` | `0x2B08` | Relocated `lcall` target inside H0 |
| Script VM | `0x38CD` | `0x320B` | Entry `320B:0810` = `5b 5a 59 45 55 8b ec 83 ec 14 c6 46 fc 1e eb 10` |
| DGROUP | `0x619F` | `0x5ADD` | `SS = 5ADD`, `DS:0x9212` @ `5ADD:9212` |

---

## 1. Grade-A Resolutions (All Open V14 & V16 Dynamic Questions Closed)

### 1.1 V14 `DS:0x9212` Writer — SOLVED (Grade A)
- **Hardware Memory-Change Watchpoint (`BPM 5ADD:9212`) hit live** at `320B:12E3` (canonical **`0x38CD:12E3`**, linear `0x39FB3`), immediately after:
  - `0x38CD:12DD`: `8b 7d 04` (`mov di, [di+4]`) → `DI = 0x9212`
  - `0x38CD:12E0`: **`36 8f 05` (`pop word ptr ss:[di]`)** with `SS = DGROUP (0x619F)`, `DS:SI = 0x2078:1D6F` (AI bytecode)
  - `0x38CD:12E3`: `ac` (`lodsb`, next VM opcode fetch)
- Memory dump at `5ADD:920A` immediately after the write confirmed `DS:0x9212` transitioned `0x0000 → 0x0001`.
- **Why V13/V14 static scans found 0 stores**: `DS:0x9212` is never written by a direct `mov [0x9212], reg`; it is written indirectly via the Script VM's `pop word ptr ss:[di]` opcode handler while interpreting AI bytecode in segment `0x2078`.

### 1.2 Secondary Native Chain (`ctx 0x226E0`, `gate 0x22F60`) & `act4 (0x2337E)` — LIVE & REACHABLE (Grade A)
- **Disproves the "dead code" hypothesis**: `BP#10 ctx (0x226E0)`, `BP#11 gate (0x22F60)`, and `act4 (0x2337E)` all fired live during the AI turn, immediately after `DS:0x9212` was populated.
- **Exact callers recovered from `SS:SP` stack dumps**:
  - `ctx (0x226E0)` called by Script VM **`0x38CD:0A23`** (return `0x38CD:0A26`), with `castle_id = 0x0012` (18), `0x001C` (28).
  - `gate (0x22F60)` called by Script VM **`0x38CD:0A45`** (return `0x38CD:0A48`), with `(0x0012, 0x8790, ...)` and `(0x001C, 0x8790, ...)`.
  - `act4 (0x2337E)` called by Script VM **`0x38CD:0A45`** (return `0x38CD:0A48`), with `(0x001C, 0x8790, 0x000B, 0x0001)`.
  - `act0 (0x23196)`, `act3 (0x23304)`, `act4_wrap (0x234FA)`, `act5_wrap (0x23598)` called by Script VM **`0x38CD:066F`** (`ff 5e f0` = `call far [bp-0x10]`, return `0x38CD:0672`). `act4_wrap` was also called natively from `0x2078:3257`.

### 1.3 Live End-to-End AI Dispatch Sequence Observed (Grade A)
Across Pass 1–3 (132 + 60 + 9 = 201 live hits):
1. **UI Polling Variant (`0x394F0` / `0x38CD:0820`)**: Fired 64× paired with `0x3950B` (`mov bx,[bx]`, `ds:[0EE0]=0EE7`, 68×) during the confirmation modal — confirming `0x38CD:0820` (`frame_type=0x1C`) is the UI/poll entry, distinct from `0x38CD:0810` (`frame_type=0x1E`).
2. **AI Turn Pipeline (live trace order)**:
   - `VM 0x38CD:12E0` writes `DS:0x9212 = 0x0001`
   - → `VM 0x38CD:0A23` calls `ctx (0x226E0)`
   - → `VM 0x38CD:0A45` calls `gate (0x22F60)`
   - → `act5 (0x2348E)` → `dispatcher (0x2303C)` (`unit=0x0012, targets=0x8790, action=3`) → `check (0x227BA)` → `six-way jmp (0x23112)` (`cs:[299D]=29CD` = H3) → `exec3 (0x32C9C)` (`call 0x69F2`)
   - → `act0 (0x23196)` → `dispatcher (0x2303C)` (`action=0`) → `check (0x227BA)` → `six-way jmp (0x23112)` (`cs:[2997]=29A3` = H0) → `exec0 (0x320EA)` (`call 0x69F2`)
   - → `act1 (0x231EA)` / `act3 (0x23304)` → `dispatcher (0x2303C)` (`action=2`) → `six-way jmp (0x23112)` (`cs:[299B]=29C0` = H2) → `exec2 (0x32114)` (`call 0x656E`)
   - → `act4 (0x2337E)`, `act4_wrap (0x234FA)`, `act5_wrap (0x23598)` all observed live.
3. **Negative Observations**:
   - `BP#9 VM_IMPORT (0x39579)` (`lcall es:[bx+0xA]`) fired **0 times** during the AI turn; AI native calls go through `0x38CD:066F / 0A23 / 0A45` instead.
   - `VM_RET_3994A (0x38CD:0C7A)` fired **0 times** during the AI turn.

---

## 2. Breakpoint Hit Summary (Pass 1 + Pass 2 + Pass 3)

| Breakpoint | Canonical Address | Live Hits | Status |
|---|---|---|---|
| `BPMEM DS:0x9212` | `619F:9212` (`0x6AC02`) | 1 (at `38CD:12E3`) | **SOLVED (Grade A)** |
| `BP#2 DISPATCHER` | `2078:28BC` (`0x2303C`) | 9 | **Verified (Grade A)** |
| `BP#3 SIXWAY_JMP` | `2078:2992` (`0x23112`) | 7 (`action ∈ {0,2,3}`) | **Verified (Grade A)** |
| `BP#5 EXEC0/2/3` | `31CA:044A/0474/0FFC` | 2 / 1 / 4 | **Verified (Grade A)** |
| `BP#6B VM_VAR` | `38CD:0820` (`0x394F0`) | 64 (UI poll) | **Verified (Grade A)** |
| `BP#7 VM_HDR` | `38CD:083B` (`0x3950B`) | 68 (`ds:[0EE0]=0EE7`) | **Verified (Grade A)** |
| `BP#9 VM_IMPORT` | `38CD:08A9` (`0x39579`) | 0 | **Not used by AI turn** |
| `BP#10 CTX` | `2078:1F60` (`0x226E0`) | 5 (`ret 38CD:0A26`) | **LIVE (Grade A)** |
| `BP#11 GATE` | `2078:27E0` (`0x22F60`) | 4 (`ret 38CD:0A48`) | **LIVE (Grade A)** |
| `BP#12 CHECK` | `2078:203A` (`0x227BA`) | 16 | **Verified (Grade A)** |
| `ACT0/1/3/4/5` | `2078:2A16..2D0E` | 2 / 1 / 1 / 1 / 10 | **LIVE (Grade A)** |
| `ACT4_WRAP / ACT5_WRAP` | `2078:2D7A / 2E18` | 3 / 1 (`ret 38CD:0672`, `2078:3257`) | **LIVE (Grade A)** |
