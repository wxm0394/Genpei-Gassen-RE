# V18: `Fmdrv.com` + `Music.gp` / `Opmusic.gp` / `Edmusic.gp` OPL2 FM Audio Reverse Engineering & SDL2 Playback

**Date**: 2026-12-11  
**Evidence Grade**: Grade A (`Fmdrv.com` 4,774-byte full 8086 disassembly + byte-exact verification across all 26 tracks)  
**Engine Verification**: `make clean && make -j` (`-Wall -Wextra -O2`, 0 warnings) + `tools/run_regression.sh` (**120/120 PASS**)

---

## 1. Hardware Target & Driver Architecture (`Fmdrv.com`)

Disassembling `games/yphz/Fmdrv.com` (`CS:0x0100..0x13A6`, 4,774 bytes) proved that the DOS version's FM sound driver targets an **AdLib / YM3812 (OPL2)** synthesizer at I/O ports **`0x388` (Index)** / **`0x389` (Data)** rather than PC-98 YM2203 (`0x188`):

- **OPL2 Detection (`0x11D2`)**: Writes `0x04=0x60`, `0x04=0x80`, verifies status bits `& 0xE0 == 0x00`, arms Timer 1 (`0x02=0xFF`, `0x04=0x21`), and confirms status `& 0xE0 == 0xC0`.
- **OPL2 Init (`0x1118`)**: Enables Waveform Select (`0x01=0x20`), CSM/Note-Sel (`0x08=0x40`), clears Rhythm (`0xBD=0x00`), and initializes 9 FM channel slots (`0x556`, stride `0x2E = 46` bytes).
- **PIT Timer & Tempo (`0x1E3`, `0x226`, `0x8D3`)**:
  - PIT Channel 0 (`0x40`) runs at divisor `0x1000` (`1193182 / 4096 = 291.304 Hz`).
  - `0xF2 <tempo>` sets 16-bit phase accumulator step `0x118 = (tempo * 0x464E) / 100`.
  - Effective sequencer tick rate = **`tempo * 0.8000 Hz`** (`48` ticks per quarter note -> `120 BPM = 96 ticks/sec`).
- **TSR API**: Exposed via **`INT 66h`** (`AH=0xFF` resident check, `AH=0xFE` status, `AH=0xF0/0xF1` fade/volume, `0x00..0x09` play/stop/channel control).

---

## 2. Music Container & Track Format (`Music.gp`, `Opmusic.gp`, `Edmusic.gp`)

All three `.gp` music archives share the same underlying track chunk format (**26 tracks total**):

| File | Size | Header Layout | Track Count | Engine Track IDs |
| --- | --- | --- | --- | --- |
| `Music.gp` | 44,640 B | `u16 count (22)` + `22 × {u32 rel_off, u16 size}` | 22 | `0..21` |
| `Opmusic.gp` | 3,760 B | `2 × {u32 rel_off, u16 size}` (no count prefix) | 2 | `22..23` |
| `Edmusic.gp` | 3,477 B | `2 × {u32 rel_off, u16 size}` (no count prefix) | 2 | `24..25` |

Each track chunk starts with:
1. **`uint16_t ch_ptrs[7]` (`0x00..0x0D`)**: Byte offsets for FM channels `0..6` (`0x0000` = unused).
2. **22-byte OPL2 Patch Bank (`0x0E .. min(ch_ptrs)`)**: Loaded dynamically via bytecode `0xF4 <int16 rel_offset>` (`0x0ADD`).
   - `+0x00..+0x01`: OPL2 `0x20` (AM/VIB/EGT/KSR/MULT) for Modulator / Carrier
   - `+0x02`: OPL2 `0xC0` (Feedback / Additive bit 0)
   - `+0x03..+0x04`: OPL2 `0xE0` (Waveform Select `0..3`)
   - `+0x05..+0x06`: OPL2 `0x40` (KSL / Total Level)
   - `+0x07..+0x08`: OPL2 `0x60` (AR / DR)
   - `+0x09..+0x0A`: OPL2 `0x80` (SL / RR)
   - `+0x0B`: Channel transpose (`int8_t`)
   - `+0x0C..+0x15`: LFO vibrato / tremolo parameters

---

## 3. Sequencer Bytecode (`0x0CBD`) & F-Number Table (`0x0744`)

- **12-Note F-Num Table (`0x0744`)**: `[343, 363, 385, 408, 432, 458, 485, 514, 544, 577, 611, 647]` (`C .. B`).
- **Event Opcodes**:
  - `0x00..0x5F`: `[note][dur][gate]` (`note == 0` or `gate == 0` -> rest / key-off)
  - `0x60..0xBF`: Short note (`note = op - 0x60`), reuses previous `dur` and `gate`
  - `0xD0..0xDF`: Loop start (`0xD0`) / repeat `n` times (`0xD1..0xDF`)
  - `0xF0 <vol>`: Set channel volume
  - `0xF1 <val>` / `0xF2 <tempo>`: Set playback tempo
  - `0xF4 <rel_i16>`: Load 22-byte OPL2 patch at `op_pos + rel`
  - `0xF8` / `0xF9`: Enable / disable tie (slur) mode
  - `0xFD`: Repeat end
  - `0xFE`: Mark infinite loop point
  - `0xFF`: End of channel (jumps back to `0xFE` loop point when looping)

---

## 4. Native C Implementation & CLI Verification

- **`include/opl2.h`, `src/opl2.c`**: Zero-dependency integer LogSin/Exp2 **YM3812 (OPL2)** 9-channel 2-operator FM synthesizer (44.1 kHz, 4 waveforms, ADSR, feedback, FM/Additive modes, no `libm` required).
- **`include/fmdrv.h`, `src/fmdrv.c`**: Multi-pack loader (`Music.gp` + `Opmusic.gp` + `Edmusic.gp`), full `Fmdrv.com` bytecode sequencer, thread-safe SDL2 audio callback (`fmdrv_player_init`), and 16-bit PCM `.wav` exporter (`fmdrv_render_wav`).
- **`src/main.c`, `CMakeLists.txt`, `tools/run_regression.sh`**:
  - Added `--dump-music`, `--play-music <0..25>`, `--render-wav <0..25> <out.wav>`, and `--v18-selftest`.
  - GUI mode (`max_frames == 0`) now automatically opens SDL2 audio and plays BGM.
  - Verified `--v18-selftest`: `opl2_synth peak=4096`, `bank_load ok=1 tracks=26`, `music0_peak=1036 op0_peak=1204 ed0_peak=1836`.
