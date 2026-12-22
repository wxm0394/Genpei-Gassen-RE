# Decompiled `Fmdrv.com` — Native Sound Blaster / AdLib OPL2 FM Driver

## 1. Distribution & Driver Identification

The `games/yphz/` release ships KOEI's **DOS/V + AdLib/Sound Blaster OPL2** resident FM driver **`Fmdrv.com`** (`4,774` bytes, `INT 66h`, identification string `"Sound Blaster BGM Driver Version 1.00 Copyright (C) 1991-93 KOEI CO.,LTD. JAPAN"`, signature `"!SOUND-DRIVER-AD-LIBPCMDRV"`), rather than PC-98 OPN/OPNA (`Fm26.com` / `Fm86.com`) binaries. All 26 soundtrack tracks (`Music.gp` ×22, `Opmusic.gp` ×2, `Edmusic.gp` ×2) are authored in `Fmdrv.com`'s native 22-byte OPL2 patch + bytecode format.

## 2. Decompiled Opcode Dispatch Table (`0x0C6F`, 21 Entries)

| Opcode | Handler (`COM` VMA) | Args | Exact Behavior |
| :--- | :--- | :--- | :--- |
| `0x00..0x5F` | `0x0CEF` | `dur, gate` | Note (`0x00` = rest) with explicit duration & gate (`gate > dur` sets tie bit `0x20`) |
| `0x60..0xBF` | `0x0CE8` | — | Note `op - 0x60` reusing `last_dur` / `last_gate` |
| `0xC0..0xCF` | `0x0C6E` | — | 0-byte NOP |
| `0xD0..0xDF` | `0x0A0A` | — | Repeat loop start (`0xD0`) / repeat end (`0xD1..0xDF`, count = `(op & 0xF) + 1`) |
| `0xE0..0xED` | `0x0C6D` | `1 B` | 1-byte skip |
| `0xEE` | `0x0BE8` | `val` | OPL2 register `0xBD` bit 7 (`AM Depth`: `4.8 dB` vs `1.0 dB`) |
| `0xEF` | `0x0C00` | `val` | OPL2 register `0xBD` bit 6 (`VIB Depth`: `14 cent` vs `7 cent`) |
| `0xF0` | `0x0A3B` | `atten` | **Channel attenuation** (`0` = loudest .. `127` = silent); `(atten + fade_atten) >> 1` added to Carrier TL (and Modulator TL if additive `conn == 1`) |
| `0xF1` | `0x0AC3` | `timer` | Timer-based tempo: `tempo = 0x1312D / (((~timer & 0xFF) + 1) * 18)` |
| `0xF2` | `0x0AB0` | `tempo` | Direct tempo (`tick_hz = tempo * 0.8 Hz`, 48 ticks = quarter note) |
| `0xF3` | `0x0C6D` | `1 B` | 1-byte skip |
| `0xF4` | `0x0ADD` | `i16 rel` | Load 22-byte OPL2 + Software LFO patch at `op_pos + rel` |
| `0xF5` | `0x0C6C` | `2 B` | 2-byte skip |
| `0xF6` | `0x0B4A` | `i8 semi, u8 len` | Tempo-scaled pitch bend / portamento (`ticks = (len * 0x04E2) / (tempo * 16)`) |
| `0xF7` | `0x0B3F` | `i8 semi, u8 ticks` | Tick-based pitch bend / portamento (`ticks = arg2 + 1`, 13-semitone table at `0x070A`) |
| `0xF8` | `0x0BB5` | — | **Software LFO ON** (`flags |= 0x08`; activates LFO if patch `p[21] != 0`) |
| `0xF9` | `0x0BCA` | — | **Software LFO OFF** (`flags &= ~0x08`; restores base pitch & TL) |
| `0xFA..0xFC` | `0x0C6E` | — | 0-byte NOP |
| `0xFD` | `0x0C1A` | — | Break out of repeat loop on final iteration (`repeat_cnt == 1`) |
| `0xFE` | `0x0C2D` | — | Set song loop point (`loop_ptr = cur_ptr`) |
| `0xFF` | `0x0C31` | — | Track end / loop back to `loop_ptr` |

## 3. 22-Byte Instrument Patch & 5-Waveform Software LFO (`0x0E1E..0x105D`)

- `p[0..10]`: OPL2 hardware registers (`0x20/0x23`, `0xC0`, `0xE0/0xE3`, `0x40/0x43`, `0x60/0x63`, `0x80/0x83`).
- `p[11]`: Signed semitone transpose (`int8_t`).
- `p[12..13]`: `uint16_t lfo_speed` (`[di+0x1C]`).
- `p[14]`: LFO waveform (`0..4`, jump table at `0x0EC4`): `0` Sawtooth (`0x0E37`), `1` Square (`0x0E79`), `2` Triangle (`0x0E40`), `3` Sample & Hold PRNG (`0x0E9A`, `seed = (seed * 0x383) % 0x7FFF`), `4` One-Shot Ramp (`0x0E64`).
- `p[15]`: Signed pitch vibrato depth `pms_depth` (`-128..+127`, `0x0EE8..0x0F5C`).
- `p[16] & 0x0F`: Index into 16-entry `s_pms_scale_tab` (`0x0724`: `0x004C..0xEA08`).
- `p[17]`: Signed amplitude tremolo depth `ams_depth` (`0x0F5D..0x0FC7`).
- `p[18..19] & 0x0F`: Per-operator (Modulator / Carrier) tremolo sensitivity (`0..15`).
- `p[20]`: LFO start delay (`<= 1` immediate, `>= 2` delays `(p[20] - 1) * 4` ticks).
- `p[21]`: Non-zero enables patch LFO capability (`flags |= 0x04`).

## 4. Master Fade-Out (`0x105E..0x10FD` + `0x08F3`)

- Exposed natively as `fmdrv_start_fade(FmdrvPlayer *pl, uint8_t speed)`. Increments `fade_atten` (`0..127`) every `speed` ticks, refreshes all active channel TL registers, and cleanly silences and halts playback when `fade_atten == 127`.
- Verified headlessly by **Test #44 (`resident_fmdrv_lfo_porta_fade`)** and **Check #269** in `tools/run_regression.sh`.
