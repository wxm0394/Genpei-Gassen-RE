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
