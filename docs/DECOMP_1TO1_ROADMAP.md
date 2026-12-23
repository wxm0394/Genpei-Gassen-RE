# Genpei Gassen (`Main.exe`) 1:1 Pure-C Decompilation Roadmap

## 1. Architecture & Verification Standard

Every function in `Main.exe` (`27` 38CD P-Code modules, `2,118` functions, `61,283` instructions) is migrated into native C11 under `include/pcode_decomp.h` + `src/pcode_decomp.c` using a **bit-exact VM38CD Oracle** workflow:

1. **Disassemble exact bytecode** via `tools/vm38cd_disasm.py --disasm 0x...` (never guessing from high-level prose alone).
2. **Translate 1:1 to pure C** operating on the exact 16-bit segmented `Vm38cd` memory model (`DS` DGROUP + `556F:0000` Sndata).
3. **Prove bit-exact equivalence** via `pcode_decomp_verify_oracle(vm, &report)`:
   - Snapshot `DS:0000..FFFF` (64 KB), `556F:0000..(dg_base-1)` (~49.9 KB Sndata), `rng_state`, and `event_flags`.
   - **Path A (Oracle)**: execute original `Main.exe` bytecode via `vm38cd_call()`.
   - **Path B (Pure C)**: restore the identical snapshot and execute the 1:1 pure-C function.
   - Assert `st_vm == VM38CD_OK && st_c == VM38CD_OK && vm_ret == c_ret && vm_mem_hash == c_mem_hash` (FNV-1a 64-bit over non-stack DGROUP `[0x0000..0xE000)`, Sndata, `rng_state`, and `event_flags`).
4. **Install native C overrides** via `pcode_decomp_install_overrides(vm)` so the resident loop progressively transitions from P-Code interpretation to 100% native C11.

## 2. Current Progress (V47 Batch 1 + Batch 2)

- **Verified 1:1 Pure-C Functions**: **25 / 2,118** (`1.18%`), **25/25 VM Oracle bit-exact PASS**
- **Modules Touched**: 11 / 27 (`mod00`, `mod08`, `mod10`, `mod11`, `mod12`, `mod13`, `mod15`, `mod16`, `mod18`, `mod23`, `mod24`)
- **Bonus VM Bug Fixed via Oracle**: `src/vm38cd.c` `INC_L` (`0x34..0x3D`) previously did not save the pre-increment value into `vm->tmp`, breaking `INC_L` + `PUSH_TMP` (`out_arr[count++] = cid` in `1055:1B2C`). Fixed and verified bit-exact.

### Batch 1 Verified Functions (`src/pcode_decomp.c`)

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 1 | 00 | `1055:1B2C` | `0x1207C` | `decomp_1055_1b2c` (collect faction castles w/ lord) | 29 | PASS |
| 2 | 00 | `1055:24A0` | `0x129F0` | `decomp_1055_24a0` (clan ctrl lookup `DS:02BC`) | 21 | PASS |
| 3 | 00 | `1055:6FD0` | `0x17520` | `decomp_1055_6fd0` (`DS:0A66 + idx*6` ptr) | 6 | PASS |
| 4 | 00 | `1055:704A` | `0x1759A` | `decomp_1055_704a` (`*(obj+0x60)[idx]`) | 5 | PASS |
| 5 | 08 | `2078:4660` | `0x24DE0` | `decomp_2078_4660` (unit AP calc & write) | 31 | PASS |
| 6 | 10 | `2078:686E` | `0x26FEE` | `decomp_2078_686e` (`kassen_agitate_prob`) | 39 | PASS |
| 7 | 15 | `28FD:0326` | `0x292F6` | `decomp_28fd_0326` (`kassen_officer_avg_power`) | 37 | PASS |
| 8 | 18 | `31CA:0046` | `0x31CE6` | `decomp_31ca_0046` (`turn_castle_rice_to_gold`) | 18 | PASS |
| 9 | 23 | `43B3:44F0` | `0x48020` | `decomp_43b3_44f0` (`obj->+0x42 = val`) | 4 | PASS |
| 10 | 23 | `43B3:44FC` | `0x4802C` | `decomp_43b3_44fc` (check `obj->+0x40` -> `DS:08AA`) | 7 | PASS |
| 11 | 24 | `43B3:4438` | `0x47F68` | `decomp_43b3_4438` (`DS:base[idx] = val`) | 5 | PASS |
| 12 | 24 | `43B3:4444` | `0x47F74` | `decomp_43b3_4444` (`return DS:base[idx]`) | 4 | PASS |
| 13 | 24 | `43B3:4532` | `0x48062` | `decomp_43b3_4532` (`obj->+0x40/+0x42/+0x44`) | 10 | PASS |


### Batch 2 Verified Functions (V47, +12 Functions, Total 25/25 PASS)

- Resolved `dispatch_call_target()` `nargs` for `28FD:0326` (`0x292F6`), `28FD:17F0` (`0x2A7C0`), and `28FD:1700` (`0x2A6D0`) in `src/vm38cd.c`.
- Disassembled and registered native 16-bit x86 `43B3:0000` (`0x43B30`, 48B) in `src/vm38cd_hal.c` (`th_43b3_0000_off_in_clan`).

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 14 | 11 | `28FD:1700` | `0x2A6D0` | `decomp_28fd_1700` (officer active in clan & stat >= 140) | 15 | PASS |
| 15 | 12 | `28FD:17F0` | `0x2A7C0` | `decomp_28fd_17f0` (count clan qualified officers 0..399) | 16 | PASS |
| 16 | 13 | `28FD:035E` | `0x2932E` | `decomp_28fd_035e` (`kassen_army_power`) | 16 | PASS |
| 17 | 16 | `28FD:180E` | `0x2A7DE` | `decomp_28fd_180e` (`turn_clan_quota`) | 13 | PASS |
| 18 | 24 | `43B3:4742` | `0x48272` | `decomp_43b3_4742` (init byte=0xFF, word@+1=0) | 9 | PASS |
| 19 | 24 | `43B3:4754` | `0x48284` | `decomp_43b3_4754` (init byte=0xFF, word@+1=0) | 9 | PASS |
| 20 | 24 | `43B3:47B0` | `0x482E0` | `decomp_43b3_47b0` (`*(u16*)(obj+0x64)`) | 3 | PASS |
| 21 | 24 | `43B3:47BC` | `0x482EC` | `decomp_43b3_47bc` (`DS:08AA=0x0B01; return 1`) | 4 | PASS |
| 22 | 24 | `43B3:48AC` | `0x483DC` | `decomp_43b3_48ac` (`*(u8*)(base+row*13+col)=0`) | 9 | PASS |
| 23 | 24 | `43B3:49CC` | `0x484FC` | `decomp_43b3_49cc` (`DS:94A4[arg1]+arg0`, `RET_LOCAL=100`) | 8 | PASS |
| 24 | 24 | `43B3:4D6A` | `0x4889A` | `decomp_43b3_4d6a` (`DS:94E8 = 0x2BE00000+0xF5600000`) | 7 | PASS |
| 25 | 24 | `43B3:5394` | `0x48EC4` | `decomp_43b3_5394` (`*(u8*)(obj+3) ^= 0x80`) | 9 | PASS |

## 3. Next Batches (Bottom-Up Dependency Order)

- **Batch 2 (Oracle Findings + Layer-0 Data Model)**:
  - Audit `decode_export_flags()` in `src/vm38cd.c` for `28FD:032A` (`xmod#15[64]` arg count) so `28FD:035E` (`kassen_army_power`) passes Oracle bit-exact.
  - Disassemble & implement native `28FD:17F4` so `28FD:180E` (`turn_clan_quota`) passes Oracle bit-exact.
  - Complete `mod24_seg43B3.c` (48 fns) and `mod23_seg43B3.c` (70 fns) data-layer methods.
- **Batch 3 (Historical Events & Small Modules)**:
  - Complete `mod06_seg18A6.c` (5 fns, 100% module clear) + all 9 historical event checks (`mod02..mod06`).
  - Complete `mod01_seg1055.c` (18 fns), `mod16_seg28FD.c` (20 fns), `mod25_seg4C33.c` (29 fns).
- **Batch 4+ (Battle, Domestic, Diplomacy, Strategic AI & Main Loop)**:
  - `mod07..mod10` (342 fns, battle & strategic AI)
  - `mod11..mod15` (392 fns, battle & diplomacy/court)
  - `mod17..mod20` (319 fns, domestic/economy/personnel)
  - `mod00`, `mod02..mod05`, `mod21..mod22`, `mod26` (remaining UI/dispatcher loops).
