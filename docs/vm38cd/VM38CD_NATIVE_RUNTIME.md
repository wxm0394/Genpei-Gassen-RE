# Native 38CD P-Code Virtual Machine (`feat/vm38cd-native-runtime`)

## 1. Overview

`include/vm38cd.h` and `src/vm38cd.c` implement a standalone C11 **Microsoft C 7.0 16-bit P-Code (`38CD`) Virtual Machine** that unpacks and executes original bytecode directly from `games/yphz/Main.exe` without DOSBox or an x86 emulator.

This branch establishes the native 38CD execution core alongside the existing SDL2/OPL2 C port (`yphz_engine`), allowing original `Main.exe` P-Code functions to run live inside the C11 process while intercepting native 8086 exports (`CS:IP`) via C host thunks.

---

## 2. Memory & Unpacker Architecture

`vm38cd_load_main_exe()` reproduces the exact `5440:0001` stub unpack sequence in a 1 MB flat real-mode address space (`uint8_t ram[0x100000]`):

| Constant | Value | Role |
|---|---|---|
| `VM38CD_BASE_SEG` | `0x1055` | MZ payload load segment (`0x10550`) |
| `VM38CD_VM_SEG` | `0x38CD` | 38CD P-Code runtime & cross-module `xmod` table (`0x38CD:1ECA`) |
| `VM38CD_DGROUP_SEG` | `0x619F` | `DS` / `SS` DGROUP segment (`0x619F0`, initial `SP = 0xFE00`) |
| RLE unpack blocks | `0x081F` | Descending literal + fill-run expansion from relocated stub |
| Segment relocations | `0x14EA` | Far segment fixups (`+BASE_SEG`) |

After unpacking, `vm38cd_discover_modules()` scans `0x10550..0x62000` for `9A 10 08 CD 38 <hdr_off:u16>` (`lcall 38CD:0810`) trampolines and `0xE8 <rel16>` function stubs, dynamically discovering:
- **27 P-Code modules**
- **2,118 P-Code functions** (sorted by linear entry address for `O(log N)` binary lookup via `vm38cd_find_func()`)

---

## 3. Execution Model & ISA Coverage

- **Stack Architecture**:
  - Real-mode `SS:BP` stack frames live inside `DGROUP` (`SS == DS == 0x619F`), so near pointers to stack locals (`LEA_L` / `LEA_L16`) are directly valid `DS`-relative offsets for `LDW_FLD`, `STW_FLD`, `LDW_IDX`, and `MEMCPY`.
  - Arguments follow MSC7 cdecl right-to-left stack order (`args[0]` at `[bp+6]`, `args[1]` at `[bp+8]`, …).
  - Separate 256-word expression operand stack (`ostk`) with 32-bit `lo`/`hi` word pairs, step-budget guard (`max_steps = 200,000`), and call-depth guard (`VM38CD_MAX_CALL_DEPTH = 64`).
- **Instruction Set**:
  - Primary 38CD opcodes `0x00..0xFF`: constants, local/argument/global/far/indexed/bitfield loads & stores, temp register ops, 16/32-bit arithmetic & bitwise ops, `CMP_U16`/`CMP_S32`, conditional/unconditional branches, intra-module `CALLF`, cross-module `CALLN`, local calls, and `RET`/`RET_W`/`RET_LOCAL`.
  - Extended `0xE6` prefix opcodes: 32-bit `PUSH_L`/`MUL_L`/`DIV_L`/`UDIV_L`/`UMOD_L`/`IMOD_L`/shifts/logic, `UDIV_W`/`UMOD_W`/`IMOD_W`/`SAR_W`/`XOR_W`/`NOT_W`, `CALLF_N`/`CALLN_N`, far field/indexed access, `ALLOCA`/`CHKSTK`, and `RET_L`.

---

## 4. Native 8086 Export Thunk Bridge

In `Main.exe`, a module export entry (`hdr_off + 8 + func_id * 4` or `kind == 0xFFFF` table) can point to either a discovered P-Code function or a native 8086 machine-code helper (e.g., `3B1A:597E`, `3B1A:5A38`, `43B3:*`).

`vm38cd_register_native(vm, cs, ip, handler, nargs, ret_kind, name, user_data)` intercepts `CALLF`/`CALLN` to any `CS:IP` and routes it directly to a C11 host function. Unregistered native targets halt cleanly with `VM38CD_ERR_UNHANDLED_NATIVE` and populate `vm->last_unhandled_cs` / `vm->last_unhandled_ip` for incremental thunking.

`vm38cd_register_default_natives()` registers verified `3B1A` math helpers (`3B1A:597E` `max_u16`, `3B1A:5A0E` `muldiv_u16`, `3B1A:5A38` `pct_u16`).

---

## 5. Verification (`--vm38cd-selftest`)

Run:
```bash
./bin/yphz_engine --vm38cd-selftest
```

Verified live executions straight from `games/yphz/Main.exe`:
1. **Unpack & Discovery**: `mods=27`, `funcs=2118`.
2. **`0x18A8E` (`18A6:002E`)**: Pure P-Code identity returning `0x1337`.
3. **`0x18E42` (`18A6:03E2`)**: Real P-Code loop scanning `DS:0xE000` / `DS:0xE040` `int16_t[]` arrays until `-1` (capped at `8`) -> `len5=5`, `len8=8`.
4. **`0x18AA8` (`18A6:0048`)**: Real `CALLN_S` -> C11 native thunk at `43B3:1C2A` -> `JZ_S` / `ADD_I +1` -> `r0=0`, `r1=1`.
5. **`0x26FEE` (`2078:686E`, `kassen_agitate_prob`)**: Full battle P-Code execution proving `< 100` troops early-out (`low=0`) and `>= 100` troops probability computation (`(max(80,60)>>2) + (72/6) + 15% = 36`, `hi=1`, `227` VM steps).

---

## 6. Roadmap for Full `Main.exe` Direct Execution

1. **DGROUP Scenario Mapping**: Map `Sndata*.gp` / `Scenario` state directly into `DS` (`0x619F`) globals (`0x9202`, `0x9212`, etc.).
2. **8086 Data Accessor Thunks (`43B3:*`, `3B1A:*`)**: Implement the remaining unit/officer/castle getter/setter and RNG thunks in C11.
3. **PC-98 HAL Thunks**: Bind `Main.exe` display, input, file I/O (`INT 21h` / `Mainevt` / `Message.gp`), and FM sound (`FMDRV`) native exports to the existing SDL2/OPL2 subsystems (`hal_video`, `input`, `fmdrv`).

---

## 7. Sndata Real-Mode RAM Mapping, `43B3:*` Data Thunks & PC-98 HAL (`src/vm38cd_hal.c`)

### 7.1 Exact `Main.exe` Real-Mode Table Segments

Disassembly of `3B1A:703A`, `43B3:16AA`, `43B3:1F4A`, and `43B3:31FC` verified the live real-mode memory map of `Sndata.gp` inside `Main.exe`:

| Table | Pointer Helper | Count × Stride | Real-Mode `SEG:0000` | Linear Range |
|---|---|---|---|---|
| **Officers** | `3B1A:703A` | `400 × 71 B (0x47)` | `0x556F:0000` | `0x556F0..0x5C5DF` |
| **Clans** | `43B3:16AA` | `16 × 20 B (0x14)` | `0x5C5E:0000` | `0x5C5E0..0x5C71F` |
| **Castles** | `43B3:1F4A` | `39 × 76 B (0x4C)` | `0x5C72:0000` | `0x5C720..0x5D2B3` |
| **Battle Units** | `43B3:31FC` | `81 × 22 B (0x16)` | `0x5F81:0000` | `0x5F810..0x5FF05` |
| **DGROUP** | `DS` | Date / AI / Event globals | `0x619F:0000` | `DS:0x3968` (month), `DS:0x396A` (year), `DS:0x934A` (events) |

- `vm38cd_map_sndata_file()` copies raw `games/yphz/Sndata.gp` scenario blocks (`0..3`) straight into `0x556F`/`0x5C5E`/`0x5C72` + `DGROUP`.
- `vm38cd_map_scenario()` / `vm38cd_sync_scenario_from_ram()` provide bidirectional synchronization with the C `Scenario` struct.

### 7.2 `43B3:*` & `3B1A:*` Data Read/Write Thunks (`vm38cd_register_data_thunks`)

Registers 42 verified native 8086 thunks operating directly on `Main.exe` real-mode RAM:
- **Officers (`0x556F`)**: `3B1A:703A/729A/72B0`, `43B3:07D8` (lead), `0886`, `09D0` (intel), `0B08` (elegance), `0BB6` (merit), `0D12` (tactics), `1092` (skill bits), `10D2` (faction).
- **Clans (`0x5C5E`)**: `43B3:16AA/170E/19D6/1C2A`.
- **Castles (`0x5C72`)**: `43B3:1F4A/20C6/20F0` (road adjacency), `2192/21A8/221E/2238/238A/23CC/2814/2B2C`, plus clamped setters `43B3:5362` (`gold` `0..rice`), `53E0` (`troops` `0..999`), `5410` (`training` `0..100`), `5440` (`morale` `0..999`).
- **Battle Units (`0x5F81`)**: `43B3:31FC/34EC/3572/35E4/35FA/3840/397E`.
- **Math / RNG / Events (`3B1A`)**: `596E` (`min_u16`), `597E` (`max_u16`), `5A0E` (`muldiv_u16`), `5A38` (`pct_u16`), `5A4A` (`wavg_u16`), `5AF8` (`sat_add`), `5B0C` (`sat_sub`), `5BC8` (`ai_ratio`), `5C02` (`roll_pct`), `5C1C` (`rand_tri`), `5CAC` (`check_event_flag`), `0072`, `007C`.

### 7.3 PC-98 HAL Thunk Bridge (`vm38cd_register_hal_thunks`)

- **Video (`hal_video`)**: `1055:0E06` (`hal_video_present`), `3B1A:71C2` (`hal_video_draw_text_sjis`), `3B1A:7F9A` (`hal_video_fill_rect`).
- **Input (`input`)**: `1055:0E28` (polls `InputState` or drains the headless `vm38cd_hal_push_key()` queue).
- **Audio (`fmdrv`)**: `3B1A:1690` (`fmdrv_play_se` live OPL2 SE mixer), `3B1A:16B0` (BGM track command).

### 7.4 Verification (`--vm38cd-hal-selftest`)

```bash
./bin/yphz_engine --vm38cd-hal-selftest
```
Verifies live `Sndata.gp` mapping (`1180/9`, Nasu no Yoichi #40 `skill_bits=0x10`, `lead=52`), `43B3` castle adjacency & clamped write-back synced to `Scenario`, live `0x26FEE` battle P-Code executing directly off mapped `Sndata.gp` RAM with zero mock callbacks, and `hal_video`/`input`/`fmdrv` OPL2 SE PCM output (`213/213` regression PASS).

---

## 8. Live Turn/Event & Battle Probe Runners (`--run-vm38cd-turn`, `--run-vm38cd-battle`)

`Vm38cd.probe_mode` records every unregistered native `CS:IP` call (`Vm38cdUnhandled` table with hit count and estimated `nargs`), balances the stack, returns `0`, and continues executing so an entire subsystem can be profiled in a single pass via `vm38cd_print_unhandled()`.

- **`./bin/yphz_engine --run-vm38cd-turn`**: Runs all **9 historical event checks** (`0x1CED8..0x1D832`) and **3 domestic commands** (`0x330FA` Yabusame, `0x33BF2` Shrine Pilgrimage, `0x35230` Waka Banquet) straight out of `Main.exe` (`12/12 OK`, `282` steps, `34` native thunk calls, printing the `13` remaining unhandled `CS:IP` targets sorted by frequency).
- **`./bin/yphz_engine --run-vm38cd-battle`**: Populates `Unit[0..1]` in `0x5F81:0000` and runs `kassen_agitate_prob` (`0x26FEE`), `kassen_field_recruit` (`0x27766`), and `kassen_supply_desertion` (`0x27A0A`) straight out of `Main.exe` (`3/3 OK`, `141` steps, `21` native thunk calls, printing the `14` remaining unhandled `CS:IP` targets).

## 9. Zero-Unhandled Native Resolution (`fn->lin + 4` P-Code Calls & Wave 2–7 Thunks)

- **Cross-Module P-Code Call Fix (`src/vm38cd.c`)**:
  - Module export tables in `Main.exe` point to `fn->lin + 4` (skipping the 4-byte x86 `E8 rel16 frame_idx` trampoline). `dispatch_call_target()` now checks both `vm38cd_find_func(vm, tlin)` and `vm38cd_find_func(vm, tlin - 4u)`, enabling 13 previously misclassified P-Code targets (`28FD:3CF6/3D90/3F08/5D60/5D8C`, `18A6:4438`, `31CA:3470`, `2078:548C/5FB0/6530/71D6/7238/726E`) to execute natively inside the 38CD VM.
  - Added 10 missing 38CD opcodes surfaced by nested execution: primary `0x4A` (`LD_THIS_W`), `0x4B` (`LD_THIS_L`), `0x4C` (`ST_THIS_W`), `0xA3` (`ST_THIS_L`), and extended `0xE6 0x0E` (`MEMMOVE_NEAR`), `0xE6 0x11` (`LEA_LCL_FAR_16`), `0xE6 0x78`..`0x7B` (`LD/ST_LCL_U8/L_16`).
- **Disassembled Native 8086 Thunks (`src/vm38cd_hal.c`, +42 thunks)**:
  - **Data / Combat / Clan / Officer (`43B3:*`, `3B1A:750A`, `544F:0290`)**: `43B3:0264`, `072A`, `07C6`, `0A6C`, `0F0C`, `12CA`, `1336`, `1874`, `18A4`, `18BA`, `1B90`, `1BEA`, `2746`, `31AC`, `3856`, `38EA`, `392E`, `3D68`, `3B1A:750A` (`off_next`), `544F:0290` (`_fmemmove`).
  - **PC-98 UI / Event / VSYNC HAL (`28FD:*`, `3B1A:*`, `1055:4312`, `18A6:2850`, `2078:4792`)**: `28FD:6122/6178/6560/6CFA/3752/37C4/5912`, `3B1A:001A/0EFC/12B2/131E/133A/17A8/18B2/19E8/1A1A/1C1E/1CCE/254A/2568/2766/2782/2876/291E/294E/43A4/4DA8/5586/598E`, `1055:4312`, `18A6:2850`, `2078:4792`.
- **Verified Live Results**:
  - `--run-vm38cd-turn`: `ran=12 ok=12 total_steps=781 native_calls=76 unhandled=0`
  - `--run-vm38cd-battle`: `ran=3 ok=3 total_steps=1844 native_calls=147 unhandled=0`

## 10. Strategic Main-Loop, Domestic, Disaster & AI Expansion (`--run-vm38cd-turn`, 20 Functions)

Expanded `--run-vm38cd-turn` from 12 to **20 live `Main.exe` P-Code entry points**, adding 8 original strategic/AI/domestic/disaster-loop functions:

1. `cmd_develop_kaikon` (`0x31E62`, `31CA:01C2`, `mod18_seg31CA.c`) — Domestic reclamation (`開墾`) command loop (`406` steps)
2. `strat_castle_tax_weight` (`0x1C292`, `18A6:3832`, `mod02_seg18A6.c`) — Strategic castle tax weight calculation (`ret=0x0014`)
3. `strat_monthly_clan_evt` (`0x1CC3E`, `18A6:41DE`, `mod03_seg18A6.c`) — Monthly clan event dispatcher (`36` steps)
4. `strat_imperial_court` (`0x21E34`, `2078:16B4`, `mod09_seg2078.c`) — Imperial court diplomacy check
5. `strat_map_castle_scan` (`0x120E4`, `1055:1B94`, `mod00_seg1055.c`) — Strategic map 39-castle ownership/status scan (`38` steps)
6. `strat_disaster_loop` (`0x1C098`, `18A6:3638`, `mod02_seg18A6.c`) — Full 39-castle seasonal disaster & command-banner loop (`940` steps)
7. `ai_officer_loyalty_eval` (`0x34DFE`, `31CA:315E`, `mod18_seg31CA.c`) — AI officer loyalty evaluation
8. `ai_defection_eval` (`0x35950`, `31CA:3CB0`, `mod18_seg31CA.c`) — AI persuasion / defection probability & clan check (`56` steps)

- **Wave 8 Disassembled Native Thunks (`src/vm38cd_hal.c`, +8 thunks)**:
  - `43B3:2C14` (`cas_flg48_tst`), `43B3:1EB6` (`clan_active` scanning `DS:0x1A30..0x1A4E`), `43B3:26D4` (`cas_w36`), `43B3:1B60` (`clan_w0c`), `43B3:2278` (`cas_act_lord` checking `Officer+0x27` status `1|2`), `43B3:0FF2` (`off_flg43_b2`), `43B3:257C` (`cas_w30`), and `1055:379E` (`ui_clr_banner` PC-98 UI HAL noop).
- **Verified Live Results**:
  - `--run-vm38cd-turn`: `ran=20 ok=20 total_steps=2298 native_calls=191 unhandled=0`
  - `--run-vm38cd-battle`: `ran=3 ok=3 total_steps=1844 native_calls=147 unhandled=0`

## 11. Interactive SDL2 Window Mode (`--vm38cd-sdl`, `--vm38cd-sdl-selftest`)

Wired the original `Main.exe` `3B1A:*` C++ UI framework and `3B1A:0EFC` event queue directly into the native PC-98 640×400 SDL2 video/input HAL:

- **Live `3B1A:*` / `28FD:*` UI -> `hal_video` (`src/vm38cd_hal.c`)**:
  - `3B1A:001A` (`crect_4arg`), `3B1A:133A`/`17A8`/`254A` (`crect_zero`), `3B1A:2568` (`crect2_copy`), `3B1A:2782` (`cbox_ctor`), and `3B1A:294E` (`cbox_attr`) persist real `CRect` bounds and color attributes in `DS`.
  - `3B1A:2766` (`cbox_draw`), `3B1A:291E` (`cbox_paint`), and `3B1A:1C1E` (`cwin_show`) read `CRect` from `DS` and draw PC-98 double-bevel bordered windows directly onto `hal_video` (`ui_box_draws++`).
  - `28FD:6122`, `28FD:6178`, and `3B1A:4DA8` (`koei_vsprintf`) capture Shift-JIS strings into `vm->last_ui_text` and render them live via `hal_video_draw_text_sjis()` (`ui_text_draws++`).
  - `28FD:3752`/`37C4` and `2078:4792` flush frames via `hal_video_present()`, while `3B1A:1CCE` and `1055:379E` clear the dialog banner.
  - `1055:1952` (`pc98_int86`) bridges Microsoft C `_int86` PC-98 BIOS calls (`INT 18h` / `INT 16h` / `INT 33h`), keeping `--run-vm38cd-battle` at `unhandled=0` (`2,024` steps).
- **Live `3B1A:0EFC` -> `input` (`src/vm38cd_hal.c`)**:
  - Polls `InputState` via `input_poll()`, translates SDL2 keyboard & mouse events into PC-98 key codes (`CR=0x0D`, `ESC=0x1B`, `UP=0x0B`, `DOWN=0x0A`, `LEFT=0x08`, `RIGHT=0x0C`, `'1'..'8'`), and populates `DS:0x08A8` (ready), `DS:0x08AA` (key), and `DS:0x08AC/0x08AE` (mouse `x, y`).
- **Interactive Runner (`./bin/yphz_engine --vm38cd-sdl`)**:
  - Opens a 640×400 (2×) SDL2 PC-98 window with real-time VM telemetry, a clickable/scrollable list of all 23 verified `Main.exe` P-Code entries (`UP/DOWN`, `ENTER`/Click, `R` Turn20, `B` Battle3, `ESC` Quit), and a live bottom PC-98 viewport rendering `3B1A:*` boxes and Shift-JIS text.
- **Headless Verification (`./bin/yphz_engine --vm38cd-sdl-selftest`)**:
  - Verified in sub-task 43 (`221/221` regression PASS): `ui_3b1a ok=1 fb_px=49856`, `input_0efc ok=1 cr=0x0D esc=0x1B up=0x0B xy=320,200`, `live_pcode ok=3/3 vid=25 inp=5 boxes=6 unhandled=0`.

## 12. Battle Main Loop, Unit Movement & Siege Tactical AI (`--run-vm38cd-battle`, 10 Functions)

Expanded `--run-vm38cd-battle` (and the interactive `--vm38cd-sdl` launcher) from 3 to **10 live `Main.exe` battle P-Code entry points** (30 total verified functions across Turn + Battle):

1. `kassen_unit_turn_loop` (`0x24CF6`, `2078:4576`, `mod07_seg2078.c`) — Full 81-unit battle turn maintenance & supply loop (`1,197` steps)
2. `kassen_unit_march_check` (`0x24B98`, `2078:4418`, `mod10_seg2078.c`) — Unit marching / tile-castle / attrition check
3. `kassen_ai_siege_supply` (`0x27E9C`, `2078:771C`, `mod07_seg2078.c`) — Battle tactical AI supply & forage decision (`418` steps)
4. `kassen_ai_morale_loss` (`0x27F6C`, `2078:77EC`, `mod09_seg2078.c`) — Battle tactical AI morale & casualty calculation (`988` steps)
5. `kassen_siege_assault_eval` (`0x29C32`, `28FD:0C62`, `mod15_seg28FD.c`) — Siege assault & castle garrison evaluation
6. `kassen_cmd_entice` (`0x27226`, `2078:6AA6`, `mod09_seg2078.c`) — Battle tactical command 「誘兵」 (`50` steps)
7. `kassen_cmd_scatter` (`0x270F2`, `2078:6972`, `mod10_seg2078.c`) — Battle tactical command 「散兵」 (`50` steps)

- **Wave 9 Disassembled Native Thunks (`src/vm38cd_hal.c`, +16 thunks)**:
  - **Unit / Battle State (`43B3:*`)**: `3D48` (`unit_active`), `370C` (`unit_gold`), `3746` (`unit_sub_gold`), `37A6` (`unit_food`), `37E0` (`unit_sub_food`), `388A` (`unit_sub_trp2`), `3ABA` (`unit_sub_b12`), `39B8` (`unit_comb_trp`), `3E10` (`unit_clan_ok`), `3680` (`unit_label`), `13BE` (`off_clan_w0`), `2C44` (`cas_flg48_b5`).
  - **Battle Map / Target / UI (`18A6:*`, `1055:3882`)**: `18A6:1C62` (`tile_is_cas`), `18A6:1CB0` (`tile_castle`), `18A6:2480` (`bat_target`), `1055:3882` (`ui_map_refresh`).
- **Verified Live Results**:
  - `--run-vm38cd-battle`: `ran=10 ok=10 total_steps=4753 native_calls=392 unhandled=0`
  - `--run-vm38cd-turn`: `ran=20 ok=20 total_steps=2298 native_calls=191 unhandled=0`
  - `--vm38cd-sdl-selftest`: `ALL PASS` (`221/221` regression PASS)

## 13. Top-Level 6-Phase `Main.exe` Campaign Main Loop (`--run-vm38cd-campaign`)

Implemented `Vm38cdCampaign` (`vm38cd_campaign_init()` + `vm38cd_campaign_step_month()` in `include/vm38cd.h` / `src/vm38cd_hal.c`), chaining all **30 verified `Main.exe` P-Code functions** into a persistent multi-month campaign driver:

- **6-Phase Monthly Cycle**:
  1. **Historical Event Checks** (`0x1CED8..0x1D832`) evaluated against live `DS:0x396A` (year) & `DS:0x3968` (month).
  2. **Strategic Map, Disaster & Court** (`0x120E4`, `0x1C098`, `0x1CC3E`, `0x21E34`, `0x1C292`).
  3. **Domestic Commands** (`0x31E62`, `0x330FA`, `0x33BF2`, `0x35230`).
  4. **Strategic AI Evaluation** (`0x34DFE`, `0x35950`).
  5. **Battle Main Loop, Movement & Siege Tactical AI** (`0x24CF6`, `0x24B98`, `0x27E9C`, `0x27F6C`, `0x29C32`, `0x26FEE`, `0x27766`, `0x27A0A`, `0x27226`, `0x270F2`).
  6. **Calendar Advance, RAM -> `Scenario` Sync & Census** (`DS:0x3968/0x396A` updated, `vm38cd_sync_scenario_from_ram()` synced, live 39-castle / 15-clan / 196,500-troop census).
- **Wave 10 Disassembled Native Thunks (`src/vm38cd_hal.c`, +5 thunks)**:
  - `3B1A:74EA` (`off_flg20_b3`), `3B1A:7E9A` (`off_w25`), `3B1A:7A1E` (`off_transfer`), `43B3:0B68` (`off_set_eleg`), `43B3:3A4C` (`unit_mor12`).
- **Interactive & CLI Entry Points**:
  - `./bin/yphz_engine --run-vm38cd-campaign 6`: `months=6/6 end_date=1181/3 pcode_ok=180/180 total_steps=43997 native_calls=3690 sc_sync=1 unhandled=0` (`224/224` regression PASS).
  - `./bin/yphz_engine --vm38cd-sdl`: Press `C` to step 1 full 6-phase campaign month live inside the 640×400 PC-98 SDL2 window.

## 14. Live `Mainmap.gp` Strategic Japan Map & 39-Castle Overlay in `--vm38cd-sdl`

Extended the interactive PC-98 640×400 SDL2 VM campaign window (`src/main.c`) so the original Japan strategic map and live `Main.exe` castle state render directly inside the VM viewport:

- **Original `Mainmap.gp` Stitching (`vm38cd_load_japan_map()`)**:
  - Decompresses and stitches all 20 `NPK016` blocks from `games/yphz/Mainmap.gp` (with `-16px` horizontal overlap at blocks `4, 8, 12, 16`) into a `1696×360` 4-bit indexed PC-98 framebuffer, clipped into the `640×236` map viewport (`y=32..268`).
- **Live 39-Castle `0x5C72` RAM Overlay (`vm38cd_draw_japan_map_overlay()`)**:
  - Reads each of the 39 castles directly from `Main.exe` real-mode RAM (`0x5C72`, stride `0x4C`, `faction_id` at `+0x28`, `troops` at `+0x3A`) combined with `ScenarioCastle` coordinates (`map_x`, `map_y`), `gold`, and `defense`, rendering faction-colored markers (`scenario_get_faction(fac)->flag_color`) and live highlight cursors.
- **Interactive Controls (`./bin/yphz_engine --vm38cd-sdl`)**:
  - Defaults to **Japan Map View** centered on Kinai/Kyoto (`scroll_x=520`); press `M` to toggle between Japan Map View and the 30-entry P-Code List View.
  - `LEFT`/`RIGHT` (`A`/`D`) pans horizontally across the `1696px` Japan map; `TAB` cycles through castles `0..38` and auto-scrolls the viewport; clicking any castle marker inspects live `FAC`, `TRP`, `GOLD`, and `DEF` in the bottom status bar.
  - `C` executes 1 full 6-phase `Main.exe` campaign month (`vm38cd_campaign_step_month()`) and refreshes the map overlay in place; `R` runs Turn20; `B` runs Battle10; `ESC` exits.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `japan_map ok=1 size=1696x360 castles=39 drawn=14 map_px=145522`, `ALL PASS` (`225/225` regression PASS).

## 15. Interactive Castle Domestic / March Command Menu Overlay in `--vm38cd-sdl`

Docked a live PC-98 Castle Command Panel (`x=432, y=36, w=202, h=228`) directly inside the `--vm38cd-sdl` Japan Map View (`src/main.c`), wired to live `Main.exe` 38CD P-Code execution on the currently selected castle `sel_castle` (`0..38`):

- **Live Castle Panel & March Link (`vm38cd_draw_castle_cmd_menu()`, `vm38cd_draw_march_link()`)**:
  - Displays selected castle `#ID`, Shift-JIS castle name, and live `FAC`/`TRP`/`GLD`/`DEF` read directly from `0x5C72` real-mode RAM.
  - Draws a dashed march-route indicator on the Japan map from `sel_castle` to its primary adjacent target castle (`vm38cd_pick_march_target()`, preferring an enemy-faction neighbor in `conns[]`).
- **6 Live `Main.exe` P-Code Castle Commands (`vm38cd_exec_castle_cmd()`)**:
  1. `1:Kaikon [DOM]` — `cmd_develop_kaikon` (`0x31E62`, args `{ cid, lord }`)
  2. `2:Yabusame [DOM]` — `cmd_yabusame_train` (`0x330FA`, args `{ lord }`)
  3. `3:Shrine [DOM]` — `cmd_shrine_pilgrimage` (`0x33BF2`, args `{ lord }`)
  4. `4:Waka [DOM]` — `cmd_waka_banquet` (`0x35230`, args `{ lord }`)
  5. `5:TaxEval [DOM]` — `strat_castle_tax_weight` (`0x1C292`, args `{ cid }`)
  6. `6:March->C#XX [WAR]` — populates attacker/defender regiments via `vm38cd_set_unit()` and runs `kassen_unit_march_check` (`0x24B98`) + `kassen_siege_assault_eval` (`0x29C32`, args `{ cid, tgt }`)
  - Every command syncs `Main.exe` RAM back to `Scenario` via `vm38cd_sync_scenario_from_ram()` and refreshes the side panel and status bar immediately.
- **Native Thunk Addition (`src/vm38cd_hal.c`)**:
  - Registered `43B3:2774` (`cas_w38`, castle `+0x38` word getter per `MAIN_EXE_ARCHITECTURE.md` §3.2) so live castle commands execute with `unhandled=0`.
- **Interactive Controls & Regression**:
  - In Map View: `UP`/`DOWN` (`W`/`S`) highlights commands `1..6`, `ENTER`/`SPACE` runs the highlighted command, `1`–`6` or left-clicking a menu row executes that command directly, clicking the map (`x<432`) or `TAB` switches castles.
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `castle_cmd ok=6/6 cid=0 tgt=1 steps=984 unhandled=0`, `ALL PASS` (`226/226` regression PASS).

## 16. March Target Cycling & Live Battle Map / Siege Resolution Modal in `--vm38cd-sdl`

Completed the end-to-end strategic-to-tactical loop inside `--vm38cd-sdl` (`src/main.c`):

- **Adjacent Enemy Target Cycling (`vm38cd_collect_march_targets()`)**:
  - Collects all adjacent enemy-faction castles from `sc->castles[cid].conns[]` (reading live factions from `0x5C72` RAM, falling back to adjacent castles when surrounded by allies).
  - In Map View, press `T` (or `[` / `]`) to cycle through all candidate march targets (`6:March->C#XX i/N`). Non-selected candidate routes render as faint cyan dashed links; the active target link renders in bright red/yellow.
- **Live Battle Map & Siege Resolution Modal (`vm38cd_draw_battle_modal()`, `vm38cd_battle_step_vm()`)**:
  - Executing `6:March` immediately opens a PC-98 double-bordered Battle Modal (`x=14, y=36, 612×228`) displaying the authentic `Hchikei.gp` `20×16` battle terrain sector (`120×96` px) with live attacker/defender tactical squads (`KassenGridState`), siege stage (`OUTER` / `GATE` / `KEEP`), troop/defense bars, and live combat logs.
  - Each tactical command (`1:Charge`, `2:Volley`, `3:Duel`, `4:Retreat`, `5`/`A`: `AutoSiege`) drives both `KassenState` siege progression and live `Main.exe` 38CD battle P-Code (`0x24CF6`, `0x27F6C`, `0x26FEE`, `0x27E9C`, `0x27226`, `0x270F2`) with `unhandled=0`.
  - Upon battle completion (`VICTORY: CASTLE CAPTURED!` / `DEFEAT` / `RETREATED`), calls `kassen_apply_result()` + `vm38cd_map_scenario()` to sync updated castle ownership, troops, and defense directly back into `Main.exe` `0x5C72` RAM and refreshes the campaign header census and Japan map overlay.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `battle_modal ok=1 tgts=1 turns=3 finished=1 res=WIN steps=6148 unhandled=0`, `ALL PASS` (`227/227` regression PASS).

## 17. Live Officer Personnel Panel (`O`) & 72,076B Native Save/Load (`F5`/`F9`) in `--vm38cd-sdl`

Extended `--vm38cd-sdl` (`src/main.c`) with live officer management and full 72,076-byte native save/load interoperability:

- **Officer Personnel / Reward & Deployment Panel (`O` key — `vm38cd_draw_officer_modal()`, `vm38cd_exec_officer_action()`)**:
  - Lists all active officers stationed at `sel_castle` directly from `Main.exe` `0x556F` real-mode RAM (`castle_id` at `+64`, `loyalty` at `+56`, personal `troops` at `+66`).
  - Supports 3 live actions (`1`–`3`, `ENTER`, or mouse click):
    1. `1:Reward (+LOY)` — executes `ai_officer_loyalty_eval` (`0x34DFE`) + `cmd_waka_banquet` (`0x35230`), raises loyalty (`+10`, capped 100) in `0x556F` RAM, deducts `50` gold from `0x5C72`, and syncs `Scenario`.
    2. `2:Draft (+TRP)` — executes `cmd_yabusame_train` (`0x330FA`), drafts up to `100` troops from castle garrison (`0x5C72`) into the officer's personal regiment (`0x556F`), and syncs `Scenario`.
    3. `3:Move->C#XX` — executes `strat_castle_tax_weight` (`0x1C292`) on destination `cur_tgt`, updates `0x556F` `+64` (`castle_id`), and syncs `Scenario`.
- **72,076-Byte Native Save/Load Bridge (`F5` / `F9` — `vm38cd_quicksave()`, `vm38cd_quickload()`)**:
  - `F5` syncs `Main.exe` `0x5C72`/`0x556F` RAM into `Scenario` + calendar (`DS:0x396A`/`DS:0x3968`) and writes a standard **72,076-byte** `YPHZSNAP` v3 file (`vm38cd_quicksave.sav`) via `save_game()`, directly interoperable with the main C11 engine's save/load pipeline.
  - `F9` loads `vm38cd_quicksave.sav` via `load_game()`, pushes all 39 castles and 401 officers back into `Main.exe` real-mode RAM (`vm38cd_map_scenario()`), restores `DS:0x396A`/`DS:0x3968`, and refreshes the campaign census and Japan map overlay.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `officer_panel ok=3/3 cid=0 noff=5 steps=553 unhandled=0`, `vm_saveload ok=1 bytes=72076 hash=0xB1C5F5FC match=1`, `ALL PASS` (`229/229` regression PASS).

## 18. Authentic `Kaodata.gp` Portraits, 4-Scenario Live Switch (`F1`/`F2`) & Dynamic PC-98 OPL2 BGM (`F12`)

Completed audiovisual and campaign-selection polish inside `--vm38cd-sdl` (`src/main.c`):

- **Authentic `Kaodata.gp` Officer Portraits (`128×160` -> `64×80`)**:
  - Reads the 90-portrait offset table from `Main.exe` (`0x4D3BB`) and decodes live portraits via `decode_officer_portrait()` whenever the user browses officers in the `O` Personnel Modal, displaying the portrait alongside `WAR`/`INT`/`POL`/`CHA`/`AGE`.
- **Live 4-Scenario Switching (`F1` / `F2` — `vm38cd_switch_scenario()`)**:
  - Switches seamlessly across all 4 historical scenarios (`S1 1180/9`, `S2 1183/6`, `S3 1184/9`, `S4 1185/9`), reloading `Sndata.gp` into `Scenario`, remapping `Main.exe` `0x5C72`/`0x556F` RAM, and refreshing the 39-castle Japan map overlay and clan/troop header.
- **Dynamic PC-98 OPL2 BGM Routing (`FmdrvBank` 26 tracks + `F12` mute)**:
  - Automatically switches YM3812 OPL2 BGM between seasonal strategic map themes (`fmdrv_map_scene_for_month()`), council music (`FMDRV_SCENE_COUNCIL` in Officer Modal), and battle music (`FMDRV_SCENE_BATTLE` in Battle Modal), with `F12` mute toggle.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `kao_portrait ok=1 oid=188 size=128x160 px=9927`, `sc_bgm_switch ok=1 scenarios=4/4 bgm_tracks=26 scenes=3/3`, `ALL PASS` (`231/231` regression PASS).

## 19. Formation Counter Triangle (`GYORIN`/`KAKUYOKU`/`HOEN`) & Live `Fire`/`Agitate` Tactics in `--vm38cd-sdl`

Upgraded the `--vm38cd-sdl` Battle Modal (`src/main.c`) with PC-98 *Genpei Gassen* tactical combat depth:

- **Formation Counter Triangle (`F` key — `vm38cd_formation_counter()`, `vm38cd_defender_formation()`)**:
  - `GYORIN` (魚鱗) counters `HOEN` (方円) → `HOEN` counters `KAKUYOKU` (鶴翼) → `KAKUYOKU` counters `GYORIN` (`ADV +25%` defender casualties / `-10%` attacker casualties; `DIS -16%`).
  - Defender formation adapts dynamically across siege stages (`OUTER`: `HOEN`, `GATE`: `KAKUYOKU`, `KEEP`: `GYORIN`); press `F` in Battle Modal to switch attacker formation live and see the `[ADV+25%]`/`[DIS-16%]`/`[EVEN]` matchup indicator.
  - Inherent traits applied on top of counter bonuses: `GYORIN` `+15%` charge & extra wall breach, `KAKUYOKU` `+15%` flank volley, `HOEN` `-20%` attacker casualties.
- **7-Command Battle Menu with Live `Fire` (`4`) & `Agitate` (`5`) Skills**:
  - `4:Fire [SKL]` — invokes live `Main.exe` `0x27E9C` + `0x270F2` + `kassen_grid_use_skill(KASSEN_SKILL_FIRE)` with `Hchikei.gp` terrain scaling (Forest `1.5×` burn, Water `0.5×` damped), damaging both garrison troops and castle walls (`morale -10`).
  - `5:Agitate [SKL]` — invokes live `Main.exe` `0x26FEE` (`2078:686E` agitate probability) + `kassen_grid_use_skill(KASSEN_SKILL_AGITATE)`, inflicting morale collapse and desertion directly on the garrison while boosting attacker morale `+8`.
  - `7:AutoSiege` (`A`) weaves `Fire` → `Agitate` → `Charge`/`Volley` rounds until siege resolution.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `battle_tactics ok=1 form_adv=1 fire_dmg=28 agit_drop=23 skills=2 unhandled=0`, `ALL PASS` (`232/232` regression PASS).

## 20. Direct `Main.exe` 38CD P-Code Casualty & Morale Takeover in `--vm38cd-sdl`

Connected `Main.exe`'s real-mode battle RAM (`0x5F81` units + `0x556F` officer regiment troops) directly into `--vm38cd-sdl`'s Battle Modal settlement (`src/main.c`):

- **Pre/Post RAM Delta Measurement (`vm38cd_seed_battle_unit()`, `vm38cd_measure_unit_delta()`)**:
  - Before each battle turn, seeds Unit 0 (attacker) and Unit 1 (defender) into `0x5F81` (`+0x0E` troops, `+0x10`/`+0x12` morale) and `0x556F` (`+0x2B` regiment troops).
  - Executes live `Main.exe` 38CD battle P-Code (`0x24CF6`, `0x27F6C`, `0x26FEE`, `0x27E9C`, `0x27A0A`, `0x27226`, `0x270F2`), then measures the exact casualty & morale deltas written by `43B3:3856` (`unit_set_trp`), `43B3:388A` (`unit_sub_trp2`), `43B3:392E` (`unit_sub_trp`), and `43B3:3ABA` (`unit_sub_b12`).
- **Direct Settlement Takeover**:
  - Whenever `Main.exe` P-Code mutates unit troops or morale (`vm_def_loss > 0`, `vm_att_loss > 0`, or `vm_mor_drop > 0`), those live VM figures directly replace the C11 base casualty/morale exchange before applying Formation Counter (`GYORIN`/`KAKUYOKU`/`HOEN`) modifiers, tagged `[VM]` in the combat log.
- **Verified Selftest & Regression**:
  - `./bin/yphz_engine --vm38cd-sdl-selftest`: `battle_vm_takeover ok=1 takeovers=1 vm_loss=439 vm_mor=200 unhandled=0`, `ALL PASS` (`233/233` regression PASS).

## 21. Top-Level Battle Main Loop Expansion (`20/20` OK), `0xE6 ext=0x18`, & Wave 11 Thunks

Expanded live `Main.exe` battle P-Code execution from 10 to **20** top-level `2078:*` battle command, tactical, and AI entries, and wired them directly into `--vm38cd-sdl`'s Battle Modal:

- **10 Newly Taken-Over `2078:*` Top-Level Battle P-Code Entries (`src/main.c`)**:
  - `0x26CEA` (`2078:656A` `kassen_cmd_assault_ex`), `0x26E84` (`2078:6704` `kassen_cmd_morale_clash`), `0x26F7C` (`2078:67FC` `kassen_cmd_raid_clash`), `0x2708A` (`2078:690A` `kassen_cmd_tactic_exec`), `0x271A2` (`2078:6A22` `kassen_cmd_flank_exec`), `0x27870` (`2078:70F0` `kassen_cmd_select_main` `"令  選  択"`), `0x27B00` (`2078:7380` `kassen_cmd_select_sub`), `0x27BD6` (`2078:7456` `kassen_ai_retreat_eval`), `0x27D28` (`2078:75A8` `kassen_ai_siege_attrit`), and `0x27E00` (`2078:7680` `kassen_ai_morale_rout`).
- **38CD Extended Opcode `0xE6 ext=0x18` (`38CD:1612` `LDL_NEAR_IDX` in `src/vm38cd.c`)**:
  - Disassembled directly from unpacked `Main.exe` (`pop cx; pop di; shl cx,1; add di,cx; push ss:[di+2]; push ss:[di]`): loads a 32-bit far pointer / dword from `DS:(base + idx * 2)` used by indirect command dispatch tables in `kassen_ai_morale_rout` (`0x25B85`).
- **Wave 11 Native 8086 Thunks (`src/vm38cd_hal.c`)**:
  - `43B3:1B26` (`clan_sub_dip`, 3 args), `43B3:3A8A` (`unit_add_mor12`, 2 args, clamped `0..100` on `0x5F81 +0x12`), `43B3:38B8` (`unit_add_trp2`, 2 args, clamped `0..20000` on `0x5F81 +0x0E`), `43B3:3994` (`unit_set_b10`, 2 args, clamped `0..100` on `0x5F81 +0x10`), and `43B3:3C60` (`unit_list_offs`, 2 args, walks `0x5F81 +0x08` -> `0x556F +0x23` linked list into `DS:out` terminated by `0xFFFF`).
- **Verified Live Runs & Regression**:
  - `./bin/yphz_engine --run-vm38cd-battle`: `summary ran=20 ok=20 total_steps=8754 native_calls=731 unhandled=0`.
  - Wired `0x26CEA`/`0x27D28` (Charge), `0x2708A`/`0x271A2` (Volley), `0x26E84`/`0x27E00` (Agitate), and `0x27BD6`/`0x27E00` (Retreat) into `vm38cd_exec_battle_action()` in `--vm38cd-sdl`.

## 22. Outermost Battle Orchestrator Takeover (`30/30` OK), Pascal `retf N` Fix, & Waves 12–13 Thunks

Pushed live `Main.exe` 38CD P-Code coverage to the outermost `2078:*` battle command, march, stratagem, field AI, phase-loop, and victory/defeat orchestrators (`--run-vm38cd-battle`: **30/30 OK**, **50/50** combined with `--run-vm38cd-turn`):

- **10 Outermost `2078:*` Battle Orchestrators Added (`src/main.c`)**:
  - `0x20E50` (`kassen_outer_attack_exec`), `0x2113E` (`kassen_outer_march_exec` `"行軍しますか"`), `0x211EC` (`kassen_outer_strat_menu` `"計    略"`), `0x21360` (`kassen_outer_field_ai`), `0x214E8` (`kassen_outer_phase_loop`), `0x215B0` (`kassen_outer_unit_cmd` `"団に命令しますか?"`), `0x2165A` (`kassen_outer_strike_loop`), `0x219C4` (`kassen_outer_end_check` `"C:LOSEPAL.PLD"`), `0x2208A` (`kassen_outer_army_turn` `"の軍団に命令しますか?"`), and `0x2759A` (`kassen_outer_cmd_master` `"令  選  択"`, also wired live into `--vm38cd-sdl` `vm38cd_exec_battle_action()`).
- **Pascal `retf N` Callee-Cleanup Fix (`src/vm38cd.c`)**:
  - Updated `dispatch_call_target()` (`(explicit_nargs > 0) ? explicit_nargs : hook->nargs`) so Pascal-convention `retf 0x10` / `retf 0x0C` native thunks (`3B1A:56EE`, `3B1A:57E4`) properly pop all callee-cleaned arguments from `ostk`.
- **Waves 12–13 Native 8086 Thunks (13 thunks in `src/vm38cd_hal.c`)**:
  - PC-98 VRAM & UI: `1055:0099` (`vram_3to4` 3-to-4 plane unpack), `1055:0107` (`vram_blit`), `3B1A:56EE` (`ui_sprite_box`, 8 args `retf 0x10`), `3B1A:57E4` (`ui_rect_box`, 6 args `retf 0x0C`), `3B1A:5EB0` (`pal_fade_to`), `3B1A:5ED0` (`pal_fade_blk`), `28FD:36D0` (`ui_delay`), `2078:05D6` (`ui_wait_tick`).
  - DOS & Audio: `1055:0983` (`dos_read_far`, `INT 21h AH=3Fh`), `1055:09C7` (`dos_lseek`, `INT 21h AH=42h`), `1055:095E` (`dos_close`, `INT 21h AH=3Eh`), `28FD:36B8` (`dos_flush_kbd`, `INT 21h AH=0Ch`), `31CA:598F` (`fmdrv_cmd08`).
- **Verified Live Runs & Regression**:
  - `./bin/yphz_engine --run-vm38cd-battle`: `summary ran=30 ok=30 total_steps=12073 native_calls=838 unhandled=0`.

## 23. Mod 11 / Mod 12 (`28FD:*`) Court Rank, March Confirm & Historical Event Takeover (`30/30` Turn OK, `60/60` Total)

Expanded `--run-vm38cd-turn` from 20 to **30** live `Main.exe` P-Code entries by taking over 10 outermost `mod11`/`mod12` (`28FD:*`) court-rank, strategic march confirmation, merit/treasure, and historical event orchestrators (**60/60** live P-Code entries across `--run-vm38cd-turn` 30 + `--run-vm38cd-battle` 30, all with `unhandled=0`):

- **10 Newly Taken-Over `mod11`/`mod12` (`28FD:*`) Top-Level Entries (`src/main.c`)**:
  - `0x2C464` (`m12_march_confirm`, `"軍しますか"`), `0x2ADFE` (`m11_court_rank_grant`, `"与えられる官位がありません"` / `"棟梁"`), `0x2A4A4` (`m12_yoshitsune_evt`, `"1185年 10月 義経、兄頼朝と敵対す"`), `0x29F1E` (`m11_saikai_rebuild_evt`, `"1184年 10月 平氏、西海で再建を図る"`), `0x2B202` (`m11_merit_award_menu`, `"論功行賞"`), `0x2D2D2` (`m11_strategic_info`, `"s情報"`), `0x2D6EA` (`m11_supply_expense`, `"消費量 %u"`), `0x2B626` (`m11_clan_strat_eval`), `0x2D4E2` (`m11_status_format`), and `0x2ED58` (`m12_treasure_select`, `"宝物を選んでください"`).
- **Authentic Per-Castle Officer Linked-List Rebuild & `43B3:2238` Fix (`src/vm38cd_hal.c`)**:
  - Fixed `43B3:2238` (`0x45D68`, `mov ax, es:[bx+0x20]`) from `castle+0x28` to `castle+0x20` (`cas_head`, head officer ID in castle).
  - Rebuilt authentic `0xFFFF`-terminated per-castle officer linked lists (`officer+0x23` next pointer) inside `vm38cd_map_sndata_file()` right after loading `Sndata.gp`, eliminating the on-disk `0 <-> 8` cycle that previously caused `28FD:14A2` (`0x2A46E`) to hit `STEP_LIMIT`, and allowing `--run-vm38cd-battle` to walk deeper (`12073 -> 18315` steps).
- **Wave 14 Native 8086 & Leaf-Predicate Thunks (36 thunks in `src/vm38cd_hal.c`)**:
  - CWindow / CRect / UI: `3B1A:1990` (`crect_set4`), `3B1A:1B20` (`cwin_attach`), `3B1A:27FA` (`cwin_set_b10`), `3B1A:2A3C` (`cwin_set_w02`), `3B1A:306E` (`cwin_set_xy`), `3B1A:3726` (`cwin_set_b11`), `3B1A:3B5C` (`cwin_ptr6`), `3B1A:44BC` (`cwin_draw_txt`), `3B1A:4F70` (`ui_fmt_draw`), `4C33:7DCA` (`ui_port_dlg`), `28FD:5D8C` (`ui_yesno_dlg`), `28FD:16F4` (`rank_match`), `28FD:184A` (`rank_merit_ok`).
  - DOS / String / Memory: `1055:0EB4` (`dos_strcpy`), `1055:0EE6` (`dos_strlen`), `1055:13C4` (`atexit_push`), `544F:04AC` (`dos_fmemset`).
  - Officer / Castle / Clan / Unit / Tile: `18A6:275A` (`tile_b0d`), `3B1A:7452` (`off_f20_b5`), `3B1A:7AB2` (`off_move_cas`), `3B1A:7D16` (`off_set_pos`), `3B1A:7FD6` (`off_lord_or2`), `43B3:016E` (`off_relocate`), `43B3:0B92` (`off_add_b36`), `43B3:0C64` (`off_stat38`), `43B3:0CEE` (`off_add_b38`), `43B3:0D9C` (`off_add_b37`), `43B3:0EB6` (`off_w45`), `43B3:0FB2` (`off_set_f43b0`), `43B3:1022` (`off_clr_f43hi`), `43B3:1148` (`off_has_w3a`), `43B3:15C8` (`list_sort_key`), `43B3:1CA2` (`clan_f12_b0`), `43B3:2074` (`cas_name_buf`), `43B3:2FC6` (`cas_w07`), `43B3:3C32` (`unit_off_cnt`).
- **Verified Live Runs & Regression**:
  - `./bin/yphz_engine --run-vm38cd-turn`: `summary ran=30 ok=30 total_steps=11458 native_calls=853 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-battle`: `summary ran=30 ok=30 total_steps=18315 native_calls=1228 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-campaign 6`: `summary months=6/6 end_date=1181/3 pcode_ok=180/180 total_steps=42677 native_calls=3664 sc_sync=1 unhandled=0`.
  - Full regression: `233/233` PASS (`0 failed`, zero compiler warnings).

## 24. Outermost Mod 00 / Mod 01 (`1055:*`) World-Map, Command-Menu & Power-Map Takeover (`40/40` Turn OK, `70/70` Total)

Pushed live `Main.exe` 38CD P-Code coverage all the way to the outermost `mod00`/`mod01` (`1055:*`) world-map command selection, army turn dispatch, power map, stronghold/officer inspection, and strategic march confirmation orchestrators (**40/40** in `--run-vm38cd-turn`, **70/70** combined with `--run-vm38cd-battle`, all `unhandled=0`):

- **10 Newly Taken-Over Outermost `mod00`/`mod01` (`1055:*`) Entries (`src/main.c`)**:
  - `0x1214A` (`m0_cmd_select_main`, `"命  令  選  択"`), `0x1261C` (`m0_army_cmd_prompt`, `"どの軍団に命令しますか?"`), `0x12780` (`m0_strat_info_exp`, `"%s情報"` / `"月消費量 %u"`), `0x12BAC` (`m0_world_march_conf`, `"行軍しますか"`), `0x12C36` (`m1_world_map_master`, 214-insn `mod01` world-map orchestrator), `0x15F1A` (`m0_faction_overview`, `"－勢力なし－"` / `"勢力"`), `0x160F8` (`m0_army_turn_dispatch`, `"団に命令しますか?"`), `0x16286` (`m0_power_map_view`, `" 勢  力  地  図"`), `0x17B8A` (`m1_castle_select_ui`, `"拠点を選択してください"`), and `0x1774E` (`m0_officer_inspect`, `"どの武将を見ますか"`).
- **38CD VM ISA Fixes (`src/vm38cd.c`)**:
  - `0xCB` (`38CD:06B8` `CALL_VIRTUAL`): replaced legacy `MEMCPY` stub with authentic C++ vtable dispatch (`lo=flags`, `hi=slot`, optional `arg_bytes` when `lo & 1`, pops near `this` pointer).
  - `0xE6 ext=0x4E` / `0x52` (`38CD:064B` / `38CD:0648` `INDIRECT_FAR_CALL_VOID` / `INDIRECT_FAR_CALL_W16`): reads 1-byte `arg_bytes`, pops `(f_seg, f_off)` in 38CD stack order, and dispatches through `dispatch_call_target()`.
  - `0xE6 ext=0x3D` (`CALLN_N`): fixed explicit `arg_bytes` byte-to-word conversion (`arg_bytes >> 1`), fixing varargs `3B1A:4F70` (`"%s情報"`, `"月消費量 %u"`) calls.
- **Wave 15 Native 8086 Thunks (10 thunks in `src/vm38cd_hal.c`)**:
  - `3B1A:12DE` (`cpoint_add`), `3B1A:12FE` (`cpoint_sub`), `3B1A:1566` (`crect_show`), `3B1A:167C` (`cwin_set_vis`), `3B1A:308C` (`cwin_set_pos4`), `3B1A:30DC` (`cwin_ctr_rect`), `3B1A:3624` (`cwin_draw_box7`, 7 args `retf 14`), `3B1A:4A08` (`cwin_draw_hdr6`, 6 args `retf 12`), `18A6:1854` (`tile_clr_mark`), and `43B3:225A` (`cas_head_fac`).
- **Verified Live Runs & Regression**:
  - `./bin/yphz_engine --run-vm38cd-turn`: `summary ran=40 ok=40 total_steps=20933 native_calls=975 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-battle`: `summary ran=30 ok=30 total_steps=13188 native_calls=892 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-campaign 6`: `summary months=6/6 end_date=1181/3 pcode_ok=180/180 total_steps=44976 native_calls=3684 sc_sync=1 unhandled=0`.
  - Full regression: `233/233` PASS (`0 failed`, zero compiler warnings).

## 25. Outermost Mod 02 / Mod 04 / Mod 05 (`18A6:*`) Title Menu, Scenario Init & `C:SAVEDATA.GP` Save/Load UI Takeover (`50/50` Turn OK, `80/80` Total)

Expanded live `Main.exe` 38CD P-Code coverage to **50/50** in `--run-vm38cd-turn` (**80/80** combined with `--run-vm38cd-battle`, all `unhandled=0`), taking over 10 outermost `mod02`/`mod04`/`mod05` (`18A6:*`) title-menu, leader/user-assignment, scenario loader, palette loader, faction info list, and `C:SAVEDATA.GP` save/load UI orchestrators:

- **10 Newly Taken-Over Outermost `mod02`/`mod04`/`mod05` (`18A6:*`) Entries (`src/main.c`)**:
  - `0x1E070` (`m5_game_start_menu`, `"それではゲームを始めます"`), `0x1DB2E` (`m2_leader_select_ui`, `"棟梁を選択してください（最大２人）"`), `0x1EC8C` (`m2_user_assign_menu`, `"誰をユーザにしますか?"`), `0x1DE04` (`m4_sndata_load_init`, `"C:SNDATA.GP"`), `0x1E4FE` (`m5_savedata_slot_ui`, `"S%u %4u年%2u月 %s %s"` / `"セーブしますか"`), `0x1E5B6` (`m4_savedata_check`, `"C:SAVEDATA.GP"`), `0x1E6AE` (`m4_savedata_load_ui`, `"C:SAVEDATA.GP"` / `"セーブデータがありません"`), `0x1E45C` (`m2_save_complete_msg`, `"セーブが終了しました"`), `0x1B884` (`m5_mainpal_load`, `"C:MAINPAL.PLD"`), and `0x18CDC` (`m2_clan_info_list`, `" 勢力情報一覧 "`).
- **38CD VM ISA & DOS/CFile Read-Only Slot Bridge (`src/vm38cd.c`, `src/vm38cd_hal.c`)**:
  - `0xE6 ext=0x80` (`38CD:1102` `ADD_L_I16`): adds 16-bit signed immediate to `[bp + loc*2]` and saves previous value to `vm->tmp`.
  - `544F:091C` (`cfile_read_at`, 6 args) & `1055:09C7` (`dos_lseek`, `VM38CD_RET_L32`) & `1055:0983` (`dos_read_far`): reads authentic 18-byte `SAVEDATA.GP` slot headers read-only from `games/yphz/Savedata.gp` (slots 0..2 occupied: 1180/10 平清盛, 1183/01 源頼朝, 1184/10 藤原秀衡; slots 3..9 empty) without modifying any original PC-98 asset.
  - `3B1A:0EFC` (`ui_event_poll`): distinguishes headless probe mode (`DS:0x08AA = 0`, selecting first menu/save slot) from explicit `InputState`/key-queue input (preserving exact PC-98 keycodes `0x0D`/`0x1B`/`0x0B` for `--vm38cd-sdl`).
  - Note: Disassembled `0xDE` (`38CD:0DE2`) and confirmed it is a compact range-table `SWITCH_W` opcode (`[switch_val, break_pc]`); kept probe-mode early-exit semantics on `0xDE` so headless `while(1) { switch(menu) }` loops terminate deterministically while preserving `233/233` regression.
- **Wave 16 Native 8086 Thunks (27 thunks in `src/vm38cd_hal.c`)**:
  - Save/Load & DOS: `28FD:38FE` (`save_slot_sz`, returns `0xA98B`), `1055:1A68` (`dos_disk_chk`), `1055:0E74` (`dos_strcat`), `28FD:3672` (`dos_disk_rst`), `544F:091C` (`cfile_read_at`), and 7 far-segment table loaders (`18A6:26F0`, `3B1A:70C0`, `43B3:16D8`, `43B3:1F90`, `43B3:1FDC`, `43B3:3240`, `43B3:420A`).
  - Far-Table Copy & Officer Copy: `3B1A:70D6` (`off_copy_rng`), `18A6:2706` (`tbl_5e51_cpy`, 19B), `43B3:16EE` (`clan_5c5e_cpy`, 20B), `43B3:1FA6` (`cas_5c72_cpy`, 76B), `43B3:1FF2` (`tbl_5d2c_cpy`, 9B), `43B3:4220` (`tbl_5d31_cpy`, 18B), `43B3:18EC` (`any_plyr_alive`).
  - UI & Keyboard: `28FD:36AC` (`ui_kbd_hit`), `28FD:3688` (`ui_kbd_get`), `28FD:3748` (`ui_wait_rel`), `3B1A:2A4C` (`cwin_w02_pt`), `3B1A:36F4` (`cwin_w04_w06`), `3B1A:49A0` (`cwin_draw_strn`), `3B1A:5EC6` (`pal_fade_wht`), `3B1A:2746` (`cwin_clip_pt`).
- **Verified Live Runs & Regression**:
  - `./bin/yphz_engine --run-vm38cd-turn`: `summary ran=50 ok=50 total_steps=25523 native_calls=1485 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-battle`: `summary ran=30 ok=30 total_steps=12648 native_calls=882 unhandled=0`.
  - `./bin/yphz_engine --run-vm38cd-campaign 6`: `summary months=6/6 end_date=1181/3 pcode_ok=180/180 total_steps=44976 native_calls=3684 sc_sync=1 unhandled=0`.
  - Full regression: `233/233` PASS (`0 failed`, zero compiler warnings).

## 26. Authentic `0xDE` (`SWITCH_W`), Real Read-Only DOS `CFile` I/O & Interactive SDL2 Title/`SAVEDATA.GP` Modals

### 26.1 Authentic `0xDE` (`38CD:0DE2` `SWITCH_W`) & `0x18` (`38CD:105B` `LEA_L16`)
- **`0xDE` (`SWITCH_W`, `src/vm38cd.c`)**: Added `bool enable_switch_w` and `uint32_t switch_dispatches` to `Vm38cd` (`include/vm38cd.h`). When `vm->enable_switch_w == true`, opcode `0xDE` executes the real `38CD:0DE2` compact range-table dispatch (popping `break_pc` and `sw_val`, restoring `break_pc` for `0xEF JMP_IND`, walking multi-block `hdr` descriptors with 8-bit/16-bit base & displacement tables, and jumping to `base_si + disp`). When `enable_switch_w == false`, probe-mode early-exit `RET_W` behavior is preserved for all 80 existing single-entry runners.
- **`0x18` (`LEA_L16`, `src/vm38cd.c`)**: Verified `38CD:105B` in unpacked `Main.exe` (`AD EB 04 ... D1 E0 03 C5 50` = `lodsw; shl ax,1; add ax,bp; push ax`). Fixed `op == 0x18` to compute `bp + v * 2` so `544F:082C` (`CFile::Open`) resolves `[bp+6]=this`, `[bp+8]=mode`, `[bp+10]=fname_off` accurately.

### 26.2 Real Read-Only DOS File Handle Table (`src/vm38cd_hal.c`)
- Backed DOS INT 21h thunks with an 8-slot strictly read-only (`"rb"`) handle table `s_dos_files[8]` targeting `games/yphz/` (case-insensitive fallback, never modifying original PC-98 assets):
  - `1055:094A` (`dos_open`): opens `C:SAVEDATA.GP` -> `games/yphz/Savedata.gp` read-only and returns handle `1..7` (`0xFFFF` on failure).
  - `1055:095E` (`dos_close`): closes handle and clears slot.
  - `1055:0983` (`dos_read_far`): reads from open handle's tracked offset into VM far memory (`dseg:doff`).
  - `1055:09C7` (`dos_lseek`): updates per-handle `pos` (`SEEK_SET` / `SEEK_CUR`) and returns 32-bit offset.
  - `1055:09DE` (`dos_creat`) & `1055:09AE` (`dos_write_far`): virtual write handle (`0x0080`) / no-op byte count return to keep `games/yphz/` immutable.

### 26.3 Interactive `--vm38cd-sdl` Title Menu & 10-Slot `C:SAVEDATA.GP` Loader (`src/main.c`)
- **Title Menu Modal (`G` key / startup overlay)**: Clickable and keyboard-navigable (`Up/Down` + `Enter` or mouse click) 4-item overlay:
  1. New Game (cycles Scenarios 1–4 and enters the live Japan map)
  2. Load `C:SAVEDATA.GP` (opens the 10-slot DOS save browser)
  3. Continue Current Map
  4. Quit
- **10-Slot `C:SAVEDATA.GP` Modal (`L` key or Title Menu item 2)**: Scans all 10 slots (`S01..S10`, `43,403` bytes/slot) and highlights occupied slots (`S01 1180/10`, `S02 1183/01`, `S03 1184/10`). Selecting an occupied slot runs live `Main.exe` P-Code `544F:082C` (`CFile::Open`) through real `0xDE SWITCH_W` -> `1055:094A` (`dos_open`) + `544F:091C` (`cfile_read_at`), imports the slot via `dos_save_apply()` into `Scenario`, re-syncs `Vm38cd` RAM + `Vm38cdCampaign`, and jumps directly into the live strategic map.

### 26.4 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS**, including Test #11 `[VM38CD-SDL] title_savedata_switch ok=1 switch_hits=1 used_slots=3 loaded=1183/01 steps=58 unhandled=0`.
- `--run-vm38cd-turn`: `50/50 OK`, `unhandled=0`.
- `--run-vm38cd-battle`: `30/30 OK`, `unhandled=0`.
- `--run-vm38cd-campaign 6`: `180/180 OK`, `unhandled=0`.
- `tools/run_regression.sh`: **235/235 PASS** (0 failed).

## 27. Live `18A6:*` New-Game Scenario & Player Clan Selection Flow in `--vm38cd-sdl`

### 27.1 4-Stage `Main.exe` `18A6:*` New-Game P-Code Pipeline (`src/main.c`)
- Added `vm38cd_run_newgame_pcode_flow()`, `vm38cd_collect_factions()`, `vm38cd_set_player_faction()`, and `vm38cd_draw_faction_modal()` in `src/main.c`:
  1. Selecting **1. NEW GAME** in the `--vm38cd-sdl` Title Menu opens the clickable/keyboard-navigable **Scenario & Player Clan Selection Modal** (`faction_modal`), listing every active clan in the chosen scenario (`S1..S4`, switchable live via `Left/Right`) with its castle count, garrison troops, capital castle ID, and leader officer ID.
  2. Confirming a clan executes the live 4-stage `Main.exe` `18A6:*` P-Code sequence (`0x1E070` `m5_game_start_menu` → `0x1DE04` `m4_sndata_load_init(sc_idx)` → `0x1DB2E` `m2_leader_select_ui(sc_idx)` → `0x1EC8C` `m2_user_assign_menu`), then maps the chosen scenario into `VM38CD_CLAN_SEG` (`0x5C5E:0000`) with `ctrl=0` (Player) for the selected clan and `ctrl=1` (AI) for all other clans.
  3. Jumps the strategic map focus (`sel_castle`) directly to the player clan's capital castle, displays `P:F%02d` in the top HUD status bar, and also keeps `player_fid` / `0x5C5E:0000` synchronized when loading a `C:SAVEDATA.GP` slot.

### 27.2 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS**, including Test #12 `[VM38CD-SDL] newgame_18a6_faction ok=1 pcode=4/4 sc=2 yr=1183 fid=2 home=17 plyr=1 steps=3331 unhandled=0` (with live `43B3:18A4` `clan_is_player` & `43B3:18EC` `any_player_alive` checks).
- `tools/run_regression.sh`: **236/236 PASS** (0 failed).

## 28. Independent User `C:SAVEDATA.GP` Disk Write & Player-Aware Automatic AI Monthly Turn in `--vm38cd-sdl`

### 28.1 Independent User `C:SAVEDATA.GP` Real Disk Write (`src/main.c`, `.gitignore`)
- Added `vm38cd_active_savedata_path()`, `vm38cd_ensure_user_savedata()`, `vm38cd_scan_savedata_slots_at()`, `vm38cd_load_dos_savedata_slot_at()`, and `vm38cd_save_dos_savedata_slot()`:
  - Interactive `--vm38cd-sdl` writes user saves to **`saves/Savedata.gp`** (`saves/` added to `.gitignore`), seeding it once from read-only `games/yphz/Savedata.gp` if absent and explicitly rejecting any write target under `games/yphz/`.
  - Inside the 10-slot `C:SAVEDATA.GP` modal (`L` key or Title Menu item 2), header displays the active storage status (`saves/Savedata.gp RW` vs `games/yphz RO -> saves/`), and footer provides clickable **`[ENT] LOAD SLOT`** and **`[S] SAVE -> saves/Savedata`** buttons (plus `S` key / Right-Click) that execute live `Main.exe` `18A6:59FC` (`0x1E45C` `m2_save_complete_msg`) and export the 43,403-byte PC-98 slot via `dos_save_export()`.
  - Added `Vm38cd::user_savedata_path` (`include/vm38cd.h`, `src/vm38cd_hal.c`): `1055:094A` (`dos_open`), `1055:0983` (`dos_read_far`), and `544F:091C` (`cfile_read_at`) prefer `user_savedata_path` when reading `C:SAVEDATA.GP`, so live `544F:082C` (`CFile::Open` via `0xDE SWITCH_W`) reads newly saved user slots directly from `saves/Savedata.gp` without touching `games/yphz/`.

### 28.2 Player-Faction-Aware Automatic AI Monthly Turn Advancement & Defense Siege (`src/main.c`)
- Added `vm38cd_step_month_with_ai()`, wired into both the **`C` key** and the clickable **`[C] END TURN -> AI`** button on the `--vm38cd-sdl` Japan map command panel:
  - Queries live `43B3:18BA` (`clan_is_ai`) for every active clan in `VM38CD_CLAN_SEG` (`0x5C5E:0000`), skipping the player's chosen clan (`player_fid`, `ctrl == 0`).
  - For each AI-controlled clan (`ctrl == 1`), executes live `Main.exe` `0x160F8` (`m0_army_turn_dispatch`) + the full original `Main.exe` strategic AI pipeline `ai_run_turn_original()` (`0x226E0` context → `0x22F60` offensive/reinforce gate → 6-way `0x2303C` domestic dispatch), re-syncs all AI builds/reinforcements/captures into `Vm38cd` RAM (`vm38cd_map_scenario`), and runs `vm38cd_campaign_step_month()` (30 monthly P-Code phases + calendar tick).
  - If an AI clan attacks one of the player's castles (`ai_rep.pending_count > 0`), automatically launches the interactive **Player Defense Siege Modal** (`kassen_begin` with `player_defends = true`) focused on the threatened player castle.

### 28.3 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS**, including:
  - Test #13: `[VM38CD-SDL] user_savedata_write ok=1 slot=4 used=4/10 reload=1183/06 cfile_hdr=1183/06 steps=117 unhandled=0`
  - Test #14: `[VM38CD-SDL] ai_turn_player_skip ok=1 fid=2 ai_clans=8 ai_acts=8 dom=53 atk=0 cap=0 date=1183/07 steps=11349 unhandled=0`
- `tools/run_regression.sh`: **238/238 PASS** (0 failed).

## 29. Historical Event `Mainevt.gp` CG Modal & Imperial Court / Diplomacy (`28FD:*`) in `--vm38cd-sdl`

### 29.1 Historical Event CG Modal (`H` key & Monthly Auto-Trigger, `src/main.c`)
- Loaded `games/yphz/Mainevt.gp` (`NpkFile`) in `run_vm38cd_sdl` and added `vm38cd_trigger_historical_event()` + `vm38cd_draw_event_modal()`:
  - Decodes authentic `Mainevt.gp` PC-98 event CG blocks (`160x128` / `128x128`) and blits them directly into the PC-98 Event Modal alongside Shift-JIS title, date, and gameplay effects (`d_gold`, `d_morale`, `d_prestige`, `affected_castles`).
  - Executes live `Main.exe` `18A6:*` event P-Code entries (`0x1CED8..0x1D832`) and applies `event_apply_effect()`, re-syncing `Vm38cd` RAM (`vm38cd_map_scenario`).
  - Automatically pops open when `event_match_date(year, month)` matches an unseen event after monthly AI advancement, and can be opened anytime via **`H`** (`Left/Right` to browse all historical events, `Enter` to trigger).

### 29.2 Imperial Court & Diplomacy Modal (`I` key, `src/main.c`)
- Added `vm38cd_exec_court_diplomacy()` + `vm38cd_draw_court_modal()` with clickable / `1-4` actions and `Left/Right` target clan cycling:
  1. **Imperial Court Tribute** (`-200G`, live `0x21E34` `strat_imperial_court` + `turn_court_eval`, auto-invoking `28FD:2ADFE` on rank promotion).
  2. **Petition Imperial Court Rank Grant** (`-300G`, live `28FD:2ADFE` `m11_court_rank_grant` + `0x21E34`).
  3. **Diplomatic Goodwill Gift** (`-150G`, live `18A6:18CDC` `m2_clan_info_list` + `turn_diplomacy_eval`).
  4. **Propose Formal Alliance** (`-250G`, live `0x18CDC` + `0x21E34`, elevating target clan relation to `85+` Allied).

### 29.3 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS**, including:
  - Test #15: `[VM38CD-SDL] event_cg_pcode ok=1 ev=0 blk=0 cg=160x128 eff_p=20 steps=11 unhandled=0`
  - Test #16: `[VM38CD-SDL] court_diplo_pcode ok=1 actions=4/4 prest=154 rank=2 rel=85 steps=8580 unhandled=0`
- `tools/run_regression.sh`: **240/240 PASS** (0 failed).

## 30. Cooperative Resident `Main.exe` Main-Loop Takeover (`3B1A:0EFC` Yield + `0xDE SWITCH_W`)

### 30.1 Coroutine Yield / Resume Engine (`include/vm38cd.h`, `src/vm38cd.c`, `src/vm38cd_hal.c`)
- Added `VM38CD_YIELD` status and cooperative resident execution APIs to `Vm38cd`:
  - `vm38cd_start_resident(vm, func_lin, args, nargs, &ret)`: enables authentic `0xDE SWITCH_W` (`enable_switch_w = true`) and non-blocking `3B1A:0EFC` yielding (`yield_on_event_poll = true`), starts the target `Main.exe` entry point, and preserves the entire call stack (`frames[0..depth-1]`), operand stack (`ostk`), `bp`, `sp`, and `ip_lin` across yields.
  - `vm38cd_resume_resident(vm, &ret)`: checks `vm38cd_hal_try_consume_0efc_input(vm)`; when no PC-98 key/mouse input is pending, immediately returns `VM38CD_YIELD` in **0 VM steps** so the SDL2 loop runs at 60 FPS without spinning; when input arrives, writes `DS:0x08A8..0x08AE` and resumes execution right after `3B1A:0EFC`.
  - `vm38cd_abort_resident(vm)` & `vm38cd_is_resident_active(vm)`: cleanly unwinds coroutine stack depth and resets `enable_switch_w` / `yield_on_event_poll` without disturbing Scenario or RAM state.
  - Preserved exact `fr->ip_lin = p` save on `0xE6` extended calls returning `VM38CD_YIELD` alongside `0x01..0x06`, `0x8B..0x90`, `0x91`, and `0x92`.

### 30.2 Interactive Resident `Main.exe` Loop Modal (`F` key in `--vm38cd-sdl`, `src/main.c`)
- Added `vm38cd_start_resident_entry()` and `vm38cd_draw_resident_modal()` (toggled via **`F`** key, shown as `F:Res` in the top HUD bar):
  - Runs live `Main.exe` resident entry points (`0x1E070` `m5_game_start_menu` → 4-frame nested `1055:5DF8` `0x16365` loop, `0x17B8A` `m1_castle_select_ui`, `0x1774E` `m0_officer_inspect`, switchable via `TAB` or `[NEXT]`).
  - Displays live 38CD call stack (`FN`, `IP`, `BP`), `YIELD`/`RESUME`/`0xDE SWITCH_W`/`STEPS` counters, `DS:0x08AA` key register, and a clickable PC-98 key strip (`[UP] [DN] [LF] [RT] [ENT] [NEXT] [EXIT]`) alongside direct keyboard forwarding.

### 30.3 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS** (17/17), including strict `probe_mode=false` Test #17:
  - `[VM38CD-SDL] resident_0efc_switch ok=1 entry=0x1E070 depth=4 yields=5 resumes=4 idle_d=0 sw=6 steps=1520 unhandled=0`
- `tools/run_regression.sh`: **241/241 PASS** (0 failed).

## 31. Native `JIS.FNT` + `zh_hans_table` Bilingual (JA/ZH) UI Rendering in `--vm38cd-sdl`

### 31.1 Bilingual PC-98 Rendering Pipeline (`src/main.c`, `include/input.h`, `src/input.c`)
- Added `vm38cd_draw_ui_text()`, `vm38cd_faction_kanji()`, `vm38cd_scenario_kanji()`, and `vm38cd_court_rank_kanji()` in `src/main.c`, routing all `--vm38cd-sdl` modal and HUD copy through `encoding_utf8_to_sjis()` → `hal_video_draw_text_sjis()` (`JIS.FNT` 16x16 Kanji/Kana + `CHR.FNT` 8x16 ASCII + automatic `zh_hans_table` 2,097-entry simplification in `ZH` mode).
- Upgraded all **9 interactive `--vm38cd-sdl` modals + Top HUD bar** from ASCII placeholders to native `JIS.FNT` Japanese/Chinese UI:
  1. Top HUD bar (`S%d %u年%02u月 勢:%02d 兵:%u G:題 L:存 H:史 I:朝 F:常`) + live clickable **`[日]`/`[中]`** language badge (`x=588..634, y=6..26`).
  2. Title Menu (`源平合戦 38CD 標題` / `主選単`, scenario titles `源平挙兵`/`義仲上洛`/`一ノ谷`/`壇ノ浦`).
  3. 10-slot `C:SAVEDATA.GP` modal (`存読一覧`, Kanji clan names, `[ENT] 読込`, `[S] 保存->saves/`).
  4. New Game Clan Selection modal (`18A6:* 棟梁選択`/`勢力選択`, Kanji clan names, `城`/`兵`/`本城`/`棟梁`).
  5. Japan Map Castle Command Panel (`1:開墾`..`6:出陣`, `[C] 月末進行->AI` / `結束回合->AI`).
  6. Battle / Siege Modal (`合戦図`, `攻城戦` `外曲輪`/`城門`/`本丸`, `戦術命令` `1:突撃`..`7:自動攻城`).
  7. Officer Personnel Modal (`武将一覧`, `人事命令` `1:褒美(+忠)` `2:徴兵(+兵)` `3:移動`).
  8. Historical Event CG Modal (`歴史事件`, `金`/`士気`/`威信`/`影響城数` alongside `Mainevt.gp` CG and `e->name_sjis`).
  9. Imperial Court & Diplomacy Modal (`朝廷・外交`/`朝廷与外交`, Kanji court ranks `無位`..`征夷大将軍`, `1. 朝廷献金`..`4. 同盟締結`).
  10. Resident `Main.exe` Loop Modal (`Main.exe 常駐主循環`, `活動調用桟`, clickable `[上][下][左][右][決定][次][終了]`).
- Added **`YPHZ_KEY_F11`** (`SDLK_F11` in `include/input.h`, `src/input.c`) and clickable HUD `[日]`/`[中]` toggle for instant live `JA <-> ZH` switching alongside `--lang ja` / `--lang zh` startup flags.

### 31.2 Verification
- `make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS** (18/18), including Test #18:
  - `[VM38CD-SDL] bilingual_jis_zh ok=1 enc=6/6 zh_map=0 zh_tbl=2097`
- `tools/run_regression.sh`: **242/242 PASS** (0 failed).

## 32. Resident `Main.exe` Real `0x1E0B5` `0xDE SWITCH_W` Branch Dispatch & Live `3B1A:*` Framebuffer Rendering

### 32.1 `0x1E0B5` Menu-Index Dispatch via `3B1A:0EFC` (`include/vm38cd.h`, `src/vm38cd_hal.c`)
- Live tracing of `m5_game_start_menu` (`0x1E070` / `18A6:5610`) revealed that `0x1E0B5` executes a 3-case `0xDE SWITCH_W` (`base=0x0000..0x0002`, `cnt=3`) switching directly on the menu choice index written into `DS:0x08AA` by `3B1A:0EFC` (`ui_event_poll`):
  - `0x0000` (New Game): dispatches into the new-game sub-menu frame (`3B1A:0EFC` re-yields on child frame `0xD59E`).
  - `0x0001` (Load Savedata): enters `Main.exe`'s authentic `C:SAVEDATA.GP` load routine (`1055:0EB4 dos_strcpy` -> `1055:094A dos_open` -> `43B3:1874 clan_ctrl` -> `3B1A:2782 cbox_ctor` -> `3B1A:291E cbox_paint` -> `28FD:37C4 ui_wait_ticks` -> `3B1A:19E8 cwin_dtor` -> `1055:0E06 hal_video_present`).
  - `0x0002` (Exit/Other): dispatches into case 2's child frame (`0xCDC2`).
- Added `VM38CD_EVENT_CHOICE_FLAG` (`0x8000u`) and `vm38cd_hal_push_menu_choice(Vm38cd *vm, uint16_t choice)` so choice `0` (`0x0000`) is cleanly distinguished from "no input" (`0`) in `key_queue`, decoded in `vm38cd_hal_try_consume_0efc_input()`, and written verbatim into `DS:0x08AA`.

### 32.2 Live `3B1A:*` PC-98 Native UI Display List & VRAM Replay (`include/vm38cd.h`, `src/vm38cd_hal.c`, `src/main.c`)
- Added `Vm38cdUiOp` (`VM38CD_UI_OP_CLEAR`, `VM38CD_UI_OP_BOX`, `VM38CD_UI_OP_TEXT`, `VM38CD_UI_OP_FADE`), 64-entry ring buffer `vm->ui_ops[]`, `vm38cd_ui_clear_ops()`, and viewport-scaled `vm38cd_ui_replay_to_hal_video(vm, vx, vy, vw, vh)`.
- Replaced remaining `th_ui_noop_void` UI stubs (`3B1A:57E4 ui_rect_box`, `3B1A:3624 cwin_draw_box7`, `3B1A:4A08 cwin_draw_hdr6`, `3B1A:44BC cwin_draw_txt`, `3B1A:4F70 ui_fmt_draw`, `3B1A:49A0 cwin_draw_strn`, `3B1A:30DC cwin_ctr_rect`, `3B1A:5EB0 pal_fade_to`, `3B1A:5ED0 pal_fade_blk`, `3B1A:5EC6 pal_fade_wht`) so `Main.exe`'s own boxes, borders, palette fades, and DS Shift-JIS strings are recorded and replayed directly onto `hal_video` VRAM via `hal_video_draw_text_sjis()` (preserving live `JA <-> ZH` rendering).
- Upgraded the Resident Mode (`F` key) modal in `src/main.c` with a live **`3B1A:* 原生描画緩衝 (VRAM Replay)`** viewport plus keyboard (`0`/`1`/`2`/`9`, `YPHZ_KEY_0`/`YPHZ_KEY_9` added in `include/input.h`, `src/input.c`) and clickable **`[0:新規] [1:読込] [2:終了] [取消]`** controls driving `0x1E0B5`'s real `0xDE SWITCH_W` branches.

### 32.3 Verification
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/yphz_engine --vm38cd-sdl-selftest`: **ALL PASS** (19/19), including Test #19:
  - `[VM38CD-SDL] resident_real_branch_ui ok=1 choices=3/3 st=YIELD/YIELD/YIELD steps=1301/1541/1303 ui_ops=10 replay=4 unhandled=0`
- `tools/run_regression.sh`: **243/243 PASS** (0 failed).

## 33. `0x1E070` 2nd-Level Submenu Chains: New Game (`18A6:54D8` → `C:SNDATA.GP` → Leader Select) & Load Savedata (`18A6:5524` → `L_565D` → `VM38CD_OK`)

### 33.1 `CFile::Open`/`Close` P-Code Arity & Extended Opcode `0xE6 0x02` (`src/vm38cd.c`)
- In `dispatch_call_target()`, supplied exact P-Code arity for `544F:082C` (`CFile::Open`, `0x54D1C`, `nargs=3`) and `544F:08DC` (`CFile::Close`, `0x54DCC`, `nargs=1`) when `vm->enable_switch_w && nargs == 0`. Previously these `export_flags`-less internal P-Code calls popped `0` arguments, so `CFile::Open` received `mode=0` and `filename=0x0000`; with real `(this, mode, filename)` arguments, `544F:082C` executes its authentic `0xDE SWITCH_W` (`@0x54DBC`) and opens `"C:SAVEDATA.GP"` / `"C:SNDATA.GP"` on the first attempt.
- Implemented extended opcode **`0xE6 0x02` (`38CD:0D2E` `PUSH_STRUCT_W`)** in `exec_ext_e6()`, verified byte-for-byte from `Main.exe` (`AC 8B FE 5E 8B C8 48 D1 E0 03 F0 FD 36 AD 50 E2`): pops near `SS` struct pointer `src`, reads `nwords = ram[p++]`, and pushes `nwords` words from `SS:[src + 2*(nwords-1)]` down to `SS:[src]` onto the operand stack. This unlocks `L_565D`'s campaign-launch epilogue in `0x1E070`.

### 33.2 Wave 17 Native Thunks (`src/vm38cd_hal.c`)
- Registered 9 native thunks completing both 2nd-level submenu chains with `unhandled=0`:
  - **Load Savedata epilogue (`L_565D`)**: `3B1A:556A` (`cwin_clr_all`), `3B1A:63E4` (`vram_reset`), `1055:2C76` (`ui_screen_rst`), `3B1A:088E` (`ui_cursor_rst`), `3B1A:3690` (`cwin_flush`).
  - **New Game 400-officer init (`18A6:5492` & `18A6:54B2`)**: `43B3:02AE` (`off_set_w29`), `3B1A:7EE4` (`off_status`), `43B3:0578` (`off_max_trp`), `43B3:05E2` (`off_set_trp`).
- Raised `--vm38cd-sdl` default `vm.max_steps` from `5000u` to `25000u` so `18A6:5492` + `18A6:54B2`'s 400-officer initialization loops (`~12,946` authentic P-Code steps) run to completion without hitting `STEP_LIMIT`.

### 33.3 Verified Multi-Step Submenu Chains & Regression
- **Load Savedata chain (`choice=1`)**: `0x1E0B5 case 1` → `18A6:5524` → `18A6:5C98` → `18A6:5C4E` → `544F:082C` (`CFile::Open("C:SAVEDATA.GP")`) → `18A6:5A9E` (10-slot picker) → `18A6:5A68` (slot loader) → `L_565D` epilogue (`0xE6 0x02`) → clean **`VM38CD_OK`** (`890` steps, `ui=6`, `unhandled=0`).
- **New Game full 4-stage launch chain (`choice=0 -> sc -> 1 -> 1`)**:
  - Added exact P-Code arity for `18A6:53A4` (`0x1DE04`, `nargs=1`) in `dispatch_call_target()` so the selected scenario index (`0..3`) is forwarded verbatim into `C:SNDATA.GP` loading and `DS:0x1A2D`.
  - Pushing `1` (OK/Confirm) at `18A6:51EE` (Leader Select) and `1` at `1055:508A` drives `Main.exe` through `43B3:4196` → `L_565D` (`0xE6 0x02`) → **`VM38CD_OK`** (`13,644` steps, `ui=7`, `unhandled=0`).
  - Added `vm38cd_sync_resident_campaign_launch()` in `src/main.c`: when `0x1E070` returns `VM38CD_OK` (both in interactive Resident Mode `F` and Test #20), reads `DS:0x1A2D` (scenario index) and player clan selection (`DS:0x1A53` / `Clan[16] +0x02==0` / `DS:0x1A30`), reloads the live main map (`Scenario` + `Vm38cdCampaign` + BGM + home castle scroll), and closes the resident modal directly onto the campaign map (verified with Scenario 3 `1184 AD`: `sync=sc2/1184/f0/c17`).
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `tools/run_regression.sh`: **244/244 PASS** (0 failed), including Test #20 (`resident_submenu_chains`).

## 34. Seamless `0x1E070` → `0x1EF7C` (`18A6:651C`) Resident Main Map Loop Handoff

### 34.1 Cooperative Yield at `28FD:36AC` (`ui_kbd_hit`) & Wave 18 Thunks (`include/vm38cd.h`, `src/vm38cd.c`, `src/vm38cd_hal.c`)
- Added `bool yielded_at_kbd_hit` to `Vm38cd` so `Main.exe`'s strategic main-map input loop (`18A6:622C` → `18A6:61B2` → `28FD:36AC ui_kbd_hit` / `28FD:3688 ui_kbd_get`) yields cooperatively at 60 FPS (`idle_d=0`) when `key_queue` is empty, and resumes on keypress by pushing `1u` for `28FD:36AC` so `28FD:3688` immediately consumes the queued key. Non-resident headless calls retain `*r = 1u`.
- Registered Wave 18 native thunks required by `0x1EF7C` (`18A6:651C` `m4_campaign_main_loop`): `1055:3E32` (`ui_phase_rst`), `3B1A:5DDE` (`pal_effect`), `43B3:1C18` (`clan_flg10`), and `28FD:689A` (`ui_map_banner`).

### 34.2 Seamless Interactive & Automated Handoff (`src/main.c`, `tools/run_regression.sh`)
- Added `m4_campaign_main_loop` (`18A6:651C` / `0x1EF7C`) as resident entry #2 in `k_vm38cd_res_entries[]`, and updated `vm38cd_draw_resident_modal()` to display `YIELD @ 28FD:36AC` vs `YIELD @ 3B1A:0EFC`.
- In interactive Resident Mode (`F` key), when `0x1E070` returns `VM38CD_OK`, `vm38cd_sync_resident_campaign_launch()` syncs the selected scenario, player faction, home castle, map scroll, and seasonal BGM, then immediately launches `0x1EF7C` (`res_entry_idx = 1`) without exiting resident mode.
- Added Test #21 (`resident_mainmap_handoff`) and Check #245 verifying the full end-to-end chain `0x1E070` (`0 -> 2 -> 1 -> 1` → `OK`) → Scenario 3 (`1184 AD`) sync → `0x1EF7C` (`st=YIELD kbd=1 idle_d=0 depth=4 res=1 steps=442 ui=3 unh=0`).
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**; `tools/run_regression.sh`: **245/245 PASS**.

## 35. `0x1EF7C` Player Strategic Command Loop (`18A6:616C` → `1055:5DF8`) & PC-98 Mouse Click Routing

### 35.1 `RetQuote` (`0x7F`), `0xE6 0x64` (`POSTINC_LCL_W_16`), Native Table Capacity & Code-Segment Guard
- Expanded `VM38CD_MAX_NATIVES` from `256` to `512` in `include/vm38cd.h` to prevent silent overflow of registered native thunks.
- Implemented MSVC 1.52 P-Code `-Oq` `RetQuote` (`0x7F`) semantics gated by `vm->enable_ret_quote` (automatically enabled for `0x1EF7C` in `vm38cd_start_resident()`): pops the frame only when `fr->is_local_call` is true and falls through sequentially otherwise, preserving all legacy non-resident regression checks.
- Implemented extended opcode **`0xE6 0x64` (`38CD:10B8` `POSTINC_LCL_W_16`)** in `src/vm38cd.c` (`tmp = SS:[bp + (imm16<<1)]; SS:[bp + (imm16<<1)] = tmp + 1`), verified byte-for-byte from `Main.exe`.
- Added exact P-Code arities in `dispatch_call_target()` for `544F:062E` (`0x54B1E`, `nargs=4`), `544F:05F2` (`0x54AE2`, `nargs=1`), and `28FD:3C78` (`0x2CC48`, `nargs=1`), plus `vm38cd_call()` frame/stack restoration on error returns.
- Added a `dseg >= 0x556Fu` code-segment write guard in `th_far_table_copy` and `th_544f_091c_cfile_read_at` (`src/vm38cd_hal.c`), preventing `0x1DE04` `Sndata.gp` loads from overwriting `28FD:166C` code when a far destination segment falls below DGROUP.

### 35.2 Wave 19/19b Player Command Loop Thunks & PC-98 Mouse Routing (`src/vm38cd_hal.c`, `src/main.c`)
- Updated `vm38cd_set_player_faction()` to set `Clan[cid]+0x12` bit 0 so `18A6:62A2` routes the player faction directly into `18A6:5D6A` (player turn banner) → `18A6:616C` (`0x1EBCC` player strategic command loop) → `1055:5DF8` (`0x16348` player event dispatcher) → `3B1A:0EFC` cooperative yield.
- Added Wave 19/19b thunks (`43B3:17B8`, `1055:2C98`, `43B3:1CF4`, `43B3:1D44`, `43B3:1BC0`, `1055:0704`, `43B3:27E6`, `43B3:2886`, `43B3:2920`, `43B3:3774`, `43B3:380E`, `43B3:3A64`, `3B1A:1814`, `28FD:3794`, `3B1A:43FA`, `3B1A:7246`, `43B3:22A2`, `3B1A:5686`, `3B1A:36C8`, `43B3:2D30`, `43B3:00A8`, `43B3:006C`, `43B3:4496`, `28FD:3950` `msg_getc` returning `0x0002` KOEI EOT, and `3B1A:591A`).
- Implemented `vm38cd_hal_push_mouse_click(vm, x, y, btn)` + `3B1A:2746` (`cwin_mouse_pt`) + `3B1A:0EFC` mouse consumption (writing `DS:0x08AC/0x08AE`, mapping left-click `btn=1` to `0x000D` confirm and right-click `btn=2` to `0x001B` cancel, and preventing stale `hal.input` overwrites in resident mode).
- Wired interactive SDL2 left/right mouse clicks in Resident Mode (`F` key) in `src/main.c` and displayed live `M(x,y)` (`DS:0x08AC/0x08AE`) in `vm38cd_draw_resident_modal()`.

### 35.3 Verification & Regression
- Test #21 (`resident_mainmap_handoff`) + Checks #245–#246 verify the complete chain `0x1E070` → `0x1EF7C` → `18A6:616C` → `1055:5DF8` → `3B1A:0EFC` yield (`efc=1 idle_d=0`) and two consecutive mouse-click resumes (`320,200` left-click → `160,120` right-click, `steps=20407 ui=15 unh=0`, returning cleanly to `VM38CD_YIELD`).
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**, `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched.
- `tools/run_regression.sh`: **246/246 PASS** (0 failed).

## 36. Direct Map-Click → `18A6:616C` (`18A6:5F9A`) Castle Selection & Domestic/Military Submenu

### 36.1 Authentic `CStratMain` (`DS:0x91AC`) & `18A6:5F9A` Castle Selection (`include/vm38cd.h`, `src/vm38cd.c`, `src/vm38cd_hal.c`)
- Added exact P-Code arities in `dispatch_call_target()` for `18A6:5F9A` (`0x1E9FA`, `CStratMain::select_castle(this, show, id)`, `nargs=3`) and message-box helpers `28FD:3996` (`0x2C966`, `nargs=1`), `28FD:3978` (`0x2C948`, `nargs=1`), and `28FD:39B8` (`0x2C988`, `nargs=2`).
- Hardened `vm38cd_call()`, `vm38cd_start_resident()`, and `vm38cd_abort_resident()` in `src/vm38cd.c` to preserve and cleanly reset `SP`/`BP` (`0xFE00`) across nested P-Code calls inside a yielded resident session and across repeated resident restarts.
- Upgraded `43B3:4496` (`th_43b3_4496_strat_main_ct`) to initialize `CStratMain` at `DS:0x91AC` (`+0x00` mode, `+0x02` selected castle `DS:0x91AE`, `+0x04` player clan ID), and registered `18A6:5F9A`'s authentic castle-branch native thunks: `43B3:217C` (`cas_tile_pos`), `18A6:1672` (`tile_to_pt`), `1055:1C66` (`cas_win_ct`), `1055:1D6A` (`cas_win_clr`), `1055:45A2` (`map_scroll_to`), `1055:1D48` (`cas_win_draw`, recording `VM38CD_UI_OP_TEXT` ops), plus `1055:37F6` (`ui_map_bg37f6`).
- Added `vm38cd_hal_strat_select_castle(vm, castle_id, mx, my)` to mirror clicked map coordinates into `DS:0x08AC/0x08AE`, update `DS:0x91AC/0x91AE`, and invoke live `Main.exe` `18A6:5F9A` (`0x1E9FA`) while keeping `0x1EF7C` parked at `3B1A:0EFC`.

### 36.2 Interactive `0x1EF7C` Map-Click HUD & `DS:0x918F` Strategic Submenus (`src/main.c`)
- When Resident Mode (`F` key) is running `0x1EF7C` (`res_entry_idx == 1`), `vm38cd_draw_resident_strat_hud()` keeps the 1696×360 Japan map unobstructed and directly clickable on the left (`x=0..431, y=32..267`), docking the authentic `DS:0x918F` 5-category strategic command menu (**内政 / 軍事 / 人事 / 外交 / 終了**) on the right (`x=432..634`) and a compact `18A6:616C` VM telemetry bar along the bottom.
- Left-clicking any castle on the map runs `vm38cd_hit_test_castle()` → `vm38cd_hal_strat_select_castle()` (`18A6:5F9A`, updating `DS:0x91AE`) and opens its Domestic/Military/Personnel/Diplomacy submenus; clicking submenu rows (`1`–`4`) runs live `Main.exe` P-Code (`0x1C292`, `0x330FA`, `0x33BF2`, `0x35230`, `0x29C32`, `0x26FEE`, `0x120E4`, `0x208AC`, `0x20AF8`) synced back to `Scenario` while remaining parked inside `18A6:616C`; clicking **終了** (`0x000D`) resumes `0x1EF7C` to advance the turn.
- Added Test #22 (`resident_strat_click_submenu`) and Check #247: `hit=c0@95,218 ds91ae=0 sub=4/4 parked=1 end_st=YIELD steps=18844 unh=0`.
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**; `tools/run_regression.sh`: **247/247 PASS**.

## 37. Authentic `Message.gp` LS11 Dialogue Stream Decoding (`28FD:3A80` / `28FD:3950` / `28FD:3CF2` → `DS:0x158A`)

### 37.1 Post-Add `vm->tmp` Fix (`0x97`/`0x98`) & Message Stream Arities (`src/vm38cd.c`)
- Fixed MSVC 1.52 P-Code `ADD_L` (`0x97`) and `ADD_G` (`0x98`) in `src/vm38cd.c` to store the pre-increment value into `vm->tmp` before writing the incremented word (`*ptr++ = ch` idiom used by `28FD:3978` `msg_putc`: `ADD_G DS:0x4EC2 += 1; STB_TMP`), so decoded Shift-JIS bytes write directly into `DS:0x158A` instead of `DS:0x0000`.
- Added exact P-Code arities in `dispatch_call_target()` for `28FD:3CF2` (`0x2CCC2`, `nargs=1`), `28FD:3E94` (`0x2CE64`, `nargs=1`), and `28FD:39E4` (`0x2C9B4`, `nargs=1`), and wired `vm38cd_hal_detach_messages()` into `vm38cd_destroy()` for leak-free cleanup.

### 37.2 Live `Message.gp` LS11 Stream HAL & Bilingual HUD (`include/vm38cd.h`, `src/vm38cd_hal.c`, `src/main.c`)
- Replaced the `28FD:3950` EOT placeholder with a live `Message.gp` LS11 stream attached via `vm38cd_hal_attach_messages(&vm, "games/yphz/Message.gp")` (`src/message.c` `message_load()`):
  - `28FD:3A80` (`th_28fd_3a80_msg_seek`, `nargs=1`): decodes `entry = msg_id / 1000`, `index = msg_id % 1000` (matching `28FD:3A7C` verbatim), updates `DS:0x4EBE`/`DS:0x4EC0`, and positions the stream cursor onto the exact decompressed string slice in `Message.gp`.
  - `28FD:3950` (`th_28fd_394c_msg_getc`, `nargs=0`): streams authentic Shift-JIS and control bytes from `Message.gp` (mapping NUL/end-of-slice to KOEI `0x0002` EOT).
  - `31CA:5DB2` (`th_31ca_5db2_is_sjis_lead`, `nargs=1`): authentic Shift-JIS lead-byte check `(0x81..0x9F || 0xE0..0xFC)`.
  - `28FD:3E88` (`th_28fd_3e88_msg_finish`, `nargs=2`): captures the completed Shift-JIS dialogue from `DS:0x158A` into `vm->msg_last_text` and emits a `VM38CD_UI_OP_TEXT` op rendered in `vm38cd_draw_resident_strat_hud()` via native `JIS.FNT` + `zh_hans_table`.
- Added Test #23 (`message_gp_stream_decode`) and Check #248: `st=OK/OK ret=0x158A/0x158A len=22/59 bytes=69 total_rd=969 unh=0`.
- `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`): **0 warnings**; `tools/run_regression.sh`: **248/248 PASS**.


## 38. `0x1EF7C` Military Sortie/Siege → `0x214E8` Original Battle Resident Main Loop Handoff

Wired the **軍事 → 3:出陣合戦** (`tab == 1, run_sub == 2`) branch of the `0x1EF7C` resident strategic HUD directly into `Main.exe`'s original battle resident phase loop (`kassen_outer_phase_loop` @ `2078:0D68` / `0x214E8`) and seamlessly back into `0x1EF7C` upon battle completion or retreat (`src/main.c`):

- **Resident Entry Registration (`k_vm38cd_res_entries[]`)**:
  - Added `kassen_outer_phase_loop` (`2078:0D68`, `0x214E8`) as resident entry #5 (index `4`).
- **Sortie/Siege Handoff Helper (`vm38cd_enter_battle_from_strat()`)**:
  - Cleanly aborts the parked `0x1EF7C` frame, seeds Unit 0 (attacker) and Unit 1 (defender) into `Main.exe` `0x5F81` RAM, runs live pre-battle checks (`0x24B98` march check, `0x29C32` siege assault eval, `0x26FEE` agitate prob), launches `vm38cd_start_resident(vm, 0x214E8u, ...)`, executes `0x2759A` (`kassen_outer_cmd_master`) and `0x219C4` (`kassen_outer_end_check`), and initializes `KassenState` / `KassenGridState` for the interactive Battle Modal.
- **Interactive Seamless Return (`battle_return_to_res`)**:
  - Updated the `0x1EF7C` Military submenu label to `3:出陣合戦 [214E8]` / `3:出阵合战 [214E8]`.
  - When leaving or finishing a battle launched from `0x1EF7C`, syncs the updated `Scenario` back into `Main.exe` RAM (`vm38cd_map_scenario()`), re-enters `0x1EF7C` (`res_entry_idx = 1`), updates `sel_castle` to the captured target castle on victory, re-selects it via `18A6:5F9A` (`DS:0x91AE`), and restores the resident strategic HUD.
- **Self-Test & Regression**:
  - Added Test #24 (`resident_strat_battle_handoff`) and Check #249 verifying the complete round-trip: `0x1EF7C` → `18A6:5F9A` (`c0`) → `0x214E8:OK` → 3 battle turns (`WIN`) → `0x1EF7C` (`ret_st=YIELD efc=1 steps=12278 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `249/249 PASS` in `tools/run_regression.sh`.


## 39. `28FD:3C7C` Dynamic Control-Code Formatting (`Message.gp` Castle/Officer/Number Substitution)

Completed authentic `28FD:3C7C` (`0x2CC48`) control-code dispatch and real-time dynamic parameter formatting directly into `DS:0x158A` for `Message.gp` dialogue (`include/vm38cd.h`, `src/vm38cd_hal.c`, `src/main.c`):

- **Lossless Half-Width Kana Lookahead & `itoa` Thunks (`src/vm38cd_hal.c`)**:
  - Registered `28FD:39AE` (`th_28fd_39ae_msg_ungetc`, `nargs=1`) to rewind `vm->msg_stream_pos` and `DS:0x4EC0` when `28FD:39E0` peeks ahead for dakuten/handakuten (`0xDE`/`0xDF`), preventing dropped bytes after half-width kana.
  - Replaced `3B1A:591A` placeholder with `th_3b1a_591a_itoa` (`nargs=2`), enabling `28FD:39B8` (`msg_put_u16`) to emit decimal ASCII numbers into `DS:0x158A`.
  - Registered `28FD:3ACA` (`th_28fd_3aca_eval_token`, `nargs=1`) for `28FD:3C7C` `case 0x02`, plus `28FD:3BD6` (`th_28fd_3bd6_is_eot`) and `28FD:3C54` (`th_28fd_3c54_msg_eot_fmt`) for `28FD:3C7C` `case 0x05` (KOEI `0x05` EOT).
- **Live RAM-Backed Parameter Substitution (`vm38cd_hal_set_msg_context()`, `vm38cd_hal_format_msg_buf()`)**:
  - Reads authentic Shift-JIS castle names from `0x5C72+0x00`, officer full names from `0x556F+0x02` + `+0x10`, officer surnames from `0x556F+0x02`, and live numeric values (`msg_ctx_value`/`msg_ctx_value2`).
  - Resolves `%s`, `%u`, `%4u`, `%B1`/`%B2`, `%N1`/`%N2`, `%W1`, and `%D1` in-place at `DS:0x158A` upon `28FD:3C7C` `case 0x05` (`28FD:3C54`) and `28FD:3E88`, while stripping inline PC-98 `C`/`W` escape prefixes and preserving `28FD:3C7C`'s `K`/`H` Katakana/Hiragana mode toggle (`DS:0x4EC4`).
  - Wired into both `vm38cd_exec_strat_submenu_cmd()` and `vm38cd_enter_battle_from_strat()` so `0x1EF7C` strategic commands and battle launches display live formatted `Message.gp` dialogue in the SDL2 HUD bottom bar.
- **Self-Test & Regression**:
  - Added Test #25 (`message_gp_dynamic_fmt`) and Check #250 verifying `msg_id=0` (`%s`/`%u`), `msg_id=3000` (`%B2`/`%B1`), `msg_id=3039` (`%B1`/`%D1`), and `msg_id=409` (`K`/`H`) decode cleanly into `DS:0x158A` with authentic Shift-JIS `肥後国府`, `源頼朝`, `源義経`, and `150` (`cas=1 off=1 num=1 clean=1 subs=7 lens=33/51/29/26 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `250/250 PASS` in `tools/run_regression.sh`.


## 40. AI Monthly Invasion (`ai_rep.pending_count > 0`) → `0x214E8` Original Battle Loop & `Message.gp` War Reports

Unified AI monthly invasions against player castles with the `0x214E8` original battle resident main loop and live `Message.gp` formatted clash & post-battle report dialogue (`src/main.c`):

- **Unified Battle Handoff & War Report (`vm38cd_enter_battle_from_strat()`, `vm38cd_format_battle_report_msg()`)**:
  - Extended `vm38cd_enter_battle_from_strat()` with `att_officer_override` and `player_defends`, so both player offensive sorties (`player_defends=false`) and AI monthly invasions (`player_defends=true`) execute through `0x24B98`/`0x29C32`/`0x26FEE` → `0x214E8` (`kassen_outer_phase_loop`) → `0x2759A`/`0x219C4` and decode live `Message.gp` `msg_id=3000` (`守備側 %B2軍 対 攻撃側 %B1軍`) via `28FD:3CF2 → 28FD:3C7C`.
  - Added `vm38cd_format_battle_report_msg()` invoked upon battle completion (`vm_ks.finished`), decoding `Message.gp` `msg_id=3039` (`%B1ﾉ勇名ｶﾞ%D1ﾆﾅﾘﾏｼﾀ`) with the victorious commander and remaining troops into `DS:0x158A` / `vm->msg_last_text`.
- **Both End-Turn Paths Wired (`0x1EF7C` Resident & Standard Map `[C]`)**:
  - `0x1EF7C` resident `do_end_turn` now runs `vm38cd_step_month_with_ai()` after resuming `18A6:616C`; if `ai_rep.pending_count > 0`, it hands off directly into `0x214E8` defensive battle (`battle_return_to_res = true`) and seamlessly returns to `0x1EF7C` afterward.
  - Standard map `[C]` end-turn (`trigger_camp_step`) also routes `ai_rep.pending_count > 0` through `vm38cd_enter_battle_from_strat()` instead of bare `kassen_begin()`.
  - Updated `vm38cd_draw_battle_modal()` to display `防衛戦` vs `攻城戦` and render live `vm->msg_last_text` clash/report lines.
- **Self-Test & Regression**:
  - Added Test #26 (`ai_invasion_battle_handoff`) and Check #251 verifying `src=c1 tgt=c0 def=1 phase=0x214E8:OK clash=1 rep=1 turns=2 res=FALL ret_st=YIELD efc=1 steps=10926 unh=0`.
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `251/251 PASS` in `tools/run_regression.sh`.


## 41. `0x1EF7C` Monthly Historical Events (`Mainevt.gp` CG + `Message.gp`) & `saves/Savedata.gp` Shortcut

Wired monthly historical event triggers (with `Mainevt.gp` CG popups + live `Message.gp` Entry 4 dialogue) and the `saves/Savedata.gp` Save/Load shortcut directly into the `0x1EF7C` resident strategic main loop (`src/main.c`):

- **Historical Event Dialogue & CG Modal (`vm38cd_trigger_historical_event()`, `vm38cd_draw_event_modal()`)**:
  - Updated `vm38cd_trigger_historical_event()` to bind live scenario context via `vm38cd_hal_set_msg_context()` and decode authentic `Message.gp` Entry 4 historical event narration (`msg_id = 4000 + (evt_idx % 9) * 5`) through `0x2CCC2` (`28FD:3CF2 -> 28FD:3C7C`) into `DS:0x158A` / `vm->msg_last_text`.
  - Updated `vm38cd_draw_event_modal(const Vm38cd *vm, ...)` to render `vm->msg_last_text` in a dedicated bottom narration strip below the 160x128 `Mainevt.gp` CG frame.
  - Wired `0x1EF7C` resident `do_end_turn` to check `event_match_date((int)camp.year, (int)camp.month)` when no AI invasion intercepts the month, automatically decoding the `Mainevt.gp` CG, firing `vm38cd_trigger_historical_event()`, and opening `event_modal` (`event_return_to_res = true`) with seamless ESC return back into `0x1EF7C`.
- **Resident `saves/Savedata.gp` Save/Load Shortcut (`savedata_return_to_res`)**:
  - Expanded the `0x1EF7C` HUD bottom bar (`vm38cd_draw_resident_strat_hud()`) to 4 action buttons: `終了/次月`, `存/読(L)`, `切入口(TAB)`, and `退出(ESC)`.
  - Pressing `L` (`YPHZ_KEY_L`) or clicking `存/読(L)` inside `0x1EF7C` opens the 10-slot `saves/Savedata.gp` Save/Load modal (`savedata_return_to_res = true`); closing (`ESC`) or loading a slot syncs the restored `Scenario` into `Main.exe` RAM, re-enters `0x1EF7C`, re-selects `DS:0x91AE` via `18A6:5F9A`, and resumes the resident strategic HUD.
- **Self-Test & Regression**:
  - Added Test #27 (`resident_event_savedata_loop`) and Check #252 verifying `0x1EF7C` → historical event `evt_idx=0` (`Mainevt.gp` 160x128 CG + `Message.gp` Entry 4 dialogue) → `saves/Savedata.gp` slot 5 (index 4) export & reload → seamless `0x1EF7C` resume (`ev=1 cg=1 msg=1 sv=1 ld=1 ret_st=YIELD efc=1 ds91ae=30 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `252/252 PASS` in `tools/run_regression.sh`.


## 42. `0x1EF7C` Resident Submenu: Imperial Court / Diplomacy (`court_diplo_pcode`) & Officer Personnel / Reward Panels

Wired both the interactive **Officer Personnel / Reward** panel (`officer_modal`) and the **Imperial Court / Diplomacy** panel (`court_modal`) directly into the `0x1EF7C` resident strategic submenu with live `Message.gp` dialogue and seamless round-trip return (`src/main.c`):

- **Resident Submenu Entry & Keyboard Shortcuts**:
  - Tab 2 (`人事`) Row 2 (`3:武将人事 [OFF]`, or shortcut `O` inside `0x1EF7C`) refreshes the selected castle's stationed officers and opens `officer_modal` with `officer_return_to_res = true`.
  - Tab 3 (`外交`) Row 2 (`3:朝廷外交 [CRT]`, or shortcut `I` inside `0x1EF7C`) ensures a non-self target clan and opens `court_modal` with `court_return_to_res = true`.
  - Closing `officer_modal` (`ESC` / `O`) or `court_modal` (`ESC` / `I`) syncs the updated `Scenario` back into `Main.exe` RAM (`vm38cd_map_scenario()`), re-enters `0x1EF7C` (`res_entry_idx = 1`), re-selects `sel_castle` via `18A6:5F9A` (`DS:0x91AE`), restores the active submenu tab (`2` or `3`), and resumes the resident strategic HUD.
- **Cooperative Yield Guard & Live `Message.gp` Dialogue**:
  - Both `vm38cd_exec_officer_action()` (`0x34DFE` / `0x35230` / `0x330FA` / `0x1C292`) and `vm38cd_exec_court_diplomacy()` (`0x21E34` / `0x2ADFE` / `0x18CDC`) now save/restore `vm->yield_on_event_poll`, `vm->enable_switch_w`, and `vm->enable_ret_quote` when invoked from `0x1EF7C`.
  - Both bind live scenario context via `vm38cd_hal_set_msg_context()` and decode authentic `Message.gp` dialogue through `0x2CCC2` (`28FD:3CF2 -> 28FD:3C7C`) into `DS:0x158A` / `vm->msg_last_text`.
- **Self-Test & Regression**:
  - Added Test #28 (`resident_court_officer_loop`) and Check #253 verifying `0x1EF7C` → Officer Reward (`0x34DFE`+`0x35230` + `Message.gp`) → `0x1EF7C` → Imperial Tribute & Diplomatic Gift (`0x21E34`+`0x18CDC` + `Message.gp`) → seamless `0x1EF7C` resume (`off=1 crt=1 dip=1 msg=1 ret_st=YIELD efc=1 ds91ae=0 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `253/253 PASS` in `tools/run_regression.sh`.


## 43. Resident Loop OPL2 BGM Track Routing (`0x1E070` / `0x1EF7C` / `0x214E8` / `event_modal` + Victory/Defeat & Seasons)

Wired full scene-driven YM3812 OPL2 BGM track routing and hardware sound effects across the entire resident playable loop (`src/main.c`):

- **Unified Resident BGM Resolver (`vm38cd_bgm_sync_for_resident_state()`)**:
  - Routes `title_modal` / `0x1E070` (`res_entry_idx == 0`) → `Opmusic.gp[1]` (Track `23`, `OPENING`).
  - Routes `0x1EF7C` (`res_entry_idx == 1`) & standard map across all 4 seasonal themes via `fmdrv_map_scene_for_month(camp.month)`: Spring (`0`), Summer (`1`), Autumn (`2`), Winter (`3`).
  - Routes `event_modal` (`Mainevt.gp` CG + `Message.gp` Entry 4) → `Music.gp[6]` (Track `6`, `EVENT`).
  - Routes `court_modal`, `officer_modal`, and `savedata_modal` → `Music.gp[4]` (Track `4`, `COUNCIL`).
  - Routes `0x214E8` `battle_modal` → `Music.gp[8]` (Track `8`, `BATTLE`, or Track `10`, `DUEL` when `duel_active`), switching automatically upon battle resolution to `Music.gp[12]` (`BAT_WIN`) on victory and `Music.gp[13]` (`BAT_LOSE`) on defeat/retreat.
  - Deduplicates track transitions and renders the live `BGM:T<nn> <LABEL>` indicator in the `0x1EF7C` bottom status bar, while triggering YM3812 OPL2 hardware SEs (`OPL2_SE_HORN` on battle entry, `OPL2_SE_FANFARE` / `OPL2_SE_SWORD` on battle outcome).
- **Self-Test & Regression**:
  - Added Test #29 (`resident_bgm_routing`) and Check #254 verifying `0x1E070` (`23`), 4-season `0x1EF7C` (`0/1/2/3` + dedup), `event_modal` (`6`), `court_modal` (`4`), `0x214E8` battle (`8`), victory (`12` + `OPL2_SE_FANFARE`), defeat (`13`), and live OPL2 PCM peak (`seasons=4/4 ev=6 crt=4 bat=8 win=12 lose=13 dedup=1 se=1 peak=4198`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `254/254 PASS` in `tools/run_regression.sh`.


## 44. `0x1EF7C` Campaign Ending Loop (Unification / Faction Fall + `Edmusic.gp` T24/T25 → `0x1E070` Return)

Closed the full end-to-end playable campaign loop (**`0x1E070` Title → `0x1EF7C` Strategy / Personnel / Court / Diplomacy → `0x214E8` Battle → `Mainevt.gp` Events → `saves/Savedata.gp` Save/Load → Unification / Defeat Ending (`Edmusic.gp` T24/T25) → `0x1E070` Title**) inside `src/main.c`:

- **Campaign Outcome Evaluation (`vm38cd_check_campaign_ending()`)**:
  - Scans live `Scenario` castle ownership after every `0x214E8` battle resolution and `0x1EF7C` monthly AI settlement.
  - Detects **National Unification (`VM38CD_END_UNIFIED`)** when `player_castles > 0 && enemy_castles == 0`, scoring the campaign via `event_eval_ending_variant()` across all 5 historical endings (`Kamakura`, `Heike`, `Asahi`, `Oshu`, `Unified`).
  - Detects **Faction Extinction (`VM38CD_END_DEFEAT`)** when `player_castles == 0`.
- **Ending Screen & `Edmusic.gp` Track 24/25 Routing (`vm38cd_draw_ending_modal()`, `vm38cd_bgm_sync_for_resident_state()`)**:
  - Decodes `Mainevt.gp` block `4` (128×128 unification CG) or block `5` (128×128 defeat CG), displays the bilingual ending banner, historical variant title, score/grade/months/castles, and live `Message.gp` epilogue box.
  - Routes OPL2 BGM automatically to `Edmusic.gp[0]` (Track `24`, `ENDING`) on unification and `Edmusic.gp[1]` (Track `25`, `DEFEAT`) on faction fall, with `OPL2_SE_FANFARE` / `OPL2_SE_SWORD`.
  - Pressing `ENTER` / `SPACE` / `ESC` or clicking resets cleanly back to `0x1E070` Title/Start Menu (`Opmusic.gp[1]` Track `23`).
- **Self-Test & Regression**:
  - Added Test #30 (`resident_ending_loop`) and Check #255 verifying unification (`var=Kamakura`, `trk_u=24`), faction fall (`def=1`, `trk_d=25`), `Mainevt.gp` `128x128` CG, live `Edmusic.gp` OPL2 PCM peak (`peak=3800`), and seamless `0x1E070` Title return (`ret_0x1e070=YIELD unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `255/255 PASS` in `tools/run_regression.sh`.


## 45. 9-Bit `Main.exe` P-Code Strategic/Battle Historical Events & Scrollable `CampaignChronicle` in `0x1EF7C`

Wired the 9 authentic `Main.exe` 38CD P-Code historical event triggers (`18A6:4478..4E49`) and the scrollable `CampaignChronicle` log directly into the `0x1EF7C` / `0x214E8` resident loop (`src/main.c`):

- **Strategic & Battle P-Code Event Triggers (`vm38cd_eval_battle_pcode_event()`, `event_check_strategic_pcode()`)**:
  - In `0x1EF7C` monthly settlement (`do_end_turn`), evaluates `event_check_strategic_pcode()` (`EVT_BIT_KISEGAWA`, `EVT_BIT_RETURN_KYOTO`, `EVT_BIT_KIYOMORI_DEATH`, `EVT_BIT_YOSHINAKA_KYOTO`) alongside date-based `Mainevt.gp` events, opening `event_modal` (`Mainevt.gp` CG + `Message.gp` Entry 4 dialogue) and recording the event in `res_chronicle`.
  - In `0x214E8` battle turns (`trigger_bat_cmd`), evaluates `event_check_battle_pcode()` (`EVT_BIT_FUJIKAWA`, `EVT_BIT_KURIKARA`, `EVT_BIT_ICHINOTANI`, `EVT_BIT_YASHIMA_FAN` — Yoshitsune `#1` + Nasu Yoichi `#40` boosting morale to 100, `EVT_BIT_ASARI_ARROW`), applying live morale deltas to `KassenState`, decoding `Message.gp` Entry 4 dialogue via `0x2CCC2`, playing `OPL2_SE_FANFARE`, and logging to `res_chronicle`.
- **Scrollable `CampaignChronicle` Modal (`C` key inside `0x1EF7C`)**:
  - Automatically logs campaign start, battle conquests/defenses, P-Code historical events, and campaign endings into `res_chronicle`.
  - Pressing `C` inside `0x1EF7C` opens `chronicle_modal` (`hud_chronicle_render(&res_chronicle, chronicle_scroll)`) with `UP`/`DOWN` scrolling and `ESC`/`C` seamless return back to `0x1EF7C` (`18A6:5F9A` `DS:0x91AE`).
- **Self-Test & Regression**:
  - Added Test #31 (`resident_pcode_events_chronicle`) and Check #256 verifying `EVT_BIT_KISEGAWA` (`0x0001`), `EVT_BIT_YASHIMA_FAN` (`0x0100`, morale `70->100`), `Message.gp` decoding, `CampaignChronicle` rendering (`entries=3`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `256/256 PASS` in `tools/run_regression.sh`.


## 46. `CampaignChronicle` Sidecar Persistence Synced with `saves/Savedata.gp` & QuickSave

Synchronized `CampaignChronicle` persistence cleanly across every save/load path in the `0x1EF7C` resident loop without altering `sizeof(Scenario) == 71274`, `YPHZSNAP` v3 (`72076` bytes), or the PC-98 binary `Savedata.gp` format (`src/main.c`):

- **Per-Slot & QuickSave Sidecar Helpers (`vm38cd_chronicle_slot_path()`, `vm38cd_chronicle_save_slot()`, `vm38cd_chronicle_load_slot()`)**:
  - Maps 10-slot `saves/Savedata.gp` slots to `<save_path>.s<01..10>.chronicle` (e.g., `saves/Savedata.gp.s05.chronicle`) and QuickSave to `vm38cd_quicksave.sav.chronicle`.
  - Gracefully falls back when loading legacy PC-98 `games/yphz/Savedata.gp` slots that have no sidecar file, initializing a fresh chronicle with a `"Loaded Slot S<nn> (YYYY/MM)"` entry.
- **Full Save/Load/Reset Wiring**:
  - Wired into `savedata_modal` Save (`exec_save`), Load (`exec_load`), QuickSave (`F5`), QuickLoad (`F9`), and Ending → `0x1E070` campaign reset (clearing `res_chronicle` & `pcode_evt_mask`).
- **Self-Test & Regression**:
  - Added Test #32 (`resident_chronicle_savedata_sync`) and Check #257 verifying 3-entry chronicle save & reload alongside `saves/Savedata.gp` slot 5 (`sv=1 ld=1 match=3/3`), missing-sidecar fallback (`fb=1`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `257/257 PASS` in `tools/run_regression.sh`.


## 47. `0x1EF7C` Officer Personnel Panel: Treasure / Famous Horse Bestowal & Confiscation (`treasure.c`)

Wired heirloom / famous horse bestowal (`treasure_grant`) and confiscation (`treasure_confiscate`) directly into the `0x1EF7C` Officer Personnel / Reward modal (`officer_modal`) with live P-Code execution, `Message.gp` dialogue, and `CampaignChronicle` logging (`src/main.c`):

- **4th Personnel Action (`4:家宝授与(+能)` / `4:家宝授予(+能)`) & Confiscation (`5:Conf`)**:
  - Expanded `vm38cd_draw_officer_modal()`'s right command list to 4 actions (`1:褒美(+忠)`, `2:徴兵(+兵)`, `3:移動->C#%02d`, `4:家宝授与(+能)`) and added `vm38cd_draw_officer_treasure_badge()` showing the clan vault count (`HEIRLOOMS:<N>`) and selected officer's active stat bonuses (`+L/+W/+I/+P`).
  - Added `vm38cd_exec_officer_treasure()`: selects an ungranted clan heirloom from `TreasureState` (`treasure_grant`), executes `0x34DFE` + `0x35230` under cooperative yield guard, applies `+15` loyalty into `0x556F` RAM and heirloom stat bonuses (`lead`/`war`/`intel`/`politics`, capped at 100), decodes live `Message.gp` dialogue via `0x2CCC2`, logs the bestowal into `CampaignChronicle`, and plays `OPL2_SE_CLICK`.
  - Pressing `5` inside `officer_modal` confiscates an heirloom held by the selected officer back to the clan vault (`treasure_confiscate`) and syncs loyalty to `0x556F` RAM.
- **Self-Test & Regression**:
  - Added Test #33 (`resident_officer_treasure`) and Check #258 verifying heirloom bestowal (`item=0`, `oid=188`, `bonus=16`), `Message.gp` decode (`msg=1`), confiscation (`conf=1`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `258/258 PASS` in `tools/run_regression.sh`.


## 48. `TreasureState` Sidecar Persistence, Clan-Elimination Heirloom Seizure & `Mainitem.gp` 64×64 Icons

Completed the full heirloom / famous horse lifecycle across `0x1EF7C` / `0x214E8` without altering `sizeof(Scenario) == 71274`, `YPHZSNAP` v3 (`72076` bytes), or PC-98 binary `Savedata.gp` layout (`src/main.c`):

- **Per-Slot & QuickSave `TreasureState` Persistence (`vm38cd_treasure_save_slot()`, `vm38cd_treasure_load_slot()`)**:
  - Saves/loads all 19 heirlooms (`TRv1` header + `owner_faction` / `owner_officer` pairs) to `<save_path>.s<01..10>.treasures` alongside 10-slot `saves/Savedata.gp` and to `vm38cd_quicksave.sav.treasures` alongside QuickSave (`F5`/`F9`).
  - Gracefully falls back to `treasure_init()` when loading legacy PC-98 `games/yphz/Savedata.gp` slots without a sidecar file.
- **Clan-Elimination Heirloom Seizure (`vm38cd_try_seize_eliminated_clan_treasure()`)**:
  - Wired into `0x214E8` battle completion (`vm_ks.finished && vm_ks.victory`): when the defeated faction holds 0 remaining castles, automatically seizes all of its remaining heirlooms via `treasure_seize()` into the victor's vault and logs the seizure into `CampaignChronicle`.
- **Authentic `Mainitem.gp` 64×64 Heirloom Icons (`vm38cd_draw_officer_treasure_badge()`)**:
  - Loads `games/yphz/Mainitem.gp` (`item_pack`) alongside `Mainevt.gp` and renders the selected officer's equipped heirloom (or first clan heirloom) icon in `officer_modal` next to the vault & stat-bonus bar.
- **Self-Test & Regression**:
  - Added Test #34 (`resident_treasure_seize_persist`) and Check #259 verifying clan-elimination seizure (`seized=2`), `TRv1` sidecar round-trip (`sv=1 ld=1 match=19/19`), missing-sidecar fallback (`fb=1`), `Mainitem.gp` `64x64` icon decode (`icon=64x64`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `259/259 PASS` in `tools/run_regression.sh`.


## 49. `0x214E8` Battle & Duel Heirloom / Famous Horse Modifiers

Wired equipped heirlooms (`TreasureState`) and famous horse (`名馬磨墨`, item 18) modifiers directly into the `0x214E8` battle resolution loop (`vm38cd_battle_step_vm`) and battle modal HUD (`vm38cd_draw_battle_modal`) without altering `sizeof(Scenario) == 71274` or `TreasureState` layout (`include/treasure.h`, `src/treasure.c`, `src/main.c`):

- **Modifier Calculation (`treasure_officer_battle_mod()`)**:
  - Aggregates equipped `lead_bonus`, `war_bonus`, `intel_bonus`, `has_famous_horse` (`TREASURE_ITEM_HORSE_SURUSUMI == 18`), and `has_famous_blade` (any equipped heirloom with `war >= 6`).
  - Computes `charge_dmg_pct` (`lead*2 + war*2 + (has_famous_horse ? 15 : 0)`, capped at `60%`), `duel_war_bonus` (`war + (has_famous_blade ? 4 : 0)`, capped at `+30`), and `retreat_loss_pct` (`0%` with `名馬磨墨`, else `clamp(10 - lead, 2, 10)%`).
- **`0x214E8` Combat, Duel & Retreat Integration (`vm38cd_battle_step_vm()`)**:
  - **Charge (`VM38CD_BAT_CHARGE`) & Volley (`VM38CD_BAT_VOLLEY`)**: Scales charge damage by `charge_dmg_pct`, grants `名馬磨墨` cavalry shock (`-15%` attacker casualties, `-5` extra wall defense), scales volley damage by `war + intel`, and applies defender heirloom mitigation/counterattack.
  - **Fire (`VM38CD_BAT_FIRE`) & Agitate (`VM38CD_BAT_AGITATE`)**: Adds `intel_bonus` to effective commander intelligence and extra wall fire damage.
  - **Duel (`VM38CD_BAT_DUEL`)**: Temporarily applies `duel_war_bonus` to attacker/defender `war` around `kassen_command(KASSEN_CMD_DUEL)` and immediately restores base `war` so persistent `Scenario` officer stats are never mutated.
  - **Retreat (`VM38CD_BAT_RETREAT`)**: Enforces pursuit casualties (`retreat_loss_pct`) for normal armies while granting **zero-casualty safe escape** (`last_att_loss = 0`, `+5` morale composure) when equipped with `名馬磨墨`.
  - **Battle Modal HUD (`vm38cd_draw_battle_modal()`)**: Displays an active gold heirloom modifier badge (`TR:C+<pct>% W+<w>` + `[HORSE]`/`[BLADE]`) on the left panel whenever the attacking commander carries battle heirlooms.
- **Self-Test & Regression**:
  - Added Test #35 (`resident_treasure_battle_duel_mod`) and Check #260 verifying charge boost (`chg=5000>3571`), blade duel modifier (`duel_w=+17`, `duel_d=149>60`, `war_rest=1`), famous-horse safe retreat (`ret=100->0`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `260/260 PASS` in `tools/run_regression.sh`.


## 50. `0x214E8` Interactive Duel Close-Up (`Hkumi.gp` / `Hikback.gp` / `Hikuchi.gp` 4-Branch Stances)

Wired the standalone interactive single-combat close-up modal (`duel_modal`) directly into the `0x214E8` resident battle interface (`src/main.c`):

- **PC-98 Duel Artwork & 36-Frame Stance Animation**:
  - Loads `games/yphz/Hkumi.gp` (`208x160` NPK), `games/yphz/Hikback.gp` (`288x176` NPK), and `games/yphz/Hikuchi.gp` (`36` 80×48 3-plane raw sprite frames via `raw_sprite_load_tile_bank_3plane`, freed across all 3 exit paths).
  - Maps the 4 authentic `Main.exe` (`0x5236c..0x5237b`) duel stances to their 9-frame animation slices: `1:肉弾 [MELEE]` (`0..8`), `2:弓矢 [ARCHERY]` (`9..17`), `3:特殊 [SPECIAL]` (`18..26`), and `4:防御 [GUARD]` (`27..35`).
- **Interactive 4-Branch Duel Exchange (`vm38cd_duel_exchange_vm()`)**:
  - Selecting `3:一騎討` inside `battle_modal` opens `duel_modal`, initializes `KassenDuelState`, sets `vm_ks.duel_active = true`, plays `OPL2_SE_HORN`, and routes OPL2 BGM to Track `10` (`DUEL`).
  - Each player stance choice (`1–4`, `UP/DOWN` + `ENTER`, or mouse click) invokes the `0x27226` duel P-Code hook, temporarily injects and cleanly restores `TreasureBattleMod.duel_war_bonus` around `kassen_duel_step()`, advances `duel_anim_tick`, and triggers branch-appropriate OPL2 SE (`OPL2_SE_ARROW` / `OPL2_SE_SWORD` / `OPL2_SE_FANFARE`).
  - On duel completion (`winner >= 0`), applies troop/morale/defense impact back into `KassenState` (and `kassen_apply_result` + `vm38cd_map_scenario` if decisive), and returns cleanly to `battle_modal` (routing OPL2 BGM back to Track `8` `BATTLE` or `12`/`13` on victory/defeat).
- **Close-Up HUD (`vm38cd_draw_duel_modal()`)**:
  - Renders `Hkumi.gp`/`Hikback.gp` backdrop, live `Hikuchi.gp` branch animation frame, attacker/defender HP bars with active `[BLADE]` `W+<n>` heirloom indicator, and the 4-branch rock-paper-scissors command selector.
- **Self-Test & Regression**:
  - Added Test #36 (`resident_duel_closeup_branches`) and Check #261 verifying `hkumi=208x160`, `hikback=288x176`, `frames=36(0,9,18,27)`, 3-exchange duel resolution (`ex=3 win=0 war_rest=1`), BGM routing (`bgm=10->8`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `261/261 PASS` in `tools/run_regression.sh`.


## 51. `0x214E8` Post-Siege Prisoner Disposition Modal (`kassen_resolve_prisoner`)

Wired the post-capture prisoner disposition workflow (`pow_modal`) directly into `0x214E8` castle-capture resolution (`src/main.c`):

- **Automatic Trigger on Castle Capture**:
  - Whenever a player offensive siege finishes in victory (`vm_ks.finished && vm_ks.victory && !vm_ks.player_defends`) — via regular siege commands (`CHARGE`/`VOLLEY`/`FIRE`/`AGITATE`/`AUTO`) or a decisive `duel_modal` victory — and the defending commander (`defender_officer`) is captured, `pow_modal` opens automatically and decodes the officer's authentic `Kaodata.gp` 64×80 portrait.
- **Disposition Execution (`vm38cd_exec_prisoner_action()`)**:
  - Supports all 3 `Main.exe` (`0x519fe..0x51b49`) actions via `kassen_resolve_prisoner()`: `1:登用する` (Recruit; refused when `loyalty >= 92`, otherwise joins victor at `loyalty = 60` in the captured castle), `2:釈放する` (Release; `+10` court prestige), and `3:首を切る` (Execute; `-15` court prestige, removes officer from active roster).
  - Updates `court_rank`, syncs officer state back into `0x556F` VM RAM (`vm38cd_map_scenario`), decodes an authentic `Message.gp` line via `0x2CCC2` under the cooperative yield guard, appends the outcome to `CampaignChronicle`, and plays action-specific OPL2 SE (`OPL2_SE_FANFARE` / `OPL2_SE_CLICK` / `OPL2_SE_SWORD`).
- **Prisoner Modal HUD (`vm38cd_draw_pow_modal()`)**:
  - Displays the captured officer's portrait, `LEAD`/`WAR`/`INT`/`POL`/`LOY` stats, recruitability indicator (`LOY >= 92` warning), current court prestige, 3 interactive disposition buttons (keyboard `1–3`, arrows+Enter, or mouse click), and status bar.
- **Self-Test & Regression**:
  - Added Test #37 (`resident_prisoner_disposition`) and Check #262 verifying high-loyalty refusal (`ref=1`), recruit (`rec=1`), release/execute prestige transitions (`prest=110->95`), chronicle logging (`chron=3`), `Message.gp` decode (`msg=1`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `262/262 PASS` in `tools/run_regression.sh`.


## 52. `0x214E8` Three-Stage Siege Progression & Castle Defense Visual Feedback

Refined the three-stage siege progression (`外曲輪` → `城門` → `本丸`) and castle defense feedback inside `0x214E8` (`src/main.c`):

- **Stage-Transition Audio, `Message.gp` Dialogue & Chronicle (`vm38cd_handle_siege_stage_transition()`)**:
  - Evaluates `kassen_siege_stage_eval()` immediately after every defense-reducing action (including `CHARGE` + `GYORIN` / `名馬磨墨` wall damage and `duel_modal` completion).
  - On **Outer Wall → Castle Gate (`defense <= 66%`)**: plays `OPL2_SE_HORN`, decodes a `Message.gp` breach line via `0x2CCC2` under the cooperative yield guard, logs `"Siege C#<id>: CASTLE-GATE breached"` into `CampaignChronicle`, and surfaces `"STAGE->城門突破!"`.
  - On **Castle Gate → Inner Keep (`defense <= 33%`)**: applies the defender `+10` desperate-stand morale boost, plays `OPL2_SE_FANFARE`, decodes `Message.gp`, logs `"Siege C#<id>: INNER-KEEP breached"` into `CampaignChronicle`, and surfaces `"STAGE->本丸決戦! DEF MOR+10"`.
- **Castle Defense Gauge & 3-Stage Breadcrumb (`vm38cd_draw_battle_modal()`)**:
  - Adds a segmented 3-tier castle defense progress bar (`220x8`) with `33%` (`本丸`) and `66%` (`城門`) threshold tick marks, live defense percentage readout, and stage-dependent color coding (green `外曲輪`, gold `城門`, red `本丸`).
  - Renders a live `1:外曲輪 > 2:城門 > 3:本丸` stage stepper directly above the combat log so the active siege phase is readable at a glance.
- **Self-Test & Regression**:
  - Added Test #38 (`resident_siege_three_stage_hud`) and Check #263 verifying both stage transitions (`trans=2`), SE routing (`se=1->4`: `OPL2_SE_HORN` → `OPL2_SE_FANFARE`), inner-keep morale boost (`mor=+10`), `Message.gp` decode (`msg=1`), chronicle entries (`chron=2`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `263/263 PASS` in `tools/run_regression.sh`.


## 53. `0x1EF7C` Real-Time Army March & Naval Route Visualization on `Mainmap.gp`

Upgraded the `0x1EF7C` strategy map overlay with automatic land-vs-naval route classification, real-time animated army/fleet march tokens, and AI invasion threat vectors (`src/main.c`):

- **Pixel-Grounded Naval Route Classifier (`vm38cd_is_naval_route()`)**:
  - Samples 24 interior points along each castle-to-castle connection on the live `1696×360` `Mainmap.gp` buffer against the calibrated ocean palette index (`map_px[0]`), classifying crossings with `>= 5` open-water samples as **Naval Routes (`水軍航路`)** (`29` naval routes & `43` land routes across the 39-castle `Sndata.gp` graph).
- **Real-Time Animated Route & Fleet Renderer (`vm38cd_draw_animated_route()`, `vm38cd_draw_map_routes_and_armies()`)**:
  - Draws animated dashed **Land March Routes** (gold/white with marching samurai banner token) and animated **Naval Sea Lanes** (cyan wave-patterned line with gliding ship hull + white triangular sail + wake trail).
  - Automatically populates `Vm38cdMapMarch` threat vectors from `ai_rep.pending` during monthly AI turns, rendering pulsing red enemy invasion paths and moving enemy army/fleet tokens on the map.
  - Displays a live route telemetry strip at the bottom-left of the map (`ROUTE C#<src>->C#<tgt> [LAND | NAVAL <pct>%] THREAT:<n>`) and drives smooth frame-paced animation (`map_march_tick`) while viewing the `0x1EF7C` map.
- **Self-Test & Regression**:
  - Added Test #39 (`resident_map_march_naval_routes`) and Check #264 verifying live `Mainmap.gp` classification (`land=43 naval=29`), animated token movement (`drawn=3 moved=1`), AI threat overlay, and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `264/264 PASS` in `tools/run_regression.sh`.

## 54. `0x1EF7C` Naval Route -> `0x214E8` Sea Battle Integration (Auto Water Terrain, Taira Suigun Bonus & Fire-Ship HUD)

Linked the `Mainmap.gp` naval route classifier (`vm38cd_is_naval_route()`) directly into `0x214E8` battle launches across player sorties, AI monthly invasions, and direct map sieges (`src/main.c`):

- **Automatic Sea-Battle Terrain & Suigun Initialization (`vm38cd_is_naval_master_faction()`, `vm38cd_is_naval_battle_active()`, `vm38cd_apply_naval_battle_setup()`)**:
  - Recognizes **Taira Clan (`平家`, Faction 0)** and **Kono Setouchi Suigun (`河野氏`, Faction 11)** as naval master factions without altering `KassenState`, `KassenGridState`, or `Scenario` layouts.
  - Whenever a battle launches across a classified naval route (`vm38cd_is_naval_route() == true`), switches `ks->bg = 3`, marks all 12 `KassenGridState` squads (`units[0..11].naval = true`), grants `+10` opening morale to Suigun factions, appends `"NAVAL[SUIGUN +20%] SEA BATTLE"` / `"NAVAL SEA BATTLE [WATER ARENA]"` to the battle log, and tags completed battles as `"Naval Battle"` in `CampaignChronicle`.
- **Sea-Battle Combat & Fire-Ship Modifiers (`vm38cd_battle_step_vm()`)**:
  - **Suigun Mastery**: During active sea battles, Taira/Kono attackers deal `+20%` damage and take `-15%` self-casualties on `CHARGE` / `VOLLEY`; Suigun defenders receive `-15%` damage and deal `+20%` counter-attack casualties.
  - **Fire Ships (`火船`)**: On sea battles, `VM38CD_BAT_FIRE` automatically switches from land fire to Fire-Ship tactics (`+20%` base damage, plus an additional `+15%` for Suigun attackers) with `FSHIP[SUIGUN]` combat telemetry.
- **Sea-Arena Minimap & Water-Battle HUD (`vm38cd_draw_battle_modal()`)**:
  - Switches the `20×16` tactical minimap to a coastal sea-battle arena (landing beach, open water with wave crests, shoal islets, and coastal keep) titled `海戦図[水軍]`.
  - Highlights the battle header in cyan (`海戦・水軍+20%` / `海戦`), displays a live `SUIGUN ATT+20%` / `SUIGUN DEF+20%` / `SEA:FSHIP+20%` indicator strip, and dynamically relabels command #4 from `4:火計[計]` to `4:火船[海]`.
- **Self-Test & Regression**:
  - Added Test #40 (`resident_naval_battle_handoff`) and Check #265 verifying automatic sea-battle setup (`bg=3 units=12 mor=70->80`), Taira Suigun charge advantage (`chg=4285>3571`), Fire-Ship resolution (`fship=17`), sea-arena HUD rendering, and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `265/265 PASS` in `tools/run_regression.sh`.

## 55. `0x214E8` Naval Fleet Composition & 6-Turn Tidal Current Modifiers

Expanded the `0x214E8` sea-battle layer with historical Genpei fleet ship classes and a Dan-no-ura-inspired 6-turn tidal current cycle without changing `Scenario`, `KassenState`, or `KassenGridState` layouts (`src/main.c`):

- **Naval Fleet Composition (`vm38cd_naval_fleet_class()`, `vm38cd_naval_fleet_counter()`)**:
  - Pressing `F` during a sea battle cycles between 3 ship classes (`att_form % 3`):
    - **関船 (`SEKIBUNE`)**: boarding/charge specialist (`+18%` `CHARGE` damage, `-10%` self-casualties); counters **小早 (`KOHAYA`)**.
    - **安宅船 (`ATAKEBUNE`)**: armored flagship archer deck (`+18%` `VOLLEY` damage, `-12%` self-casualties); counters **関船 (`SEKIBUNE`)**.
    - **小早 (`KOHAYA`)**: agile scout & fire-ship flotilla (`+25%` Fire-Ship `FIRE` damage, `+5` extra morale shock, halved retreat pursuit casualties); counters **安宅船 (`ATAKEBUNE`)**.
  - Fleet triangle matchup applies `+15%` offense / `-8%` self-casualties on advantage (`ADV+15%`) and `-12%` offense on disadvantage (`DIS-12%`).
- **6-Turn Tidal Current Cycle (`vm38cd_naval_tide_phase()`, `vm38cd_handle_tide_shift()`)**:
  - Cycles deterministically with `ks->turn % 6`:
    - **潮止まり (`SLACK`, turns `0, 3`)**: calm neutral current (`+5%` `VOLLEY` accuracy).
    - **順潮 (`FLOW+15%`, turns `1, 2`)**: current sweeps toward defender (`+15%` attacker damage on `CHARGE`/`VOLLEY`/`FIRE`, `-10%` attacker self-casualties).
    - **逆潮 (`EBB-12%`, turns `4, 5`)**: current reverses toward attacker (`-12%` attacker damage, `+15%` attacker self-casualties; softened to `-6%` / `+8%` for Taira/Kono Suigun masters).
  - Phase transitions trigger `vm38cd_handle_tide_shift()` (`TIDE SHIFT -> FLOW / EBB / SLACK` log entry + `OPL2_SE_HORN` alert).
- **Sea-Battle Minimap & HUD (`vm38cd_draw_battle_modal()`)**:
  - Drifts wave crests across the `20×16` coastal arena in the active tidal direction, displays the live fleet matchup (`FLT:SEKIBUNE vs ...`), shows a color-coded `TIDE:FLOW +15%` / `TIDE:EBB -12%` / `TIDE:SLACK 0%` indicator, and updates the control hint to `1-7 F:Fleet A:Au`.
- **Self-Test & Regression**:
  - Added Test #41 (`resident_naval_fleet_tide_mod`) and Check #266 verifying fleet triangle (`tri=3/3`), Sekibune charge edge (`flt_chg=4844>1833`), Kohaya fire-ship edge (`koh_fs=62>57`), tidal `FLOW` vs `EBB` damage & casualty swing (`tide_chg=5000>4262`, `tide_aloss=318<522`), tide-shift alerts (`shifts=2`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `266/266 PASS` in `tools/run_regression.sh`.

## 56. Historical Naval Battle Events (Dan-no-ura / Yashima / Mizushima / Itsukushima) & Dedicated OPL2 BGM Routing

Added historical naval battle recognition, exclusive battle events, `Mainevt.gp` CG preloading, and dedicated `Music.gp` OPL2 BGM track routing inside `0x214E8` (`src/main.c`), alongside aligning `vm38cd_is_naval_master_faction()` to the exact `Sndata.gp` Suigun faction IDs (`1=平氏`, `11=熊野別当`, `12=伊予河野氏`):

- **Historical Sea-Battle Recognition & Events (`vm38cd_match_hist_naval_battle()`, `vm38cd_eval_hist_naval_event()`)**:
  - **壇ノ浦海戦 (`VM38CD_HNAV_DAN_NO_URA`, Shimonoseki `#8` ↔ Hikoshima `#3`)**: Triggers *Dan-no-ura Tide Reversal & Kumano Defection* (`att_morale +15`, `def_morale -20`, `OPL2_SE_FANFARE`, `Mainevt.gp[5]`, `Message.gp` `0x2CCC2` decode, `CampaignChronicle` entry).
  - **屋島海戦 (`VM38CD_HNAV_YASHIMA`, Yashima `#6`)**: Triggers *Nasu no Yoichi Fan Shot* (`att_morale +15`, `def_morale -12`, `OPL2_SE_FANFARE`, `Mainevt.gp[4]`).
  - **水島海戦 (`VM38CD_HNAV_MIZUSHIMA`, Bitchu `#12` / Bingo `#11`)**: Triggers *Taira Chained Fleet & Solar Eclipse* (Suigun `+15` morale / opponent `-15` morale, `OPL2_SE_HORN`, `Mainevt.gp[3]`).
  - **厳島海戦 (`VM38CD_HNAV_ITSUKUSHIMA`, Itsukushima `#10` / Iyo `#4`)**: Triggers *Setouchi Suigun Clash* (`att_morale +12`, `OPL2_SE_HORN`, `Mainevt.gp[4]`).
  - Deduplicated via `hist_naval_evt_mask` so each historical naval event fires once per campaign; `vm38cd_draw_battle_modal()` renders the matched historical battle title (`壇ノ浦海戦` / `屋島海戦` / `水島海戦` / `厳島海戦`) directly in the header.
- **Dedicated Sea-Battle OPL2 BGM Routing (`vm38cd_bgm_sync_for_resident_state()`)**:
  - Routes decisive historical sea battles (Dan-no-ura / Yashima / Mizushima) to **`Music.gp[9]` (`NAVAL_HIST`)**, general/Setouchi sea battles (`ks->bg == 3`) to **`Music.gp[11]` (`NAVAL_SEA`)**, and preserves standard land battles on **`Music.gp[8]` (`BATTLE`)** and duels on **`Music.gp[10]` (`DUEL`)** without changing `FMDRV_SCENE_COUNT == 10`.
- **Self-Test & Regression**:
  - Added Test #42 (`resident_hist_naval_events_bgm`) and Check #267 verifying OPL2 BGM routing (`dan=T9 sea=T11 land=T8`, live PCM `peak=3716`), 3 historical naval events + dedup (`evts=3 chron=3`), Dan-no-ura morale swing (`mor=80->95`), `Mainevt.gp[5]` CG decode (`128x128`), and seamless `0x1EF7C` resume (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `267/267 PASS` in `tools/run_regression.sh`.

## 57. Decompiled `Open.exe` & `End.exe` Authentic Opening/Ending Storyboard Player

Reverse-engineered the two unpacked Microsoft C 7.0 16-bit DOS PC-98 cutscene executables (`games/yphz/Open.exe`, `79,605` B, `_main` at `0310:6566`; `games/yphz/End.exe`, `92,121` B, `_main` at `0358:6E12`) and replaced the linear block stepper in `include/movie.h` / `src/movie.c` with their authentic multi-act storyboard engines (full disassembly reference in `docs/decompiled/OPEN_END_EXE_DECOMPILED.md`):

- **Embedded PC-98 Header Palettes & 640×400 Layered Canvas (`src/movie.c`)**:
  - Parses the raw 48-byte PC-98 `[B,R,G]` 4-bit palettes directly from `Opendat.gp` (`41` palettes at `0x000..0x7B0`) and `Enddat.gp` (`14` palettes at `0x000..0x2A0`), applying fixed-point `0..256` brightness fades and palette cycling via `movie_apply_palette()` without `<math.h>`.
  - Composites paired top/bottom (`640×200`, `576×176`) and left/right (`320×400`) backdrops plus transparent-zero cutout overlays onto an indexed `640×400` offscreen canvas (`MovieState.canvas`).
- **`Open.exe` 4-Act Storyboard (`Opendat.gp`, 52 blocks, 41 palettes)**:
  - **Act 1 (`0x94D6`)**: `blk[0]+[1]` (`PAL[0..7]` cycle), `blk[2]+[3]` + `blk[18]` calligraphy (`PAL[8..15]`), `blk[4]+[5]` (`PAL[16]`).
  - **Act 2 (`0x94F0`)**: L/R `blk[12]+[13]` backdrop + 15-frame `344×192` animation `blk[19..33]` + vertical calligraphy strips `blk[14..17]`.
  - **Act 3 (`0x950E`)**: `blk[6]+[7]` (`PAL[17]`) + sequential cutouts `blk[34]@(360,56)`, `blk[35]@(16,152)`, `blk[36]@(184,184)` + `PAL[18..24]` cycle.
  - **Act 4 (`0x9528`)**: `blk[8]+[9]` + `blk[37..39]@(72,64)` (`PAL[25..28]`), `blk[10]+[11]` + `blk[40]@(280,176)` + `blk[41]@(160,152)` (`PAL[29..32]`), and title finale `blk[42]+[43]` + overlays `blk[44..51]` (`PAL[33..36]` → `PAL[37..40]`).
- **`End.exe` 6-Act Storyboard (`Enddat.gp` 84 blocks / 14 palettes + `Logo.gp`)**:
  - **Act 1 (`0x8856`)**: Framed `576×352` scene `blk[9]@(32,24)` + `blk[10]@(32,200)` (`PAL[9]`).
  - **Acts 2–4 (`0x8E86` / `0x9916` / `0x9A20`)**: Full-screen `blk[0]+[1]` / `blk[2]+[3]` / `blk[4]+[5]`, epilogue vignettes `blk[11..23]`, 10-frame `64×64` emblem `blk[30..39]`, `640×16` frame bars `blk[42..43]`, and vertical staff roll `blk[40..51,68..83]`.
  - **Act 5 (`0x9FAE`)**: 3 faction-matched ending variants (`DGROUP+0x05D0..0x0600`) at `(32,24)` / `(32,200)` — Variant 0 Minamoto (`blk[24]+[25]`, `PAL[11]`), Variant 1 Taira (`blk[28]+[29]`, `PAL[13]`), Variant 2 Other (`blk[26]+[27]`, `PAL[12]`).
  - **Act 6 (`0xA0EA`)**: KOEI Logo finale loading `Logo.gp` `blk[0]@(216,96)` (`208×112`) + `blk[1]@(184,224)` (`272×104`).
- **Resident Loop Integration & Self-Test**:
  - Wired `O` in the resident SDL2 loop to replay `Open.exe` (`Opmusic.gp`) and `M` on the ending screen (plus `--unified`) to play the faction-matched `End.exe` finale (`Edmusic.gp`), cleanly restoring `Mainpal.pld` on skip/completion.
  - Added Test #43 (`resident_open_end_storyboard`) and Check #268 verifying `open=41p/4a/nz=67330`, `end=14p/6a/logo=1/var=1/lnz=10849`, and seamless `0x1E070` resident return (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `268/268 PASS` in `tools/run_regression.sh`.

## 58. Decompiled `Fmdrv.com` Native OPL2 Driver Details (Attenuation, 5-Wave Software LFO, Portamento & Master Fade)

Completed full static disassembly of `games/yphz/Fmdrv.com` (`4,774` B KOEI DOS TSR, `"Sound Blaster BGM Driver Version 1.00"`, `INT 66h` — noting this DOS/V release uses `Fmdrv.com` OPL2 rather than PC-98 `Fm26.com`/`Fm86.com`) and restored all remaining driver subsystems in `include/fmdrv.h` and `src/fmdrv.c` (full reference in `docs/decompiled/FMDRV_COM_DECOMPILED.md`):

- **Exact `0xF0` Attenuation Volume (`0x0A3B..0x0A9E`)**:
  - Corrected `0xF0` from inverted loudness to authentic attenuation (`0` = loudest .. `127` = silent, default `0x0E`), summing `ch->volume + pl->fade_atten` clamped to `127`, shifting right 1 (`0..63`), and adding `lfo_tl_mod[op]` while preserving `KSL` (`patch[5+op] & 0xC0`).
- **5-Waveform Software LFO (`0xF8`/`0xF9` + Patch Bytes `p[12..21]`, `0x0E1E..0x105D`)**:
  - Fixed `0xF8` / `0xF9` from mistakenly toggling `tie_mode` to their true `Fmdrv.com` functions (`0x0BB5` LFO ON / `0x0BCA` LFO OFF with base pitch & TL restoration).
  - Implemented all 5 KOEI LFO waveforms (`0x0EC4`: Sawtooth, Square, Triangle, Sample & Hold PRNG `0x383`, One-Shot Ramp), LFO delay (`(p[20] - 1) * 4`), pitch vibrato using the exact 16-entry `0x0724` PMS table (`0x004C..0xEA08`), and per-operator amplitude tremolo (`p[17..19]`).
- **Pitch Bend / Portamento (`0xF6`/`0xF7`, `0x0B3F..0x0BB4`) & OPL2 `0xBD` Depth (`0xEE`/`0xEF`)**:
  - Implemented tick-based (`0xF7`) and tempo-scaled (`0xF6`) portamento using the exact 13-semitone table at `0x070A` (`0x0000..0x7FFF`), plus `0xEE` (bit 7 AM Depth) and `0xEF` (bit 6 VIB Depth) writes to OPL2 register `0xBD`.
- **Master Fade-Out (`fmdrv_start_fade()`, `0x105E..0x10FD`) & Self-Test**:
  - Added smooth hardware-stepped master fade-out ramping `fade_atten` to `127` and halting playback cleanly.
  - Added Test #44 (`resident_fmdrv_lfo_porta_fade`) and Check #269 verifying real `Music.gp[10]` software LFO ticks (`lfo=1582`), portamento ticks (`porta=92`), peak `12116`, non-zero PCM output, and full fade-out completion (`fade=1(127)`), with `269/269 PASS` in `tools/run_regression.sh`.

## 59. Decompiled `Genpei.com` Shell Orchestrator, `Grpdrv.exe` (`INT 18h`), `DOSJP.COM` & `Install.exe`

Completed full static disassembly of the final four DOS binaries in `games/yphz/`, achieving 100% binary decompilation coverage across the entire 1994 KOEI *Genpei Gassen* DOS/V distribution (full reference in `docs/decompiled/GENPEI_GRPDRV_DECOMPILED.md`):

- **`Genpei.com` (`1,884` B, `Ver 1.0 1992-07-20 By S.Yoshida`)**:
  - Hooks `INT 24h` (`0x0706`), loads `FMDRV.COM` (`0x0735`) and `GRPDRV.EXE` (`0x0752`), executes `OPEN.EXE` (`0x06A3`) → `MAIN.EXE` (`0x06C9`) → `END.EXE` (`0x06E3`, triggered specifically when `MAIN.EXE` exits with `rc == 0`; `rc == 2` prints Shift-JIS OOM error at `0x05D3` and aborts), then invokes `GRPDRV.EXE` a second time (`0x06E9`) to self-uninstall `INT 18h`, calls `INT 66h AH=FFh` (`0x0745`) to unload `FMDRV.COM`, and restores `INT 24h` (`0x0722`).
  - Modeled as `Vm38cdShellPhase` / `genpei_shell_step()` in `src/main.c`.
- **`Grpdrv.exe` (`21,875` B, `GRAPHIC DRIVER V0.00 (c) KOEI`)**:
  - Self-toggling `INT 18h` VGA 640×480×16 (Mode 12h) planar TSR (`CS:001D` signature check at `0x529C`) with a 38-entry jump table (`CS:003D`, `AH=0x00..0x25`): Bresenham line (`0x3066`), clipped rect fill (`0x3489`), flood fill (`0x36B7`), planar BitBlt (`0x2A1D`/`0x2C2D`), RLE/LZ unpacker (`0x41EB`), VGA DAC fade (`0x2947`), `MS$KANJI` / `INT 15h AX=5000h` Kanji font service (`0x270F`/`0x2EA3`), `640×480` clipping clamp (`AH=0x1D`, `0x2E17`), and exact PC-98 `(B,R,G,I)` ↔ VGA `(B,G,R,I)` plane color remap table (`CS:0x22FA`, bit 1 ↔ bit 2 involution).
  - Implemented `grpdrv_remap_pc98_color()`, `grpdrv_set_clip_rect()`, and `grpdrv_pack_text_color()` in `src/main.c`.
- **`DOSJP.COM` (`3,871` B) & `Install.exe` (`21,731` B)**:
  - Documented `Dos-J Plus Ver. 1.1s [MJ]` XMS Kanji font TSR (`JIS.FNT` → `MS$KANJI`) and KOEI `INSTALL.EXE(DOS/V) Ver 1.0` (`A:INSTALL.SYS` floppy installer).
- **Self-Test & Regression**:
  - Added Test #45 (`resident_genpei_shell_grpdrv`) and Check #270 verifying all 3 `Genpei.com` execution paths (unification `rc=0`, normal quit `rc=1`, OOM abort `rc=2`), `Grpdrv.exe` self-toggling count (`toggle=2`), `CS:0x22FA` 16-color involution (`16/16`), `AH=0x1D` `[0..639, 0..479]` clipping, and `0x1E070` resident return (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `270/270 PASS` in `tools/run_regression.sh`.

## 60. Wave 20: Elimination of All 29 `th_ui_noop_void` Stub Thunks in `src/vm38cd_hal.c`

Replaced all 29 remaining `th_ui_noop_void` stub registrations in `src/vm38cd_hal.c` (`0` remaining) with real state-tracked C11 HAL implementations across 6 subsystems:

- **Window Lifecycle & Visibility (`CWin` / `CRect`, 6 thunks)**: `3B1A:19E8` (`cwin_dtor`), `3B1A:1B20` (`cwin_attach`), `3B1A:1566` (`crect_show`), `3B1A:167C` (`cwin_set_vis`), `3B1A:556A` (`cwin_clr_all`), `1055:1D6A` (`cas_win_clr`) now mutate real `DS` window visibility/link fields (`+0x06`, `+0x10`, `+0x11`), emit `VM38CD_UI_OP_BOX`/`CLEAR` ops, and forward to `hal_video`.
- **VRAM Sync, Cursor & Map Viewport (`6 thunks`)**: `3B1A:63E4` (`vram_reset`), `3B1A:088E` (`ui_cursor_rst`), `3B1A:43FA` (`cwin_sync43fa`), `3B1A:5686` (`vram_sync5686`), `1055:45A2` (`map_scroll_to` clamping to `[0..70]×[0..22]` in `vm->map_scroll_x/y`), and `1055:37F6` (`ui_map_bg37f6`).
- **Battle FX, Portrait Dialog, Banner & Formatted Text (`4 thunks`)**: `28FD:5912` (`bat_fx_anim` + OPL2 SE trigger), `4C33:7DCA` (`ui_port_dlg`), `28FD:689A` (`ui_map_banner`), and `1055:0704` (`ui_txt_fmt4` reading `DS:str_ptr` into `VM38CD_UI_OP_TEXT`).
- **Officer Position, In-Place List Sorting & Tile Marks (`3 thunks`)**: `3B1A:7D16` (`off_set_pos` writing `+0x40` castle byte), `43B3:15C8` (`list_sort_key` performing deterministic ascending/descending in-place sort on `0xFFFF`-terminated `DS` officer lists by leadership/war/int/pol/charm/loyalty/troops), and `18A6:1854` (`tile_clr_mark` clearing bit 1 at `0x5E51:tile*0x13+0x0D`).
- **Input Release, Tick Wait & DOS Disk Reset (`3 thunks`)**: `28FD:3748` (`ui_wait_rel`), `28FD:3794` (`ui_wait_ticks`), and `28FD:3672` (`dos_disk_rst` via `fflush(NULL)`).
- **Far-Segment Table Loaders (`7 thunks`)**: `18A6:26F0` (`0x5E51`), `3B1A:70C0` (`0x556F`), `43B3:16D8` (`0x5C5E`), `43B3:1F90` (`0x5C72`), `43B3:1FDC` (`0x5D2C`), `43B3:3240` (`0x5F81`), and `43B3:420A` (`0x5D31`) wired to `th_far_table_load` with `vm->hal_table_loads` tracking and on-demand `Scenario` sync.
- **Self-Test & Regression**: Added Test #46 (`resident_hal_real_thunks`) and Check #271 (`271/271 PASS`), zero warnings (`-Wall -Wextra -O2`).

## 61. V40 Bit-Exact `Main.exe` `mod07..mod10` AI & Diplomacy/Raid P-Code Alignment

Extracted and aligned 5 exact integer formulas directly from `docs/decompiled/mod07_seg2078.c`, `mod08_seg2078.c`, and `mod10_seg2078.c` into `include/ai.h`, `src/ai.c`, `include/turn.h`, and `src/turn.c`:

- **`ai_officer_competent_2078_43fa()` (`fn_2078_43FA` @ `0x24B7A`, `mod07`)**: Exact integer competence threshold `((loyalty + charm + lead) / 3) >= 50` matching `43B3:072A`, `43B3:0D12`, `43B3:07D8`.
- **`ai_unit_ap_2078_4660()` (`fn_2078_4660` @ `0x24DE0`, `mod08`)**: Exact strategic unit AP formula `ap = 8 - ((100 - morale) / 40)` plus `+1` if on a castle with skill flag (`43B3:136C`) or in field with commander `lead >= 80` (`43B3:07D8`).
- **`turn_diplomacy_war_penalty_2078_15f6()` (`fn_2078_15F6` @ `0x21D76`, `mod07`)**: Exact global war/infamy diplomacy penalty subtracting `((100 - hostility[f]) / 10) + 2` from every other active clan (`43B3:1B26`).
- **`turn_clan_inherit_diplomacy_2078_1798()` (`fn_2078_1798` @ `0x21F18`, `mod10`)**: Exact clan succession diplomacy row clone (`43B3:19D6` → `43B3:1AAC`) with self-relation forced to `100`.
- **`turn_army_raid_attrition_2078_656a()` (`fn_2078_656A` @ `0x26CEA`, `mod10`)**: Exact army raid/ambush formula retaining `(rand(16)+70)%` gold/rice, deducting `((100 - morale) >> 1) + 2`% troops and `((100 - morale) >> 2) + 2` morale, adding `rand(8)+3` attacker morale, and subtracting `10` diplomacy (`43B3:1B26`).
- **Self-Test & Regression**: Added Test #47 (`resident_mod07_10_pcode_formulas`) and Check #272 (`272/272 PASS`), zero warnings (`-Wall -Wextra -O2`).

## 62. V41 `Mainobj.gp` & `Mainstl.gp` Resident SDL2 Graphics Integration

Decoded and wired the final two previously unrendered original graphical asset packs (`games/yphz/Mainobj.gp` and `games/yphz/Mainstl.gp`) directly into the resident `--vm38cd-sdl` 640×400 PC-98 framebuffer (`src/main.c`):

- **`Mainobj.gp` (`24,544` B, 4-plane PC-98 raw sprite bank — 63× `24×32` tiles, referenced by `fn_31CA_5590` @ `0x37230`)**:
  - Loaded via `raw_sprite_load_tile_bank("games/yphz/Mainobj.gp", RAW_SPRITE_UNIT_W, RAW_SPRITE_UNIT_H, 64, &obj_bank)` in `run_vm38cd_sdl()`.
  - Implemented `vm38cd_blit_mainobj_sprite()` (PC-98 color-0 transparent key + viewport clipping) and `vm38cd_draw_mainobj_map_layer()` to render faction castle emblem/unit sprites on the selected castle and animated land-army / naval-fleet sprites along active march vectors over `Mainmap.gp`.
- **`Mainstl.gp` (`60,633` B, NPK016 13-block container — 12× `64×152` clan still pillars + 1× `520×168` wide strategic banner)**:
  - Loaded via `npk_load(&stl_pack, "games/yphz", "Mainstl.gp")` in `run_vm38cd_sdl()`.
  - Implemented `vm38cd_draw_mainstl_panel()` to decode and render the active faction's `64×152` still pillar in the bottom-right PC-98 viewport `(566, 276, 44, 96)`, with click-on-pillar or `F2` toggle for block 12's `520×168` wide strategic banner overlay.
- **Self-Test & Regression**:
  - Added Test #48 (`resident_mainobj_mainstl_render`) and Check #273 verifying `obj_tiles=63`, `obj_drawn>=3`, `obj_px>0`, `stl_blks=13`, `pillar=64x152`, `banner=520x168`, `stl_px>0`, and clean `0x1E070` resident yield (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `273/273 PASS` in `tools/run_regression.sh`.

## 63. V42 Bit-Exact `Main.exe` `mod11..mod15` Battle & Domestic P-Code Formulas

Audited `docs/decompiled/mod11_seg28FD.c` through `mod15_seg28FD.c` and aligned six additional tactical battle, army readiness, and domestic court formulas bit-exact in `src/kassen.c` and `src/turn.c`:

- **`fn_28FD_0494` (`0x29464`, `mod11`) → `kassen_stratagem_chance_28fd_0494()`**: `(intel >> 2) + (charm / 5)` with `+10%` bonus via `kassen_pct_u16()` (`3B1A:5A38`) when the tactician flag (`fn_2078_4A12`) is active.
- **`fn_28FD_0C22` (`0x29BF2`, `mod12`) → `kassen_supply_retreat_need_28fd_0c22()`**: Returns `1` when `total_troops < target_troops` under pressure or `total_troops < kassen_pct_u16(target_troops, 75)` (`3B1A:5A38`).
- **`fn_28FD_035E` (`0x2932E`, `mod13`) → `kassen_army_power_28fd_035e()`**: `kassen_weighted_avg_u16(avg_off_power, total_troops, training, cur_troops)` (`3B1A:5A4A`) `+ (unit_morale / 10) + 1` (`43B3:3A4C`).
- **`fn_28FD_0562` (`0x29532`, `mod13`) → `kassen_assault_chance_28fd_0562()`**: `(war >> 2) + (charm / 5)` with `+10%` bonus via `kassen_pct_u16()` (`3B1A:5A38`).
- **`fn_28FD_149E` (`0x2A46E`, `mod14`) → `turn_collect_elegance100_28fd_149e()`**: Walks a castle's officer roster (optionally skipping the lord per `3B1A:7F9A`) and collects every officer with `elegance == 100` (`43B3:0B08`) into a `-1`-terminated array.
- **`fn_28FD_0326` (`0x292F6`, `mod15`) → `kassen_officer_avg_power_28fd_0326()`**: Averages `lead + war + (SKILL_BIT_KIRYAKU ? 10 : 0)` across army officers and adds `1` (returning `1` if empty).
- **Self-Test & Regression**:
  - Added Test #49 (`resident_mod11_15_pcode_formulas`) and Check #274 verifying all 6 exact integer results (`strat=38 ret=1/0 avg=131 pow=120 aslt=42 eleg=2`) and clean `0x1E070` resident yield (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `274/274 PASS` in `tools/run_regression.sh`.

## 64. V43 Bit-Exact `Main.exe` `mod16..mod20` Economy, Development & Officer Qualification Formulas

Audited `docs/decompiled/mod16_seg28FD.c` through `mod20_seg31CA.c` and aligned seven domestic economy, fortification development, and officer qualification formulas bit-exact in `src/turn.c` and `src/ai.c`:

- **`fn_28FD_180E` (`0x2A7DE`, `mod16`) → `turn_clan_quota_28fd_180e()`**: Returns `0` if clan is inactive (`43B3:1EB6`), else `min(base_limit, clan_stat >> 3)` (`3B1A:596E`, `43B3:1B90`).
- **`fn_31CA_0068` (`0x31D08`, `mod17`) → `turn_castle_gold_to_rice_31ca_0068()`**: Market buy exchange `gained_rice = (gold_spent * 3) / 5` (`3B1A:5A0E`), deducting castle gold (`43B3:2746`) and adding rice (`43B3:27B4`).
- **`fn_31CA_0046` (`0x31CE6`, `mod18`) → `turn_castle_rice_to_gold_31ca_0046()`**: Market sell exchange `gained_gold = (rice_spent * 3) / 5` (`3B1A:5A0E`), deducting castle rice (`43B3:27E6`) and adding gold (`43B3:2714`).
- **`fn_31CA_0258` (`0x31EF8`, `mod18`) → `ai_officer_court_qual_31ca_0258()`**: Elite court qualification `(war + merit + elegance) >= 210` (`43B3:0886 + 0BB6 + 0B08`).
- **`fn_31CA_013E` (`0x31DDE`, `mod19`) → `ai_officer_civil_spec_31ca_013e()`**: Civil/tactician specialist check `(intel + elegance) >= 140` (`43B3:09D0 + 0B08`), excluding frontline-only commanders (`lead >= 70 && intel < 60`).
- **`fn_31CA_05A8` (`0x32248`, `mod20`) → `turn_castle_dev_gain_31ca_05a8()`**: Fortification/development gain `((gold_spent / 100) * officer_fame) / 100 + 1` (`3B1A:5A38`, `43B3:0A6C`), deducting gold (`43B3:2746`) and updating defense (`43B3:25BC`, clamped to `1000`).
- **`fn_31CA_1062` (`0x32D02`, `mod20`) → `ai_officer_commander_qual_31ca_1062()`**: Grand commander qualification `(war + lead + elegance) >= 210` (`43B3:0886 + 07D8 + 0B08`).
- **Self-Test & Regression**:
  - Added Test #50 (`resident_mod16_20_pcode_formulas`) and Check #275 verifying `quota=8 g2r=300 r2g=150 dev=9 qual=3/3` and clean `0x1E070` resident yield (`ret_st=YIELD efc=1 unh=0`).
  - Verified zero warnings (`-Wall -Wextra -O2`), `sizeof(Scenario) == 71274` unchanged, `games/yphz/` untouched, and `275/275 PASS` in `tools/run_regression.sh`.

## 65. V44 Bit-Exact `Main.exe` `mod21..mod26` Formulas (All 27 Modules `mod00..mod26` Aligned)

Completed the final sweep across `docs/decompiled/mod21_seg3B1A.c` through `mod26_seg544F.c`, aligning six core layout, formatting, battle-control, and DMA formulas bit-exact in `src/kassen.c` and `src/turn.c`:

- **`fn_3B1A_2E56` (`0x3DFF6`, `mod21`) → `kassen_grid_tiles_3b1a_2e56()`**: Tactical 32×32 grid coverage `cols = (w + 94) / 32`, `rows = (h + 78) / 32`, returning `cols * rows`.
- **`fn_3B1A_6814` (`0x419B4`, `mod22`) → `turn_fmt_u16_dec_3b1a_6814()`**: Unsigned base-10 integer formatter using `/ 10` and `% 10` (`0` emits `"0"`).
- **`fn_43B3_5150` (`0x48C80`, `mod23`) → `kassen_pick_subunit_43b3_5150()`**: Sub-unit selector `rand(unit_count - 1) + 1` skipping commander slot `0` (returns `0` when `unit_count <= 1`).
- **`fn_43B3_4BCC` (`0x486FC`, `mod24`) → `kassen_battle_rout_check_43b3_4bcc()`**: Battle rout/retreat check requiring `can_rout && my_units >= 3` and `(turn_mult * rand100) >= ((enemy_units * cmd_lead) >> 1)`.
- **`fn_4C33_20DC` (`0x4E40C`, `mod25`) → `kassen_prebattle_allowance_4c33_20dc()`**: Pre-battle council allowance upgrading `base_level` `0 → 2` in phase `3`, returning `4` when `base_level >= 2`.
- **`fn_544F_0D34` (`0x55224`, `mod26`) → `turn_dma_blocks_544f_0d34()`**: Returns `byte_len / 16` when active and `byte_len > 0`, else `0`.
- **Self-Test & Regression**:
  - Added Test #51 (`resident_mod21_26_pcode_formulas`) and Check #276 verifying `tiles=42(7x6) fmt=1185 sub=1..5 rout=1 allow=4 dma=16` and clean `0x1E070` resident yield (`ret_st=YIELD efc=1 unh=0`).
  - With V40 (`mod07..mod10`), V42 (`mod11..mod15`), V43 (`mod16..mod20`), and V44 (`mod21..mod26`) complete alongside earlier V9–V39 ports, **all 27 `Main.exe` P-Code modules (`mod00..mod26`)** now have verified bit-exact native C11 coverage (`276/276 PASS`).

## 66. V45 Live Integration of V40–V44 Bit-Exact Formulas into `ai.c`, `turn.c`, and `kassen.c`

Wired the verified V40, V42, V43, and V44 bit-exact `Main.exe` P-Code formulas directly into the active runtime execution paths while preserving `sizeof(Scenario) == 71274`, `FMDRV_SCENE_COUNT == 10`, and all prior regression invariants:

- **`src/ai.c`**:
  - `ai_do_domestic()` now uses `kassen_supply_retreat_need_28fd_0c22()` (`mod12`, `3B1A:5A38(cap, 75)`) for recruitment readiness.
  - `ai_run_turn()` and `ai_run_turn_original()` select commanders via `ai_pick_live_commander_v45()` (preferring `ai_officer_commander_qual_31ca_1062()` from `mod20`, then `ai_officer_competent_2078_43fa()` from `mod07`) and apply `turn_diplomacy_war_penalty_2078_15f6()` (`mod07`) on every launched AI invasion.
- **`src/turn.c`**:
  - `turn_run_month_cycle()` now executes `turn_clan_quota_28fd_180e()` (`mod16`), `turn_collect_elegance100_28fd_149e()` (`mod14`), `turn_fmt_u16_dec_3b1a_6814()` (`mod22`), and `turn_dma_blocks_544f_0d34()` (`mod26`) each simulated month.
- **`src/kassen.c`**:
  - `kassen_command()` now runs live `kassen_officer_avg_power_28fd_0326()` (`mod15`), `kassen_army_power_28fd_035e()` (`mod13`), `kassen_stratagem_chance_28fd_0494()` (`mod11`), `kassen_assault_chance_28fd_0562()` (`mod13`), `kassen_supply_retreat_need_28fd_0c22()` (`mod12`), and `kassen_battle_rout_check_43b3_4bcc()` (`mod24`).
  - `kassen_grid_ai_step()` now runs live `kassen_grid_tiles_3b1a_2e56()` (`mod21`), `kassen_prebattle_allowance_4c33_20dc()` (`mod25`), `kassen_pick_subunit_43b3_5150()` (`mod23`), and `ai_unit_ap_2078_4660()` (`mod08`) AP refresh.
- **Self-Test & Regression**:
  - Added `ai_live_formula_stats()`, `turn_live_formula_stats()`, `kassen_live_formula_stats()`, Test #52 (`resident_v40_44_live_integration`), and Check #277 (`277/277 PASS`).

## 67. V46: 1:1 Pure-C Decompilation Framework & Batch 1 (13/13 VM38CD Oracle Bit-Exact)

- Added `include/pcode_decomp.h`, `src/pcode_decomp.c`, and `docs/DECOMP_1TO1_ROADMAP.md` establishing the 1:1 pure-C decompilation registry (`PCODE_DECOMP_TOTAL_MAIN_FUNCS == 2118`) and automated bit-exact VM38CD differential oracle (`pcode_decomp_verify_oracle()` + `pcode_decomp_install_overrides()`).
- Translated and verified Batch 1 (**13/13 functions** across 7 modules: `mod00`, `mod08`, `mod10`, `mod15`, `mod18`, `mod23`, `mod24`) against original `Main.exe` bytecode over identical DGROUP + Sndata + `rng_state` + `event_flags` snapshots (FNV-1a 64-bit state hash + return value equality).
- Fixed a real 38CD interpreter bug caught by the Oracle in `src/vm38cd.c`: `INC_L` (`0x34..0x3D`) now saves the pre-increment value into `vm->tmp` before incrementing, matching `Main.exe` `INC_L` + `PUSH_TMP` (`out_arr[count++]`) semantics.
- Added Selftest #53 (`resident_v46_pcode_1to1_oracle`) and Regression Check #278 (`278/278 PASS`).

## 68. V47: 1:1 Pure-C Decompilation Batch 2 (25/25 VM38CD Oracle Bit-Exact)

- Audited `dispatch_call_target()` in `src/vm38cd.c` and added exact `nargs` resolution for `28FD:0326` (`0x292F6`), `28FD:17F0` (`0x2A7C0`), and `28FD:1700` (`0x2A6D0`), unblocking bit-exact execution of `28FD:035E` (`kassen_army_power`) and `28FD:180E` (`turn_clan_quota`).
- Disassembled original 48-byte 16-bit x86 `43B3:0000` (`0x43B30`) and registered `th_43b3_0000_off_in_clan` in `src/vm38cd_hal.c`.
- Added 12 new 1:1 pure-C functions in `src/pcode_decomp.c` (`28FD:1700`, `28FD:17F0`, `28FD:035E`, `28FD:180E`, plus 8 `mod24_seg43B3` data-layer functions `43B3:4742`, `4754`, `47B0`, `47BC`, `48AC`, `49CC`, `4D6A`, `5394`), bringing total verified 1:1 pure-C functions to **25 / 2,118** across **11 / 27 modules** (`pass=25/25 fail=0 inst=25`, `278/278 PASS`).

## 69. V48: 1:1 Pure-C Decompilation Batch 3 (43/43 VM38CD Oracle Bit-Exact)

- Added exact 1-arg `nargs` resolution for `mod24` internal `fl=0x0060` calls (`43B3:45BA`, `43B3:46CE`, `43B3:4742`, `43B3:4754`, `43B3:48BE`) in `src/vm38cd.c`.
- Added 18 new 1:1 pure-C functions in `src/pcode_decomp.c` (`mod24_seg43B3`: `4492`, `4516`, `4524`, `4546`, `4650`, `484C`, `485A`, `45BA`, `46CE`, `45A6`, `46BA`, `4394`, `4726`, `4960`, `4D54`, `5388`, `48BE`, `4940`), lifting `mod24_seg43B3` verified 1:1 coverage from `11/48` (`22.9%`) to **`29/48` (`60.4%`)** and total verified 1:1 pure-C functions to **43 / 2,118** across **11 / 27 modules** (`pass=43/43 fail=0 inst=43`, `278/278 PASS`).

## 70. V49: 1:1 Pure-C Decompilation Batch 4 (59/59 VM38CD Oracle Bit-Exact, `mod06` 100% Cleared)

- Added `43B3:4474` (`0x47FA4`) 1-arg `nargs` resolution in `src/vm38cd.c`.
- Added 16 new 1:1 pure-C functions in `src/pcode_decomp.c`, achieving the **first 100% cleared `Main.exe` module** (`mod06_seg18A6`: `18A6:0000`, `18A6:08B4`, `18A6:2E0E`, `18A6:6552` — `4/4 = 100%`), plus its exact dependency chain (`18A6:5D04` in `mod03`, `18A6:5D1A` in `mod02`, `43B3:4474` in `mod23`), and pure data/arithmetic/initializer functions in `mod01` (`1055:2458`, `1055:6558`, `1055:732A`), `mod16` (`28FD:0000`, `28FD:3D68`), and `mod25` (`4C33:20B2`, `4C33:20C8`, `4C33:6998`, `4C33:69AE`).
- Total verified 1:1 pure-C functions: **59 / 2,118** across **16 / 27 modules** (`pass=59/59 fail=0 inst=59`, `278/278 PASS`).

## 71. V50: 1:1 Pure-C Decompilation Batch 5 (86/86 VM38CD Oracle Bit-Exact, 27/27 Modules 100% Activated)

- Added 27 new 1:1 pure-C functions in `src/pcode_decomp.c` covering all 11 previously untouched `Main.exe` modules (`mod04`, `mod05`, `mod07`, `mod09`, `mod14`, `mod17`, `mod19`, `mod20`, `mod21`, `mod22`, `mod26`), including PC-98 640x400 screen dimension init (`31CA:5564`), modulo ring counter (`28FD:2910`), 32-bit field/global accessors (`2078:02C2`, `544F:0D28`, `544F:0D9E`, `544F:0E5E`), `CWin`/`CRect` setters & initializers (`3B1A:3376`, `3B1A:3C40`, `3B1A:3552`, `3B1A:3B72`, `3B1A:3022`, etc.).
- Total verified 1:1 pure-C functions: **86 / 2,118** across **27 / 27 modules (100% module activation)** (`pass=86/86 fail=0 inst=86`, `278/278 PASS`).

## 72. V51: 1:1 Pure-C Decompilation Batch 6 (111/111 VM38CD Oracle Bit-Exact, 100+ Milestone)

- Added 25 new 1:1 pure-C functions in `src/pcode_decomp.c` across `mod21_seg3B1A` (+7: `0350`, `3526`, `3794`, `3488`, `3494`, `6FEA`, `315A`), `mod22_seg3B1A` (+10: `0346`, `37DE`, `3244`, `0094`, `675E`, `677E`, `4218`, `4228`, `4238`, `3964`), and `mod26_seg544F` (+8: `0082`, `00E0`, `0DCE`, `0E4E`, `071A`, `0DBE`, `005C`, `04F2`).
- Crossed the **100+ verified 1:1 pure-C functions milestone**: **111 / 2,118 (5.24%)** across **27 / 27 modules (100% module activation)** (`pass=111/111 fail=0 inst=111`, `278/278 PASS`).

## 73. V52: 1:1 Pure-C Decompilation Batch 7 (127/127 VM38CD Oracle Bit-Exact, `mod24` 45/48 = 93.8%)

- Disassembled and registered 2 native 16-bit x86 helpers in `src/vm38cd_hal.c`: `18A6:2508` (`th_18a6_2508_ctor`, 47B C++ constructor allocating 314B filled with `0xFFFF`) and `43B3:7286` (`th_43b3_7286_side_troops`, 147B `BattleGrid::total_troops_plus1`).
- Added exact `nargs` resolution in `src/vm38cd.c` for `mod24` dtor/ctor/dialog callees (`1055:5B32`, `3B1A:3238/31AC/3488/3244/3458/350C`, `18A6:4F5A`, `2078:4AF4`, `43B3:44C4/459A`, `3B1A:39F8/2E3C/6F86/6972/3A12`).
- Added 16 new 1:1 pure-C functions in `src/pcode_decomp.c` for `mod24_seg43B3` (`44C4`, `459A`, `462A`, `46AE`, `4954`, `4736`, `4D48`, `43BC`, `43A8`, `44B0`, `45C6`, `47CA`, `4636`, plus the 3 core battle AI logic functions `43B3:4DD4` [40 insns], `43B3:5172` [83 insns], and `43B3:4BCC` [135 insns]).
- `mod24_seg43B3` reaches **45 / 48 (93.8%)** — 100% of all non-modal functions cleared (only 3 interactive modal dialog loops `43B3:4A50`, `43B3:51E6`, `43B3:537A` remain). Total verified 1:1 pure-C functions: **127 / 2,118 (6.00%)** across **27 / 27 modules** (`pass=127/127 fail=0 inst=127`, `278/278 PASS`).

## 74. V53: 1:1 Pure-C Decompilation Batch 8 (150/150 VM38CD Oracle Bit-Exact, `mod25` 21/29 = 72.4%)

- Disassembled and registered native 16-bit x86 helper `3B1A:187E` (`th_3b1a_187e_cwin_b13_bit1`, 20B) in `src/vm38cd_hal.c` and added exact `nargs` entries in `src/vm38cd.c` for `mod01`/`mod16`/`mod25` callees.
- Added 23 new 1:1 pure-C functions in `src/pcode_decomp.c` across `mod25_seg4C33` (+17 -> **21 / 29 = 72.4%**), `mod16_seg28FD` (+4 -> **7 / 20 = 35.0%**), and `mod01_seg1055` (+2 -> **5 / 18 = 27.8%**).
- Crossed the **150+ verified 1:1 pure-C functions milestone**: **150 / 2,118 (7.08%)** across **27 / 27 modules** (`pass=150/150 fail=0 inst=150`, `278/278 PASS`).

## 75. V54: 1:1 Pure-C Decompilation Batch 9 (160/160 VM38CD Oracle Bit-Exact, `mod25` 75.9%, `mod16` 50.0%, `mod01` 50.0%)

- Fixed a 38CD interpreter bug in `src/vm38cd.c`: `0x95` (`ADD_L16`) now indexes local frame slots by `* 2` (`vm->bp + (int)v * 2`, matching `0x97 ADD_L`), ensuring 16-bit local-variable addition (`1055:7786`, `1055:686A`) matches original `Main.exe`.
- Widened `PcodeDecompEntry.sample_args[4]` -> `sample_args[8]` in `include/pcode_decomp.h` (internal struct only) to support 5-arg and 7-arg Oracle verification entries.
- Disassembled and registered 6 native 16-bit x86 helpers in `src/vm38cd_hal.c` (`43B3:3AE8`, `43B3:429A`, `43B3:0EE2`, `3B1A:1822`, `43B3:707A`, `43B3:2ED6`) and added 4 `nargs` entries in `src/vm38cd.c` (`0x17CF4`, `0x17CD6`, `0x16DBA`, `0x3EDE0`).
- Added 10 new 1:1 pure-C functions in `src/pcode_decomp.c` across `mod25_seg4C33` (+1 -> **22 / 29 = 75.9%**), `mod16_seg28FD` (+3 -> **10 / 20 = 50.0%**), `mod01_seg1055` (+4 -> **9 / 18 = 50.0%**), and `mod00_seg1055` (+2 -> **6 / 197 = 3.0%**), reaching **160 / 2,118 (7.55%)** across **27 / 27 modules** (`pass=160/160 fail=0 inst=160`, `278/278 PASS`).

## 76. V55: 1:1 Pure-C Decompilation Batch 10 (200/200 VM38CD Oracle Bit-Exact, 200+ Milestone, `mod23` 43/70 = 61.4%)

- Added 17 `nargs=1` entries in `src/vm38cd.c` for `mod23` internal `fl=0x0060` destructors and cross-module destructor callees.
- Added 40 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#161..#200`, plus shared `decomp_scalar_dtor_helper`) sweeping `mod23_seg43B3` battle data accessors, 16/32-bit struct setters, `CRect`/string/free helpers, destructor forwarders, and scalar deleting destructors.
- `mod23_seg43B3` leaps from `3/70 (4.3%)` to **`43 / 70 (61.4%)`**; total verified 1:1 pure-C functions cross the **200+ milestone**: **`200 / 2,118 (9.44%)`** across **27 / 27 modules** (`pass=200/200 fail=0 inst=200`, `278/278 PASS`).

## 77. V56: 1:1 Pure-C Decompilation Batch 11 (227/227 VM38CD Oracle Bit-Exact, 10%+ Milestone at 10.72%, `mod26` 38/75 = 50.7%)

- Added 3 internal `nargs` entries in `src/vm38cd.c` for `mod26` (`544F:08DC`, `544F:05F2`, `544F:05B2`).
- Added 27 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#201..#227`) sweeping `mod26_seg544F` system stubs, status getters, DOS file close/lseek wrappers (`544F:08DC`, `0996`, `0AEA`, `0C2A`), stream/callback/timer helpers (`544F:0B02`, `0B62`, `0C46`, `0D0E`, `0DAA`, `0EB8`, `00EA`), and DMA block count calculator (`544F:0D34`).
- `mod26_seg544F` leaps from `11/75 (14.7%)` to **`38 / 75 (50.7%)`**; total verified 1:1 pure-C functions cross the **10% overall milestone**: **`227 / 2,118 (10.72%)`** across **27 / 27 modules** (`pass=227/227 fail=0 inst=227`, `278/278 PASS`).

## 78. V57: 1:1 Pure-C Decompilation Batch 12 (252/252 VM38CD Oracle Bit-Exact, 250+ Milestone at 11.90%, `mod17..mod20`)

- Added 25 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#228..#252`) sweeping domestic economy, officer attribute/qualification formulas, unit-slot accessors, and `CRect`/dialog initializers across `mod17_seg31CA` (+5 -> **8 / 87 = 9.2%**: `575C`, `2748`, `2758`, `3ACA`, `0068` `turn_castle_gold_to_rice`), `mod18_seg31CA` (+10 -> **11 / 104 = 10.6%**: `0A02`, `0A0C`, `1858`, `1862`, `2728`, `2732`, `2B52`, `19D4`, `19E6`, `219E`), `mod19_seg31CA` (+5 -> **7 / 92 = 7.6%**: `5720`, `5728`, `37E2`, `012E`, `44AC`), and `mod20_seg31CA` (+5 -> **7 / 33 = 21.2%**: `5372`, `031A`, `449A`, `3ADE`, `1062` commander qualification).
- Crossed the **250+ verified 1:1 pure-C functions milestone**: **`252 / 2,118 (11.90%)`** across **27 / 27 modules** (`pass=252/252 fail=0 inst=252`, `278/278 PASS`).

## 79. V58: 1:1 Pure-C Decompilation Batch 13 (302/302 VM38CD Oracle Bit-Exact, 300+ Milestone at 14.26%, `mod21` & `mod22`)

- Fixed `3B1A:3508` entry-point offset (`0x3E6ACu -> 0x3E6A8u`) caught by the VM Oracle and added 9 `nargs=1` destructor entries in `src/vm38cd.c` (`1055:5F8A`, `1055:6A28`, `1055:297E`, `1055:2458`, `3B1A:37FC/3A34/3C28/3C34/3CC0`).
- Added 50 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#253..#302`) sweeping `CWin`/UI base-class constructors (`3B1A:3B7E`, `3B1A:3458`, `3B1A:322A`), `CRect` initializers/forwarders, `CALL_VIRTUAL` wrappers, destructor forwarders, vtable+free destructor (`3B1A:3A50`), and 8 scalar deleting destructors across `mod21_seg3B1A` (+25 -> **`34 / 140 = 24.3%`**) and `mod22_seg3B1A` (+25 -> **`38 / 107 = 35.5%`**).
- Crossed the **300+ verified 1:1 pure-C functions milestone**: **`302 / 2,118 (14.26%)`** across **27 / 27 modules** (`pass=302/302 fail=0 inst=302`, `278/278 PASS`).

## 80. V59: 1:1 Pure-C Decompilation Batch 14 (323/323 VM38CD Oracle Bit-Exact, 15%+ Milestone at 15.25%, `mod22` 54/107 = 50.5%)

- Disassembled and registered native 16-bit x86 helper `3B1A:27AA` (`th_3b1a_27aa_cwin_base_dtor`, 14B `*(u16*)this = 0x5E4E`) in `src/vm38cd_hal.c` and added 9 `nargs=1` entries in `src/vm38cd.c` (`3B1A:32E6/32F2/3592/33DE/3D0A/6794`, `18A6:06D6/0856/0B0C`).
- Raised `VM38CD_MAX_NATIVES` from `512` to `3072` in `include/vm38cd.h` to give full headroom for all 2,118 P-Code native overrides alongside ~300 HAL thunks.
- Added 21 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#303..#323`), lifting `mod22_seg3B1A` to **`54 / 107 (50.5%)`** (8th module >= 50%) and `mod21_seg3B1A` to **`39 / 140 (27.9%)`**, crossing the **15% overall milestone**: **`323 / 2,118 (15.25%)`** across **27 / 27 modules** (`pass=323/323 fail=0 inst=323`, `278/278 PASS`).

## 81. V60: 1:1 Pure-C Decompilation Batch 15 (381/381 VM38CD Oracle Bit-Exact, 350+ Milestone at 17.99%, `mod07..mod15` +58)

- Added 58 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#324..#381`) sweeping strategy AI/diplomacy (`mod07..mod10`, +26) and battle/court (`mod11..mod15`, +32): `CRect` initializers and static-init forwarders, officer/clan predicate checks (`2078:5ADA`, `28FD:16F0`, `28FD:1846`), `MenuTable` initializer (`28FD:1CFA`), battle/court stream buffer & stack primitives (`28FD:3D52`, `28FD:39AA`, `28FD:3936`, `28FD:3978`), event dispatch (`2078:01A0`), and RNG helper (`28FD:2902`).
- Crossed the **350+ verified 1:1 pure-C functions milestone**: **`381 / 2,118 (17.99%)`** across **27 / 27 modules** (`pass=381/381 fail=0 inst=381`, `278/278 PASS`).

## 82. V61: 1:1 Pure-C Decompilation Batch 16 (402/402 VM38CD Oracle Bit-Exact, 400+ Milestone at 18.98%, +8 Native x86 HALs & `mod11..mod15` +21)

- Disassembled from `Main.exe` and registered 8 native 16-bit x86 helpers in `src/vm38cd_hal.c`: `43B3:1222` (`th_43b3_1222_off_unlink_item`), `43B3:11C4` (`th_43b3_11c4_off_append_item`), `18A6:27B2` (`th_18a6_27b2_court_clear_slot`), `43B3:0304` (`th_43b3_0304_off_clear_court`), `43B3:3278` (`th_43b3_3278_army_unit_cnt`), `43B3:33CA` (`th_43b3_33ca_unit_unlink_army`), `43B3:34CE` (`th_43b3_34ce_unit_reset`), and `43B3:0032` (`th_43b3_0032_off_in_clan_active`).
- Added 4 unconditional `nargs` entries in `src/vm38cd.c` (`0x2C966u` `28FD:3996`, `0x2C948u` `28FD:3978`, `0x2A6C0u` `28FD:16F0`, `0x2EFD6u` `28FD:6006`).
- Added 21 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#382..#402`) across `mod11` (+6 -> `17/75 = 22.7%`), `mod12` (+5 -> `11/69 = 15.9%`), `mod13` (+3 -> `11/84 = 13.1%`), `mod14` (+4 -> `10/80 = 12.5%`), and `mod15` (+3 -> `11/84 = 13.1%`), covering treasure transfers (`28FD:202A`), battle unit unlink/reset (`28FD:00EE`), court slot assignment & counting (`28FD:16AE`, `28FD:1828`), active clan officer scans (`28FD:1FDA`), and battle message stream formatting (`28FD:3996`, `28FD:39B8`).
- Crossed the **400+ verified 1:1 pure-C functions milestone**: **`402 / 2,118 (18.98%)`** across **27 / 27 modules** (`pass=402/402 fail=0 inst=402`, `278/278 PASS`).

## 83. V62: 1:1 Pure-C Decompilation Batch 17 (436/436 VM38CD Oracle Bit-Exact, 20% Milestone at 20.59%, `mod11..mod15` +34)

- Added 34 new 1:1 pure-C battle & court logic functions in `src/pcode_decomp.c` (`#403..#436`), lifting every module in `mod11..mod15` to >= 20%: `mod11` (+8 -> `25/75 = 33.3%`), `mod12` (+5 -> `16/69 = 23.2%`), `mod13` (+8 -> `19/84 = 22.6%`), `mod14` (+6 -> `16/80 = 20.0%`), and `mod15` (+7 -> `18/84 = 21.4%`).
- Covers clan elimination & successor selection (`28FD:166C`, `161A`, `1588`, `15FC`), castle/officer list scans (`28FD:13E4`, `1566`, `0ED2`, `0EAA`, `143A`, `2CCE`, `2F32`, `171E`), battle zero-troop & ratio checks (`28FD:0254`, `03D8`), battle HUD & dialog sizing (`28FD:545A`, `5478`, `5F3E`), and script stack/stream control (`28FD:3C50`, `3D44`).
- Crossed the **20% overall 1:1 pure-C decompilation milestone**: **`436 / 2,118 (20.59%)`** across **27 / 27 modules** (`pass=436/436 fail=0 inst=436`, `278/278 PASS`).

## 84. V63: 1:1 Pure-C Decompilation Batch 18 (471/471 VM38CD Oracle Bit-Exact, 22.24%, `mod11` >= 50% & `mod11..mod15` >= 25%)

- Added 8 unconditional P-Code `nargs` rules in `src/vm38cd.c` (`0x2CCC2u` `28FD:3CF2`, `0x2B8E0u` `28FD:2910`, `0x2A6EEu` `28FD:171E`, `0x2AD58u` `28FD:1D88`, `0x17CACu` `1055:775C`, `0x2C3D6u` `28FD:3406`, `0x2CA8Cu` `28FD:3ABC`, `0x2C97Au` `28FD:39AA`) and normalized `decomp_28fd_28f2` to `VM38CD_RET_VOID`.
- Added 35 new 1:1 pure-C battle & court logic functions in `src/pcode_decomp.c` (`#437..#471`), pushing **`mod11` to `38/75 (50.7%)`** (9th module >= 50%) and lifting all 5 modules in `mod11..mod15` to **`>= 25%`**: `mod11` (+13 -> `38/75 = 50.7%`), `mod12` (+2 -> `18/69 = 26.1%`), `mod13` (+5 -> `24/84 = 28.6%`), `mod14` (+4 -> `20/80 = 25.0%`), and `mod15` (+11 -> `29/84 = 34.5%`).
- Covers court rank promotion & treasure selection (`28FD:24D2`, `35B6`), officer stat mentorship & sorting (`28FD:0FCC`, `2BF4`, `342E`, `3406`, `33DE`, `16BE`), message script arithmetic & formatting (`28FD:3AC6`, `3962`, `5D1E`, `77C2`, `3232`), and battle/duel turn loops (`28FD:029C`, `0DA6`, `4126`, `2E78`, `2E96`).
- Verified **`471 / 2,118 (22.24%)`** across **27 / 27 modules** (`pass=471/471 fail=0 inst=471`, `278/278 PASS`).

## 85. V64: 1:1 Pure-C Decompilation Batch 19 (509/509 VM38CD Oracle Bit-Exact, 500+ Milestone at 24.03%, `mod12..mod15` +38)

- Registered 2 native 16-bit unit-resource setter HALs in `src/vm38cd_hal.c` (`43B3:3722` `unit_set_gold`, `43B3:37BC` `unit_set_food`, clamping to `5000u`) and added 1 unconditional P-Code `nargs` rule in `src/vm38cd.c` (`0x3E358u` `3B1A:31B8`).
- Added 38 new 1:1 pure-C battle, court diplomacy, and CWin UI functions in `src/pcode_decomp.c` (`#472..#509`): `mod12` (+12 -> `30/69 = 43.5%`), `mod13` (+11 -> `35/84 = 41.7%`), `mod14` (+7 -> `27/80 = 33.8%`), and `mod15` (+8 -> `37/84 = 44.0%`).
- Covers the full 4-action AI court/diplomacy suite (`28FD:03F0`, `0428`, `045E`, `052C`), battle loot/attrition/result sequences (`28FD:4E22`, `0274`, `4E54`, `4E78`, `4F2A`), clan/officer relation & loyalty checks (`28FD:0B02`, `0B28`, `00D0`, `0EFA`, `137C`, `31C2`), battle/court message guards (`28FD:2924`, `2D3A`, `2D4E`, `2D6C`, `2E5A`, `31F4`, `3208`, `325C`, `328E`, `32D6`, `3300`), and CWin subclass constructors (`28FD:5E02`, `59D8`, `5B6C`).
- Crossed the **500+ verified 1:1 pure-C functions milestone** and **24% overall progress**: **`509 / 2,118 (24.03%)`** across **27 / 27 modules** (`pass=509/509 fail=0 inst=509`, `278/278 PASS`).

## 86. V65: 1:1 Pure-C Decompilation Batch 20 (539/539 VM38CD Oracle Bit-Exact, 25%+ Milestone at 25.45%, `mod12`/`mod13`/`mod15` >= 50%)

- Disassembled from `Main.exe` and registered 12 native 16-bit `43B3`/`3B1A` getters & mutators in `src/vm38cd_hal.c` (`43B3:35B8` `unit_set_dest`, `43B3:3588` `unit_set_tile`, `43B3:10A8` `off_set_clan`, `3B1A:7EB0` `off_set_w25`, `43B3:0E02` `off_set_b44`, `43B3:0BA4` `off_add_loy`, `43B3:0B3E` `off_loy_mode`, `43B3:1300` `off_lead_chk`, `43B3:1AAC` `clan_set_dip`, `43B3:21BE` `cas_set_fac`, `43B3:1DEA` `clan_off_cnt`, `3B1A:7D7E` `off_move_cas`) and added 17 unconditional P-Code `nargs` rules in `src/vm38cd.c`.
- Added 30 new 1:1 pure-C battle, court diplomacy, message script, and CWin UI functions in `src/pcode_decomp.c` (`#510..#539`), pushing **`mod12` (`35/69 = 50.7%`)**, **`mod13` (`43/84 = 51.2%`)**, and **`mod15` (`44/84 = 52.4%`)** all past 50% (joining `mod11` at `50.7%` -> **12 modules >= 50%**), and lifting `mod14` to `37/80 (46.3%)`.
- Covers AI unit routing & turn orchestration (`28FD:0D34`, `0C22`, `0D6C`), AI raid probability & execution (`28FD:04E4`, `0562`, `05BE`), castle capture/dispersion & officer defection/succession (`28FD:4B08`, `47EE`, `40AE`, `3F48`, `13A4`, `1312`, `15AC`, `1088`, `149E`, `2FA4`, `30BE`), diplomacy & court rank assignment (`28FD:11BA`, `1DF6`, `1746`, `1858`, `2316`, `23FA`, `0E70`), message script decoder & boolean evaluator (`28FD:3CF2`, `3B92`), and CWin court preview/menu layout/dtor (`28FD:1B02`, `1AB8`, `5B32`, `25EA`).
- Crossed the **25% overall 1:1 pure-C decompilation milestone**: **`539 / 2,118 (25.45%)`** across **27 / 27 modules** (`pass=539/539 fail=0 inst=539`, `278/278 PASS`).

## 87. V66: 1:1 Pure-C Decompilation Batch 21 (576/576 VM38CD Oracle Bit-Exact, 27.19%, `mod11..mod15` ALL >= 50%, `mod07..mod10` +34)

- Disassembled from `Main.exe` and registered 3 native 16-bit `3B1A`/`43B3` HALs in `src/vm38cd_hal.c` (`3B1A:72C6` `off_parent_ch`, `3B1A:730C` `off_is_kin`, `43B3:3BBA` `unit_clr_14`) and added 1 unconditional P-Code `nargs` rule in `src/vm38cd.c` (`0x24DE0u` `2078:4660`).
- Added 37 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#540..#576`): **`mod14` (+3 -> `40/80 = 50.0%`)**, completing **>= 50% coverage across all 5 modules `mod11..mod15`** (**13 modules >= 50%** total), plus **+34** strategy, diplomacy, AI probability, and CWin UI functions across **`mod07` (+13 -> `21/96 = 21.9%`)**, **`mod08` (+4 -> `9/71 = 12.7%`)**, **`mod09` (+12 -> `22/96 = 22.9%`)**, and **`mod10` (+5 -> `15/79 = 19.0%`)**.
- Covers `mod14` message display, CWin screen-clamp & officer kinship defection (`28FD:3E94`, `5E58`, `42A6`), strategic AI unit AP/flag sweeps (`2078:4694`, `46E2`), the 7-function AI unit action probability suite (`2078:7428`, `779E`, `717A`, `735C`, `76F8`, `6F40`, `6FB6`, `7652`), diplomacy tier/boost/reset & faction transfers (`2078:4A2C`, `57EA`, `5824`, `182C`, `180E`, `174E`, `59BA`, `6300`), officer stat/kinship/subordinate selection (`2078:43FA`, `5C08`, `4A0E`, `652C`, `6DCE`, `71D2`, `49E6`, `74CA`, `49C8`, `70A6`, `5C24`, `71B6`), and CWin header/string/treasure event handlers (`2078:513A`, `5362`, `02F6`, `4C1E`).
- Verified **`576 / 2,118 (27.19%)`** across **27 / 27 modules** (`pass=576/576 fail=0 inst=576`, `278/278 PASS`).

## 88. V67: 1:1 Pure-C Decompilation Batch 22 (638/638 VM38CD Oracle Bit-Exact, 30.12% Milestone, `mod07..mod10` +62)

- Disassembled from `Main.exe` and registered 6 native 16-bit `3B1A`/`43B3` HALs in `src/vm38cd_hal.c` (`3B1A:5A0E` `mul_div_u16`, `3B1A:5A38` `mul_div_100`, `43B3:18D2` `clan_is_ctrl2`, `43B3:17F0` `clan_w0_text`, `43B3:078A` `off_set_42`, `43B3:1BA6` `clan_set_0e`) and added 11 unconditional P-Code `nargs` rules in `src/vm38cd.c`.
- Added 62 new 1:1 pure-C strategic AI, diplomacy, raiding, officer/clan evaluation, and CWin UI functions in `src/pcode_decomp.c` (`#577..#638`): **`mod07` (+13 -> `34/96 = 35.4%`)**, **`mod08` (+17 -> `26/71 = 36.6%`)**, **`mod09` (+13 -> `35/96 = 36.5%`)**, and **`mod10` (+19 -> `34/79 = 43.0%`)**.
- Covers `mul_div_100`-powered AI probability & combat/raid/bribe scoring (`2078:6704`, `6732`, `674E`, `679E`, `67FC`, `683C`, `684E`, `68AC`, `6A86`, `707C`, `716A`, `71F2`, `7212`, `726A`, `7380`, `73BC`, `7456`, `763A`, `76E8`, `77CC`, `786A`), diplomacy & alliance/truce/war state handlers (`2078:44B0`, `4550`, `46FC`, `4714`, `47A6`, `47F2`, `4800`, `4836`, `4844`, `4854`, `4862`, `4892`, `48A0`, `48B0`, `48BE`, `4966`), clan/officer attribute & action dispatchers (`2078:5384`, `55DC`, `55F0`, `5608`, `5646`, `57D6`, `59F8`, `5D38`, `602E`, `603C`, `620C`, `6448`, `66B4`), and CWin strategic dialog/window helpers (`2078:05C2`, `0624`, `063E`, `1166`, `14D2`, `14E0`, `1500`, `1510`, `1530`, `153E`, `19F2`, `1A1A`).
- Crossed the **30% overall 1:1 pure-C decompilation milestone**: **`638 / 2,118 (30.12%)`** across **27 / 27 modules** (**13 modules >= 50%**, `pass=638/638 fail=0 inst=638`, `278/278 PASS`).

## 89. V68: 1:1 Pure-C Decompilation Batch 23 (681/681 VM38CD Oracle Bit-Exact, 32.15%, `mod07..mod10` ALL >= 50%, 17/27 Modules >= 50%)

- Disassembled from `Main.exe` and registered 4 authentic 16-bit native HALs in `src/vm38cd_hal.c` (`18A6:1A1A` `tile_find_unit`, `18A6:19A2` `tile_find_cas`, `18A6:1A8E` `tile_cnt_units`, `1055:3E64` `ui_inval_strip`) and added 37 unconditional P-Code `nargs` rules in `src/vm38cd.c`.
- Added 43 new 1:1 pure-C strategic AI, diplomacy, raiding/poaching, BGM/SE message dialog, and CWin UI functions in `src/pcode_decomp.c` (`#639..#681`), pushing **all four modules of the `2078` segment past 50%**: **`mod07` (+14 -> `48/96 = 50.0%`)**, **`mod08` (+10 -> `36/71 = 50.7%`)**, **`mod09` (+13 -> `48/96 = 50.0%`)**, and **`mod10` (+6 -> `40/79 = 50.6%`)**.
- Enabled `vm->enable_ret_quote` in `pcode_decomp_verify_oracle()` for MSVC P-Code `RetQuote`/`CALL_BACK` functions (`2078:5AEA`, `2078:0370`, `2078:5C3A`, `2078:6480`).
- Reached **`681 / 2,118 (32.15%)`** across **27 / 27 modules**, with **17 / 27 modules >= 50%** (including the 11-module continuous block `mod06..mod16` and 5-module block `mod22..mod26` plus `mod01`), verified **`pass=681/681 fail=0 inst=681`** and **`278/278 PASS`**.

## 90. V69: 1:1 Pure-C Decompilation Batch 24 (742/742 VM38CD Oracle Bit-Exact, 35.03%, `mod20` & `mod21` >= 50%, 19/27 Modules >= 50%)

- Added 61 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#682..#742`): **`mod21` (+48 -> `87/140 = 62.1%`)** covering 27 scalar deleting destructors, 2 thunk deleting destructors (`-38`), UI/object constructors/flags, 2D rectangle hit-testing (`3B1A:2CE2`), and BGM/SE audio driver helpers (`3B1A:00F0..0496`); **`mod20` (+10 -> `17/33 = 51.5%`)** covering diplomacy/battle formulas, unit facing/flags (`31CA:4722`), officer selection (`31CA:2768`), and menu/action builders (`31CA:3748`, `31CA:5166`); plus 3 pure zero-callee helpers in `mod17..mod19` (`31CA:0690`, `31CA:501A`, `31CA:313E`).
- Added 23 verified `nargs` rules in `src/vm38cd.c` for `mod20`/`mod21` callees while preserving `ran=50 ok=50 unhandled=0` in `--run-vm38cd-turn`.
- Reached **`742 / 2,118 (35.03%)`** across **27 / 27 modules**, with **19 / 27 modules >= 50%** (`mod01`, `mod06..mod16`, and `mod20..mod26`), verified **`pass=742/742 fail=0 inst=742`** and **`278/278 PASS`**.

## 91. V70: 1:1 Pure-C Decompilation Batch 25 (848/848 VM38CD Oracle Bit-Exact, 40.04% Milestone, `mod18` & `mod19` >= 50%, 21/27 Modules >= 50%)

- Disassembled from `Main.exe` and registered 5 native 16-bit HALs in `src/vm38cd_hal.c` (`3B1A:597E` `max_u16`, `43B3:0922` `off_war`, `43B3:067A` `off_2f`, `3B1A:7ADA` `off_xfer_cas`, `4C33:659C` `ui_draw_map_bg`), and added verified `nargs` rules + `enable_switch_w` (`0x54D1Cu`/`0x54DCCu`) gating in `src/vm38cd.c`.
- Added 106 new 1:1 pure-C strategic, diplomacy, domestic, officer/corps management, and UI/dialog functions in `src/pcode_decomp.c` (`#743..#848`): **`mod17` (+23 -> `32/88 = 36.4%`)**, **`mod18` (+42 -> `54/105 = 51.4%`)**, and **`mod19` (+41 -> `49/93 = 52.7%`)**.
- Crossed the **40% overall 1:1 pure-C decompilation milestone**: **`848 / 2,118 (40.04%)`** across **27 / 27 modules**, with **21 / 27 modules >= 50%** (`mod01`, `mod06..mod16`, and `mod18..mod26`), verified **`pass=848/848 fail=0 inst=848`**, **`--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`**, and **`278/278 PASS`**.

## 92. V71: 1:1 Pure-C Decompilation Batch 26 (932/932 VM38CD Oracle Bit-Exact, 44.00%, `mod17` >= 50%, `mod06..mod26` ALL >= 50%, 22/27 Modules >= 50%)

- Disassembled from `Main.exe` and registered 11 native 16-bit HAL thunks in `src/vm38cd_hal.c` (`43B3:2814` `cas_w3a`, `43B3:0FA2` `off_tst_f43b0`, `3B1A:7442` `off_tst_f20b5`, `43B3:3B00` `unit_set_ap`, `43B3:25EC` `cas_sub_dev`, `43B3:2D40` `cas_clr_f48`, `43B3:128C` `off_has_itype`, `43B3:71A0` `ui_cas_bar`, `28FD:6302` `msg_fmt_3`, `28FD:66DE` `filter_cas`, `18A6:2726` `rank_name_str`) and added 11 verified `nargs` rules in `src/vm38cd.c`.
- Added 84 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#849..#932`): **Wave A** pushed **`mod17` (+12 -> `44/88 = 50.0%`)** past 50%, completing the **21-module continuous block `mod06..mod26` all >= 50%**; **Wave B** harvested 72 zero-gap functions across the 5 remaining `< 50%` modules: **`mod00` (+36 -> `42/199 = 21.1%`)**, **`mod02` (+9 -> `10/76 = 13.2%`)**, **`mod03` (+6 -> `7/70 = 10.0%`)**, **`mod04` (+10 -> `12/111 = 10.8%`)**, and **`mod05` (+11 -> `13/97 = 13.4%`)**.
- Reached **`932 / 2,118 (44.00%)`** across **27 / 27 modules**, with **22 / 27 modules >= 50%** (`mod01`, `mod06..mod26`), verified **`pass=932/932 fail=0 inst=932`**, **`--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`**, and **`278/278 PASS`**.

## 93. V72: 1:1 Pure-C Decompilation Batch 27 (1,090/1,090 VM38CD Oracle Bit-Exact, 51.46% >50% Halfway Milestone, `mod00` >= 50%, 23/27 Modules >= 50%)

- Added 158 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#933..#1090`) across the remaining `< 50%` modules: **`mod00` (+63 -> `105/199 = 52.8%`, crossing 50%)**, **`mod02` (+18 -> `28/76 = 36.8%`)**, **`mod03` (+15 -> `22/70 = 31.4%`)**, **`mod04` (+27 -> `39/111 = 35.1%`)**, and **`mod05` (+35 -> `48/97 = 49.5%`, 1 function shy of 50%)**.
- Crossed the **50% overall 1:1 pure-C decompilation halfway milestone**: **`1,090 / 2,118 (51.46%)`** across **27 / 27 modules**, with **23 / 27 modules >= 50%** (`mod00`, `mod01`, `mod06..mod26`), leaving only 41 functions across `mod02..mod05` to reach 27/27 modules >= 50%.
- Verified **`pass=1090/1090 fail=0 inst=1090`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

## 94. V73: 1:1 Pure-C Decompilation Batch 28 (1,145/1,145 VM38CD Oracle Bit-Exact, 54.06%, ALL 27/27 Modules >= 50% Milestone)

- Disassembled from `Main.exe` and registered 10 authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c` (`3B1A:5C8E` `set_gflag`, `43B3:2BDE` `cas_set_f48`, `43B3:2BF8` `cas_clr_f48m`, `43B3:2408` `cas_w2c`, `43B3:2FA8` `cas_name_str`, `43B3:0F38` `off_clr_flg43`, `43B3:2714` `cas_add_gold`, `43B3:27B4` `cas_add_rice`, `43B3:00D4` `off_is_st6`, `1055:2C86` `cwin_close_w`).
- Added 55 new 1:1 pure-C functions in `src/pcode_decomp.c` (`#1091..#1145`) with `CALL_BACK` (`0x7E`), `LEA_L` (`0x18..0x22`, `0x99`, `0x46`), and `xmod` `export_flags` decoding across the final 4 `< 50%` modules: **`mod02` (+12 -> `40/76 = 52.6%`)**, **`mod03` (+15 -> `37/70 = 52.9%`)**, **`mod04` (+17 -> `56/111 = 50.5%`)**, and **`mod05` (+11 -> `59/97 = 60.8%`)**.
- Achieved the **ALL 27 / 27 modules >= 50%** milestone: **`1,145 / 2,118 (54.06%)`** verified **`pass=1145/1145 fail=0 inst=1145`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

## 95. V74: 1:1 Pure-C Decompilation Batch 29 (1,274/1,274 VM38CD Oracle Bit-Exact, 60.15% >60% Milestone, `mod06` 100%, 13/27 Modules >= 60%, ALL 27/27 >= 50%)

- Disassembled from `Main.exe` and registered 6 authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c` (`43B3:172E` `clan_cas_shuf`, `3B1A:2AC2` `flag_bit0`, `3B1A:73D8` `off_flag_msk`, `3B1A:748A` `off_flag_80`, `43B3:24DC` `cas_f2e`, `43B3:1A24` `clan_hostile`).
- Swept all 27 modules with the upgraded `CALL_BACK` (`0x7E`), `CALL_LOCAL16` (`0x48`), `LEA_L` (`0x18..0x22`, `0x46`, `0x99`), `LDL_ARG` (`0x5B..0x5D`, `0x5F`, `0xF9`), `nargs <= 8`, and extended `0xE6` sub-op (`0x02`, `0x04`, `0x08`, `0x0E`, `0x11`, `0x13`, `0x18`, `0x1A`, `0x32`, `0x37`, `0x80`) transpiler, adding **+129** bit-exact C11 functions in `src/pcode_decomp.c` (`#1146..#1274`) across 21 modules (notably `mod00 +28 -> 133/199 = 66.8%`, `mod08 +12 -> 48/71 = 67.6%`, `mod26 +12 -> 50/75 = 66.7%`, `mod22 +11 -> 65/107 = 60.7%`, and **`mod06 +1 -> 5/5 = 100.0%`**).
- Crossed the **60% overall 1:1 pure-C decompilation milestone**: **`1,274 / 2,118 (60.15%)`** across all **27 / 27 modules >= 50%** (`13 / 27` modules `>= 60%`), verified **`pass=1274/1274 fail=0 inst=1274`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

## 96. V75: 1:1 Pure-C Decompilation Batch 30 (1,396/1,396 VM38CD Oracle Bit-Exact, 65.91% >65% Milestone, `mod06` 100%, `mod24` 97.9%, 20/27 Modules >= 60%, 8/27 >= 70%, ALL 27/27 >= 50%)

- Disassembled from `Main.exe` and registered 21 authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c` (`3B1A:3B1C` `rect_set_0e`, `3B1A:3B32` `rect_cpy6`, `43B3:2C8A` `cas_tst_f46`, `43B3:2CD0` `cas_tst_f46_2`, `43B3:2D20` `cas_tst_f46_10`, `3B1A:73B6` `off_clr_f21`, `3B1A:74FA` `off_clr_f21_8`, `43B3:2630` `cas_w34`, `43B3:261A` `cas_w32`, `43B3:23F2` `cas_w2a`, `43B3:2854` `cas_add_w3a`, `43B3:1102` `off_w40`, `43B3:1118` `off_set_w40`, `43B3:052E` `off_age`, `3B1A:755C` `is_ffff`, `3B1A:5C7C` `tst_g1a28`, `1055:0F2E` `abs16`, `43B3:0F1E` `off_set_f43`, `43B3:1082` `off_set_f43_40`, `43B3:3B56` `unit_f14`, `43B3:3C0A` `unit_f14_b1`).
- Expanded the 1:1 transpiler to cover `0x07..0x08` (`LDL_L`), `0x4B` (`LD_THIS_L`), `0x89` (`CALL_BACK1`), `0xA3` (`ST_THIS_L`), `0xDE` (`RET_W`), `0xE2` (`CMP_S32`), `0xE3` (`ADD_L`), `0xE4` (`SUB_L`), `0xEA` (`PUSH_PC_REL`), `0xEC..0xEE` (`LDB/LDW/LDL_FAR_FLD`), `0xEF` (`JMP_IND`), and `0xE6 0x05` (`DIV_L`), adding **+122** bit-exact C11 functions in `src/pcode_decomp.c` (`#1275..#1396`) across 25 modules (notably `mod15 +19 -> 63/84 = 75.0%`, `mod13 +12 -> 56/84 = 66.7%`, `mod14 +12 -> 54/80 = 67.5%`, `mod21 +10 -> 105/140 = 75.0%`, `mod22 +9 -> 74/107 = 69.2%`, and `mod24 +2 -> 47/48 = 97.9%`).
- Crossed the **65% overall 1:1 pure-C decompilation milestone**: **`1,396 / 2,118 (65.91%)`** across all **27 / 27 modules >= 50%** (`20 / 27` modules `>= 60%`, `8 / 27` modules `>= 70%`), verified **`pass=1396/1396 fail=0 inst=1396`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

## 97. V75.1: `mod24` (`43B3`) 100.0% Completion (`1,397/1,397` VM38CD Oracle Bit-Exact, `65.96%`, Second 100% Module)

- Added the final remaining function of `mod24` (`43B3:4A50` / `0x48580`, `#1397`) in `src/pcode_decomp.c` with exact `push_pcode_frame` stack allocation, added `lin - 4` fallback for cross-module export-table entries in `call_sub()`, and added `yield_on_event_poll` modal-yield parity verification in `pcode_decomp_verify_oracle()` (requiring identical `VM38CD_YIELD` status, return value, and full DGROUP+Sndata memory hash).
- **`mod24` (`43B3`) is now `48 / 48 (100.0%)`** (2nd 100% module alongside `mod06` `5/5`), bringing total 1:1 pure-C coverage to **`1,397 / 2,118 (65.96%)`**, verified **`pass=1397/1397 fail=0 inst=1397`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

## 98. V75.2: `mod25` (`4C33`) 100.0% Completion (`1,401/1,401` VM38CD Oracle Bit-Exact, `66.15%`, Third 100% Module)

- Disassembled native 16-bit x86 `3B1A:2898` (`0x3DA38`, calling `3B1A:1566` + `3B1A:2A10`) from `Main.exe` and registered authentic HAL thunk `th_3b1a_2898_cwin_pt_in_rect` (`cwin_pt_in_rect`, `nargs=2`, `VM38CD_RET_W16`) in `src/vm38cd_hal.c`.
- Added all 4 remaining functions of `mod25` (`4C33:21B0` / `0x4E4E0`, `4C33:2276` / `0x4E5A6`, `4C33:6ADC` / `0x52E0C`, `4C33:6B7E` / `0x52EAE`, `#1398..#1401`) in `src/pcode_decomp.c` with exact `push_pcode_frame` stack allocation, live `[bp+6/8/10]` reads, and `yield_on_event_poll` modal-yield parity.
- **`mod25` (`4C33`) is now `29 / 29 (100.0%)`** (3rd 100% module alongside `mod06` `5/5` and `mod24` `48/48`), bringing total 1:1 pure-C coverage to **`1,401 / 2,118 (66.15%)`**, verified **`pass=1401/1401 fail=0 inst=1401`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V76 (Batch 31 — 70% Overall Milestone: `1,490 / 2,118 = 70.35%`)
- Harvested **+89 bit-exact 1:1 pure-C functions** (`#1402..#1490`) across 18 modules in `src/pcode_decomp.c` using upgraded transpiler parity (`call_sub` `lin-4` fallback, exact `hdr_off+8` / `xmod` call resolution, `0xE6 0x2C`/`0x4E`/`0x52`, `yield_on_event_poll`, and `enable_ret_quote`).
- Total 1:1 pure-C coverage reached **`1,490 / 2,118 (70.35%)`** (`3/27` at 100%, `14/27` >= 70%, `26/27` >= 60%, `27/27` >= 50%), verified **`pass=1490/1490 fail=0 inst=1490`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V77 (Batch 32 — 15 Authentic 16-bit x86 HALs + 76.68% / ALL 27/27 >= 60%)
- Added **15 authentic 16-bit x86 native HAL thunks** in `src/vm38cd_hal.c` (`43B3:1630`, `43B3:02DC`, `43B3:09AC`, `43B3:0C40`, `43B3:2948`, `28FD:6A3A`, `28FD:6B04`, `28FD:6B9E`, `28FD:6C86`, `28FD:6C64`, `28FD:6CBE`, `18A6:1618`, `1055:44F4`, `1055:3532`, `4C33:62FC`).
- Harvested **+134 bit-exact 1:1 pure-C functions** (`#1491..#1624`) across 22 modules in `src/pcode_decomp.c` (`mod17` +13 -> `62/88 = 70.5%`).
- Total 1:1 pure-C coverage reached **`1,624 / 2,118 (76.68%)`** (`3/27` at 100%, `8/27` >= 80%, `25/27` >= 70%, **ALL `27/27` >= 60%**), verified **`pass=1624/1624 fail=0 inst=1624`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V78 (Batch 33 — 16 Authentic 16-bit x86 HALs + 80.50% / ALL 27/27 >= 70%)
- Added **16 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`43B3:2E3A`, `28FD:6B5A`, `28FD:63C6`, `28FD:68DE`, `3B1A:27B8`, `3B1A:7432`, `43B3:2C34`, `43B3:0910`, `43B3:241E`, `43B3:3DCC`, `3B1A:5EFA`, `3B1A:26E8`, `3B1A:35C6`, `3B1A:3908`, `3B1A:2982`, `18A6:1CFC`).
- Harvested **+81 bit-exact 1:1 pure-C functions** (`#1625..#1705`) across 21 modules in `src/pcode_decomp.c` (`mod03` +10 -> `57/70 = 81.4%`, `mod19` +7 -> `69/93 = 74.2%`).
- Total 1:1 pure-C coverage reached **`1,705 / 2,118 (80.50%)`** (`3/27` at 100%, `13/27` >= 80%, **ALL `27/27` >= 70%**), verified **`pass=1705/1705 fail=0 inst=1705`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V79 (Batch 34 — 25 Authentic 16-bit x86 HALs + 86.69% / 8/27 >= 90%, 26/27 >= 80%)
- Added **25 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total `437` natives: `43B3:1E1C`, `43B3:05AA`, `43B3:29A2`, `43B3:29F2`, `43B3:2A28`, `43B3:17DA`, `43B3:31E6`, `43B3:330A`, `43B3:3448`, `3B1A:2A10`, `3B1A:12C6`, `3B1A:381C`, `43B3:2D50`, `3B1A:7F28`, `28FD:60E4`, `43B3:1132`, `43B3:3B6E`, `43B3:3BEA`, `18A6:27C2`, `1055:0B40`, `3B1A:56A6`, `3B1A:38B2`, `3B1A:572C`, `3B1A:3AE4`, `3B1A:3AFC`).
- Harvested **+131 bit-exact 1:1 pure-C functions** (`#1706..#1836`) across 24 modules in `src/pcode_decomp.c` with full-opcode transpiler (`_lret[32]` local call stack, `vm->tmp`/`vm->tmp_seg`, exact `eval_cond`).
- Total 1:1 pure-C coverage reached **`1,836 / 2,118 (86.69%)`** (`3/27` at 100%, `8/27` >= 90%, `26/27` >= 80%, **ALL `27/27` >= 70%**), verified **`pass=1836/1836 fail=0 inst=1836`**, **`--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V80 (Batch 35 — 39 Authentic 16-bit x86 HALs + `call_sub_ostk` + 91.03% / 16/27 >= 90%, ALL 27/27 >= 80%)
- Added **39 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total `476` natives).
- Added `vm38cd_call_pcode_ostk()` (`include/vm38cd.h`, `src/vm38cd.c`) + `call_sub_ostk()` (`src/pcode_decomp.c`) to preserve caller `bp`/`sp` and share `vm->ostk` on P-Code sub-calls.
- Harvested **+92 bit-exact 1:1 pure-C functions** (`#1837..#1928`) across 23 modules in `src/pcode_decomp.c`.
- Total 1:1 pure-C coverage reached **`1,928 / 2,118 (91.03%)`** (`3/27` at 100%, `16/27` >= 90%, **ALL `27/27` >= 80%**), verified **`pass=1928/1928 fail=0 inst=1928`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V81 (Batch 36 — 116 Authentic 16-bit x86 HALs + 3 `0xE6` Opcodes + 95.04% / 5/27 at 100%, 16/27 >= 95%, 26/27 >= 90%, ALL 27/27 >= 85%)
- Implemented all 3 remaining `0xE6` extended P-Code opcodes in `src/vm38cd.c` (`E6:5B` `INC_L_B`, `E6:8D` `ADDF_G_B`, `E6:92` `ADDF_L_16_B`), bringing `UNHANDLED_OP` to **0**.
- Added **116 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total `592` registered natives).
- Harvested **+85 bit-exact 1:1 pure-C functions** (`#1929..#2013`) across 24 modules in `src/pcode_decomp.c` (plus indirect-call `_cs`/`_ip` fix in `decomp_2078_625e` and compare-pop fix in `decomp_1055_22fa`).
- Total 1:1 pure-C coverage reached **`2,013 / 2,118 (95.04%)`** (`5/27` at 100%: `mod01`/`mod06`/`mod16`/`mod24`/`mod25`; `16/27` >= 95%; `26/27` >= 90%; **ALL `27/27` >= 85%**), verified **`pass=2013/2013 fail=0 inst=2013`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V82 (Batch 37 — 48 Authentic 16-bit x86 HALs + 96.55% / 8/27 at 100%, 20/27 >= 95%, ALL 27/27 >= 90%)

- Added **48 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total `640` registered natives) and fixed `3B1A:0BEE` (`cwin_hit0bee`) return kind to `VM38CD_RET_W16`.
- Harvested **+32 bit-exact 1:1 pure-C functions** (`#2014..#2045`) across 18 modules in `src/pcode_decomp.c` (including non-zero `sample_args={1,1,1,1}` for `mod00 0x164FE` and `0x7F` dual-word return parity).
- Total 1:1 pure-C coverage reached **`2,045 / 2,118 (96.55%)`** (`8/27` at 100%: `mod01`/`mod06`/`mod15`/`mod16`/`mod20`/`mod24`/`mod25`/`mod26`; `20/27` >= 95%; **ALL `27/27` >= 90%**, lowest `mod02` `71/76 = 93.42%`), verified **`pass=2045/2045 fail=0 inst=2045`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V83 (Batch 38 — VM 0x37/0x9C/3B1A:12B2 Fixes + 4 HALs + 97.73% / 11/27 at 100%, 23/27 >= 95%, ALL 27/27 >= 93%)

- Fixed `0x37` (`CALLF_N` arg count `arg_bytes >> 1`), `0x9C` (`ALLOCA` zero-init mirrored onto `ostk`), and `3B1A:12B2` (`export_flags == 0x000Cu` `ostk` sync) in `src/vm38cd.c`.
- Added **4 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`3B1A:1916`, `3B1A:19DA`, `43B3:2E98`, `4C33:05FA`; total `644` registered natives) and fixed `3B1A:1E88` (`cwin_draw1e88`) return kind to `VM38CD_RET_W16`.
- Synchronized 3 existing functions (`decomp_2078_14e0`, `decomp_2078_14d2`, `decomp_3b1a_3e1a`) and harvested **+25 bit-exact 1:1 pure-C functions** (`#2046..#2070`) across 8 modules in `src/pcode_decomp.c`.
- Total 1:1 pure-C coverage reached **`2,070 / 2,118 (97.73%)`** (`11/27` at 100%: `mod01`/`mod06`/`mod13`/`mod14`/`mod15`/`mod16`/`mod20`/`mod21`/`mod24`/`mod25`/`mod26`; `23/27` >= 95%; **ALL `27/27` >= 93.42%**, lowest `mod02` `71/76 = 93.42%`), verified **`pass=2070/2070 fail=0 inst=2070`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V84 (Batch 39 — Code-Segment Corruption Fix + 2 HALs + 98.39% / 13/27 at 100%, 26/27 >= 95%, ALL 27/27 >= 94.79%)
- Root-caused and fixed `mod23` code-segment corruption (`0x47F3A..0x4818A` zeroed via `seg=0x3B20` from `decomp_2078_09be`): added `lin >= 0x556F0u` guards in `th_544f_091c_cfile_read_at` & `th_1055_0983_dos_read_far` (`src/vm38cd_hal.c`) and blocked wild `seg == 0x3B20u` writes in `vm38cd_wr8`/`wr16`/`wr32` (`src/vm38cd.c`).
- Added **2 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`18A6:2152` `route_find`, `1055:4362` `map_route_anim`; total `646` registered natives).
- Upgraded `decomp_18a6_61a6` and `decomp_18a6_413c` to `call_sub_ostk` frames and harvested **+14 bit-exact 1:1 pure-C functions** (`#2071..#2084`) across 10 modules in `src/pcode_decomp.c` (including `decomp_28fd_0a24` completing `mod11`, `decomp_28fd_0056` completing `mod12`, and `decomp_43b3_440a`/`4464`/`465a` taking `mod23` to `69/70`).
- Total 1:1 pure-C coverage reached **`2,084 / 2,118 (98.39%)`** (`13/27` at 100%: `mod01`/`mod06`/`mod11`/`mod12`/`mod13`/`mod14`/`mod15`/`mod16`/`mod20`/`mod21`/`mod24`/`mod25`/`mod26`; `26/27` >= 95%; **ALL `27/27` >= 94.79%**, lowest `mod09` `91/96 = 94.79%`), verified **`pass=2084/2084 fail=0 inst=2084`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V85 (Batch 40 — 99.10% / 16/27 at 100% / ALL 27/27 >= 95.71% + 2 HALs)

- Updated `dispatch_call_target` native hook branch in `src/vm38cd.c` to zero-initialize `args[16]` and clamp `nargs` to `vm->osp` for varargs callers (`28FD:63C6`/`28FD:6560`, `3B1A:35C6`).
- Added **2 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`28FD:6EB2` `pick_commander`, `18A6:1AFC` `map_noop_1afc`; total `648` registered natives).
- Harvested **+15 bit-exact 1:1 pure-C functions** (`#2085..#2099`) across 8 modules in `src/pcode_decomp.c`, completing **`mod10` (79/79)**, **`mod18` (105/105)**, and **`mod22` (107/107)** and lifting `mod09` from `91/96` to `95/96 (98.96%)`.
- Total 1:1 pure-C coverage reached **`2,099 / 2,118 (99.10%)`** (`16/27` at 100%, **ALL `27/27` >= 95.71%**, lowest `mod03` `67/70`), verified **`pass=2099/2099 fail=0 inst=2099`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V86 (Batch 41 — 99.67% / 22/27 at 100% / ALL 27/27 >= 97.94%)

- Implemented `0x4F` (`LEA_G meta`) far-pointer push (`idx >= near_cnt`), `0xE6 0x83` (`ADDF_L_8_B`), and 7 P-Code `nargs` overrides (`0x20AF0`, `0x1C630`, `0x32E5C`, `0x1C844`, `0x1C6EC`, `0x1C798`, `0x1C71E`) in `src/vm38cd.c`.
- Synchronized 10 pre-existing functions and harvested **+12 bit-exact 1:1 pure-C functions** (`#2100..#2111`) across 7 modules in `src/pcode_decomp.c`, completing **`mod02` (76/76)**, **`mod03` (70/70)**, **`mod04` (111/111)**, **`mod17` (88/88)**, **`mod19` (93/93, `main()`)**, and **`mod23` (70/70)**, plus the final non-excluded function in `mod08` (`70/71 = 98.59%`).
- Total 1:1 pure-C coverage reached **`2,111 / 2,118 (99.67%)`** (`22/27` at 100%, **ALL `27/27` >= 97.94%**, only 4 non-excluded + 3 excluded remaining), verified **`pass=2111/2111 fail=0 inst=2111`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V87 (Batch 42 — 99.86% / 24/27 at 100% / 100% Non-Excluded Complete)
- Added 3 callee `nargs` rules in `src/vm38cd.c` (`0x164FE` -> 9, `0x1B396` -> 3, `0x3E1DE` -> 9 for caller `0x1D954`) and matched `18A6:2988`'s `0x7F RET_LOCAL` frame handoff in `decomp_18a6_2b0c`.
- Harvested the **final 4 non-excluded bit-exact 1:1 pure-C functions** (`#2112..#2115`) in `src/pcode_decomp.c`, completing **`mod00` (199/199 = 100%)** and **`mod05` (97/97 = 100%)**.
- Total 1:1 pure-C coverage reached **`2,115 / 2,118 (99.86%)`** (**100% of all non-excluded functions**, `24/27` modules at 100%, **ALL `27/27` >= 98.59%**, only the 3 excluded state-mutating functions `0x215B0`/`0x2183E`/`0x211EC` remaining), verified **`pass=2115/2115 fail=0 inst=2115`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.

### V88 (Batch 43 — GRAND COMPLETION 100.00% / ALL 27/27 Modules at 100%)
- Added full 1 MB `vm->ram` + `vm->hal_video_ops` isolated snapshot/restore in `pcode_decomp_verify_oracle` for the final 3 state-mutating animation functions (`0x211EC`, `0x215B0`, `0x2183E`).
- Harvested the **final 3 bit-exact 1:1 pure-C functions** (`#2116..#2118`) in `src/pcode_decomp.c`, completing **`mod07`**, **`mod08` (71/71)**, and **`mod09`** to **100%**.
- Total 1:1 pure-C coverage reached **`2,118 / 2,118 (100.00%)`** (**ALL `27/27` modules at 100.00%**, zero excluded functions remaining), verified **`pass=2118/2118 fail=0 inst=2118`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`**, `-std=c11 -Wall -Wextra -O2` zero warnings, and **`278/278 PASS`**.
