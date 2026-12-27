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

### Batch 3 Verified Functions (V48, +18 Functions, Total 43/43 PASS)

- Added `mod24` internal `fl=0x0060` 1-arg `nargs` resolution in `src/vm38cd.c` (`43B3:45BA`, `43B3:46CE`, `43B3:4742`, `43B3:4754`, `43B3:48BE`).
- Pushed `mod24_seg43B3` verified 1:1 pure-C coverage from `11/48` (`22.9%`) to **`29/48` (`60.4%`)**, covering all remaining pure `LD_THIS_W`/`ST_THIS_W` data-layer accessors, `CWin` destructors, scalar deleting destructors, `CRect` initializers, and static init forwarders.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 26 | 24 | `43B3:4492` | `0x47FC2` | `decomp_43b3_4492` (`ST_THIS_W` 7-word struct init) | 15 | PASS |
| 27 | 24 | `43B3:4516` | `0x48046` | `decomp_43b3_4516` (`this+0x38=a2, this+0x3A=a1`) | 5 | PASS |
| 28 | 24 | `43B3:4524` | `0x48054` | `decomp_43b3_4524` (`this+0x3C=a2, this+0x3E=a1`) | 5 | PASS |
| 29 | 24 | `43B3:4546` | `0x48076` | `decomp_43b3_4546` (`this+0x36=a1`) | 3 | PASS |
| 30 | 24 | `43B3:4650` | `0x48180` | `decomp_43b3_4650` (`return *(u16*)(this+0x0A)`) | 2 | PASS |
| 31 | 24 | `43B3:484C` | `0x4837C` | `decomp_43b3_484c` (`(int16_t)*(this+0x12) / 2048`) | 4 | PASS |
| 32 | 24 | `43B3:485A` | `0x4838A` | `decomp_43b3_485a` (`(int16_t)*(this+0x14) / 2048`) | 4 | PASS |
| 33 | 24 | `43B3:45BA` | `0x480EA` | `decomp_43b3_45ba` (`cwin_dtor` -> `3B1A:19E8`) | 3 | PASS |
| 34 | 24 | `43B3:46CE` | `0x481FE` | `decomp_43b3_46ce` (`cwin_dtor` -> `3B1A:19E8`) | 3 | PASS |
| 35 | 24 | `43B3:45A6` | `0x480D6` | `decomp_43b3_45a6` (scalar deleting dtor `45BA + 1055:0E06`) | 10 | PASS |
| 36 | 24 | `43B3:46BA` | `0x481EA` | `decomp_43b3_46ba` (scalar deleting dtor `46CE + 1055:0E06`) | 10 | PASS |
| 37 | 24 | `43B3:4394` | `0x47EC4` | `decomp_43b3_4394` (scalar deleting dtor `3B1A:3690 + 1055:0E06`) | 10 | PASS |
| 38 | 24 | `43B3:4726` | `0x48256` | `decomp_43b3_4726` (init `DS:9388` & `DS:938C`) | 5 | PASS |
| 39 | 24 | `43B3:4960` | `0x48490` | `decomp_43b3_4960` (`crect_4arg(&DS:94D0, 16, 280, 376, 216)`) | 7 | PASS |
| 40 | 24 | `43B3:4D54` | `0x48884` | `decomp_43b3_4d54` (`crect_4arg(&DS:94DC, 16, 280, 376, 216)`) | 7 | PASS |
| 41 | 24 | `43B3:5388` | `0x48EB8` | `decomp_43b3_5388` (static init pair `4D54 + 4D6A`) | 3 | PASS |
| 42 | 24 | `43B3:48BE` | `0x483EE` | `decomp_43b3_48be` (vtable reset `0x762A` + optional vcall) | 13 | PASS |
| 43 | 24 | `43B3:4940` | `0x48470` | `decomp_43b3_4940` (scalar deleting dtor `48BE + 1055:0E06`) | 10 | PASS |

### Batch 4 Verified Functions (V49, +16 Functions, Total 59/59 PASS — First 100% Cleared Module: `mod06_seg18A6` 4/4!)

- Added `43B3:4474` (`0x47FA4`) 1-arg `nargs` resolution in `src/vm38cd.c`.
- **Achieved first 100% module clear**: `mod06_seg18A6` (`4/4 = 100.0%`), plus its exact dependency chain in `mod02`, `mod03`, and `mod23`, and pure data/initializer/arithmetic functions in `mod01`, `mod16`, and `mod25`.
- Expanded module coverage from `11/27` to **`16/27` modules (`59.3%`)**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 44 | 23 | `43B3:4474` | `0x47FA4` | `decomp_43b3_4474` (7-word struct zero/init, returns `this`) | 16 | PASS |
| 45 | 3 | `18A6:5D04` | `0x1E764` | `decomp_18a6_5d04` (`crect_4arg(&DS:91BA, 16, 280, 376, 216)`) | 7 | PASS |
| 46 | 2 | `18A6:5D1A` | `0x1E77A` | `decomp_18a6_5d1a` (init `DS:91AC` via `43B3:4474`) | 3 | PASS |
| 47 | 6 | `18A6:0000` | `0x18A60` | `decomp_18a6_0000` (`crect_4arg(&DS:806C, 16, 280, 376, 216)`) | 7 | PASS |
| 48 | 6 | `18A6:08B4` | `0x19314` | `decomp_18a6_08b4` (`DS:8097|=3`, port dlg & `cwin` pos init) | 35 | PASS |
| 49 | 6 | `18A6:2E0E` | `0x1B86E` | `decomp_18a6_2e0e` (`crect_4arg(&DS:9166, 16, 280, 376, 216)`) | 7 | PASS |
| 50 | 6 | `18A6:6552` | `0x1EFB2` | `decomp_18a6_6552` (static init pair `18A6:5D04 + 18A6:5D1A`) | 3 | PASS |
| 51 | 1 | `1055:2458` | `0x129A8` | `decomp_1055_2458` (vtable reset `0x6056` + optional vcall) | 11 | PASS |
| 52 | 1 | `1055:6558` | `0x16AA8` | `decomp_1055_6558` (32-bit scaled scroll thumb formula) | 23 | PASS |
| 53 | 1 | `1055:732A` | `0x1787A` | `decomp_1055_732a` (forwarder -> `43B3:2192` `cas_circ`) | 3 | PASS |
| 54 | 16 | `28FD:0000` | `0x28FD0` | `decomp_28fd_0000` (`crect_4arg(&DS:9288, 16, 280, 376, 216)`) | 7 | PASS |
| 55 | 16 | `28FD:3D68` | `0x2CD38` | `decomp_28fd_3d68` (`crect_4arg(&DS:93D4, 16, 280, 376, 216)`) | 7 | PASS |
| 56 | 25 | `4C33:20B2` | `0x4E3E2` | `decomp_4c33_20b2` (`crect_4arg(&DS:9510, 16, 280, 376, 216)`) | 7 | PASS |
| 57 | 25 | `4C33:20C8` | `0x4E3F8` | `decomp_4c33_20c8` (`DS:950C = 0x2BE00000 + 0xF5600000`) | 7 | PASS |
| 58 | 25 | `4C33:6998` | `0x52CC8` | `decomp_4c33_6998` (`crect_4arg(&DS:953E, 16, 280, 376, 216)`) | 7 | PASS |
| 59 | 25 | `4C33:69AE` | `0x52CDE` | `decomp_4c33_69ae` (`DS:953A = 0x2BE00000 + 0xF5600000`) | 7 | PASS |

### Batch 5 Verified Functions (V50, +27 Functions, Total 86/86 PASS — 27/27 Modules 100% Activated!)

- Activated all 11 remaining untouched modules (`mod04`, `mod05`, `mod07`, `mod09`, `mod14`, `mod17`, `mod19`, `mod20`, `mod21`, `mod22`, `mod26`), reaching **27 / 27 (100%) `Main.exe` module coverage** with `mod06_seg18A6` at `4/4 (100%)` and `mod24_seg43B3` at `29/48 (60.4%)`.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 60 | 4 | `18A6:002E` | `0x18A8E` | `decomp_18a6_002e` (identity return `arg0`) | 2 | PASS |
| 61 | 4 | `18A6:335E` | `0x1BDBE` | `decomp_18a6_335e` (forwarder -> `18A6:2E0E`) | 2 | PASS |
| 62 | 5 | `18A6:0016` | `0x18A76` | `decomp_18a6_0016` (`return 0`) | 2 | PASS |
| 63 | 5 | `18A6:03A6` | `0x18E06` | `decomp_18a6_03a6` (`return 0`) | 2 | PASS |
| 64 | 7 | `2078:1E18` | `0x22598` | `decomp_2078_1e18` (`crect_4arg(&DS:91FA, 16, 280, 376, 216)`) | 7 | PASS |
| 65 | 7 | `2078:54F0` | `0x25C70` | `decomp_2078_54f0` (`crect_4arg(&DS:9238, 16, 280, 376, 216)`) | 7 | PASS |
| 66 | 7 | `2078:5E9C` | `0x2661C` | `decomp_2078_5e9c` (`crect_4arg(&DS:924E, 16, 280, 376, 216)`) | 7 | PASS |
| 67 | 9 | `2078:02C2` | `0x20A42` | `decomp_2078_02c2` (`*(u32*)(arg0+0x44) = arg1_lo \| arg2_hi<<16`) | 4 | PASS |
| 68 | 9 | `2078:58B2` | `0x26032` | `decomp_2078_58b2` (forwarder -> `2078:54F0`) | 2 | PASS |
| 69 | 14 | `28FD:2910` | `0x2B8E0` | `decomp_28fd_2910` (ring counter `DS:49E4 = (DS:49E4+1) % arg0`) | 7 | PASS |
| 70 | 14 | `28FD:4FF4` | `0x2DFC4` | `decomp_28fd_4ff4` (`crect_4arg(&DS:93EC, 16, 280, 376, 216)`) | 7 | PASS |
| 71 | 14 | `28FD:59B8` | `0x2E988` | `decomp_28fd_59b8` (forwarder -> `28FD:4FF4`) | 2 | PASS |
| 72 | 19 | `31CA:37EC` | `0x3548C` | `decomp_31ca_37ec` (`crect_4arg(&DS:9454, 16, 280, 376, 216)`) | 7 | PASS |
| 73 | 19 | `31CA:537E` | `0x3701E` | `decomp_31ca_537e` (`crect_4arg(&DS:9558, 16, 280, 376, 216)`) | 7 | PASS |
| 74 | 17 | `31CA:5564` | `0x37204` | `decomp_31ca_5564` (`DS:8788=640, DS:878A=400` PC-98 screen dims) | 5 | PASS |
| 75 | 17 | `31CA:43FA` | `0x3609A` | `decomp_31ca_43fa` (`crect_4arg(&DS:94A8, 16, 280, 376, 216)`) | 7 | PASS |
| 76 | 17 | `31CA:43F0` | `0x36090` | `decomp_31ca_43f0` (forwarder -> `31CA:37EC`) | 2 | PASS |
| 77 | 20 | `31CA:0000` | `0x31CA0` | `decomp_31ca_0000` (`crect_4arg(&DS:941A, 16, 280, 376, 216)`) | 7 | PASS |
| 78 | 20 | `31CA:4410` | `0x360B0` | `decomp_31ca_4410` (`DS:94CA = 0x2BE00000 + 0xF5600000`) | 7 | PASS |
| 79 | 21 | `3B1A:3376` | `0x3E516` | `decomp_3b1a_3376` (`*(u16*)(this+0x12) = arg1`) | 3 | PASS |
| 80 | 21 | `3B1A:3C40` | `0x3EDE0` | `decomp_3b1a_3c40` (`*(u16*)(arg0+0x5C) = arg1`) | 4 | PASS |
| 81 | 22 | `3B1A:3552` | `0x3E6F2` | `decomp_3b1a_3552` (`return arg0 + 20`) | 3 | PASS |
| 82 | 22 | `3B1A:3B72` | `0x3ED12` | `decomp_3b1a_3b72` (`return *(u16*)(arg0+17)`) | 4 | PASS |
| 83 | 22 | `3B1A:3022` | `0x3E1C2` | `decomp_3b1a_3022` (`DS:80BA=arg2, DS:80BC=arg1`) | 5 | PASS |
| 84 | 26 | `544F:0D28` | `0x55218` | `decomp_544f_0d28` (`return *(u16*)DS:5AEC`) | 3 | PASS |
| 85 | 26 | `544F:0D9E` | `0x5528E` | `decomp_544f_0d9e` (`return *(u8*)DS:5ABE`) | 3 | PASS |
| 86 | 26 | `544F:0E5E` | `0x5534E` | `decomp_544f_0e5e` (`*(u32*)DS:5AF8 = 0`) | 4 | PASS |

### Batch 6 Verified Functions (V51, +25 Functions, Total 111/111 PASS — 100+ Milestone Crossed!)

- Deepened pure data accessors, struct methods, `CRect`/`CWin` helpers, and DMA/timer globals across `mod21_seg3B1A` (+7), `mod22_seg3B1A` (+10), and `mod26_seg544F` (+8), crossing **111 / 2,118 (5.24%)** bit-exact VM38CD Oracle verified 1:1 pure-C functions across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 87 | 21 | `3B1A:0350` | `0x3B4F0` | `decomp_3b1a_0350` (`return *(u16*)DS:805C`) | 3 | PASS |
| 88 | 21 | `3B1A:3526` | `0x3E6C6` | `decomp_3b1a_3526` (`return *(u16*)(arg0+0x5C)`) | 4 | PASS |
| 89 | 21 | `3B1A:3794` | `0x3E934` | `decomp_3b1a_3794` (`*(u16*)(arg0+0x5C) = 0`) | 4 | PASS |
| 90 | 21 | `3B1A:3488` | `0x3E628` | `decomp_3b1a_3488` (`cwin_dtor` virtual call) | 4 | PASS |
| 91 | 21 | `3B1A:3494` | `0x3E634` | `decomp_3b1a_3494` (`cwin_dtor` virtual call) | 4 | PASS |
| 92 | 21 | `3B1A:6FEA` | `0x4218A` | `decomp_3b1a_6fea` (`*(u16*)(arg0+0x5C) = arg1`) | 4 | PASS |
| 93 | 21 | `3B1A:315A` | `0x3E2FA` | `decomp_3b1a_315a` (`*(u16*)(arg0+17) = arg1`) | 4 | PASS |
| 94 | 22 | `3B1A:0346` | `0x3B4E6` | `decomp_3b1a_0346` (`return *(u16*)DS:805A`) | 3 | PASS |
| 95 | 22 | `3B1A:37DE` | `0x3E97E` | `decomp_3b1a_37de` (`return *(u16*)(arg0+0x12)`) | 4 | PASS |
| 96 | 22 | `3B1A:3244` | `0x3E3E4` | `decomp_3b1a_3244` (`cwin_dtor` virtual call) | 4 | PASS |
| 97 | 22 | `3B1A:0094` | `0x3B234` | `decomp_3b1a_0094` (`crect_4arg(&DS:7D54, ...)`) | 7 | PASS |
| 98 | 22 | `3B1A:675E` | `0x418FE` | `decomp_3b1a_675e` (`crect_4arg(&DS:8E46, ...)`) | 7 | PASS |
| 99 | 22 | `3B1A:677E` | `0x4191E` | `decomp_3b1a_677e` (`crect_4arg(&DS:8E4E, ...)`) | 7 | PASS |
| 100 | 22 | `3B1A:4218` | `0x3F3B8` | `decomp_3b1a_4218` (`(*(u8*)(arg0+0x11) & 2) ? 1 : 0`) | 5 | PASS |
| 101 | 22 | `3B1A:4228` | `0x3F3C8` | `decomp_3b1a_4228` (`(*(u8*)(arg0+0x11) & 1) ? 1 : 0`) | 5 | PASS |
| 102 | 22 | `3B1A:4238` | `0x3F3D8` | `decomp_3b1a_4238` (`(*(u8*)(arg0+0x11) & 2) ? 1 : 0`) | 5 | PASS |
| 103 | 22 | `3B1A:3964` | `0x3EB04` | `decomp_3b1a_3964` (`(*(u16*)(arg0+19) & 1) ? 1 : 0`) | 5 | PASS |
| 104 | 26 | `544F:0082` | `0x54572` | `decomp_544f_0082` (`return *(u16*)DS:5AE8`) | 3 | PASS |
| 105 | 26 | `544F:00E0` | `0x545D0` | `decomp_544f_00e0` (`return *(u16*)DS:5AEA`) | 3 | PASS |
| 106 | 26 | `544F:0DCE` | `0x552BE` | `decomp_544f_0dce` (`*(u8*)DS:5ABE = arg0`) | 4 | PASS |
| 107 | 26 | `544F:0E4E` | `0x5533E` | `decomp_544f_0e4e` (`*(u32*)DS:5AF8 = arg1_lo \| arg2_hi<<16`) | 4 | PASS |
| 108 | 26 | `544F:071A` | `0x54C0A` | `decomp_544f_071a` (`return *(u16*)(arg0+2)`) | 4 | PASS |
| 109 | 26 | `544F:0DBE` | `0x552AE` | `decomp_544f_0dbe` (`return *(u8*)(0x5AC0 + (u8)arg1)`) | 4 | PASS |
| 110 | 26 | `544F:005C` | `0x5454C` | `decomp_544f_005c` (`crect_4arg(&DS:9560, ...)`) | 7 | PASS |
| 111 | 26 | `544F:04F2` | `0x549E2` | `decomp_544f_04f2` (`DS:5AF6 = 0; DS:5AF4 = 0`) | 5 | PASS |

### Batch 7 Verified Functions (V52, +16 Functions, Total 127/127 PASS — `mod24_seg43B3` 45/48 = 93.8%, 100% Non-Modal Cleared!)

- Disassembled and implemented 2 native 16-bit x86 helpers in `src/vm38cd_hal.c`: `18A6:2508` (`th_18a6_2508_ctor`, 47B C++ constructor) and `43B3:7286` (`th_43b3_7286_side_troops`, 147B `BattleGrid::total_troops_plus1`).
- Translated and bit-exact verified **16 more functions** in `mod24_seg43B3` (bringing `mod24_seg43B3` to **45 / 48 = 93.8%** — 100% of all non-modal functions in `mod24`, including the 135-insn Battle AI Command & Rout Selector `43B3:4BCC`, 83-insn Battle Duel/Event Officer Picker `43B3:5172`, and 40-insn Active Battle Officer Picker `43B3:4DD4`; only the 3 interactive modal dialog loops `43B3:4A50`, `43B3:51E6`, `43B3:537A` remain).
- Total verified 1:1 pure-C functions: **127 / 2,118 (6.00%)** across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 112 | 24 | `43B3:44C4` | `0x47FF4` | `decomp_43b3_44c4` (dtor forwarder -> `1055:5B32`) | 3 | PASS |
| 113 | 24 | `43B3:459A` | `0x480CA` | `decomp_43b3_459a` (dtor forwarder -> `3B1A:3238`) | 3 | PASS |
| 114 | 24 | `43B3:462A` | `0x4815A` | `decomp_43b3_462a` (dtor forwarder -> `3B1A:31AC`) | 3 | PASS |
| 115 | 24 | `43B3:46AE` | `0x481DE` | `decomp_43b3_46ae` (dtor forwarder -> `3B1A:3488`) | 3 | PASS |
| 116 | 24 | `43B3:4954` | `0x48484` | `decomp_43b3_4954` (dtor forwarder -> `3B1A:3488`) | 3 | PASS |
| 117 | 24 | `43B3:4736` | `0x48266` | `decomp_43b3_4736` (static init `43B3:4710` + `43B3:4726`) | 3 | PASS |
| 118 | 24 | `43B3:4D48` | `0x48878` | `decomp_43b3_4d48` (static init `43B3:4960` + `43B3:4976`) | 3 | PASS |
| 119 | 24 | `43B3:43BC` | `0x47EEC` | `decomp_43b3_43bc` (ctor: `3B1A:3458` + vtable `0x6FD6`) | 6 | PASS |
| 120 | 24 | `43B3:43A8` | `0x47ED8` | `decomp_43b3_43a8` (scalar deleting dtor `18A6:4F5A` + `1055:0E06`) | 10 | PASS |
| 121 | 24 | `43B3:44B0` | `0x47FE0` | `decomp_43b3_44b0` (scalar deleting dtor `43B3:44C4` + `1055:0E06`) | 10 | PASS |
| 122 | 24 | `43B3:45C6` | `0x480F6` | `decomp_43b3_45c6` (scalar deleting dtor `2078:4AF4` + `1055:0E06`) | 10 | PASS |
| 123 | 24 | `43B3:47CA` | `0x482FA` | `decomp_43b3_47ca` (scalar deleting dtor `43B3:459A` + `1055:0E06`) | 10 | PASS |
| 124 | 24 | `43B3:4636` | `0x48166` | `decomp_43b3_4636` (ctor: `18A6:2508` + vtable `0x73FA` + fields `+6/+8/+10`) | 12 | PASS |
| 125 | 24 | `43B3:4DD4` | `0x48904` | `decomp_43b3_4dd4` (pick active battle officer passing `43B3:12CA`) | 40 | PASS |
| 126 | 24 | `43B3:5172` | `0x48CA2` | `decomp_43b3_5172` (pick battle officer for duel/event if outnumbered) | 83 | PASS |
| 127 | 24 | `43B3:4BCC` | `0x486FC` | `decomp_43b3_4bcc` (battle AI command & rout selector: 0/1/2/3/4) | 135 | PASS |

### Batch 8 Verified Functions (V53, +23 Functions, Total 150/150 PASS — 150+ Milestone & `mod25` 21/29 = 72.4%!)

- Disassembled and registered native 16-bit x86 helper `3B1A:187E` (`th_3b1a_187e_cwin_b13_bit1`, 20B `(*(u8*)(this+0x13) & 2) ? 1 : 0`) in `src/vm38cd_hal.c`.
- Swept small modules `mod25_seg4C33` (+17 -> **21 / 29 = 72.4%**), `mod16_seg28FD` (+4 -> **7 / 20 = 35.0%**), and `mod01_seg1055` (+2 -> **5 / 18 = 27.8%**), reaching **150 / 2,118 (7.08%)** bit-exact VM38CD Oracle verified 1:1 pure-C functions across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 128 | 25 | `4C33:2262` | `0x4E592` | `decomp_4c33_2262` (menu table init `DS:9504` via `3B1A:3B82`) | 7 | PASS |
| 129 | 25 | `4C33:6A6C` | `0x52D9C` | `decomp_4c33_6a6c` (menu table init `DS:9532` via `3B1A:3B82`) | 7 | PASS |
| 130 | 25 | `4C33:239C` | `0x4E6CC` | `decomp_4c33_239c` (static init `20B2 + 20C8 + 2262`) | 4 | PASS |
| 131 | 25 | `4C33:6B70` | `0x52EA0` | `decomp_4c33_6b70` (static init `6998 + 69AE + 6A6C`) | 4 | PASS |
| 132 | 25 | `4C33:23CE` | `0x4E6FE` | `decomp_4c33_23ce` (forwarder -> `3B1A:3A44`) | 5 | PASS |
| 133 | 25 | `4C33:21CE` | `0x4E4FE` | `decomp_4c33_21ce` (conditional `CWin` hide/redraw) | 8 | PASS |
| 134 | 25 | `4C33:21E2` | `0x4E512` | `decomp_4c33_21e2` (conditional `CWin` show) | 10 | PASS |
| 135 | 25 | `4C33:238A` | `0x4E6BA` | `decomp_4c33_238a` (`CWin` zero-init via `3B1A:33FA`) | 9 | PASS |
| 136 | 25 | `4C33:23F0` | `0x4E720` | `decomp_4c33_23f0` (dtor: vtable `0x7706` + `3B1A:3488`) | 13 | PASS |
| 137 | 25 | `4C33:23DC` | `0x4E70C` | `decomp_4c33_23dc` (scalar deleting dtor `4C33:23F0 + 1055:0E06`) | 10 | PASS |
| 138 | 25 | `4C33:6BB0` | `0x52EE0` | `decomp_4c33_6bb0` (dtor: vtable `0x78E6`) | 12 | PASS |
| 139 | 25 | `4C33:6B9C` | `0x52ECC` | `decomp_4c33_6b9c` (scalar deleting dtor `4C33:6BB0 + 1055:0E06`) | 10 | PASS |
| 140 | 25 | `4C33:21F8` | `0x4E528` | `decomp_4c33_21f8` (draw battle pre-action header `"%s軍 合戦前行動"`) | 20 | PASS |
| 141 | 25 | `4C33:240C` | `0x4E73C` | `decomp_4c33_240c` (scalar/vector deleting dtor `3B1A:358A + 1055:0E06`) | 23 | PASS |
| 142 | 25 | `4C33:23AA` | `0x4E6DA` | `decomp_4c33_23aa` (`CWin` full geometry/color/visibility setup) | 19 | PASS |
| 143 | 16 | `28FD:28F2` | `0x2B8C2` | `decomp_28fd_28f2` (format officer name via `43B3:170E + 28FD:3E98`) | 5 | PASS |
| 144 | 16 | `28FD:5058` | `0x2E028` | `decomp_28fd_5058` (planar tile blit loop `(w>>3)*h x 28FD:500E`) | 20 | PASS |
| 145 | 1 | `1055:794C` | `0x17E9C` | `decomp_1055_794c` (alternating row color + list item draw) | 16 | PASS |
| 146 | 16 | `28FD:147A` | `0x2A44A` | `decomp_28fd_147a` (castle active lord eligibility check) | 21 | PASS |
| 147 | 16 | `28FD:3EF2` | `0x2CEC2` | `decomp_28fd_3ef2` (format message into `DS:158A` via `28FD:3ECA`) | 6 | PASS |
| 148 | 1 | `1055:255C` | `0x12AAC` | `decomp_1055_255c` (sync dialog coords `DS:029C/029E` + show) | 28 | PASS |
| 149 | 25 | `4C33:6B36` | `0x52E66` | `decomp_4c33_6b36` (update officer info panel `+0x44` & redraw) | 35 | PASS |
| 150 | 25 | `4C33:2220` | `0x4E550` | `decomp_4c33_2220` (battle pre-action window event dispatcher) | 39 | PASS |

### Batch 9 Verified Functions (V54, +10 Functions, Total 160/160 PASS — `mod25` 75.9%, `mod16` 50.0%, `mod01` 50.0%!)

- **Bonus VM Bug Fixed via Oracle**: Fixed `0x95` (`ADD_L16`) in `src/vm38cd.c` to scale local frame offset by `* 2` (`vm->bp + (int)v * 2`, matching `0x97 ADD_L`), ensuring `ADD_L16 [bp+3] += 2` (`1055:7786`) and `ADD_L16 [bp+5] += 18` (`1055:686A`) execute bit-exact.
- Widened `PcodeDecompEntry.sample_args[4]` -> `sample_args[8]` in `include/pcode_decomp.h` to support 5-arg (`1055:66DE`) and 7-arg (`1055:77C4`) Oracle entries (internal struct only; zero ABI impact on `Scenario`/saves).
- Disassembled and registered 6 native 16-bit x86 helpers in `src/vm38cd_hal.c`: `43B3:3AE8` (`th_unit_byte_fld` +0x13), `43B3:429A` (`th_43b3_429a_5d31_b0d`), `43B3:0EE2` (`th_43b3_0ee2_off_set_45`), `3B1A:1822` (`th_3b1a_1822_cwin_w0c`), `43B3:707A` (`th_43b3_707a_find_unit_slot`), and `43B3:2ED6` (`th_43b3_2ed6_cas_off_cnt`).
- Translated and bit-exact verified **10 more functions** across `mod25_seg4C33` (+1 -> **22 / 29 = 75.9%**), `mod16_seg28FD` (+3 -> **10 / 20 = 50.0%**), `mod01_seg1055` (+4 -> **9 / 18 = 50.0%**), and `mod00_seg1055` (+2 -> **6 / 197 = 3.0%**), reaching **160 / 2,118 (7.55%)** across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 151 | 25 | `4C33:6A34` | `0x52D64` | `decomp_4c33_6a34` (draw `"%s軍"` + `"残り%dターン"` battle header) | 28 | PASS |
| 152 | 16 | `28FD:23D2` | `0x2B3A2` | `decomp_28fd_23d2` (randomize `+0x45` stat for officers in clan `0..399`) | 22 | PASS |
| 153 | 16 | `28FD:4DCA` | `0x2DD9A` | `decomp_28fd_4dca` (battle/duel side setup writing `DS:4F2A..4F34`) | 56 | PASS |
| 154 | 16 | `28FD:0B44` | `0x29B14` | `decomp_28fd_0b44` (strategic castle-pair target search) | 50 | PASS |
| 155 | 1 | `1055:665C` | `0x16BAC` | `decomp_1055_665c` (scan & clamp `-1`-terminated u16 array) | 34 | PASS |
| 156 | 1 | `1055:7A54` | `0x17FA4` | `decomp_1055_7a54` (forwarder -> `43B3:429A`) | 3 | PASS |
| 157 | 1 | `1055:66DE` | `0x16C2E` | `decomp_1055_66de` (vertical/diagonal 2-byte Kanji string draw, 5 args) | 37 | PASS |
| 158 | 1 | `1055:77C4` | `0x17D14` | `decomp_1055_77c4` (court-rank select dialog ctor, 7 args) | 27 | PASS |
| 159 | 0 | `1055:77A4` | `0x17CF4` | `decomp_1055_77a4` (count `-1`-terminated u16 array up to 256) | 16 | PASS |
| 160 | 0 | `1055:7786` | `0x17CD6` | `decomp_1055_7786` (fill u16 array with `0xFFFF`) | 15 | PASS |

### Batch 10 Verified Functions (V55, +40 Functions, Total 200/200 PASS — 200+ Milestone & `mod23` 43/70 = 61.4%!)

- Added 17 `nargs=1` entries in `src/vm38cd.c` for `mod23` internal `fl=0x0060` destructors and cross-module destructor callees (`43B3:4388/43CC/456E/458E/47F2/4912/462A/46AE/4954`, `3B1A:3468`, `18A6:5750/6626`, `2078:4D1A/5096/532C`, `28FD:25EA/281E`).
- Swept **40 functions** in `mod23_seg43B3` (`#161..#200`), lifting `mod23_seg43B3` from `3/70 (4.3%)` to **`43 / 70 = 61.4%`** and crossing the **200+ verified 1:1 pure-C functions milestone**: **`200 / 2,118` (`9.44%`)** across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 161 | 23 | `43B3:436A` | `0x47E9A` | `decomp_43b3_436a` (`return *(u8*)(self+0)`) | 3 | PASS |
| 162 | 23 | `43B3:44E4` | `0x48014` | `decomp_43b3_44e4` (`return *(u16*)(self+0x62)`) | 3 | PASS |
| 163 | 23 | `43B3:450E` | `0x4803E` | `decomp_43b3_450e` (empty void `RET`) | 1 | PASS |
| 164 | 23 | `43B3:4552` | `0x48082` | `decomp_43b3_4552` (empty void `RET`) | 1 | PASS |
| 165 | 23 | `43B3:4666` | `0x48196` | `decomp_43b3_4666` (`return *(u16*)(self+0x5E)`) | 3 | PASS |
| 166 | 23 | `43B3:4680` | `0x481B0` | `decomp_43b3_4680` (`*(u16*)(self+0x38) = arg1`) | 3 | PASS |
| 167 | 23 | `43B3:468C` | `0x481BC` | `decomp_43b3_468c` (`*(u16*)(self+0x36) = (arg1!=0)?1:0`) | 6 | PASS |
| 168 | 23 | `43B3:4766` | `0x48296` | `decomp_43b3_4766` (`self+0x0E/0x10/0x12 = arg3/arg2/arg1`) | 7 | PASS |
| 169 | 23 | `43B3:4778` | `0x482A8` | `decomp_43b3_4778` (`self+0x14/0x18/0x1C` 3x u32 setter, 7 args) | 7 | PASS |
| 170 | 23 | `43B3:478C` | `0x482BC` | `decomp_43b3_478c` (`self+0x20/0x22/0x24 = arg3/arg2/arg1`) | 7 | PASS |
| 171 | 23 | `43B3:479E` | `0x482CE` | `decomp_43b3_479e` (`if *(self+0x60) DS:08AA=0x0B01; return 1`) | 7 | PASS |
| 172 | 23 | `43B3:47FE` | `0x4832E` | `decomp_43b3_47fe` (`return *(u16*)(self+0x4E)`) | 3 | PASS |
| 173 | 23 | `43B3:4922` | `0x48452` | `decomp_43b3_4922` (`return 0`) | 2 | PASS |
| 174 | 23 | `43B3:4976` | `0x484A6` | `decomp_43b3_4976` (`DS:94D8 = 0x2BE00000 + 0xF5600000`) | 7 | PASS |
| 175 | 23 | `43B3:4710` | `0x48240` | `decomp_43b3_4710` (`crect_4arg(&DS:933A, 16, 280, 376, 216)`) | 7 | PASS |
| 176 | 23 | `43B3:4672` | `0x481A2` | `decomp_43b3_4672` (`strcpy(self+64, arg1)` via `1055:0EB4`) | 5 | PASS |
| 177 | 23 | `43B3:46DA` | `0x4820A` | `decomp_43b3_46da` (`strcpy(*(self+0x36), arg1)` via `1055:0EB4`) | 4 | PASS |
| 178 | 23 | `43B3:4912` | `0x48442` | `decomp_43b3_4912` (`free(*(self+169))` via `1055:0E06`) | 6 | PASS |
| 179 | 23 | `43B3:48F2` | `0x48422` | `decomp_43b3_48f2` (scalar deleting dtor `43B3:4912 + 1055:0E06`) | 10 | PASS |
| 180 | 23 | `43B3:4388` | `0x47EB8` | `decomp_43b3_4388` (dtor forwarder -> `3B1A:31AC`) | 3 | PASS |
| 181 | 23 | `43B3:4374` | `0x47EA4` | `decomp_43b3_4374` (scalar deleting dtor `43B3:4388 + 1055:0E06`) | 10 | PASS |
| 182 | 23 | `43B3:43CC` | `0x47EFC` | `decomp_43b3_43cc` (dtor forwarder -> `3B1A:3468`) | 3 | PASS |
| 183 | 23 | `43B3:43D8` | `0x47F08` | `decomp_43b3_43d8` (scalar deleting dtor `43B3:43CC + 1055:0E06`) | 10 | PASS |
| 184 | 23 | `43B3:456E` | `0x4809E` | `decomp_43b3_456e` (dtor forwarder -> `3B1A:19E8`) | 3 | PASS |
| 185 | 23 | `43B3:455A` | `0x4808A` | `decomp_43b3_455a` (scalar deleting dtor `43B3:456E + 1055:0E06`) | 10 | PASS |
| 186 | 23 | `43B3:458E` | `0x480BE` | `decomp_43b3_458e` (dtor forwarder -> `3B1A:3238`) | 3 | PASS |
| 187 | 23 | `43B3:457A` | `0x480AA` | `decomp_43b3_457a` (scalar deleting dtor `43B3:458E + 1055:0E06`) | 10 | PASS |
| 188 | 23 | `43B3:47F2` | `0x48322` | `decomp_43b3_47f2` (dtor forwarder -> `3B1A:3238`) | 3 | PASS |
| 189 | 23 | `43B3:47DE` | `0x4830E` | `decomp_43b3_47de` (scalar deleting dtor `43B3:47F2 + 1055:0E06`) | 10 | PASS |
| 190 | 23 | `43B3:4906` | `0x48436` | `decomp_43b3_4906` (dtor forwarder -> `3B1A:3488`) | 3 | PASS |
| 191 | 23 | `43B3:4616` | `0x48146` | `decomp_43b3_4616` (scalar deleting dtor `43B3:462A + 1055:0E06`) | 10 | PASS |
| 192 | 23 | `43B3:469A` | `0x481CA` | `decomp_43b3_469a` (scalar deleting dtor `43B3:46AE + 1055:0E06`) | 10 | PASS |
| 193 | 23 | `43B3:492C` | `0x4845C` | `decomp_43b3_492c` (scalar deleting dtor `43B3:4954 + 1055:0E06`) | 10 | PASS |
| 194 | 23 | `43B3:4450` | `0x47F80` | `decomp_43b3_4450` (scalar deleting dtor `18A6:5750 + 1055:0E06`) | 10 | PASS |
| 195 | 23 | `43B3:44D0` | `0x48000` | `decomp_43b3_44d0` (scalar deleting dtor `18A6:6626 + 1055:0E06`) | 10 | PASS |
| 196 | 23 | `43B3:45DA` | `0x4810A` | `decomp_43b3_45da` (scalar deleting dtor `2078:4D1A + 1055:0E06`) | 10 | PASS |
| 197 | 23 | `43B3:45EE` | `0x4811E` | `decomp_43b3_45ee` (scalar deleting dtor `2078:5096 + 1055:0E06`) | 10 | PASS |
| 198 | 23 | `43B3:4602` | `0x48132` | `decomp_43b3_4602` (scalar deleting dtor `2078:532C + 1055:0E06`) | 10 | PASS |
| 199 | 23 | `43B3:46E8` | `0x48218` | `decomp_43b3_46e8` (scalar deleting dtor `28FD:25EA + 1055:0E06`) | 10 | PASS |
| 200 | 23 | `43B3:46FC` | `0x4822C` | `decomp_43b3_46fc` (scalar deleting dtor `28FD:281E + 1055:0E06`) | 10 | PASS |

### Batch 11 Verified Functions (V56, +27 Functions, Total 227/227 PASS — **10%+ Milestone (10.72%)** & `mod26` 38/75 = 50.7%!)

- Added 3 internal `nargs` entries in `src/vm38cd.c` for `mod26` (`544F:08DC`, `544F:05F2`, `544F:05B2`).
- Swept **27 functions** in `mod26_seg544F` (`#201..#227`), lifting `mod26_seg544F` from `11/75 (14.7%)` to **`38 / 75 = 50.7%`** (7th module at >= 50% coverage) and crossing the **10% overall milestone**: **`227 / 2,118` (`10.72%`)** across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 201 | 26 | `544F:0072` | `0x54562` | `decomp_544f_0072` (empty void `RET`) | 1 | PASS |
| 202 | 26 | `544F:007A` | `0x5456A` | `decomp_544f_007a` (empty void `RET`) | 1 | PASS |
| 203 | 26 | `544F:04EA` | `0x549DA` | `decomp_544f_04ea` (empty void `RET`) | 1 | PASS |
| 204 | 26 | `544F:0E6A` | `0x5535A` | `decomp_544f_0e6a` (empty void `RET`) | 1 | PASS |
| 205 | 26 | `544F:0E72` | `0x55362` | `decomp_544f_0e72` (empty void `RET`) | 1 | PASS |
| 206 | 26 | `544F:0EA6` | `0x55396` | `decomp_544f_0ea6` (empty void `RET`) | 1 | PASS |
| 207 | 26 | `544F:0CFA` | `0x551EA` | `decomp_544f_0cfa` (`return 0`) | 2 | PASS |
| 208 | 26 | `544F:0D04` | `0x551F4` | `decomp_544f_0d04` (`return 0`) | 2 | PASS |
| 209 | 26 | `544F:0D6C` | `0x5525C` | `decomp_544f_0d6c` (forwarder -> `544F:00E0`, `*(u16*)DS:5AEA`) | 2 | PASS |
| 210 | 26 | `544F:0D76` | `0x55266` | `decomp_544f_0d76` (`return 1`) | 2 | PASS |
| 211 | 26 | `544F:0D80` | `0x55270` | `decomp_544f_0d80` (`return 0`) | 2 | PASS |
| 212 | 26 | `544F:0D8A` | `0x5527A` | `decomp_544f_0d8a` (`return 1`) | 2 | PASS |
| 213 | 26 | `544F:0D94` | `0x55284` | `decomp_544f_0d94` (`return 1`) | 2 | PASS |
| 214 | 26 | `544F:0EAE` | `0x5539E` | `decomp_544f_0eae` (forwarder -> `544F:005C` `crect DS:9560`) | 2 | PASS |
| 215 | 26 | `544F:08DC` | `0x54DCC` | `decomp_544f_08dc` (`dos_close(*(self+4))` via `1055:095E`) | 7 | PASS |
| 216 | 26 | `544F:09EE` | `0x54EDE` | `decomp_544f_09ee` (`*(u16*)(self+13) = 0`) | 7 | PASS |
| 217 | 26 | `544F:0DAA` | `0x5529A` | `decomp_544f_0daa` (`(*(u16*)DS:5ABA) ? *(u8*)DS:5ABC : 0xFF`) | 9 | PASS |
| 218 | 26 | `544F:0996` | `0x54E86` | `decomp_544f_0996` (`dos_lseek(*(self+4), off32, whence)` via `1055:09C7`) | 11 | PASS |
| 219 | 26 | `544F:0AEA` | `0x54FDA` | `decomp_544f_0aea` (`if (*(self+13) == 0) 544F:08DC(self)`) | 11 | PASS |
| 220 | 26 | `544F:0EB8` | `0x553A8` | `decomp_544f_0eb8` (`unsigned min16(arg0, arg1)`) | 12 | PASS |
| 221 | 26 | `544F:0C46` | `0x55136` | `decomp_544f_0c46` (`invoke DS:5AF8 callback if non-null else 0`) | 13 | PASS |
| 222 | 26 | `544F:0C2A` | `0x5511A` | `decomp_544f_0c2a` (`close file & free buffer *(self+6)`) | 14 | PASS |
| 223 | 26 | `544F:0D0E` | `0x551FE` | `decomp_544f_0d0e` (`query timer/status via 31CA:6026 if DS:5AEA != 0`) | 16 | PASS |
| 224 | 26 | `544F:0B62` | `0x55052` | `decomp_544f_0b62` (`if (*(self+13)) return 544F:05F2(self+6, arg1) else 0`) | 17 | PASS |
| 225 | 26 | `544F:0B02` | `0x54FF2` | `decomp_544f_0b02` (`if (*(self+13)) { 544F:05B2(self+6); *(self+13)=0; }`) | 19 | PASS |
| 226 | 26 | `544F:00EA` | `0x545DA` | `decomp_544f_00ea` (`reset DS:5ABA=0, DS:5ABC=0xFF`) | 22 | PASS |
| 227 | 26 | `544F:0D34` | `0x55224` | `decomp_544f_0d34` (`DMA block count calc -> DS:5AF6`) | 32 | PASS |

### Batch 12 Verified Functions (V57, +25 Functions, Total 252/252 PASS — **250+ Milestone (11.90%)** across `mod17..mod20`!)

- Swept **25 domestic, economy, officer-stat, and `CRect`/dialog-initializer functions** across `mod17_seg31CA` (+5 -> **8 / 87 = 9.2%**), `mod18_seg31CA` (+10 -> **11 / 104 = 10.6%**), `mod19_seg31CA` (+5 -> **7 / 92 = 7.6%**), and `mod20_seg31CA` (+5 -> **7 / 33 = 21.2%**), crossing the **250+ verified 1:1 pure-C functions milestone**: **`252 / 2,118` (`11.90%`)** across **27 / 27 modules**.

| # | Mod | CS:IP | Linear | Symbol | Insns | Oracle |
|---:|---:|---|---|---|---:|---|
| 228 | 17 | `31CA:575C` | `0x373FC` | `decomp_31ca_575c` (forwarder -> `31CA:537E` `crect DS:9558`) | 2 | PASS |
| 229 | 17 | `31CA:2748` | `0x343E8` | `decomp_31ca_2748` (`43B3:0886(oid) + 43B3:0A6C(oid)`) | 6 | PASS |
| 230 | 17 | `31CA:2758` | `0x343F8` | `decomp_31ca_2758` (`43B3:0886(oid) + 43B3:07D8(oid)`) | 6 | PASS |
| 231 | 17 | `31CA:3ACA` | `0x3576A` | `decomp_31ca_3aca` (`(43B3:07D8(oid) > 43B3:09D0(oid)) ? 1 : 0`) | 9 | PASS |
| 232 | 17 | `31CA:0068` | `0x31D08` | `decomp_31ca_0068` (`turn_castle_gold_to_rice`, returns `(amt/10000)+1`) | 13 | PASS |
| 233 | 18 | `31CA:0A02` | `0x326A2` | `decomp_31ca_0a02` (forwarder -> `31CA:0000` `crect DS:941A`) | 2 | PASS |
| 234 | 18 | `31CA:0A0C` | `0x326AC` | `decomp_31ca_0a0c` (`crect_4arg(&DS:942C, 16, 280, 376, 216)`) | 7 | PASS |
| 235 | 18 | `31CA:1858` | `0x334F8` | `decomp_31ca_1858` (forwarder -> `31CA:0A0C`) | 2 | PASS |
| 236 | 18 | `31CA:1862` | `0x33502` | `decomp_31ca_1862` (`crect_4arg(&DS:943C, 16, 280, 376, 216)`) | 7 | PASS |
| 237 | 18 | `31CA:2728` | `0x343C8` | `decomp_31ca_2728` (forwarder -> `31CA:1862`) | 2 | PASS |
| 238 | 18 | `31CA:2732` | `0x343D2` | `decomp_31ca_2732` (`crect_4arg(&DS:944A, 16, 280, 376, 216)`) | 7 | PASS |
| 239 | 18 | `31CA:2B52` | `0x347F2` | `decomp_31ca_2b52` (forwarder -> `28FD:5D8C(arg0)`) | 3 | PASS |
| 240 | 18 | `31CA:19D4` | `0x33674` | `decomp_31ca_19d4` (`28FD:6122(arg1, rand(3) + 127)`) | 7 | PASS |
| 241 | 18 | `31CA:19E6` | `0x33686` | `decomp_31ca_19e6` (`28FD:6122(arg1, rand(3) + 131)`) | 7 | PASS |
| 242 | 18 | `31CA:219E` | `0x33E3E` | `decomp_31ca_219e` (`28FD:6122(arg0, arg2); 28FD:6122(arg1, arg3)`) | 7 | PASS |
| 243 | 19 | `31CA:5720` | `0x373C0` | `decomp_31ca_5720` (empty void `RET`) | 1 | PASS |
| 244 | 19 | `31CA:5728` | `0x373C8` | `decomp_31ca_5728` (empty void `RET`) | 1 | PASS |
| 245 | 19 | `31CA:37E2` | `0x35482` | `decomp_31ca_37e2` (forwarder -> `31CA:2732`) | 2 | PASS |
| 246 | 19 | `31CA:012E` | `0x31DCE` | `decomp_31ca_012e` (`43B3:07D8(oid) + 43B3:09D0(oid)`) | 6 | PASS |
| 247 | 19 | `31CA:44AC` | `0x3614C` | `decomp_31ca_44ac` (`*(u8*)(43B3:707A(DS:9496, arg0) + 0x2F)`) | 5 | PASS |
| 248 | 20 | `31CA:5372` | `0x37012` | `decomp_31ca_5372` (static init `31CA:43FA` + `31CA:4410`) | 3 | PASS |
| 249 | 20 | `31CA:031A` | `0x31FBA` | `decomp_31ca_031a` (`43B3:09D0(oid) >> 4`) | 5 | PASS |
| 250 | 20 | `31CA:449A` | `0x3613A` | `decomp_31ca_449a` (`*(u16*)(*(u16*)(43B3:707A(DS:9496, arg0) + 53) + 0x2C)`) | 7 | PASS |
| 251 | 20 | `31CA:3ADE` | `0x3577E` | `decomp_31ca_3ade` (`(43B3:07D8(oid) + 43B3:09D0(oid)) >= 140 ? 1 : 0`) | 11 | PASS |
| 252 | 20 | `31CA:1062` | `0x32D02` | `decomp_31ca_1062` (`(43B3:0886 + 43B3:07D8 + 43B3:0B08) >= 210 ? 1 : 0`) | 14 | PASS |

### Batch 13 Verified Functions (V58, +50 Functions, Total 302/302 PASS — **300+ Milestone (14.26%)** across `mod21_seg3B1A` & `mod22_seg3B1A`!)

- Fixed `3B1A:3508` (`0x3E6A8`, previously mis-offset as `0x3E6AC`) and added 9 `nargs=1` destructor entries in `src/vm38cd.c` (`1055:5F8A`, `1055:6A28`, `1055:297E`, `1055:2458`, `3B1A:37FC/3A34/3C28/3C34/3CC0`).
- Swept **50 `CWin` / UI base-class functions** (`#253..#302`) across `mod21_seg3B1A` (+25 -> **`34 / 140 = 24.3%`**) and `mod22_seg3B1A` (+25 -> **`38 / 107 = 35.5%`**), crossing the **300+ verified 1:1 pure-C functions milestone**: **`302 / 2,118` (`14.26%`)** across **27 / 27 modules**.

| Range | Mod | Count | Category & Key Symbols | Oracle |
|---|---:|---:|---|---|
| `#253..#259` | 21 | 7 | Empty void `RET` stubs (`3B1A:035A/3276/351E/3988/3B94/3B9C/3BA4`) | PASS |
| `#260..#263` | 21 | 4 | `CWin` `CALL_VIRTUAL` wrappers (`3B1A:327E/3530/3382/33EA`) | PASS |
| `#264` | 21 | 1 | Constant `return 0` (`3B1A:3990`) | PASS |
| `#265..#268` | 21 | 4 | `CRect` initializers & forwarders (`3B1A:2DD0/3018` `DS:7D78`, `3B1A:3DE6/41D6` `DS:809A`) | PASS |
| `#269..#276` | 21 | 8 | `CWin` destructor forwarders -> `1055:5F8A` / `1055:6A28` (`3B1A:3A28/3A34/3C28/3C34/3CB4/3CC0/3D4A/3D56`) | PASS |
| `#277` | 21 | 1 | `CWin` destructor vtable `0x6676` + `free(*(self+2))` (`3B1A:3A50`) | PASS |
| `#278..#280` | 22 | 3 | `CRect` forwarders (`3B1A:04AE/6774/6F36`) | PASS |
| `#281..#291` | 22 | 11 | `CWin` destructor forwarders (`3B1A:31AC/3238/3468/37D2/37FC/3BE8/3BF4/3C74/3C80/3D0A/3D16`) | PASS |
| `#292..#294` | 22 | 3 | Core constructors: `3B1A:3B7E` (5-arg `MenuTable`/`CRect` 4-word ctor), `3B1A:3458` (`CWin` ctor + vtable `0x62D6`), `3B1A:322A` (`3B1A:2E38(self, -1)`) | PASS |
| `#295..#302` | 22 | 8 | Scalar deleting destructors (`3B1A:32B2/33B6/3444/37E8/39E0/3C00/3C14/3C8C`) | PASS |

### Batch 14 Verified Functions (V59, +21 Functions, Total 323/323 PASS — **15%+ Milestone (15.25%)** & `mod22` 54/107 = 50.5%!)

- Disassembled and registered native 16-bit x86 helper `3B1A:27AA` (`th_3b1a_27aa_cwin_base_dtor`, 14B `*(u16*)this = 0x5E4E`) in `src/vm38cd_hal.c`, unlocking the entire `CWin` base destructor chain across `mod21` and `mod22`.
- Raised `VM38CD_MAX_NATIVES` from `512` to `3072` in `include/vm38cd.h` (internal runtime struct only; zero ABI impact on `Scenario`/saves) so all 2,118 P-Code overrides and ~300 HAL thunks coexist without overflow.
- Swept **21 functions** (`#303..#323`) across `mod21_seg3B1A` (+5 -> **`39 / 140 = 27.9%`**) and `mod22_seg3B1A` (+16 -> **`54 / 107 = 50.5%`** — **8th module >= 50%**), crossing the **15% overall milestone**: **`323 / 2,118` (`15.25%`)** across **27 / 27 modules**.

| Range | Mod | Count | Category & Key Symbols | Oracle |
|---|---:|---:|---|---|
| `#303..#306` | 21 | 4 | `CWin` base destructor chain -> `3B1A:27AA` (`3B1A:32E6/32F2/3592/3586`) | PASS |
| `#307` | 21 | 1 | `3B1A:6794` (`*(self+0)=0x6676; *(self+2)=malloc(256)`) | PASS |
| `#308..#309` | 22 | 2 | `CWin` destructor forwarders -> `3B1A:32F2` (`3B1A:32DA/33DE`) | PASS |
| `#310..#316` | 22 | 7 | Scalar deleting destructors (`3B1A:32C6/33CA/355E/3CF6/3D6E/3D82/3D96`) | PASS |
| `#317..#323` | 22 | 7 | `CWin`/`CPoint` methods: `3B1A:3976` (bit1 flag), `3B1A:3954` (decremented `3A40`), `3B1A:011E` (`DS:9389 & 4`), `3B1A:39F4` (MI ctor `0x6616`/`0x661A`), `3B1A:3A62` (MI scalar dtor `self-38`), `3B1A:2C96` (`CPoint::operator!=`), `3B1A:2E38` (clan/rank slot clamped `<= 3`) | PASS |

### Batch 15 Verified Functions (V60, +58 Functions, Total 381/381 PASS — **350+ Milestone (17.99%)**, `mod07..mod15` Full Sweep!)

- Added reusable `decomp_crect_4arg_helper()` and `decomp_void_fwd_helper()` in `src/pcode_decomp.c` and swept **58 functions** (`#324..#381`) across all 9 strategy/diplomacy/battle/court modules (`mod07..mod15`):
  - `mod07_seg2078`: +5 -> **`9 / 96` (`9.4%`)**
  - `mod08_seg2078`: +4 -> **`6 / 71` (`8.5%`)**
  - `mod09_seg2078`: +8 -> **`10 / 96` (`10.4%`)**
  - `mod10_seg2078`: +9 -> **`10 / 79` (`12.7%`)**
  - `mod11_seg28FD`: +10 -> **`11 / 75` (`14.7%`)**
  - `mod12_seg28FD`: +5 -> **`6 / 69` (`8.7%`)**
  - `mod13_seg28FD`: +7 -> **`8 / 84` (`9.5%`)**
  - `mod14_seg28FD`: +3 -> **`6 / 80` (`7.5%`)**
  - `mod15_seg28FD`: +7 -> **`8 / 84` (`9.5%`)**
- Crossed the **350+ verified 1:1 pure-C functions milestone**: **`381 / 2,118` (`17.99%`)** across **27 / 27 modules**.

| Range | Mod | Count | Category & Key Symbols | Oracle |
|---|---:|---:|---|---|
| `#324..#328` | 07 | 5 | `CRect` forwarders (`2078:1E0E/54E6/5E92/7408`) & `2078:7412` (`crect DS:927E`) | PASS |
| `#329..#332` | 08 | 4 | `2078:154C` fwd, `2078:1556/43E4` (`crect`), `2078:5ADA` (`18A6:1C62(43B3:3572(arg0)) == 0`) | PASS |
| `#333..#340` | 09 | 8 | `CRect` forwarders (`2078:63EC/6DAE/7882`) & 5 `crect` inits (`2078:1A3E/58BC/63F6/6D22/6DB8`) | PASS |
| `#341..#349` | 10 | 9 | 3 `crect` inits (`2078:0000/4730/6B90`), 5 forwarders (`2078:1A34/1F3C/4726/6B86/6D18`), `2078:01A0` (`*(u16*)arg1==4` dispatch) | PASS |
| `#350..#359` | 11 | 10 | 5 forwarders (`28FD:0E50/362C/3D5E/4272/60A0`), `28FD:3D52` (`DS:4EBE=0`), 3 `crect` (`28FD:3636/427C/60AA`), `28FD:16F0` (`18A6:275A(a0)==a1`) | PASS |
| `#360..#364` | 12 | 5 | `28FD:3624` (void `RET`), `28FD:3ABC` (`return 0`), `28FD:39AA` (`DS:4EC0 -= arg0`), `28FD:7608` (`crect`), `28FD:3936` (`DS:4DBC[--DS:4EBC]` stack pop) | PASS |
| `#365..#371` | 13 | 7 | 2 forwarders (`28FD:3F28/7892`), `28FD:1CFA` (`MenuTable` init via `3B1A:3B7E`), 3 `crect` (`28FD:2594/3908/3F32`), `28FD:1846` (`(int16_t)1055:775C(a0) <= (int16_t)a1`) | PASS |
| `#372..#374` | 14 | 3 | `28FD:2588` (static init `1698`+`1CFA`), `28FD:59C2` (`crect`), `28FD:3978` (stream byte push `DS:4EC2++`, `++DS:4EC6 >= 254 -> DS:4EF0=1`) | PASS |
| `#375..#381` | 15 | 7 | 4 forwarders (`28FD:168E/364C/4FEA/60C0`), `28FD:2902` (`DS:49E4 = rand(6)` via `3B1A:5C1C`), 2 `crect` (`28FD:0E5A/1698`) | PASS |

### Batch 16 Verified Functions (V61: **402 / 2,118 = 18.98%**, 400+ Milestone, +8 Native x86 HALs + `mod11..mod15` +21)

Disassembled and registered 8 native 16-bit x86 helpers in `src/vm38cd_hal.c` (`43B3:1222` `off_unlink_itm`, `43B3:11C4` `off_append_itm`, `18A6:27B2` `court_clr_slt`, `43B3:0304` `off_clr_court`, `43B3:3278` `army_unit_cnt`, `43B3:33CA` `unit_unlink`, `43B3:34CE` `unit_reset`, `43B3:0032` `off_clan_act`) and added 4 unconditional `nargs` entries in `src/vm38cd.c` (`28FD:3996`, `28FD:3978`, `28FD:16F0`, `28FD:6006`), unlocking **21** additional battle & court logic functions (`#382..#402`) across `mod11..mod15`, crossing the **400+ verified 1:1 pure-C functions milestone** (**402 / 2,118 = 18.98%** across all 27/27 modules, `pass=402/402 fail=0 inst=402`, `278/278 PASS`):

| Range | Mod | Added | Summary | Oracle |
|---|---:|---:|---|---|
| `#382..#387` | 11 | 6 | `28FD:202A` (treasury unlink+append transfer), `28FD:00EE` (battle unit unlink+reset), `28FD:39CA/5A00/761E/762E` (`mod11` -> `17/75 = 22.7%`) | PASS |
| `#388..#392` | 12 | 5 | `28FD:1A7E`, `28FD:1F1A`, `28FD:39B8` (`3B1A:591A` itoa + stream push), `28FD:6006` (`18A6:6B52` P-Code dispatch), `28FD:7690` (`mod12` -> `11/69 = 15.9%`) | PASS |
| `#393..#395` | 13 | 3 | `28FD:01CC`, `28FD:391E`, `28FD:3996` (NUL-terminated string stream push via `28FD:3978`; `mod13` -> `11/84 = 13.1%`) | PASS |
| `#396..#399` | 14 | 4 | `28FD:16AE` (court slot clear+assign), `28FD:43BC`, `28FD:1196`, `28FD:1FDA` (active clan officer scan via `43B3:0032`; `mod14` -> `10/80 = 12.5%`) | PASS |
| `#400..#402` | 15 | 3 | `28FD:1828` (count court slots matching clan), `28FD:2B84`, `28FD:7646` (`mod15` -> `11/84 = 13.1%`) | PASS |

### Batch 17 Verified Functions (V62: **436 / 2,118 = 20.59%**, 20% Overall Milestone, `mod11..mod15` +34)

Deep-swept **34** additional non-modal battle & court logic functions (`#403..#436`) across `mod11..mod15`, crossing the **20% overall 1:1 pure-C decompilation milestone** (**436 / 2,118 = 20.59%** across all 27/27 modules, `pass=436/436 fail=0 inst=436`, `278/278 PASS`):

| Range | Mod | Added | New Total | Summary | Oracle |
|---|---:|---:|---:|---|---|
| `#403..#410` | 11 | +8 | `25/75 (33.3%)` | `28FD:1460` (loyalty==100 defection), `28FD:13E4/1566` (clan castle sweeps), `28FD:15FC` (successor), `28FD:166C` (elimination), `28FD:545A` (HUD refresh), `28FD:0ED2` (officer count), `28FD:3C50` (script pop) | PASS |
| `#411..#415` | 12 | +5 | `16/69 (23.2%)` | `28FD:4C9A`, `28FD:3D44` (script reset), `28FD:3EC6` (`DS:80E0` draw wrapper), `28FD:0EAA` (`43B3:00A8` officer count), `28FD:5D7A` | PASS |
| `#416..#422, #433` | 13 | +8 | `19/84 (22.6%)` | `28FD:5D5C/5D6A`, `28FD:03D8` (troop ratio), `28FD:4BFC` (player/AI route), `28FD:3602`, `28FD:143A` (loyalty==100 list scan), `28FD:0254` (zero-troop battle end), `28FD:2CCE` (castle officer match) | PASS |
| `#423..#427, #434` | 14 | +6 | `16/80 (20.0%)` | `28FD:4BEA`, `28FD:77E4` (`1055:7282` mode dispatch), `28FD:531A`, `28FD:5EDA` (indexed callback loop), `28FD:2F32` (hostile neighbor castle search), `28FD:5D4C` | PASS |
| `#428..#432, #435..#436` | 15 | +7 | `18/84 (21.4%)` | `28FD:5600/560E`, `28FD:161A/1588` (AI/player clan fall), `28FD:5478` (cross-side HUD), `28FD:5F3E` (`3B1A:598E` dialog box sizing), `28FD:171E` (max `43B3:0EB6` across 400 officers) | PASS |

### Batch 18 (V63) — `mod11..mod15` Battle & Court Sweep (`+35` -> `471 / 2,118 = 22.24%`, `mod11` >= 50%!)

Deep-swept **35** additional zero-missing-HAL battle & court logic functions (`#437..#471`) across `mod11..mod15` plus 8 unconditional `nargs` rules in `src/vm38cd.c` (`28FD:3CF2`, `28FD:2910`, `28FD:171E`, `28FD:1D88`, `1055:775C`, `28FD:3406`, `28FD:3ABC`, `28FD:39AA`), lifting `mod11` to **`38 / 75 (50.7%)`** (**9th module >= 50%**) and every module in `mod11..mod15` to **`>= 25%`** (**471 / 2,118 = 22.24%** across all 27/27 modules, `pass=471/471 fail=0 inst=471`, `278/278 PASS`):

| Range | Mod | Added | New Total | Summary | Oracle |
|---|---:|---:|---:|---|---|
| `#437..#449` | 11 | +13 | `38/75 (50.7%)` | `28FD:5D1E` (msg dialog), `28FD:3398/2E78` (battle guards), `28FD:203A` (elegance code), `28FD:318E/331E/089A` (clan/officer/unit queries), `28FD:24D2` (court rank promotion), `28FD:35B6` (treasure menu), `28FD:2BF4/0FCC` (stat checks & mentorship), `28FD:342E` (officer shuffle & sort), `28FD:3AC6` (script arithmetic evaluator) | PASS |
| `#450..#451` | 12 | +2 | `18/69 (26.1%)` | `28FD:3406` (random word-array shuffle), `28FD:0DA6` (unit turn action & post-turn check) | PASS |
| `#452..#456` | 13 | +5 | `24/84 (28.6%)` | `28FD:1FFC` (stat-tiered message roll), `28FD:0F22` (castle faction officer), `28FD:1EEC` (rank eligibility scan), `28FD:2206` (collect clan officers), `28FD:16BE` (array element removal) | PASS |
| `#457..#460` | 14 | +4 | `20/80 (25.0%)` | `28FD:4126` (active clan unit sweep), `28FD:2C24` (castle lord chain check), `28FD:33DE` (random array shuffle), `28FD:2EB4` (lead >= 70 officer search) | PASS |
| `#461..#471` | 15 | +11 | `29/84 (34.5%)` | `28FD:3962` (encoded msg word), `28FD:2E96/32B8/3232` (battle/clan guards & formatted msg), `28FD:77C2` (castle banner), `28FD:3A5A` (BGM setup), `28FD:01A4` (clear battle table), `28FD:116A` (free clan slot), `28FD:5B9C` (UI widget attach), `28FD:029C` (10-round duel loop), `28FD:2B0C` (low-elegance officer check) | PASS |

### Batch 19 (V64) — `mod12..mod15` Battle & Court Sweep (`+38` -> `509 / 2,118 = 24.03%`, **500+ Milestone!**)

Harvested **38** ultra-clean battle, court diplomacy, and CWin UI functions (`#472..#509`) across `mod12..mod15`, plus 2 native unit-resource HALs in `src/vm38cd_hal.c` (`43B3:3722` `unit_set_gold`, `43B3:37BC` `unit_set_food`) and 1 unconditional `nargs` rule in `src/vm38cd.c` (`0x3E358u` `3B1A:31B8`), crossing the **500+ verified 1:1 pure-C functions milestone** (**`509 / 2,118 = 24.03%`** across all 27/27 modules, `pass=509/509 fail=0 inst=509`, `278/278 PASS`) and lifting every module in `mod11..mod15` to **`>= 33.8%`**:

| Range | Mod | Added | New Total | Summary | Oracle |
|---|---:|---:|---:|---|---|
| `#472..#483` | 12 | +12 | `30/69 (43.5%)` | `28FD:5E02` (CWin ctor), `28FD:3300/2D6C/328E/3208` (battle/clan msg guards), `28FD:0B28` (adjacent castle match), `28FD:0274` (70–90% troop attrition), `28FD:4F2A` (battle result banner/BGM), `28FD:4E22` (90% gold/rice loot), `28FD:5B6C` (UI widget attach), `28FD:1D88` (SE 18/19 + msg), `28FD:03F0` (AI court/diplomacy action #1) | PASS |
| `#484..#494` | 13 | +11 | `35/84 (41.7%)` | `28FD:31F4` (random msg 1161+rand(6)), `28FD:4AF6` (post-battle cleanup), `28FD:17D4` (400-officer clear), `28FD:2D4E/2E5A` (rank guards), `28FD:487A` (officer msg 579/589), `28FD:0D16` (action dispatch), `28FD:00D0` (active officer count), `28FD:59D8` (CWin ctor), `28FD:0B02` (adjacent castle filter), `28FD:045E` (AI court/diplomacy action #3) | PASS |
| `#495..#501` | 14 | +7 | `27/80 (33.8%)` | `28FD:2924/2D3A` (random msgs 1125/1144), `28FD:4E78` (battle banner msg 555), `28FD:32D6/325C` (clan/stat msg guards), `28FD:0EFA` (active officer scan), `28FD:31C2` (>=5 allied clans check) | PASS |
| `#502..#509` | 15 | +8 | `37/84 (44.0%)` | `28FD:010A` (muldiv+pct formula), `28FD:1AA4` (combat modifier), `28FD:418E` (400-officer tag clear), `28FD:4E54` (post-battle officer status roll), `28FD:137C` (loyalty threshold check), `28FD:1400` (defection event msg 1051), `28FD:0428/052C` (AI court/diplomacy actions #2 & #4) | PASS |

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

### Batch 20 Verified Functions (`src/pcode_decomp.c`, V65 — **25%+ Milestone & 12 Modules >= 50%**)

- **Added**: **+30** bit-exact 1:1 pure-C functions (`#510..#539`) across `mod12` (+5 -> `35/69 = 50.7%`), `mod13` (+8 -> `43/84 = 51.2%`), `mod14` (+10 -> `37/80 = 46.3%`), and `mod15` (+7 -> `44/84 = 52.4%`).
- **Native HALs Added (`src/vm38cd_hal.c`, +12)**: `43B3:35B8` (`unit_set_dest`), `43B3:3588` (`unit_set_tile`), `43B3:10A8` (`off_set_clan`), `3B1A:7EB0` (`off_set_w25`), `43B3:0E02` (`off_set_b44`), `43B3:0BA4` (`off_add_loy`), `43B3:0B3E` (`off_loy_mode`), `43B3:1300` (`off_lead_chk`), `43B3:1AAC` (`clan_set_dip`), `43B3:21BE` (`cas_set_fac`), `43B3:1DEA` (`clan_off_cnt`), `3B1A:7D7E` (`off_move_cas`).
- **VM `nargs` Rules Added (`src/vm38cd.c`, +17)**: `0x2A816u` (`28FD:1846`), `0x25148u` (`2078:49C8`), `0x2CA4Cu` (`28FD:3A7C`), `0x2C8EEu` (`28FD:391E`), `0x2C9B0u` (`28FD:39E0`), `0x3E5B4u` (`3B1A:3414`), `0x2A67Eu` (`28FD:16AE`), `0x2AA88u` (`28FD:1AB8`), `0x29D04u` (`28FD:0D34`), `0x29D3Cu` (`28FD:0D6C`), `0x29908u` (`28FD:0938`), `0x29784u` (`28FD:07B4`), `0x29CE6u` (`28FD:0D16`), `0x29620u` (`28FD:0650`), `0x299F4u` (`28FD:0A24`), `0x29B5Eu` (`28FD:0B8E`), `0x29BF2u` (`28FD:0C22`).
- **Cumulative Total**: **`539 / 2,118` (`25.45%`)** across **27 / 27 modules**, **12 modules >= 50%** (`mod24`, `mod06`, `mod25`, `mod23`, `mod13`, `mod15`, `mod11`, `mod12`, `mod26`, `mod22`, `mod01`, `mod16`), `pass=539/539 fail=0 inst=539`, `278/278 PASS`.

### Batch 21 Verified Functions (`src/pcode_decomp.c`, V66 — **`mod11..mod15` ALL >= 50% & 13 Modules >= 50%**)

- **Added**: **+37** bit-exact 1:1 pure-C functions (`#540..#576`) across `mod14` (+3 -> `40/80 = 50.0%`, completing >= 50% across all of `mod11..mod15`), `mod07` (+13 -> `21/96 = 21.9%`), `mod08` (+4 -> `9/71 = 12.7%`), `mod09` (+12 -> `22/96 = 22.9%`), and `mod10` (+5 -> `15/79 = 19.0%`).
- **Native HALs Added (`src/vm38cd_hal.c`, +3)**: `3B1A:72C6` (`off_parent_ch`), `3B1A:730C` (`off_is_kin`), `43B3:3BBA` (`unit_clr_14`).
- **VM `nargs` Rules Added (`src/vm38cd.c`, +1)**: `0x24DE0u` (`2078:4660`).
- **Cumulative Total**: **`576 / 2,118` (`27.19%`)** across **27 / 27 modules**, **13 modules >= 50%** (`mod24`, `mod06`, `mod25`, `mod23`, `mod15`, `mod13`, `mod11`, `mod12`, `mod26`, `mod22`, `mod01`, `mod14`, `mod16`), `pass=576/576 fail=0 inst=576`, `278/278 PASS`.

### Batch 22 Verified Functions (`src/pcode_decomp.c`, V67 — **30%+ Milestone: 638 / 2,118 = 30.12%**)

- **Added**: **+62** bit-exact 1:1 pure-C functions (`#577..#638`) across `mod07` (+13 -> `34/96 = 35.4%`), `mod08` (+17 -> `26/71 = 36.6%`), `mod09` (+13 -> `35/96 = 36.5%`), and `mod10` (+19 -> `34/79 = 43.0%`).
- **Native HALs Added (`src/vm38cd_hal.c`, +6)**: `3B1A:5A0E` (`mul_div_u16`), `3B1A:5A38` (`mul_div_100`), `43B3:18D2` (`clan_is_ctrl2`), `43B3:17F0` (`clan_w0_text`), `43B3:078A` (`off_set_42`), `43B3:1BA6` (`clan_set_0e`).
- **VM `nargs` Rules Added (`src/vm38cd.c`, +11)**: `0x29244u` (`28FD:0274`), `0x24FC4u` (`2078:4844`), `0x24FE2u` (`2078:4862`), `0x2ED3Au` (`28FD:5D6A`), `0x2ED4Au` (`28FD:5D7A`), `0x26E84u` (`2078:6704`), `0x26F7Cu` (`2078:67FC`), `0x24F8Eu` (`2078:480E`), `0x24FF2u` (`2078:4872`), `0x2E800u` (`28FD:5830`), `0x21ACEu` (`2078:134E`).
- **Cumulative Total**: **`638 / 2,118` (`30.12%`)** across **27 / 27 modules**, **13 modules >= 50%** (`mod24`, `mod06`, `mod25`, `mod23`, `mod15`, `mod13`, `mod11`, `mod12`, `mod26`, `mod22`, `mod01`, `mod14`, `mod16`), `pass=638/638 fail=0 inst=638`, `278/278 PASS`.

### Batch 23 Verified Functions (`src/pcode_decomp.c`, V68 — **`mod07..mod10` ALL >= 50% & 17/27 Modules >= 50%**)

- **Added**: **+43** bit-exact 1:1 pure-C functions (`#639..#681`) across `mod07` (+14 -> `48/96 = 50.0%`), `mod08` (+10 -> `36/71 = 50.7%`), `mod09` (+13 -> `48/96 = 50.0%`), and `mod10` (+6 -> `40/79 = 50.6%`), pushing the entire `2078` segment (`mod07..mod10`) past 50%!
- **Native HALs Added (`src/vm38cd_hal.c`, +4)**: `18A6:1A1A` (`tile_find_unit`), `18A6:19A2` (`tile_find_cas`), `18A6:1A8E` (`tile_cnt_units`), `1055:3E64` (`ui_inval_strip`).
- **VM `nargs` Rules Added (`src/vm38cd.c`, +37)**: Wave A (8), Wave B (12), and Wave C (17) unconditional `nargs` dispatches across `1055`/`2078`/`28FD`/`3B1A`.
- **Cumulative Total**: **`681 / 2,118` (`32.15%`)** across **27 / 27 modules**, **17 modules >= 50%** (`mod24`, `mod06`, `mod25`, `mod23`, `mod15`, `mod13`, `mod08`, `mod11`, `mod12`, `mod26`, `mod10`, `mod22`, `mod01`, `mod07`, `mod09`, `mod14`, `mod16`), `pass=681/681 fail=0 inst=681`, `278/278 PASS`.

### V69 (Batch 24 — `mod20` & `mod21` >= 50% + 35% Total Milestone)
- **Added**: **+61** bit-exact 1:1 pure-C functions (`#682..#742`) across `mod21` (+48 -> `87/140 = 62.1%`), `mod20` (+10 -> `17/33 = 51.5%`), `mod17` (+1 -> `9/88 = 10.2%`), `mod18` (+1 -> `12/105 = 11.4%`), and `mod19` (+1 -> `8/93 = 8.6%`), pushing both `mod20` and `mod21` past 50% and crossing the **35% overall milestone**!
- **VM Dispatch**: Added 23 verified `nargs` rules in `src/vm38cd.c` for cross-module and intra-module `mod20`/`mod21` callees (keeping `--run-vm38cd-turn` at `50/50 ok, unhandled=0`).
- **Cumulative Total**: **`742 / 2,118` (`35.03%`)** across **27 / 27 modules**, **19 modules >= 50%** (`mod01`, `mod06..mod16` [11 consecutive], `mod20..mod26` [7 consecutive]), `pass=742/742 fail=0 inst=742`, `278/278 PASS`.

### V70 (Batch 25 — `mod18` & `mod19` >= 50%, `mod17` 36.4%, 40% Total Milestone)
- **Added**: **+106** bit-exact 1:1 pure-C functions (`#743..#848`) across `mod17` (+23 -> `32/88 = 36.4%`), `mod18` (+42 -> `54/105 = 51.4%`), and `mod19` (+41 -> `49/93 = 52.7%`), pushing both `mod18` and `mod19` past 50% and crossing the **40% overall milestone**!
- **Native HALs Added (`src/vm38cd_hal.c`, +5)**: `3B1A:597E` (`max_u16`), `43B3:0922` (`off_war`), `43B3:067A` (`off_2f`), `3B1A:7ADA` (`off_xfer_cas`), `4C33:659C` (`ui_draw_map_bg`).
- **VM Dispatch**: Added verified `nargs` rules in `src/vm38cd.c` for `mod17..mod19` and `3B1A` callees, plus `enable_switch_w` (`0x54D1Cu`/`0x54DCCu`) and `enable_ret_quote` gating while keeping `--run-vm38cd-turn` at `50/50 ok, unhandled=0`.
- **Cumulative Total**: **`848 / 2,118` (`40.04%`)** across **27 / 27 modules**, **21 modules >= 50%** (`mod01`, `mod06..mod16` [11 consecutive], `mod18..mod26` [9 consecutive]), `pass=848/848 fail=0 inst=848`, `278/278 PASS`.

### V71 (Batch 26 — `mod17` >= 50% -> `mod06..mod26` ALL >= 50% + `mod00`/`mod02..mod05` Wave B Harvest)
- **Added**: **+84** bit-exact 1:1 pure-C functions (`#849..#932`):
  - **Wave A (`mod17 +12 -> 44/88 = 50.0%`)**: `31CA:0BBA`, `22A8`, `2348`, `469A`, `23B6`, `1268`, `2430`, `310C`, `21AE`, `3320`, `39B6`, `3F52` — pushing `mod17` to 50.0% so **all 21 consecutive modules `mod06..mod26`** (and `22 / 27` total) are now `>= 50%`!
  - **Wave B (`mod00` +36, `mod02` +9, `mod03` +6, `mod04` +10, `mod05` +11 -> `+72`)**: 72 zero-gap 1-to-9-insn functions (pure getters/setters/nops, `3B1A:001A` rect initializers, `3B1A:3B7E` list initializers, static-init call wrappers, and 1-call native wrappers) across the 5 remaining `< 50%` modules (`mod00: 42/199 = 21.1%`, `mod02: 10/76 = 13.2%`, `mod03: 7/70 = 10.0%`, `mod04: 12/111 = 10.8%`, `mod05: 13/97 = 13.4%`).
- **Native HALs Added (`src/vm38cd_hal.c`, +11)**: `43B3:2814` (`cas_w3a`), `43B3:0FA2` (`off_tst_f43b0`), `3B1A:7442` (`off_tst_f20b5`), `43B3:3B00` (`unit_set_ap`), `43B3:25EC` (`cas_sub_dev`), `43B3:2D40` (`cas_clr_f48`), `43B3:128C` (`off_has_itype`), `43B3:71A0` (`ui_cas_bar`), `28FD:6302` (`msg_fmt_3`), `28FD:66DE` (`filter_cas`), `18A6:2726` (`rank_name_str`).
- **VM Dispatch (`src/vm38cd.c`, +11)**: Added 11 verified `nargs` rules (`0x361F4u`, `0x33DF0u`, `0x34C6Au`, `0x34D1Au`, `0x34D34u`, `0x34DDEu`, `0x35B4Eu`, `0x2E2EAu`, `0x2D0F6u`, `0x2CF76u`, `0x21880u`) while preserving `--run-vm38cd-turn` at `ran=50 ok=50 unhandled=0`.
- **Cumulative Total**: **`932 / 2,118` (`44.00%`)** across **27 / 27 modules**, **22 modules >= 50%** (`mod01`, `mod06..mod26` [21 consecutive]), `pass=932/932 fail=0 inst=932`, `278/278 PASS`.

### V72 (Batch 27 — 50% Overall Halfway Milestone `1,090/2,118` + `mod00` >= 50% -> `23/27` Modules >= 50%)
- **Added**: **+158** bit-exact 1:1 pure-C functions (`#933..#1090`) across the 5 `< 50%` modules:
  - **`mod00` (`1055`)**: `+63` -> **`105/199 (52.8%)`** (**crossed 50%!**)
  - **`mod02` (`18A6`)**: `+18` -> `28/76 (36.8%)`
  - **`mod03` (`18A6`)**: `+15` -> `22/70 (31.4%)`
  - **`mod04` (`18A6`)**: `+27` -> `39/111 (35.1%)`
  - **`mod05` (`18A6`)**: `+35` -> `48/97 (49.5%)` (1 function from 50%)
- **Cumulative Total**: **`1,090 / 2,118` (`51.46%`)** across **27 / 27 modules**, **23 / 27 modules >= 50%** (`mod00`, `mod01`, `mod06..mod26`), `pass=1090/1090 fail=0 inst=1090`, `--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`, `278/278 PASS`.

### V73 (Batch 28 — ALL 27/27 Modules >= 50% Milestone `1,145/2,118` = `54.06%`)
- **Added**: **+55** bit-exact 1:1 pure-C functions (`#1091..#1145`) + **10** authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c` (`3B1A:5C8E` `set_gflag`, `43B3:2BDE` `cas_set_f48`, `43B3:2BF8` `cas_clr_f48m`, `43B3:2408` `cas_w2c`, `43B3:2FA8` `cas_name_str`, `43B3:0F38` `off_clr_flg43`, `43B3:2714` `cas_add_gold`, `43B3:27B4` `cas_add_rice`, `43B3:00D4` `off_is_st6`, `1055:2C86` `cwin_close_w`), pushing all 4 remaining `< 50%` modules past 50%:
  - **`mod02` (`18A6`)**: `+12` -> **`40/76 (52.6%)`**
  - **`mod03` (`18A6`)**: `+15` -> **`37/70 (52.9%)`**
  - **`mod04` (`18A6`)**: `+17` -> **`56/111 (50.5%)`**
  - **`mod05` (`18A6`)**: `+11` -> **`59/97 (60.8%)`**
- **Cumulative Total**: **`1,145 / 2,118` (`54.06%`)** across **27 / 27 modules**, **ALL 27 / 27 modules >= 50%**, `pass=1145/1145 fail=0 inst=1145`, `--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`, `278/278 PASS`.

### Batch 29 Verified Functions (V74, +129 Functions + 6 Authentic 16-Bit x86 HAL Thunks, Total 1,274/1,274 PASS — **60.15% >60% Milestone**, `mod06` 100%, 13/27 >= 60%, ALL 27/27 >= 50%)

- Disassembled from `Main.exe` and registered 6 authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c`: `43B3:172E` (`clan_cas_shuf`), `3B1A:2AC2` (`flag_bit0`), `3B1A:73D8` (`off_flag_msk`), `3B1A:748A` (`off_flag_80`), `43B3:24DC` (`cas_f2e`), and `43B3:1A24` (`clan_hostile`).
- Upgraded the 1:1 transpiler pipeline with `CALL_BACK` (`0x7E`), `CALL_LOCAL16` (`0x48`), `LEA_L` (`0x18..0x22`, `0x46`, `0x99`), `LDL_ARG` (`0x5B..0x5D`, `0x5F`, `0xF9`), `nargs <= 8`, `0xE6` sub-ops (`0x02`, `0x04`, `0x08`, `0x0E`, `0x11`, `0x13`, `0x18`, `0x1A`, `0x32`, `0x37`, `0x80`), and per-label loop/stack guards across all 27 modules (`#1146..#1274`):
  - `mod00` (+28 -> `133/199 = 66.8%`), `mod01` (+2 -> `11/18 = 61.1%`), `mod02` (+2 -> `42/76 = 55.3%`), `mod03` (+2 -> `39/70 = 55.7%`), `mod04` (+5 -> `61/111 = 55.0%`), `mod05` (+5 -> `64/97 = 66.0%`), **`mod06` (+1 -> `5/5 = 100.0%`)**, `mod07` (+6 -> `54/96 = 56.2%`), `mod08` (+12 -> `48/71 = 67.6%`), `mod09` (+8 -> `56/96 = 58.3%`), `mod10` (+8 -> `48/79 = 60.8%`), `mod11` (+6 -> `44/75 = 58.7%`), `mod13` (+1 -> `44/84 = 52.4%`), `mod14` (+2 -> `42/80 = 52.5%`), `mod18` (+2 -> `56/105 = 53.3%`), `mod19` (+5 -> `54/93 = 58.1%`), `mod20` (+1 -> `18/33 = 54.5%`), `mod21` (+8 -> `95/140 = 67.9%`), `mod22` (+11 -> `65/107 = 60.7%`), `mod25` (+2 -> `24/29 = 82.8%`), `mod26` (+12 -> `50/75 = 66.7%`).
- Crossed the **60% overall 1:1 pure-C decompilation milestone**: **`1,274 / 2,118 (60.15%)`** across all **27 / 27 modules >= 50%** (`13 / 27` modules `>= 60%`, `mod06` `100.0%`), verified **`pass=1274/1274 fail=0 inst=1274`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, and **`278/278 PASS`**.

### Batch 30 Verified Functions (V75, +122 Functions + 21 Authentic 16-Bit x86 HAL Thunks, Total 1,396/1,396 PASS — **65.91% >65% Milestone**, `mod06` 100%, `mod24` 97.9%, 20/27 >= 60%, 8/27 >= 70%, ALL 27/27 >= 50%)

- Disassembled from `Main.exe` and registered 21 authentic 16-bit x86 native HAL thunks in `src/vm38cd_hal.c`: `3B1A:3B1C` (`rect_set_0e`), `3B1A:3B32` (`rect_cpy6`), `43B3:2C8A` (`cas_tst_f46`), `43B3:2CD0` (`cas_tst_f46_2`), `43B3:2D20` (`cas_tst_f46_10`), `3B1A:73B6` (`off_clr_f21`), `3B1A:74FA` (`off_clr_f21_8`), `43B3:2630` (`cas_w34`), `43B3:261A` (`cas_w32`), `43B3:23F2` (`cas_w2a`), `43B3:2854` (`cas_add_w3a`), `43B3:1102` (`off_w40`), `43B3:1118` (`off_set_w40`), `43B3:052E` (`off_age`), `3B1A:755C` (`is_ffff`), `3B1A:5C7C` (`tst_g1a28`), `1055:0F2E` (`abs16`), `43B3:0F1E` (`off_set_f43`), `43B3:1082` (`off_set_f43_40`), `43B3:3B56` (`unit_f14`), and `43B3:3C0A` (`unit_f14_b1`).
- Expanded the 1:1 transpiler pipeline to cover all primary opcodes `0x00..0xFF` except `0xCB` (`CALL_VIRTUAL`), adding `0x07..0x08` (`LDL_L`), `0x4B` (`LD_THIS_L`), `0x89` (`CALL_BACK1`), `0xA3` (`ST_THIS_L`), `0xDE` (`RET_W`), `0xE2` (`CMP_S32`), `0xE3` (`ADD_L`), `0xE4` (`SUB_L`), `0xEA` (`PUSH_PC_REL`), `0xEC..0xEE` (`LDB/LDW/LDL_FAR_FLD`), `0xEF` (`JMP_IND`), and `0xE6 0x05` (`DIV_L`), adding **+122** bit-exact C11 functions (`#1275..#1396`) across 25 modules:
  - `mod00` (+3 -> `136/199 = 68.3%`), `mod02` (+1 -> `43/76 = 56.6%`), `mod03` (+2 -> `41/70 = 58.6%`), `mod04` (+1 -> `62/111 = 55.9%`), `mod05` (+4 -> `68/97 = 70.1%`), `mod07` (+3 -> `57/96 = 59.4%`), `mod08` (+1 -> `49/71 = 69.0%`), `mod09` (+2 -> `58/96 = 60.4%`), `mod10` (+3 -> `51/79 = 64.6%`), `mod11` (+3 -> `47/75 = 62.7%`), `mod12` (+5 -> `40/69 = 58.0%`), `mod13` (+12 -> `56/84 = 66.7%`), `mod14` (+12 -> `54/80 = 67.5%`), **`mod15` (+19 -> `63/84 = 75.0%`)**, `mod16` (+2 -> `12/20 = 60.0%`), `mod17` (+3 -> `47/88 = 53.4%`), `mod18` (+6 -> `62/105 = 59.0%`), `mod19` (+4 -> `58/93 = 62.4%`), `mod20` (+2 -> `20/33 = 60.6%`), **`mod21` (+10 -> `105/140 = 75.0%`)**, `mod22` (+9 -> `74/107 = 69.2%`), `mod23` (+6 -> `49/70 = 70.0%`), **`mod24` (+2 -> `47/48 = 97.9%`)**, `mod25` (+1 -> `25/29 = 86.2%`), `mod26` (+6 -> `56/75 = 74.7%`).
- Crossed the **65% overall 1:1 pure-C decompilation milestone**: **`1,396 / 2,118 (65.91%)`** across all **27 / 27 modules >= 50%** (**`20 / 27` modules `>= 60%`**, **`8 / 27` modules `>= 70%`**, `mod06` `100.0%`, `mod24` `97.9%`), verified **`pass=1396/1396 fail=0 inst=1396`**, **`--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`**, and **`278/278 PASS`**.

### V75.1 (`mod24` 100.0% Completion — Second 100% Module, `1,397 / 2,118 = 65.96%`)

- Decompiled the final remaining function in `mod24` (`43B3:4A50`, `0x48580`, `frame=27`, `#1397`) — a confirmation-dialog wrapper calling `3B1A:69DA`, `3B1A:6F86`, `3B1A:12B2`, `3B1A:6AF0` (modal event loop), `3B1A:6F98`, `4C33:21E6`, and `43B3:4A08` — with exact `push_pcode_frame` stack-frame layout (`bp`, `sp`, zero-init locals), `call_sub` `lin - 4` export-entry fallback, and `yield_on_event_poll` modal-yield parity in `pcode_decomp_verify_oracle()`.
- **`mod24` (`43B3`) reached `48 / 48 (100.0%)`**, becoming the **second 100%-complete module** (alongside `mod06` `5/5 = 100.0%`), bringing the cumulative total to **`1,397 / 2,118 (65.96%)`** (`pass=1397/1397 fail=0 inst=1397`, `278/278 PASS`).

### V75.2 (`mod25` 100.0% Completion — Third 100% Module, `1,401 / 2,118 = 66.15%`)

- Disassembled native 16-bit x86 `3B1A:2898` (`0x3DA38`, calling `3B1A:1566` + `3B1A:2A10`) from `Main.exe` and registered authentic HAL thunk `th_3b1a_2898_cwin_pt_in_rect` (`cwin_pt_in_rect`, `nargs=2`, `VM38CD_RET_W16`) in `src/vm38cd_hal.c`.
- Decompiled all 4 remaining functions of `mod25` (`4C33`) in `src/pcode_decomp.c` (`#1398..#1401`):
  - `4C33:21B0` (`0x4E4E0`, `frame=24`, `decomp_4c33_21b0`) — officer selection modal dialog loop
  - `4C33:2276` (`0x4E5A6`, `frame=10`, `decomp_4c33_2276`) — filtered officer selection modal wrapper with live `[bp+6/8/10]` reads and exact VM `ostk` / `yield_on_event_poll` parity
  - `4C33:6ADC` (`0x52E0C`, `frame=23`, `decomp_4c33_6adc`) — window hit-test and cursor dispatch using `3B1A:2898` (`cwin_pt_in_rect`)
  - `4C33:6B7E` (`0x52EAE`, `frame=2`, `decomp_4c33_6b7e`) — window cleanup / event helper
- **`mod25` (`4C33`) reached `29 / 29 (100.0%)`**, becoming the **third 100%-complete module** (alongside `mod06` `5/5` and `mod24` `48/48`), bringing the cumulative total to **`1,401 / 2,118 (66.15%)`** (`pass=1401/1401 fail=0 inst=1401`, `278/278 PASS`).

### V76 (Batch 31 — 70% Overall Milestone Crossed, `1,490 / 2,118 = 70.35%`)
- Applied the V75.1/V75.2 transpiler upgrades (`call_sub` `lin-4` fallback, `yield_on_event_poll` & `enable_ret_quote` parity, exact RAM-based `resolve_and_call_far`/`resolve_and_call_near` table lookups, `0xE6 0x2C`/`0x4E`/`0x52` sub-ops, and `max_insns=2000`) to harvest **+89 bit-exact pure-C functions** (`#1402..#1490`) across **18 modules** (`mod00` +19, `mod01` +2, `mod02` +10, `mod03` +4, `mod04` +16, `mod05` +9, `mod07` +3, `mod09` +3, `mod10` +2, `mod11` +2, `mod12` +2, `mod13` +4, `mod14` +2, `mod15` +4, `mod17` +2, `mod18` +2, `mod19` +1, `mod22` +2).
- **Cumulative coverage crossed 70.0%**: **`1,490 / 2,118 (70.35%)`**, with **`3/27` modules at 100%** (`mod06` `5/5`, `mod24` `48/48`, `mod25` `29/29`), **`14/27` >= 70%** (up from `8/27`), **`26/27` >= 60%** (up from `20/27`), and **ALL `27/27` >= 50%**.
- Verified `pass=1490/1490 fail=0 inst=1490 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V77 (Batch 32 — 75% Milestone & ALL 27/27 >= 60%, 25/27 >= 70%)
- Implemented **15 authentic 16-bit x86 native HAL thunks** in `src/vm38cd_hal.c` disassembled from `games/yphz/Main.exe`: `43B3:1630` (`sort_list_cb`), `43B3:02DC` (`off_clr_court`), `43B3:09AC` (`off_add_b33`), `43B3:0C40` (`off_add_b37`), `43B3:2948` (`cas_set_w3c`), `28FD:6A3A` (`off_pick_morale`), `28FD:6B04` (`list_flg43_loy`), `28FD:6B9E` (`lists_flg43_loy`), `28FD:6C86` (`off_flg20_msg`), `28FD:6C64` (`list_intel_msg`), `28FD:6CBE` (`list_low_s42`), `18A6:1618` (`node_to_scr_pt`), `1055:44F4` (`scroll_to_unit`), `1055:3532` (`ui_draw_panel`), `4C33:62FC` (`cg_wipe_reveal`).
- Audited and aligned full primary (`0x00..0xFF`) and extended (`0xE6`) opcode semantics plus near-call return propagation in the transpiler to harvest **+134 bit-exact pure-C functions** (`#1491..#1624`) across **22 modules** (`mod00` +2, `mod02` +3, `mod03` +2, `mod04` +3, `mod05` +3, `mod07` +9, `mod08` +1, `mod09` +9, `mod10` +4, `mod11` +6, `mod12` +10, `mod13` +11, `mod14` +3, `mod15` +6, `mod16` +2, `mod17` +13, `mod18` +12, `mod19` +3, `mod20` +5, `mod21` +9, `mod22` +12, `mod23` +6).
- **Milestones**: Total **`1,624 / 2,118 (76.68%)`**; `mod17` jumped from `49/88 (55.7%)` to **`62/88 (70.5%)`**, achieving **ALL `27/27` modules >= 60%**, **`25/27` modules >= 70%**, **`8/27` modules >= 80%**, and **`3/27` at 100%** (`mod06`, `mod24`, `mod25`).
- Verified `pass=1624/1624 fail=0 inst=1624 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V78 (Batch 33 — 80% Milestone & ALL 27/27 >= 70%, 13/27 >= 80%)
- Implemented **16 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`43B3:2E3A` `clan_see_cas`, `28FD:6B5A` `cas_off_b2_b3`, `28FD:63C6` `cas_col_off`, `28FD:68DE` `clan_col_off`, `3B1A:27B8` `cwin_set_rect`, `3B1A:7432` `off_set_f21_20`, `43B3:2C34` `cas_f48_b3`, `43B3:0910` `off_add_b32`, `43B3:241E` `cas_set_w2c`, `43B3:3DCC` `unit_visible`, `3B1A:5EFA` `ui_res_813e`, `3B1A:26E8` `ui_draw_26e8`, `3B1A:35C6` `ui_draw_txt_pt`, `3B1A:3908` `ui_draw_line`, `3B1A:2982` `cwin_vcall_8`, `18A6:1CFC` `map_anim_move`).
- Aligned transpiler stack frame sizing (`push_pcode_frame` `local_bytes`), export-table `decode_export_flags` call/return semantics, and full `0xE6` extended opcode dispatch to harvest **+81 bit-exact pure-C functions** (`#1625..#1705`) across **21 modules** (`mod00` +12, `mod02` +1, `mod03` +10 -> `57/70 = 81.4%`, `mod04` +9, `mod05` +4, `mod07` +6, `mod08` +2, `mod09` +3, `mod10` +4, `mod12` +1, `mod13` +2, `mod14` +6, `mod15` +1, `mod16` +1, `mod17` +3, `mod18` +4, `mod19` +7 -> `69/93 = 74.2%`, `mod22` +3, `mod23` +1, `mod26` +1).
- Reached **`1,705 / 2,118 (80.50%)`** total 1:1 pure-C coverage: **`3/27` at 100%** (`mod06` 5/5, `mod24` 48/48, `mod25` 29/29), **`13/27` >= 80%**, and **ALL `27/27` >= 70%**.
- Verified `pass=1705/1705 fail=0 inst=1705 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V79 (Batch 34 — 85% Milestone Crossed: 1,836 / 2,118 = 86.69%, 8/27 >= 90%, 26/27 >= 80%)
- Implemented **25 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total registered HALs: `437`), disassembled directly from unpacked `Main.exe` VM RAM: `43B3:1E1C`, `43B3:05AA`, `43B3:29A2`, `43B3:29F2`, `43B3:2A28`, `43B3:17DA`, `43B3:31E6`, `43B3:330A`, `43B3:3448`, `3B1A:2A10`, `3B1A:12C6`, `3B1A:381C`, `43B3:2D50`, `3B1A:7F28`, `28FD:60E4`, `43B3:1132`, `43B3:3B6E`, `43B3:3BEA`, `18A6:27C2`, `1055:0B40`, plus 5 `th_v78_ui_video_void` UI wrappers (`3B1A:56A6` 8a, `3B1A:38B2` 7a, `3B1A:572C` 8a, `3B1A:3AE4` 2a, `3B1A:3AFC` 5a).
- Extended the 1:1 transpiler to full primary (`0x00..0xFF`) + `0xE6` opcode coverage with local call stack (`_lret[32]` for `0x48`/`0x7E`/`0x89`/`0x7F`), `vm->tmp`/`vm->tmp_seg`, exact `eval_cond`, and `callee->lin` nargs overrides to harvest **+131 bit-exact pure-C functions** (`#1706..#1836`) across **24 modules** (`mod00` +15, `mod01` +3, `mod02` +7, `mod03` +3, `mod04` +3, `mod05` +6, `mod07` +5, `mod08` +2, `mod09` +8, `mod10` +5, `mod11` +6, `mod12` +5, `mod13` +3, `mod14` +8, `mod15` +4, `mod16` +2, `mod17` +8, `mod18` +8, `mod19` +7, `mod20` +3, `mod21` +6, `mod22` +4, `mod23` +4, `mod26` +6).
- Reached **`1,836 / 2,118 (86.69%)`** total 1:1 pure-C coverage: **`3/27` at 100%** (`mod06` 5/5, `mod24` 48/48, `mod25` 29/29), **`8/27` >= 90%**, **`26/27` >= 80%** (up from `13/27`; only `mod08` at `76.06%`), and **ALL `27/27` >= 70%**.
- Verified `pass=1836/1836 fail=0 inst=1836 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V80 (Batch 35 — 90% Milestone Smashed: 1,928 / 2,118 = 91.03%, 16/27 >= 90%, ALL 27/27 >= 80%)
- Implemented **39 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total registered HALs: `476`), disassembled directly from unpacked `Main.exe` VM RAM: `1055:1124`, `43B3:41E4`, `43B3:425E`, `43B3:4280`, `43B3:4314`, `43B3:1162`, `43B3:11AA`, `43B3:0104`, `43B3:2A48`, `43B3:0F72`, `3B1A:5620`, `3B1A:576E`, `3B1A:1660`, `3B1A:2708`, `43B3:1C74`, `43B3:30FE`, `43B3:3114`, `43B3:1806`, `43B3:1C5C`, `43B3:1D0C`, `43B3:1824`, `18A6:1A54`, `43B3:3CA8`, `43B3:3610`, `3B1A:7054`, `3B1A:7092`, `3B1A:74BA`, `43B3:220C`, `43B3:23BA`, `3B1A:75EE`, `3B1A:7998`, `43B3:2A5E`, `3B1A:1628`, `43B3:188A`, `3B1A:7F6A`, `3B1A:7F8A`, `3B1A:7FBA`, `3B1A:707C`, `3B1A:7422`.
- Added `vm38cd_call_pcode_ostk()` (`include/vm38cd.h`, `src/vm38cd.c`) + `call_sub_ostk()` (`src/pcode_decomp.c`) to preserve caller `vm->bp`/`vm->sp` and share `vm->ostk` across P-Code sub-calls, eliminating frame-clobber `STEP_LIMIT`, `STACK_UNDERFLOW`, and VOID-callee return-overwrite divergences.
- Harvested **+92 bit-exact pure-C functions** (`#1837..#1928`) across **23 modules** (`mod00` +5, `mod01` +1 -> `17/18 = 94.44%`, `mod02` +3, `mod03` +3 -> `63/70 = 90.00%`, `mod04` +9 -> `102/111 = 91.89%`, `mod05` +3 -> `93/97 = 95.88%`, `mod07` +9 -> `89/96 = 92.71%`, `mod08` +9 -> `63/71 = 88.73%`, `mod09` +4, `mod10` +4, `mod11` +7 -> `68/75 = 90.67%`, `mod12` +6 -> `64/69 = 92.75%`, `mod13` +3 -> `79/84 = 94.05%`, `mod14` +3 -> `76/80 = 95.00%`, `mod15` +3 -> `81/84 = 96.43%`, `mod16` +1 -> `18/20 = 90.00%`, `mod17` +3, `mod18` +4, `mod19` +4, `mod21` +4, `mod22` +2 -> `97/107 = 90.65%`, `mod23` +1, `mod26` +1).
- Reached **`1,928 / 2,118 (91.03%)`** total 1:1 pure-C coverage (`190` remaining): **`3/27` at 100%** (`mod06` 5/5, `mod24` 48/48, `mod25` 29/29), **`16/27` >= 90%** (doubled from `8/27`), and **ALL `27/27` >= 80%**.
- Verified `pass=1928/1928 fail=0 inst=1928 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V81 (Batch 36 — 95% Milestone Crossed: 2,013 / 2,118 = 95.04%, 5/27 at 100%, 16/27 >= 95%, 26/27 >= 90%, ALL 27/27 >= 85%)
- Implemented **all 3 remaining `0xE6` extended P-Code opcodes** in `src/vm38cd.c` (`E6:5B` `INC_L_B`, `E6:8D` `ADDF_G_B`, `E6:92` `ADDF_L_16_B`), reducing `UNHANDLED_OP` across all 2,118 functions to **0**.
- Implemented **116 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` across Batches A–E (total registered HALs: `592`, up from `476`), disassembled directly from unpacked `Main.exe` VM RAM (covering castle/clan/officer/unit/tile accessors, diplomacy/seize/disband mutations, `1055:0010/09F1..0B33` sound/FM/timer, `31CA:5832..6026` map/message helpers, and `3B1A`/`28FD` UI/window primitives).
- Fixed indirect-call `_cs`/`_ip` stack pop order in `decomp_2078_625e` (re-emitted with `call_sub_ostk`) and missing comparison pop in `decomp_1055_22fa`.
- Harvested **+85 bit-exact pure-C functions** (`#1929..#2013`) across **24 modules** (`mod00` +1, `mod01` +1 -> **18/18 = 100%**, `mod02` +2, `mod03` +3, `mod04` +5, `mod05` +2, `mod07` +4, `mod08` +3, `mod09` +4, `mod10` +5, `mod11` +4, `mod12` +3, `mod13` +3, `mod14` +2, `mod15` +2 -> `83/84 = 98.81%`, `mod16` +2 -> **20/20 = 100%**, `mod17` +6, `mod18` +2, `mod19` +4, `mod20` +4 -> `32/33 = 96.97%`, `mod21` +6, `mod22` +3, `mod23` +4, `mod26` +10 -> `74/75 = 98.67%`).
- Reached **`2,013 / 2,118 (95.04%)`** total 1:1 pure-C coverage (`105` remaining): **`5/27` at 100%** (`mod01` 18/18, `mod06` 5/5, `mod16` 20/20, `mod24` 48/48, `mod25` 29/29), **`16/27` >= 95%**, **`26/27` >= 90%** (only `mod18` at `94/105 = 89.52%`), and **ALL `27/27` >= 85%**.
- Verified `pass=2013/2013 fail=0 inst=2013 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V82 (Batch 37 — ALL 27/27 >= 90% Milestone: 2,045 / 2,118 = 96.55%, 8/27 at 100%, 20/27 >= 95%, ALL 27/27 >= 93.42%)

- Implemented **48 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (total registered HALs: `640`, up from `592`) and fixed `3B1A:0BEE` (`cwin_hit0bee`) return kind from `VM38CD_RET_VOID` to `VM38CD_RET_W16`.
- Harvested **+32 bit-exact pure-C functions** (`#2014..#2045`) across **18 modules** (`mod00` +2, `mod02` +2, `mod03` +1, `mod07` +1, `mod08` +2, `mod09` +2, `mod11` +1, `mod13` +1 -> `83/84 = 98.81%`, `mod14` +1 -> `79/80 = 98.75%`, `mod15` +1 -> **84/84 = 100%**, `mod17` +2, `mod18` +5 -> `99/105 = 94.29%`, `mod19` +6, `mod20` +1 -> **33/33 = 100%**, `mod21` +2, `mod23` +1, `mod26` +1 -> **75/75 = 100%**).
- Reached **`2,045 / 2,118 (96.55%)`** total 1:1 pure-C coverage (`73` remaining): **`8/27` at 100%** (`mod01` 18/18, `mod06` 5/5, `mod15` 84/84, `mod16` 20/20, `mod20` 33/33, `mod24` 48/48, `mod25` 29/29, `mod26` 75/75), **`20/27` >= 95%**, and **ALL `27/27` >= 90%** (lowest: `mod02` at `71/76 = 93.42%`).
- Verified `pass=2045/2045 fail=0 inst=2045 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21134 native_calls=1381 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V83 (Batch 38 — 11/27 at 100% Milestone: 2,070 / 2,118 = 97.73%, 11/27 at 100%, 23/27 >= 95%, ALL 27/27 >= 93.42%)

- Fixed three core VM38CD runtime edge cases in `src/vm38cd.c`: `0x37` (`CALLF_N` arg word count `arg_bytes >> 1`), `0x9C` (`ALLOCA` stack allocation + zero-fill mirrored onto `ostk`), and `3B1A:12B2` (`export_flags == 0x000Cu` top-2 `ostk` word sync when `args[0] == vm->sp`).
- Implemented **4 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`3B1A:1916` `crect_ctor5`, `3B1A:19DA` `crect_get2`, `43B3:2E98` `cas_can_see`, `4C33:05FA` `kgrid_scan_05fa`; total registered HALs: `644`, up from `640`) and fixed `3B1A:1E88` (`cwin_draw1e88`) return kind from `VM38CD_RET_VOID` to `VM38CD_RET_W16`.
- Synchronized 3 existing decompiled functions (`decomp_2078_14e0`, `decomp_2078_14d2`, `decomp_3b1a_3e1a`) and harvested **+25 bit-exact pure-C functions** (`#2046..#2070`) across **8 modules** (`mod00` +4, `mod11` +1 -> `74/75 = 98.67%`, `mod12` +1 -> `68/69 = 98.55%`, `mod13` +1 -> **84/84 = 100%**, `mod14` +1 -> **80/80 = 100%**, `mod18` +4 -> `103/105 = 98.10%`, `mod21` +8 -> **140/140 = 100%**, `mod22` +5 -> `105/107 = 98.13%`).
- Reached **`2,070 / 2,118 (97.73%)`** total 1:1 pure-C coverage (`48` remaining): **`11/27` at 100%** (`mod01`, `mod06`, `mod13`, `mod14`, `mod15`, `mod16`, `mod20`, `mod21`, `mod24`, `mod25`, `mod26`), **`23/27` >= 95%**, and **ALL `27/27` >= 93.42%** (lowest: `mod02` at `71/76 = 93.42%`).
- Verified `pass=2070/2070 fail=0 inst=2070 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V84 (Batch 39 — 98% Milestone + 13/27 at 100%: 2,084 / 2,118 = 98.39%, 13/27 at 100%, 26/27 >= 95%, ALL 27/27 >= 94.79%)
- Fixed code-segment corruption where `decomp_2078_09be` (`0x2113E`) passed `0x3B20` as a far segment into `544F:091C` (`cfile_read_at`) and zeroed `mod23` bytecode at `0x47F3A..0x4818A`: guarded `th_544f_091c_cfile_read_at` / `th_1055_0983_dos_read_far` (`lin >= 0x556F0u`) in `src/vm38cd_hal.c` and blocked wild `seg == 0x3B20u` writes in `vm38cd_wr8`/`wr16`/`wr32` (`src/vm38cd.c`).
- Implemented **2 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`18A6:2152` `route_find`, `1055:4362` `map_route_anim`; total registered HALs: `646`, up from `644`).
- Upgraded 2 existing functions (`decomp_18a6_61a6`, `decomp_18a6_413c`) to clean `call_sub_ostk` stack frames and harvested **+14 bit-exact pure-C functions** (`#2071..#2084`) across **10 modules** (`mod00` +1 -> `197/199 = 98.99%`, `mod02` +2 -> `73/76 = 96.05%`, `mod04` +2 -> `109/111 = 98.20%`, `mod10` +1 -> `76/79 = 96.20%`, `mod11` +1 -> **75/75 = 100%**, `mod12` +1 -> **69/69 = 100%**, `mod18` +1 -> `104/105 = 99.05%`, `mod19` +1 -> `91/93 = 97.85%`, `mod22` +1 -> `106/107 = 99.07%`, `mod23` +3 -> `69/70 = 98.57%`).
- Reached **`2,084 / 2,118 (98.39%)`** (only `34` functions remaining), **`13/27` modules at 100%** (+2 new: `mod11`, `mod12`), **`26/27` >= 95%**, and **ALL `27/27` >= 94.79%** (lowest `mod09` `91/96 = 94.79%`).
- Verified `pass=2084/2084 fail=0 inst=2084 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V85 (Batch 40 — 99% Milestone + ALL 27/27 >= 95% + 16/27 at 100%: 2,099 / 2,118 = 99.10%, 16/27 at 100%, ALL 27/27 >= 95.71%)

- Hardened `dispatch_call_target` native hook argument handling in `src/vm38cd.c` (`args[16] = {0}` zero-init + `vm->osp` clamp) to cleanly support varargs 4-vs-5 callers of `28FD:63C6`/`28FD:6560` and 3-arg callers of `3B1A:35C6`.
- Implemented **2 authentic 16-bit x86 HAL thunks** in `src/vm38cd_hal.c` (`28FD:6EB2` `pick_commander` with helpers `6DD0/6DF0/6E1E/6E4C`, `18A6:1AFC` `map_noop_1afc` verified 1-byte `0xCB lret`; total registered HALs: `648`, up from `646`).
- Harvested **+15 bit-exact pure-C functions** (`#2085..#2099`) across **8 modules** (`mod07` +1 -> `95/96 = 98.96%`, `mod08` +1 -> `69/71 = 97.18%`, `mod09` +4 -> `95/96 = 98.96%`, `mod10` +3 -> **79/79 = 100%**, `mod17` +3 -> `87/88 = 98.86%`, `mod18` +1 -> **105/105 = 100%**, `mod19` +1 -> `92/93 = 98.92%`, `mod22` +1 -> **107/107 = 100%**).
- **Milestones**: Total 1:1 pure-C coverage crossed **99%** at **`2,099 / 2,118 (99.10%)`**; **16/27 modules at 100%** (`mod01`/`06`/`10`/`11`/`12`/`13`/`14`/`15`/`16`/`18`/`20`/`21`/`22`/`24`/`25`/`26`); **ALL 27/27 modules >= 95.71%** (lowest `mod03` `67/70`).
- Verified `pass=2099/2099 fail=0 inst=2099 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V86 (Batch 41 — 99.67% Milestone + 22/27 at 100% + ALL 27/27 >= 97.94%: 2,111 / 2,118 = 99.67%)

- Fixed three VM38CD P-Code fidelity gaps in `src/vm38cd.c`: (1) `0x4F` (`LEA_G meta`, DOS `38CD:136E`) far-pointer `[fseg, foff]` push when `idx >= near_cnt`, (2) extended opcode `0xE6 0x83` (`ADDF_L_8_B`, DOS `38CD:1172`), and (3) `0x20AF0` (`2078:0370`) `nargs` `3 -> 4` plus 6 P-Code `nargs` overrides (`0x1C630`, `0x32E5C`, `0x1C844`, `0x1C6EC`, `0x1C798`, `0x1C71E`).
- Synchronized 10 pre-existing functions in `src/pcode_decomp.c` (`decomp_2078_052a`/`0512`, `decomp_18a6_3e1a`/`3d20`/`3d2c`/`3e8c`, `decomp_18a6_4310`, `decomp_2078_143e`/`1462`, `decomp_544f_0c62`), added `call_sub_ostk` `probe_mode` fallback for `VM38CD_ERR_FUNC_NOT_FOUND`, and sized `decomp_43b3_4ebc` local frame to 256 bytes (`[bp-234]`).
- Harvested **+12 bit-exact pure-C functions** (`#2100..#2111`) across **7 modules**, completing **6 more modules to 100%**: `mod02` +3 (`0x1BA62`/`0x1C52A`/`0x1CA56` -> **76/76 = 100%**), `mod03` +3 (`0x1B632`/`0x1B73A`/`0x1C618` -> **70/70 = 100%**), `mod04` +2 (`0x1C818`/`0x1C898` -> **111/111 = 100%**), `mod17` +1 (`0x32F86` -> **88/88 = 100%**), `mod19` +1 (`0x373D0` `main()` -> **93/93 = 100%**), `mod23` +1 (`0x489EC` -> **70/70 = 100%**), plus `mod08` +1 (`0x219C4` -> `70/71 = 98.59%`, last non-excluded function).
- **Milestones**: Total 1:1 pure-C coverage reached **`2,111 / 2,118 (99.67%)`**; **22/27 modules at 100%**; **ALL 27/27 modules >= 97.94%** (lowest `mod05` `95/97 = 97.94%`); only **7 functions remain** (3 excluded state-mutating + 4 non-excluded: `mod00` `0x1681E`/`0x169A6`, `mod05` `0x1B56C`/`0x1D954`).
- Verified `pass=2111/2111 fail=0 inst=2111 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V87 (Batch 42 — 100% Non-Excluded Milestone + 24/27 at 100% + ALL 27/27 >= 98.59%: 2,115 / 2,118 = 99.86%)
- Added 3 targeted callee `nargs` rules in `src/vm38cd.c` (`0x164FE` `1055:5FB2` -> 9 args; `0x1B396` `18A6:293A` -> 3 args; `0x3E1DE` `3B1A:3042` -> 9 args scoped to caller `0x1D954`) and matched `18A6:2988`'s `0x7F RET_LOCAL` frame handoff in `decomp_18a6_2b0c`.
- Harvested the **final 4 non-excluded bit-exact pure-C functions** (`#2112..#2115`) in `Main.exe`, completing **2 more modules to 100%**: `mod00` +2 (`0x1681E` `1055:62CE`, `0x169A6` `1055:6456` -> **199/199 = 100%**) and `mod05` +2 (`0x1B56C` `18A6:2B0C`, `0x1D954` `18A6:4EF4` -> **97/97 = 100%**).
- **Milestones**: Total 1:1 pure-C coverage reached **`2,115 / 2,118 (99.86%)`** — **100.00% of all non-excluded functions** (`24/27` modules at 100%, **ALL 27/27 >= 98.59%**, lowest `mod08` `70/71 = 98.59%`). Only the 3 permanently excluded state-mutating functions remain (`mod07 0x215B0`, `mod08 0x2183E`, `mod09 0x211EC`).
- Verified `pass=2115/2115 fail=0 inst=2115 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.

### V88 (Batch 43 — GRAND COMPLETION 100.00% / ALL 27/27 Modules at 100%: 2,118 / 2,118 = 100.00%)
- Added full 1 MB `vm->ram` + `vm->hal_video_ops` sandbox snapshot/restore isolation in `pcode_decomp_verify_oracle` for the final 3 state-mutating cutscene/animation functions, safely isolating `1055:0099` (`vram_3to4`) and `3B1A:5EFA` (`ui_res_813e`) side effects without altering any resident VM state.
- Harvested the **final 3 functions** (`#2116..#2118`) in `Main.exe`, completing the last 3 modules to **100%**: `mod07` +1 (`0x215B0` `2078:0E30` -> **100%**), `mod08` +1 (`0x2183E` `2078:10BE` -> **71/71 = 100%**), `mod09` +1 (`0x211EC` `2078:0A6C` -> **100%**).
- **Grand Milestone**: Total 1:1 pure-C coverage reached **`2,118 / 2,118 (100.00%)`** — **ALL 27/27 modules at 100.00%**, zero excluded functions remaining in the entire binary.
- Verified `pass=2118/2118 fail=0 inst=2118 ret_st=YIELD efc=1 unh=0`, `--run-vm38cd-turn` `ran=50 ok=50 total_steps=21090 native_calls=1379 unhandled=0`, `-std=c11 -Wall -Wextra -O2` zero warnings, and `278/278 PASS`.
