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

## 2. Current Progress (V46 Batch 1)

- **Verified 1:1 Pure-C Functions**: **13 / 2,118** (`0.61%`), **13/13 VM Oracle bit-exact PASS**
- **Modules Touched**: 7 / 27 (`mod00`, `mod08`, `mod10`, `mod15`, `mod18`, `mod23`, `mod24`)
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
