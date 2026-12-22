# Decompiled `Open.exe` & `End.exe` — Opening & Ending Cutscene Architecture

This document records the static disassembly and asset-layout mapping of the two standalone 16-bit DOS PC-98 cutscene executables in *Genpei Gassen* (源平合戦, KOEI, 1994): `games/yphz/Open.exe` and `games/yphz/End.exe`, and their native C11/SDL2 storyboard implementation in `include/movie.h` and `src/movie.c`.

## 1. Binary Architecture Summary

Both executables are **unpacked Microsoft C 7.0 16-bit DOS MZ** binaries containing **zero `INT 38h` P-Code calls** — they drive PC-98 16-color GVRAM, embedded 48-byte `B,R,G` palettes, and FM/OPL2 music directly.

| Binary | File Size | MZ Header | Image Size | Entry `CS:IP` | `DGROUP` Segment (Linear) | `_main` (`CS:IP` / Linear) | Assets Loaded |
| :--- | ---: | ---: | ---: | :--- | :--- | :--- | :--- |
| `Open.exe` | 79,605 B | 5,120 B | 74,485 B | `0013:1102` (`0x1232`) | `0x1084` (`0x10840`) | `0310:6566` (`0x9666`) | `Opendat.gp` (853,233 B), `Logo.gp` (8,043 B), `Opmusic.gp` (3,760 B) |
| `End.exe` | 92,121 B | 5,632 B | 86,489 B | `0013:12F0` (`0x1420`) | `0x137B` (`0x137B0`) | `0358:6E12` (`0xA392`) | `Enddat.gp` (1,037,151 B), `Logo.gp` (8,043 B), `Edmusic.gp` (3,477 B) |

## 2. Embedded Palette Format (`Opendat.gp` / `Enddat.gp`)

Before the first `NPK016` compressed block, both containers store a contiguous array of 48-byte PC-98 16-color palettes (`16 colors × 3 bytes`, 4-bit `0..15` per channel, byte order `[c*3] = B`, `[c*3+1] = R`, `[c*3+2] = G` — identical to `Mainpal.pld`):

- `Opendat.gp`: `0x000..0x7B0` → **41 palettes** (`41 × 48 = 1,968` bytes), followed by **52 `NPK016` blocks**.
- `Enddat.gp`: `0x000..0x2A0` → **14 palettes** (`14 × 48 = 672` bytes), followed by **84 `NPK016` blocks**.
- `Logo.gp`: `0x000` → **0 header palettes**, **5 `NPK016` blocks** (uses `Enddat.gp` `PAL[9]` during fade-in).

## 3. `Open.exe` Decompiled 4-Act Storyboard (`_main` at `0x9666`)

`_main` calls `init(0x95A4)` → `timer(0x781C)` → `bgm/logo(0x7DF2)` → Acts 1–4 → `cleanup(0x9550)`:

| Act | Entry Address | Sub-Routines | `Opendat.gp` Blocks & Coordinates | Palettes |
| :--- | :--- | :--- | :--- | :--- |
| **Act 1** | `0x94D6` | `0x7FF4`, `0x82B0` | `blk[0]` `(0,0)` + `blk[1]` `(0,200)` (`640×400`); `blk[2]` `(0,0)` + `blk[3]` `(0,200)` + `blk[18]` (`144×384`) calligraphy; `blk[4]` `(0,0)` + `blk[5]` `(0,200)` | `PAL[0..7]` 8-step cycle, `PAL[8..15]` cycle, `PAL[16]` |
| **Act 2** | `0x94F0` | `0x86C0`, `0x8940` | `blk[12]` `(0,0)` + `blk[13]` `(320,0)` (`320×400` L/R halves); 15-frame `344×192` animation `blk[19..33]` (`DGROUP+0x05E8..0x063C`); vertical calligraphy strips `blk[14..17]` (`DGROUP+0x0520`) | `PAL[16]` |
| **Act 3** | `0x950E` | `0x8942`, `0x8A38`, `0x8AFC`, `0x8BC2`, `0x8D64` | `blk[6]` `(0,0)` + `blk[7]` `(0,200)` (`640×400`); sequential cutouts `blk[34]` (`264×208`) at `(360,56)`, `blk[35]` (`304×240`) at `(16,152)`, `blk[36]` (`280×216`) at `(184,184)` | `PAL[17]` → `PAL[18..24]` cycle |
| **Act 4** | `0x9528` | `0x8FA2`, `0x906C`, `0x90DC`, `0x914C`, `0x92CC`, `0x93A6`, `0x9428` | `blk[8]+[9]` + `blk[37..39]` (`272×224`) at `(72,64)`; `blk[10]+[11]` + `blk[40]` (`352×200`) at `(280,176)` + `blk[41]` (`312×216`) at `(160,152)`; Title finale `blk[42]+[43]` (`640×400`) + overlays `blk[44..51]` (`DGROUP+0x05B8`) | `PAL[25..28]`, `PAL[29..32]`, `PAL[33..36]` → `PAL[37..40]` |

## 4. `End.exe` Decompiled 6-Act Storyboard (`_main` at `0xA392`)

`_main` dispatches six sequential acts (`0x8856` → `0x8E86` → `0x9916` → `0x9F9E` → `0x9FAE` → `0xA0EA`):

| Act | Entry Address | `Enddat.gp` / `Logo.gp` Blocks & Coordinates | Palettes |
| :--- | :--- | :--- | :--- |
| **Act 1** | `0x8856` | Framed opening scene: `blk[9]` (`576×176`) at `(32,24)` + `blk[10]` (`576×176`) at `(32,200)` | `PAL[9]` fade-in (`0x2CC:0x411`) |
| **Act 2** | `0x8E86` | Full-screen `blk[0]` `(0,0)` + `blk[1]` `(0,200)` + epilogue vignettes `blk[11..16]` | `PAL[0..2]` cycle |
| **Act 3** | `0x9916` | Full-screen `blk[2]` `(0,0)` + `blk[3]` `(0,200)` + vignettes `blk[17..23]` + 10-frame `64×64` animated emblem `blk[30..39]` (`DGROUP+0x04A0`) | `PAL[3..5]` cycle |
| **Act 4** | `0x9A20` / `0x9F9E` | Full-screen `blk[4]` `(0,0)` + `blk[5]` `(0,200)` + `640×16` top/bottom frame bars `blk[42]` `(0,0)` / `blk[43]` `(0,384)` + vertical staff roll & calligraphy strips `blk[40..41,44..51,68..83]` | `PAL[6..8]` cycle |
| **Act 5** | `0x9FAE` | **3 Clan Ending Variants** (`DGROUP+0x05D0..0x0600`), `576×176` top+bottom at `(32,24)` & `(32,200)`:<br>• Variant 0 (Minamoto / `faction_id=0`): `blk[24]` (`0x08E316`) + `blk[25]` (`0x097C8D`)<br>• Variant 1 (Taira / `faction_id=1`): `blk[28]` (`0x0B035F`) + `blk[29]` (`0x0B66F0`)<br>• Variant 2 (Other clans / `faction_id>=2`): `blk[26]` (`0x0A1CD1`) + `blk[27]` (`0x0AA396`) | Variant 0: `PAL[11]` (`0x210`)<br>Variant 1: `PAL[13]` (`0x270`)<br>Variant 2: `PAL[12]` (`0x240`) |
| **Act 6** | `0xA0EA` | **KOEI Logo Finale** (`Logo.gp`, 8,043 B): `blk[0]` (`208×112`) at `(216,96)` + `blk[1]` (`272×104`) at `(184,224)` | `PAL[9]` fade-in / hold / fade-out + music fade (`0x829A`) |

## 5. Native Runtime Integration

- `src/movie.c` maintains an indexed `640×400` compositing framebuffer (`MovieState.canvas`) and applies the embedded 48-byte `B,R,G` palettes with integer fixed-point fade (`0..256`, zero `<math.h>`).
- In the resident SDL2 loop (`src/main.c`), pressing **`O`** launches the authentic 4-act `Open.exe` opening with `Opmusic.gp` (`FMDRV_SCENE_OPENING`), and pressing **`M`** on the campaign ending screen (or triggering `--unified`) launches the authentic 6-act `End.exe` finale with the player's matched clan variant and `Edmusic.gp` (`FMDRV_SCENE_ENDING`), restoring `Mainpal.pld` on skip/completion.
- Verified headlessly by **Test #43 (`resident_open_end_storyboard`)** and **Check #268** in `tools/run_regression.sh`.
