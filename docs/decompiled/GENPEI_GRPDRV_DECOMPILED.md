# `Genpei.com`, `Grpdrv.exe`, `DOSJP.COM` & `Install.exe` Decompilation Report

Complete static disassembly of the remaining 16-bit DOS/V launcher, graphics TSR driver, Japanese font TSR, and floppy installer binaries in `games/yphz/`. Together with `OPEN_END_EXE_DECOMPILED.md`, `FMDRV_COM_DECOMPILED.md`, and `mod00..mod26` (`Main.exe`), this completes 100% binary coverage of the 1994 KOEI *Genpei Gassen* DOS/V distribution.

---

## 1. Binary Inventory (`games/yphz/`)

| File | Size | Format | Role | Native C11/SDL2 Equivalent |
|---|---|---|---|---|
| `Genpei.com` | 1,884 B | Raw `.COM` (`CS:0100h`) | Top-level DOS shell orchestrator (`Ver 1.0 1992-07-20 By S.Yoshida`) | `Vm38cdShellPhase` lifecycle in `src/main.c` |
| `Grpdrv.exe` | 21,875 B | MZ `.EXE` (`512` B hdr, `21,363` B img) | `INT 18h` self-toggling VGA 640×480×16 TSR (`GRAPHIC DRIVER V0.00 (c) KOEI`) | `src/video.c` + `grpdrv_remap_pc98_color()` / `grpdrv_clip_rect()` |
| `DOSJP.COM` | 3,871 B | Raw `.COM` | `Dos-J Plus Ver. 1.1s [MJ]` XMS Kanji font TSR (`JIS.FNT` → `MS$KANJI` / `INT 15h AX=5000h`) | `src/font.c` (`Jis.fnt` direct loader) |
| `Install.exe` | 21,731 B | MZ `.EXE` (`512` B hdr, `21,219` B img) | `INSTALL.EXE(DOS/V) Ver 1.0` floppy-to-HDD installer driven by `A:INSTALL.SYS` | Not needed on native filesystem |

---

## 2. `Genpei.com` — Top-Level Process Orchestrator

- **Entry point**: `0x0100: jmp 0x0655`
- **Banner (`0x0103`)**: `"MS-DOS ... SHELL PROGRAM Ver 1.0 1992-07-20 By S.Yoshida"`
- **Child executable table (`0x053E..0x056B`)**:
  - `0x053E`: `"FMDRV.COM\0"`
  - `0x0548`: `"GRPDRV.EXE\0"`
  - `0x0553`: `"OPEN.EXE\0"`
  - `0x055C`: `"MAIN.EXE\0"`
  - `0x0565`: `"END.EXE\0"`

### Exact Execution Flow (`0x0655..0x0760`)

1. **Install Critical Error Handler (`0x0706`)**: Saves `INT 24h` vector and hooks `0x07B9` (`"DISK ERROR HIT ENTER to RETRY"`).
2. **Load Resident Drivers**:
   - Spawns `FMDRV.COM` via `INT 21h AH=4Bh` (`0x0735`) — installs `INT 66h` OPL2 sound TSR.
   - Spawns `GRPDRV.EXE` via `INT 21h AH=4Bh` (`0x0752`) — installs `INT 18h` VGA 640×480×16 graphics TSR.
3. **Run `OPEN.EXE` (`0x06A3`)**:
   - Reads child exit code via `INT 21h AH=4Dh`.
   - `rc == 2`: prints Shift-JIS out-of-memory error (`0x05D3`) and jumps directly to driver teardown.
   - `rc == 0`: proceeds to `MAIN.EXE`.
   - Any other non-zero `rc`: skips `MAIN.EXE` and `END.EXE`, jumps to driver teardown.
4. **Run `MAIN.EXE` (`0x06C9`)**:
   - Positions BIOS text cursor to row `0x1A`, col `0x01` (`INT 10h AH=02h`).
   - Spawns `MAIN.EXE` and reads exit code via `INT 21h AH=4Dh`.
   - `rc == 2`: prints Shift-JIS error (`0x05D3`) and aborts to teardown.
   - **`rc == 0` (Campaign Unification / Ending Trigger)**: proceeds to `END.EXE` (`0x06E3`).
   - **Any other non-zero `rc` (Normal Quit / Return to DOS)**: skips `END.EXE` and goes directly to teardown.
5. **Run `END.EXE` (`0x06E3`)**: Plays the 6-act ending storyboard + `Logo.gp` KOEI finale.
6. **Clean Teardown (`0x06E9..0x0750`)**:
   - Invokes `GRPDRV.EXE` a **second time** (`0x06E9`) — `Grpdrv.exe` detects its own `INT 18h` signature and self-uninstalls!
   - Calls `INT 66h AH=FFh` + `INT 21h AH=49h` (`0x0745`) to unload `FMDRV.COM`.
   - Restores `INT 24h` (`0x0722`) and exits to DOS via `INT 21h AH=4Ch`.

---

## 3. `Grpdrv.exe` — `INT 18h` VGA 640×480×16 Graphics TSR

- **Signature (`CS:001D`)**: `"GRAPHIC DRIVER V0.00 (c) KOEI   "` (32 bytes / 16 words)
- **Footer (`CS:531B`)**: `"Graphic Driver Ver ... Copyright (c) KOEI 199..."`
- **Entry (`0000:0000 -> jmp 0x527E`) — Self-Toggling TSR**:
  - Reads current `INT 18h` vector (`INT 21h AX=3518h`) and compares 16 words at `ES:001D` against `CS:001D` (`0x529C`).
  - **First call (Install)**: saves old `INT 18h` into far `jmp` at `0x0013`, installs `INT 18h -> 0000:0018` (`jmp 0x214F`), frees PSP environment block, stays resident via `INT 21h AX=3100h` (`DX = 0x527E/16 + 0x11`).
  - **Second call (Uninstall, triggered by `Genpei.com` at `0x06E9`)**: restores saved `INT 18h` (`0x52F6`), frees resident TSR block (`INT 21h AH=49h` at `0x5314`), exits `4C00h`.

### PC-98 ↔ VGA Plane Color Remap Table (`CS:0x22FA`)

PC-98 16-color bitplanes are ordered `(B, R, G, I)` whereas IBM VGA Mode 12h bitplanes are `(B, G, R, I)`. `Grpdrv.exe` bridges this in both `CS:0x22FA` (used by `AH=0x1B` and `AH=0x25`) and inline bit-swapping in `AH=0x05` / `AH=0x06`:

```c
static const uint8_t GRPDRV_PC98_TO_VGA[16] = {
    0, 1, 4, 5, 2, 3, 6, 7, 8, 9, 12, 13, 10, 11, 14, 15
};
```

This mapping is an exact **involution** (`remap(remap(c)) == c`): it swaps bit 1 (`0x02`) and bit 2 (`0x04`) while preserving bit 0 (`Blue`) and bit 3 (`Intensity`).

### Complete `INT 18h` Dispatch Table (`CS:003D`, 38 Functions `AH=0x00..0x25`)

Dispatcher at `CS:0x214F` indexes `CS:[0x003D + (AH << 1)]` and performs a far return (`retf`).

| `AH` | Offset | Function | Key Hardware / State Details |
|---:|---|---|---|
| `0x00` | `0x217F` | Init Graphics Mode | Switches to VGA Mode 12h (`640×480×16`, 80 B/scanline), resets clip `[0..639, 0..479]` (`CS:0x1940..0x1946`) |
| `0x01` | `0x2235` | Restore Text Mode | Restores saved video mode `CS:0x01BD` (`INT 10h AH=00h`) and cursor `CX=0607h` |
| `0x02` | `0x2255` | Show Graphics (No-op) | `retf` (PC-98 GDC compatibility stub) |
| `0x03` | `0x2256` | Hide Graphics (No-op) | `retf` (PC-98 GDC compatibility stub) |
| `0x04` | `0x2277` | Clear VRAM | Fills `0x4B00` words (`38,400` B = `640×480/8`) at `A000:0000` with plane mask `~CS:0x00A0` |
| `0x05` | `0x229C` | Set Draw Color | Swaps bit 1 ↔ bit 2 (`R↔B`) on `AL`, stores in `CS:0x00A0` |
| `0x06` | `0x22C6` | Get Draw Color | Reads `CS:0x00A0` and reverses bit 1 ↔ bit 2 swap into `AL` |
| `0x07` | `0x22E1` | Set Plane Mask | Sets plane rotation/mask registers `CS:0x00A2`, `CS:0x00A1` |
| `0x08` | `0x230A` | Set Draw ROP | Sets VGA logical op mode (`CS:0x0094`: PSET/AND/OR/XOR) |
| `0x09` | `0x232D` | Set Fill Pattern | Configures tile/pattern buffer (`BX <= 1, CX <= 16`) |
| `0x0A` | `0x2374` | PutPixel | Clipped pixel plot `(BX, CX)` against `CS:0x1940..0x1946` |
| `0x0B` | `0x23D4` | GetPixel | Reads 4-plane color at `(BX, CX)` |
| `0x0C` | `0x2478` | DrawLine | Point (`0x2374`), axis-aligned, or Bresenham (`0x3066`) `(BX,CX)→(SI,DI)` |
| `0x0D` | `0x24CD` | DrawBox | Rectangle outline / degenerate line `(BX,CX)→(SI,DI)` |
| `0x0E` | `0x252A` | FloodFill | Clipped scanline flood fill (`0x36B7`) from `(BX, CX)` |
| `0x0F` | `0x2616` | FillRect | Clipped solid/pattern rectangle `(BX, CX, W=SI, H=DI)` (`0x3489`) |
| `0x10` | `0x265A` | Unpack Image | RLE/LZ planar image decoder (`0x41EB`, `0x4DC8`, `0x4E46`) |
| `0x11` | `0x270F` | Get Kanji Glyph | 16×16 JIS glyph (`BX`), Gaiji range `0x7621..0x767E`, `INT 15h AX=5000h` (`0x2671`) |
| `0x12` | `0x27E0` | Get ANK Glyph | 8×16 ANK glyph (`BL`) via `CS:0x2664` or VGA BIOS `INT 10h AX=1130h` (`0x27FD`) |
| `0x13` | `0x2837` | Blit Clipped Rect | Clipped VRAM transfer `(BX, CX, W=SI, H=DI)` |
| `0x14` | `0x28B4` | Set Palette Entry | Updates shadow `CS:0x198D + AL*3` and programs VGA DAC `0x3C8`/`0x3C9` (`4-bit << 2`) |
| `0x15` | `0x2912` | Set Palette Block | Bulk shadow + VGA DAC palette write |
| `0x16` | `0x2947` | Palette Fade | Multi-step VSync-synchronized palette fade (`0x2257`) |
| `0x17` | `0x2A1D` | PutImage (Planar) | Clipped 4-plane sprite/image BitBlt `(BX, CX, W=DX, H=SI)` |
| `0x18` | `0x2C2D` | GetImage (Planar) | Clipped 4-plane VRAM capture `(BX, CX, W=DX, H=SI)` |
| `0x19` | `0x2D08` | VRAM Scroll / Copy | Screen-to-screen block move (`DX <= 640, SI <= 480`) |
| `0x1A` | `0x2D63` | Wait VSync | Loops `BX` times calling `0x2FCF` (polls VGA status port `0x3DA` bit 3) |
| `0x1B` | `0x2D71` | Set Text Colors | Remaps `BL` (fg) and `BH` (bg) via `CS:0x22FA` into `CS:0x009C`/`0x009E` |
| `0x1C` | `0x2DAC` | Draw 16×16 Bitmap | Draws 1bpp Kanji/icon buffer (`ES:DI`) using active fg/bg colors |
| `0x1D` | `0x2E17` | Set Clipping Rect | Clamps `(BX, CX, SI, DI)` to `[0..639] × [0..479]` (`0x27F × 0x1DF`) |
| `0x1E` | `0x2E52` | Key Hit | Non-blocking `INT 16h AH=11h` check (returns `AX=1` or `0`) |
| `0x1F` | `0x2E62` | Normalize Key | Strips `0xE0`/`0xF0` extended prefix bytes from `BX` |
| `0x20` | `0x2E79` | Query Resolution | Returns `AX = 640 (0x0280)`, `BX = 480 (0x01E0)` |
| `0x21` | `0x2E80` | Read Palette Shadow | Copies `CX` RGB triples from `CS:0x198D` |
| `0x22` | `0x2EA3` | Open `MS$KANJI` | Opens `"MS$KANJI"` (`INT 21h AX=3D00h`) + IOCTL `AX=4402h` to get font entry `CS:0x19C7` |
| `0x23` | `0x2EEA` | Call `MS$KANJI` | Invokes `lcall *CS:0x19C7` when `CS:0x19C6 == 0` |
| `0x24` | `0x2F00` | Read Extended Key | Blocking `INT 16h AH=10h` + shift state `AH=12h` |
| `0x25` | `0x2F0C` | Set Packed Text Color | Splits `AL` low/high nibbles, remaps via `CS:0x22FA`, delegates to `AH=0x1B` |

---

## 4. `DOSJP.COM` & `Install.exe`

- **`DOSJP.COM` (`3,871` B)**: Third-party `Dos-J Plus Ver. 1.1s [MJ]` (`CalZ-DosJv1.1-MarK`) minimal DOS/V Kanji TSR. Loads `JIS.FNT` into XMS and exposes `MS$KANJI` / `INT 15h AX=5000h` so `Grpdrv.exe` `AH=0x11`/`0x22`/`0x23` can render Japanese text on non-Japanese MS-DOS systems. Our native engine reads `games/yphz/Jis.fnt` directly in `src/font.c`.
- **`Install.exe` (`21,731` B)**: Standard KOEI `INSTALL.EXE(DOS/V) Ver 1.0` (Microsoft C Run-Time Library 1992) script interpreter that parses `A:INSTALL.SYS` (`DISKFREE`, `GAME_NAME`, `WRITE_FNAME`, `CLS_ALL`, `INIT_END`) to copy floppy disks to a hard drive. Not invoked at runtime.
