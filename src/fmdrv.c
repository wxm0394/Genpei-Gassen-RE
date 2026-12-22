#include "fmdrv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sdl_compat.h"

// ---------------------------------------------------------------------------
// Constants verified directly from games/yphz/Fmdrv.com disassembly
// ---------------------------------------------------------------------------

// Fmdrv.com 0x0744: 12-note F-Number table (C .. B)
static const uint16_t s_fnum_tab[12] = {
    0x0157, 0x016B, 0x0181, 0x0198, 0x01B0, 0x01CA,
    0x01E5, 0x0202, 0x0220, 0x0241, 0x0263, 0x0287
};

// Fmdrv.com 0x0724: 16-entry PMS (pitch modulation sensitivity) scale table
static const uint16_t s_pms_scale_tab[16] = {
    0x004C, 0x0072, 0x00BE, 0x010A, 0x017D, 0x02FE, 0x079C, 0x0FAD,
    0x2145, 0x2ADC, 0x3FC8, 0x4B2F, 0x5744, 0x7FFF, 0x9F58, 0xEA08
};

// Fmdrv.com 0x070A: 13-entry portamento / pitch-bend semitone ratio table (0..12)
static const uint16_t s_porta_scale_tab[13] = {
    0x0000, 0x079C, 0x0FAD, 0x1838, 0x2145, 0x2ADC, 0x3505,
    0x3FC8, 0x4B2F, 0x5744, 0x6411, 0x71A1, 0x7FFF
};

// OPL2 Modulator operator slot offset per channel (0..6)
static const uint8_t s_mod_slot[FMDRV_NUM_CHANNELS] = {
    0x00, 0x01, 0x02, 0x08, 0x09, 0x0A, 0x10
};

static uint16_t read_u16_le(const uint8_t *p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static int16_t read_i16_le(const uint8_t *p) {
    return (int16_t)read_u16_le(p);
}

static uint32_t read_u32_le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint8_t *read_entire_file(const char *path, size_t *out_sz) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    if (sz <= 0) {
        fclose(f);
        return NULL;
    }
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = (uint8_t *)malloc((size_t)sz);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    if (out_sz) *out_sz = (size_t)sz;
    return buf;
}

static void inspect_track_header(FmdrvTrackInfo *ti) {
    if (!ti || !ti->data || ti->data_size < 14) return;
    uint16_t min_ptr = 0xFFFF;
    for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
        ti->ch_ptrs[c] = read_u16_le(ti->data + c * 2);
        if (ti->ch_ptrs[c] >= 14 && ti->ch_ptrs[c] < min_ptr) {
            min_ptr = ti->ch_ptrs[c];
        }
    }
    if (min_ptr != 0xFFFF && min_ptr >= 14) {
        ti->num_instruments = (min_ptr - 14) / 22;
    }
    ti->initial_tempo = 120;
    if (ti->ch_ptrs[0] >= 14 && (uint32_t)ti->ch_ptrs[0] + 2u <= ti->data_size) {
        uint16_t p = ti->ch_ptrs[0];
        for (int step = 0; step < 8 && (uint32_t)p + 1u < ti->data_size; step++) {
            uint8_t op = ti->data[p];
            if (op == 0xF2) {
                ti->initial_tempo = ti->data[p + 1];
                break;
            } else if (op == 0xF1) {
                uint8_t v = ti->data[p + 1];
                uint32_t d = (uint32_t)((uint8_t)(~v) + 1u) * 18u;
                if (d > 0) ti->initial_tempo = (uint8_t)(0x1312Du / d);
                break;
            } else if (op >= 0xF8) {
                p += 1;
            } else if (op == 0xF4 || op == 0xF5 || op == 0xF6 || op == 0xF7 || op <= 0x5F) {
                p += 3;
            } else if (op >= 0x60 && op <= 0xDF) {
                p += 1;
            } else {
                p += 2;
            }
        }
    }
}

static void add_pack_tracks(FmdrvBank *bank, const char *asset_dir,
                            const char *filename, bool has_count_u16) {
    char path[512];
    snprintf(path, sizeof(path), "%s/%s", asset_dir, filename);
    size_t sz = 0;
    uint8_t *raw = read_entire_file(path, &sz);
    if (!raw) return;

    size_t dir_off = 0;
    int count = 2;
    if (has_count_u16) {
        if (sz < 2) { free(raw); return; }
        count = (int)read_u16_le(raw);
        dir_off = 2;
    }
    size_t base_off = dir_off + (size_t)count * 6u;
    if (base_off > sz) { free(raw); return; }

    for (int i = 0; i < count && bank->num_tracks < FMDRV_MAX_TRACKS; i++) {
        uint32_t rel = read_u32_le(raw + dir_off + (size_t)i * 6u);
        uint16_t tsz = read_u16_le(raw + dir_off + (size_t)i * 6u + 4u);
        if (base_off + rel + tsz > sz || tsz < 14) continue;

        FmdrvTrackInfo *ti = &bank->tracks[bank->num_tracks++];
        memset(ti, 0, sizeof(*ti));
        snprintf(ti->source_name, sizeof(ti->source_name), "%s", filename);
        ti->sub_index = i;
        ti->data_size = tsz;
        ti->data = (uint8_t *)malloc(tsz);
        if (!ti->data) {
            bank->num_tracks--;
            break;
        }
        memcpy(ti->data, raw + base_off + rel, tsz);
        inspect_track_header(ti);
    }

    free(raw);
}

bool fmdrv_bank_load(FmdrvBank *bank, const char *asset_dir) {
    if (!bank || !asset_dir) return false;
    memset(bank, 0, sizeof(*bank));
    add_pack_tracks(bank, asset_dir, "Music.gp", true);
    add_pack_tracks(bank, asset_dir, "Opmusic.gp", false);
    add_pack_tracks(bank, asset_dir, "Edmusic.gp", false);
    return bank->num_tracks > 0;
}

void fmdrv_bank_free(FmdrvBank *bank) {
    if (!bank) return;
    for (int i = 0; i < bank->num_tracks; i++) {
        free(bank->tracks[i].data);
        bank->tracks[i].data = NULL;
    }
    bank->num_tracks = 0;
}

// ---------------------------------------------------------------------------
// OPL2 Sequencer Helpers (faithful to Fmdrv.com 0x077E..0x10FD)
// ---------------------------------------------------------------------------

static void fmdrv_update_tempo(FmdrvPlayer *pl, uint8_t tempo) {
    if (tempo < 20) tempo = 20;
    pl->tempo = tempo;
    // Fmdrv.com 0x08D3: tick_hz = tempo * 0.8000 Hz (48 ticks = 1 quarter note)
    // samples_per_tick = sample_rate / (tempo * 0.8) = (sample_rate * 5) / (tempo * 4)
    uint32_t denom = (uint32_t)tempo * 4u;
    pl->samples_per_tick = (pl->sample_rate * 5u + denom / 2u) / denom;
    if (pl->samples_per_tick < 1) pl->samples_per_tick = 1;
}

static void fmdrv_write_pitch_keep_key(FmdrvPlayer *pl, int c, uint16_t fnum_block) {
    FmdrvChannel *ch = &pl->ch[c];
    opl2_write(&pl->opl, (uint8_t)(0xA0 + c), (uint8_t)(fnum_block & 0xFFu));
    uint8_t hi = (uint8_t)((fnum_block >> 8) & 0x1Fu);
    if (ch->key_on) hi |= 0x20u;
    opl2_write(&pl->opl, (uint8_t)(0xB0 + c), hi);
}

static void fmdrv_key_off(FmdrvPlayer *pl, int c) {
    FmdrvChannel *ch = &pl->ch[c];
    if (ch->key_on) {
        ch->key_on = 0;
        ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_KEY_ON);
        uint8_t hi = (uint8_t)((ch->last_fnum_block >> 8) & 0x1Fu);
        opl2_write(&pl->opl, (uint8_t)(0xB0 + c), hi);
    }
}

static void fmdrv_key_on(FmdrvPlayer *pl, int c, uint16_t fnum_block) {
    FmdrvChannel *ch = &pl->ch[c];
    ch->last_fnum_block = fnum_block;
    ch->key_on = 1;
    ch->flags |= FMDRV_CH_FLAG_KEY_ON;
    fmdrv_write_pitch_keep_key(pl, c, fnum_block);
}

static void fmdrv_apply_volume(FmdrvPlayer *pl, int c) {
    FmdrvChannel *ch = &pl->ch[c];
    if (!ch->patch_valid) return;

    // Fmdrv.com 0x0A42..0x0A9E + 0x08F3:
    //   ch->volume is attenuation (0=loudest .. 127=silent), summed with master
    //   fade_atten (0..127), shifted right 1 -> 0..63 TL boost.
    //   Carrier always receives attenuation; Modulator receives it if conn==1.
    //   Software LFO tremolo adds lfo_tl_mod[op] on top.
    uint8_t mod_slot = s_mod_slot[c];
    uint8_t conn = ch->patch[2] & 1u; // bit 0 = additive
    uint16_t eff_vol = (uint16_t)(ch->volume & 0x7Fu) + (uint16_t)pl->fade_atten;
    if (eff_vol > 127u) eff_vol = 127u;
    uint8_t atten_boost = (uint8_t)(eff_vol >> 1);

    for (int op = 0; op < 2; op++) {
        uint8_t raw_tl = ch->patch[5 + op];
        uint8_t ksl = raw_tl & 0xC0u;
        uint16_t tl = (uint16_t)(raw_tl & 0x3Fu);
        if (op == 1 || conn == 1) {
            tl += atten_boost;
        }
        tl += ch->lfo_tl_mod[op];
        if (tl > 63u) tl = 63u;
        opl2_write(&pl->opl, (uint8_t)(0x40 + mod_slot + op * 3), (uint8_t)(ksl | (uint8_t)tl));
    }
}

static void fmdrv_apply_patch(FmdrvPlayer *pl, int c, uint16_t patch_off) {
    if (!pl->track_data || patch_off + 22u > pl->track_size) return;
    FmdrvChannel *ch = &pl->ch[c];
    const uint8_t *p = pl->track_data + patch_off;
    memcpy(ch->patch, p, 22);
    ch->patch_valid = 1;
    ch->transpose = (int8_t)p[11];

    fmdrv_key_off(pl, c);
    uint8_t slot = s_mod_slot[c];
    opl2_write(&pl->opl, (uint8_t)(0x20 + slot), p[0]);
    opl2_write(&pl->opl, (uint8_t)(0x23 + slot), p[1]);
    opl2_write(&pl->opl, (uint8_t)(0xC0 + c),    p[2]);
    opl2_write(&pl->opl, (uint8_t)(0xE0 + slot), p[3]);
    opl2_write(&pl->opl, (uint8_t)(0xE3 + slot), p[4]);
    opl2_write(&pl->opl, (uint8_t)(0x40 + slot), p[5]);
    opl2_write(&pl->opl, (uint8_t)(0x43 + slot), p[6]);
    opl2_write(&pl->opl, (uint8_t)(0x60 + slot), p[7]);
    opl2_write(&pl->opl, (uint8_t)(0x63 + slot), p[8]);
    opl2_write(&pl->opl, (uint8_t)(0x80 + slot), p[9]);
    opl2_write(&pl->opl, (uint8_t)(0x83 + slot), p[10]);

    // Fmdrv.com 0x0B10..0x0B3A: patch[21] != 0 enables software LFO capability
    ch->lfo_state &= (uint8_t)(~FMDRV_LFO_ACTIVE);
    ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_PATCH_LFO);
    ch->lfo_tl_mod[0] = 0;
    ch->lfo_tl_mod[1] = 0;
    if (p[21] != 0) {
        ch->flags |= FMDRV_CH_FLAG_PATCH_LFO;
        if (ch->flags & FMDRV_CH_FLAG_LFO_ON) {
            ch->lfo_state |= (FMDRV_LFO_ACTIVE | 0x03u);
            ch->lfo_counter = 0;
            ch->lfo_val = 0;
            ch->lfo_dir = 1;
        }
    }
    fmdrv_apply_volume(pl, c);
}

// ---------------------------------------------------------------------------
// Fmdrv.com 0x0E1E..0x105D: 5-Waveform Software LFO (Vibrato & Tremolo)
// plus 0x0B3F..0x0BB4 Portamento / Pitch Bend
// ---------------------------------------------------------------------------

static void fmdrv_apply_pitch_mod(FmdrvPlayer *pl, int c, int32_t signed_mod, uint16_t scale) {
    FmdrvChannel *ch = &pl->ch[c];
    uint16_t base = ch->last_fnum_block;
    uint32_t fnum = base & 0x3FFu;
    uint32_t blk  = base & 0x1C00u;

    if (signed_mod >= 0) {
        uint32_t m = (uint32_t)signed_mod;
        uint32_t delta = ((fnum * m) / 0x7FFFu);
        delta = (delta * (uint32_t)scale) / 0x7FFFu;
        uint32_t nf = fnum + delta;
        while (nf > 0x3FFu) {
            if (blk < 0x1C00u) {
                blk += 0x0400u;
                nf >>= 1;
            } else {
                nf = 0x3FFu;
                break;
            }
        }
        fmdrv_write_pitch_keep_key(pl, c, (uint16_t)(blk | nf));
    } else {
        uint32_t m = (uint32_t)(-signed_mod);
        uint32_t ratio = (m * (uint32_t)scale) / 0x7FFFu;
        uint32_t denom = 0x7FFFu + ratio;
        uint32_t nf = (denom > 0u) ? ((fnum * 0x7FFFu) / denom) : fnum;
        if (nf > 0x3FFu) nf = 0x3FFu;
        fmdrv_write_pitch_keep_key(pl, c, (uint16_t)(blk | nf));
    }
}

static int16_t fmdrv_lfo_step_wave(FmdrvPlayer *pl, FmdrvChannel *ch, uint8_t wave) {
    uint16_t spd = ch->lfo_speed;
    if (spd == 0) return ch->lfo_val;
    int32_t step;

    switch (wave) {
        case 0: // 0x0E37: Sawtooth
            step = (int32_t)spd * (int32_t)ch->lfo_dir;
            {
                int32_t next = (int32_t)ch->lfo_val + step;
                if (next > 32767 || next < -32768) {
                    ch->lfo_val = (int16_t)(-ch->lfo_val);
                } else {
                    ch->lfo_val = (int16_t)next;
                }
            }
            break;
        case 1: // 0x0E79: Square
            {
                uint16_t half_per = (uint16_t)(0x7FFFu / spd);
                if (half_per == 0) half_per = 1;
                uint16_t phase = ch->lfo_counter / half_per;
                ch->lfo_val = (phase & 1u) ? (int16_t)-32767 : (int16_t)32767;
            }
            break;
        case 2: // 0x0E40: Triangle
            step = (int32_t)(spd << 1) * (int32_t)ch->lfo_dir;
            {
                int32_t next = (int32_t)ch->lfo_val + step;
                if (next > 32767 || next < -32768) {
                    ch->lfo_dir = (int16_t)(-ch->lfo_dir);
                } else {
                    ch->lfo_val = (int16_t)next;
                }
            }
            break;
        case 3: // 0x0E9A: Sample & Hold PRNG (seed = (seed * 0x383) % 0x7FFF)
            {
                uint16_t per = (uint16_t)((0x7FFFu / spd) | 1u);
                if ((ch->lfo_counter % per) == 0u) {
                    uint32_t r = ((uint32_t)pl->lfo_rng * 0x383u + 1u) % 0x7FFFu;
                    pl->lfo_rng = (uint16_t)r;
                    ch->lfo_val = (int16_t)r;
                }
            }
            break;
        case 4: // 0x0E64: One-shot ramp (clamps at +32767)
        default:
            if (ch->lfo_val < 32767) {
                int32_t next = (int32_t)ch->lfo_val + (int32_t)spd * (int32_t)ch->lfo_dir;
                if (next > 32767) next = 32767;
                if (next < -32767) next = -32767;
                ch->lfo_val = (int16_t)next;
            }
            break;
    }
    if (ch->lfo_val == (int16_t)-32768) ch->lfo_val = -32767;
    return ch->lfo_val;
}

static void fmdrv_update_channel_modulation(FmdrvPlayer *pl, int c) {
    FmdrvChannel *ch = &pl->ch[c];
    if (!ch->active || !ch->key_on || !ch->patch_valid) return;

    // 1. Portamento / Pitch Bend (0xF6 / 0xF7)
    if (ch->flags & FMDRV_CH_FLAG_PORTA) {
        int32_t next = (int32_t)ch->lfo_val + (int32_t)ch->lfo_speed;
        if (next > 32767) next = 32767;
        ch->lfo_val = (int16_t)next;
        int32_t signed_mod = (ch->lfo_state & FMDRV_LFO_PORTA_DOWN) ? -next : next;
        fmdrv_apply_pitch_mod(pl, c, signed_mod, ch->lfo_pms_scale);
        pl->porta_ticks++;
        return;
    }

    // 2. Software LFO (0x0FC8..0x105D)
    if (!(ch->lfo_state & FMDRV_LFO_ACTIVE)) return;
    const uint8_t *p = ch->patch;
    uint16_t spd = read_u16_le(p + 12);
    if (spd == 0) return;

    ch->lfo_speed = spd;
    ch->lfo_pms_scale = s_pms_scale_tab[p[16] & 0x0Fu];

    uint8_t st = ch->lfo_state & FMDRV_LFO_STATE_MASK;
    if (st == 3u) {
        // Re-arm delay on new note (0x1007..0x1033)
        ch->lfo_state = (uint8_t)((ch->lfo_state & ~FMDRV_LFO_STATE_MASK) | 1u);
        uint8_t dly = p[20];
        if (dly <= 1u) {
            ch->lfo_counter = 0;
            ch->lfo_val = 0;
            ch->lfo_dir = 1;
            ch->lfo_state = (uint8_t)((ch->lfo_state & ~FMDRV_LFO_STATE_MASK) | 2u);
        } else {
            ch->lfo_counter = (uint16_t)((uint16_t)(dly - 1u) << 2);
            return;
        }
    } else if (st == 1u) {
        // Delay countdown (0x1035)
        if (ch->lfo_counter > 0u) ch->lfo_counter--;
        if (ch->lfo_counter > 0u) return;
        ch->lfo_val = 0;
        ch->lfo_dir = 1;
        ch->lfo_state = (uint8_t)((ch->lfo_state & ~FMDRV_LFO_STATE_MASK) | 2u);
    }

    if ((ch->lfo_state & FMDRV_LFO_STATE_MASK) == 2u) {
        uint8_t wave = (p[14] <= 4u) ? p[14] : 0u;
        int16_t lv = fmdrv_lfo_step_wave(pl, ch, wave);
        ch->lfo_counter++;

        // Pitch Vibrato (0x0EE8..0x0F5C)
        int8_t pms_depth = (int8_t)p[15];
        if (pms_depth != 0) {
            int32_t mod = ((int32_t)lv * (int32_t)pms_depth) / 127;
            fmdrv_apply_pitch_mod(pl, c, mod, ch->lfo_pms_scale);
        }

        // Amplitude Tremolo (0x0F5D..0x0FC7)
        int8_t ams_depth = (int8_t)p[17];
        if (ams_depth != 0) {
            int32_t a_val = (lv < 0) ? -lv : lv;
            int32_t depth = (ams_depth < 0) ? -ams_depth : ams_depth;
            uint32_t base_atten = ((uint32_t)a_val * (uint32_t)depth) / 0x7FFFu;
            ch->lfo_tl_mod[0] = (uint8_t)((base_atten * (uint32_t)(p[18] & 0x0Fu)) / 15u);
            ch->lfo_tl_mod[1] = (uint8_t)((base_atten * (uint32_t)(p[19] & 0x0Fu)) / 15u);
            fmdrv_apply_volume(pl, c);
        }
        pl->lfo_mod_ticks++;
    }
}

static void fmdrv_play_note(FmdrvPlayer *pl, int c, uint8_t raw_note) {
    FmdrvChannel *ch = &pl->ch[c];
    if (ch->last_gate == 0 || raw_note == 0) {
        if (ch->key_on) fmdrv_key_off(pl, c);
        ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_PORTA);
        return;
    }

    int note = (int)raw_note + (int)ch->transpose;
    if (note < 0) note = 0;
    if (note > 95) note = 95;
    int oct = note / 12;
    int semi = note % 12;
    if (oct > 7) oct = 7;

    uint16_t fnum_block = (uint16_t)(s_fnum_tab[semi] | ((uint16_t)oct << 10));
    ch->lfo_tl_mod[0] = 0;
    ch->lfo_tl_mod[1] = 0;

    if (!ch->tie_mode) {
        if (ch->key_on) fmdrv_key_off(pl, c);
        fmdrv_key_on(pl, c, fnum_block);
        if (ch->lfo_state & FMDRV_LFO_ACTIVE) {
            ch->lfo_state = (uint8_t)((ch->lfo_state & ~FMDRV_LFO_STATE_MASK) | 3u);
        }
    } else {
        // Tie/slur: update pitch without retriggering envelope if already on
        if (!ch->key_on) {
            fmdrv_key_on(pl, c, fnum_block);
        } else {
            ch->last_fnum_block = fnum_block;
            fmdrv_write_pitch_keep_key(pl, c, fnum_block);
        }
    }
}

static void fmdrv_step_channel(FmdrvPlayer *pl, int c) {
    FmdrvChannel *ch = &pl->ch[c];
    if (!ch->active || !pl->track_data) return;

    if (ch->dur_cnt > 1) {
        ch->dur_cnt--;
        if (ch->gate_cnt > 0) {
            ch->gate_cnt--;
            if (ch->gate_cnt == 0 && !ch->tie_mode) {
                fmdrv_key_off(pl, c);
            }
        }
        return;
    }

    // Clear any completed portamento from the previous note before fetching next opcodes
    ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_PORTA);

    // Fetch bytecode until a note/rest consumes a duration or channel stops
    for (int guard = 0; guard < 128; guard++) {
        if (ch->cur_ptr >= pl->track_size) {
            ch->active = 0;
            fmdrv_key_off(pl, c);
            return;
        }
        uint16_t op_pos = ch->cur_ptr;
        uint8_t op = pl->track_data[ch->cur_ptr++];

        if (op <= 0x5F) {
            if ((uint32_t)ch->cur_ptr + 2u > pl->track_size) { ch->active = 0; return; }
            ch->last_dur = pl->track_data[ch->cur_ptr++];
            ch->last_gate = pl->track_data[ch->cur_ptr++];
            if (ch->last_dur == 0) ch->last_dur = 1;
            ch->dur_cnt = ch->last_dur;
            ch->gate_cnt = ch->last_gate;
            ch->tie_mode = (ch->last_gate > ch->last_dur) ? 1 : 0;
            if (ch->tie_mode) ch->flags |= FMDRV_CH_FLAG_TIE;
            else ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_TIE);
            ch->last_note = op;
            fmdrv_play_note(pl, c, op);
            return;
        } else if (op <= 0xBF) {
            uint8_t note = (uint8_t)(op - 0x60u);
            ch->dur_cnt = (ch->last_dur > 0) ? ch->last_dur : 1;
            ch->gate_cnt = ch->last_gate;
            ch->tie_mode = (ch->last_gate > ch->last_dur) ? 1 : 0;
            if (ch->tie_mode) ch->flags |= FMDRV_CH_FLAG_TIE;
            else ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_TIE);
            ch->last_note = note;
            fmdrv_play_note(pl, c, note);
            return;
        } else if (op <= 0xCF) {
            // 0x0C6E: 0-byte NOP
            continue;
        } else if (op <= 0xDF) {
            // 0x0A0A: Repeat loop start (0xD0) / end (0xD1..0xDF)
            uint8_t cnt = op & 0x0Fu;
            if (cnt == 0) {
                if (ch->repeat_start == 0) ch->repeat_start = ch->cur_ptr;
            } else if (ch->repeat_start != 0) {
                if (ch->repeat_cnt == 0) {
                    ch->repeat_cnt = (uint8_t)(cnt + 1u);
                    ch->repeat_ret = ch->cur_ptr;
                }
                ch->repeat_cnt--;
                if (ch->repeat_cnt > 0) {
                    ch->cur_ptr = ch->repeat_start;
                } else {
                    ch->repeat_start = 0;
                }
            }
        } else if (op <= 0xED) {
            // 0x0C6D: 1-byte skip
            if (ch->cur_ptr < pl->track_size) ch->cur_ptr++;
        } else if (op == 0xEE) {
            // 0x0BE8: OPL2 reg 0xBD bit 7 (AM depth 4.8dB vs 1.0dB)
            if (ch->cur_ptr < pl->track_size) {
                uint8_t v = pl->track_data[ch->cur_ptr++];
                pl->reg_bd = (uint8_t)((pl->reg_bd & 0x7Fu) | ((v & 1u) << 7));
                opl2_write(&pl->opl, 0xBD, pl->reg_bd);
                pl->bd_writes++;
            }
        } else if (op == 0xEF) {
            // 0x0C00: OPL2 reg 0xBD bit 6 (VIB depth 14 cent vs 7 cent)
            if (ch->cur_ptr < pl->track_size) {
                uint8_t v = pl->track_data[ch->cur_ptr++];
                pl->reg_bd = (uint8_t)((pl->reg_bd & 0xBFu) | ((v & 1u) << 6));
                opl2_write(&pl->opl, 0xBD, pl->reg_bd);
                pl->bd_writes++;
            }
        } else if (op == 0xF0) {
            // 0x0A3B: Channel volume attenuation (0=loudest .. 127=silent)
            if (ch->cur_ptr < pl->track_size) {
                ch->volume = pl->track_data[ch->cur_ptr++] & 0x7Fu;
                fmdrv_apply_volume(pl, c);
            }
        } else if (op == 0xF1) {
            // 0x0AC3: Timer-based tempo
            if (ch->cur_ptr < pl->track_size) {
                uint8_t v = pl->track_data[ch->cur_ptr++];
                uint32_t d = (uint32_t)((uint8_t)(~v) + 1u) * 18u;
                if (d > 0) fmdrv_update_tempo(pl, (uint8_t)(0x1312Du / d));
            }
        } else if (op == 0xF2) {
            // 0x0AB0: Direct tempo
            if (ch->cur_ptr < pl->track_size) {
                fmdrv_update_tempo(pl, pl->track_data[ch->cur_ptr++]);
            }
        } else if (op == 0xF3) {
            // 0x0C6D: 1-byte skip
            if (ch->cur_ptr < pl->track_size) ch->cur_ptr++;
        } else if (op == 0xF4) {
            // 0x0ADD: Relative 22-byte OPL2 + LFO patch pointer
            if ((uint32_t)ch->cur_ptr + 2u <= pl->track_size) {
                int16_t rel = read_i16_le(pl->track_data + ch->cur_ptr);
                ch->cur_ptr += 2;
                int32_t target = (int32_t)op_pos + (int32_t)rel;
                if (target >= 14 && (uint32_t)target + 22u <= pl->track_size) {
                    fmdrv_apply_patch(pl, c, (uint16_t)target);
                }
            }
        } else if (op == 0xF5) {
            // 0x0C6C: 2-byte skip
            if ((uint32_t)ch->cur_ptr + 2u <= pl->track_size) ch->cur_ptr += 2;
        } else if (op == 0xF6 || op == 0xF7) {
            // 0x0B4A (0xF6 tempo-scaled) / 0x0B3F (0xF7 tick-based) Portamento
            if ((uint32_t)ch->cur_ptr + 2u <= pl->track_size) {
                int8_t semi = (int8_t)pl->track_data[ch->cur_ptr++];
                uint8_t len = pl->track_data[ch->cur_ptr++];
                uint32_t ticks = 1u;
                if (op == 0xF7) {
                    ticks = (uint32_t)len + 1u;
                } else {
                    uint32_t n = (len == 0u) ? 256u : (uint32_t)len;
                    uint32_t denom = (uint32_t)(pl->tempo ? pl->tempo : 1u) * 16u;
                    ticks = (n * 0x04E2u) / denom;
                    if (ticks == 0u) ticks = 1u;
                }
                ch->lfo_speed = (uint16_t)(0x8000u / ticks);
                ch->lfo_state &= (uint8_t)(~FMDRV_LFO_PORTA_DOWN);
                int asemi = semi;
                if (asemi < 0) {
                    asemi = -asemi;
                    ch->lfo_state |= FMDRV_LFO_PORTA_DOWN;
                }
                if (asemi > 12) asemi = 0;
                ch->lfo_pms_scale = s_porta_scale_tab[asemi];
                ch->lfo_counter = 0;
                ch->lfo_val = 0;
                ch->lfo_dir = 1;
                ch->flags |= FMDRV_CH_FLAG_PORTA;
            }
        } else if (op == 0xF8) {
            // 0x0BB5: Software LFO ON
            ch->flags |= FMDRV_CH_FLAG_LFO_ON;
            if (ch->flags & FMDRV_CH_FLAG_PATCH_LFO) {
                ch->lfo_state |= (FMDRV_LFO_ACTIVE | 0x03u);
            }
        } else if (op == 0xF9) {
            // 0x0BCA: Software LFO OFF (restores unmodified pitch & TL)
            ch->flags &= (uint8_t)(~FMDRV_CH_FLAG_LFO_ON);
            ch->lfo_state &= (uint8_t)(~FMDRV_LFO_ACTIVE);
            ch->lfo_tl_mod[0] = 0;
            ch->lfo_tl_mod[1] = 0;
            if (ch->key_on) {
                fmdrv_write_pitch_keep_key(pl, c, ch->last_fnum_block);
                fmdrv_apply_volume(pl, c);
            }
        } else if (op == 0xFD) {
            // 0x0C1A: Repeat break on last iteration
            if (ch->repeat_cnt == 1) {
                ch->repeat_cnt = 0;
                ch->repeat_start = 0;
                if (ch->repeat_ret != 0) ch->cur_ptr = ch->repeat_ret;
            }
        } else if (op == 0xFE) {
            // 0x0C2D: Set song loop point
            ch->loop_ptr = ch->cur_ptr;
        } else if (op == 0xFF) {
            // 0x0C31: Track end / loop back
            fmdrv_key_off(pl, c);
            if (pl->loop_enabled && ch->loop_ptr != 0) {
                ch->cur_ptr = ch->loop_ptr;
                ch->dur_cnt = 1;
                ch->gate_cnt = 0;
                ch->repeat_start = 0;
                ch->repeat_cnt = 0;
            } else {
                ch->active = 0;
                return;
            }
        }
    }
}

static void fmdrv_step_fade(FmdrvPlayer *pl) {
    // Fmdrv.com 0x105E..0x10FD: master fade-out stepper
    if (!pl->fade_active) return;
    pl->fade_sub++;
    uint8_t step_ticks = (pl->fade_speed > 0u) ? pl->fade_speed : 4u;
    if (pl->fade_sub < step_ticks) return;
    pl->fade_sub = 0;
    if (pl->fade_atten < 127u) {
        pl->fade_atten++;
        for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
            if (pl->ch[c].active) fmdrv_apply_volume(pl, c);
        }
    }
    if (pl->fade_atten >= 127u) {
        pl->fade_active = 0;
        pl->playing = false;
        for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
            pl->ch[c].active = 0;
            fmdrv_key_off(pl, c);
        }
    }
}

static void fmdrv_tick(FmdrvPlayer *pl) {
    if (!pl->playing) return;
    int any_active = 0;
    for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
        if (pl->ch[c].active) {
            fmdrv_step_channel(pl, c);
            fmdrv_update_channel_modulation(pl, c);
            if (pl->ch[c].active) any_active = 1;
        }
    }
    fmdrv_step_fade(pl);
    pl->total_ticks++;
    if (!any_active && pl->playing) {
        if (pl->loop_enabled) {
            for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
                if (pl->ch[c].start_ptr != 0) {
                    pl->ch[c].cur_ptr = (pl->ch[c].loop_ptr != 0)
                                            ? pl->ch[c].loop_ptr
                                            : pl->ch[c].start_ptr;
                    pl->ch[c].active = 1;
                    pl->ch[c].dur_cnt = 1;
                }
            }
        } else {
            pl->playing = false;
        }
    }
}

void fmdrv_render_samples(FmdrvPlayer *pl, int16_t *out_mono, size_t frames) {
    if (!pl || !out_mono || frames == 0) return;

    if (!pl->playing || pl->muted) {
        memset(out_mono, 0, frames * sizeof(int16_t));
    } else {
        size_t pos = 0;
        while (pos < frames) {
            if (pl->tick_accum == 0) {
                fmdrv_tick(pl);
                pl->tick_accum = pl->samples_per_tick;
            }
            size_t chunk = frames - pos;
            if (chunk > pl->tick_accum) chunk = pl->tick_accum;
            opl2_render_i16(&pl->opl, out_mono + pos, chunk);
            pl->tick_accum -= (uint32_t)chunk;
            pos += chunk;
        }
    }

    // V38B: Mix active one-shot OPL2 sound effect over BGM
    if (pl->se_pos < pl->se_len) {
        for (size_t i = 0; i < frames && pl->se_pos < pl->se_len; i++) {
            int32_t mixed = (int32_t)out_mono[i] + (int32_t)pl->se_pcm[pl->se_pos++];
            if (mixed > 32767) mixed = 32767;
            if (mixed < -32768) mixed = -32768;
            out_mono[i] = (int16_t)mixed;
        }
    }
}

// ---------------------------------------------------------------------------
// SDL2 Audio Callback & Lifecycle
// ---------------------------------------------------------------------------

static void sdl_audio_callback(void *userdata, Uint8 *stream, int len) {
    FmdrvPlayer *pl = (FmdrvPlayer *)userdata;
    size_t frames = (size_t)len / sizeof(int16_t);
    fmdrv_render_samples(pl, (int16_t *)stream, frames);
}

void fmdrv_player_init(FmdrvPlayer *pl, uint32_t sample_rate, bool open_sdl_audio) {
    if (!pl) return;
    memset(pl, 0, sizeof(*pl));
    pl->sample_rate = (sample_rate > 0) ? sample_rate : FMDRV_SAMPLE_RATE;
    pl->current_track = -1;
    pl->lfo_rng = 0x1235u;
    opl2_init(&pl->opl, pl->sample_rate);
    fmdrv_update_tempo(pl, 120);

    if (open_sdl_audio) {
        if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
            SDL_InitSubSystem(SDL_INIT_AUDIO);
        }
        SDL_AudioSpec want;
        SDL_zero(want);
        want.freq = (int)pl->sample_rate;
        want.format = AUDIO_S16SYS;
        want.channels = 1;
        want.samples = 1024;
        want.callback = sdl_audio_callback;
        want.userdata = pl;

        SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
        if (dev != 0) {
            pl->audio_dev_id = dev;
            pl->audio_open = true;
            SDL_PauseAudioDevice(dev, 0);
        }
    }
}

void fmdrv_player_shutdown(FmdrvPlayer *pl) {
    if (!pl) return;
    if (pl->audio_open && pl->audio_dev_id != 0) {
        SDL_CloseAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
        pl->audio_open = false;
        pl->audio_dev_id = 0;
    }
    pl->playing = false;
}

bool fmdrv_play_track(FmdrvPlayer *pl, const FmdrvBank *bank, int track_idx, bool loop) {
    if (!pl || !bank || track_idx < 0 || track_idx >= bank->num_tracks) return false;
    const FmdrvTrackInfo *ti = &bank->tracks[track_idx];
    if (!ti->data || ti->data_size < 14) return false;

    if (pl->audio_open) SDL_LockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);

    opl2_reset(&pl->opl);
    opl2_write(&pl->opl, 0x01, 0x20); // Enable waveform select
    opl2_write(&pl->opl, 0x08, 0x40);
    pl->reg_bd = 0x00;
    opl2_write(&pl->opl, 0xBD, pl->reg_bd);

    memset(pl->ch, 0, sizeof(pl->ch));
    pl->track_data = ti->data;
    pl->track_size = ti->data_size;
    pl->current_track = track_idx;
    pl->loop_enabled = loop;
    pl->tick_accum = 0;
    pl->total_ticks = 0;
    pl->fade_active = 0;
    pl->fade_speed = 4;
    pl->fade_sub = 0;
    pl->fade_atten = 0;
    pl->lfo_mod_ticks = 0;
    pl->porta_ticks = 0;
    pl->bd_writes = 0;
    if (pl->lfo_rng == 0u) pl->lfo_rng = 0x1235u;
    fmdrv_update_tempo(pl, 120);

    int active_cnt = 0;
    for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
        uint16_t p = ti->ch_ptrs[c];
        if (p >= 14 && p < ti->data_size) {
            pl->ch[c].start_ptr = p;
            pl->ch[c].cur_ptr = p;
            pl->ch[c].active = 1;
            pl->ch[c].volume = 0x0E; // Fmdrv.com default attenuation (14 -> TL+7)
            pl->ch[c].last_dur = 0x30;
            pl->ch[c].last_gate = 0x2D;
            pl->ch[c].dur_cnt = 1;
            pl->ch[c].lfo_dir = 1;
            active_cnt++;
        }
    }
    pl->playing = (active_cnt > 0);

    if (pl->audio_open) SDL_UnlockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    return pl->playing;
}

void fmdrv_stop(FmdrvPlayer *pl) {
    if (!pl) return;
    if (pl->audio_open) SDL_LockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    pl->playing = false;
    pl->fade_active = 0;
    for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
        pl->ch[c].active = 0;
        fmdrv_key_off(pl, c);
    }
    if (pl->audio_open) SDL_UnlockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
}

void fmdrv_start_fade(FmdrvPlayer *pl, uint8_t speed) {
    if (!pl || !pl->playing) return;
    if (pl->audio_open) SDL_LockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    pl->fade_active = 1;
    pl->fade_speed = (speed > 0u) ? speed : 4u;
    pl->fade_sub = 0;
    if (pl->audio_open) SDL_UnlockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
}

void fmdrv_set_muted(FmdrvPlayer *pl, bool muted) {
    if (!pl) return;
    if (pl->audio_open) SDL_LockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    pl->muted = muted;
    if (pl->audio_open) SDL_UnlockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
}

bool fmdrv_render_wav(const FmdrvBank *bank, int track_idx, const char *wav_path,
                      int seconds, int *out_peak, double *out_rms) {
    if (!bank || !wav_path || seconds <= 0) return false;
    FmdrvPlayer pl;
    fmdrv_player_init(&pl, FMDRV_SAMPLE_RATE, false);
    if (!fmdrv_play_track(&pl, bank, track_idx, true)) return false;

    uint32_t total_frames = (uint32_t)seconds * FMDRV_SAMPLE_RATE;
    int16_t *pcm = (int16_t *)malloc((size_t)total_frames * sizeof(int16_t));
    if (!pcm) return false;

    fmdrv_render_samples(&pl, pcm, total_frames);

    int peak = 0;
    double sum_sq = 0.0;
    for (uint32_t i = 0; i < total_frames; i++) {
        int v = pcm[i];
        int av = (v < 0) ? -v : v;
        if (av > peak) peak = av;
        sum_sq += (double)v * (double)v;
    }
    if (out_peak) *out_peak = peak;
    if (out_rms) {
        double ms = sum_sq / (double)total_frames;
        double g = (ms > 0.0) ? ms : 0.0;
        if (g > 0.0) {
            for (int it = 0; it < 32; it++) g = 0.5 * (g + ms / g);
        }
        *out_rms = g;
    }

    FILE *f = fopen(wav_path, "wb");
    if (!f) {
        free(pcm);
        return false;
    }
    uint32_t data_bytes = total_frames * 2u;
    uint32_t riff_sz = 36u + data_bytes;
    uint8_t hdr[44] = {
        'R','I','F','F',
        (uint8_t)(riff_sz), (uint8_t)(riff_sz >> 8),
        (uint8_t)(riff_sz >> 16), (uint8_t)(riff_sz >> 24),
        'W','A','V','E',
        'f','m','t',' ',
        16, 0, 0, 0,
        1, 0,       // PCM
        1, 0,       // Mono
        (uint8_t)(FMDRV_SAMPLE_RATE), (uint8_t)(FMDRV_SAMPLE_RATE >> 8),
        (uint8_t)(FMDRV_SAMPLE_RATE >> 16), (uint8_t)(FMDRV_SAMPLE_RATE >> 24),
        (uint8_t)(FMDRV_SAMPLE_RATE * 2), (uint8_t)((FMDRV_SAMPLE_RATE * 2) >> 8),
        (uint8_t)((FMDRV_SAMPLE_RATE * 2) >> 16), (uint8_t)((FMDRV_SAMPLE_RATE * 2) >> 24),
        2, 0, 16, 0,
        'd','a','t','a',
        (uint8_t)(data_bytes), (uint8_t)(data_bytes >> 8),
        (uint8_t)(data_bytes >> 16), (uint8_t)(data_bytes >> 24)
    };
    fwrite(hdr, 1, sizeof(hdr), f);
    fwrite(pcm, sizeof(int16_t), total_frames, f);
    fclose(f);
    free(pcm);
    fmdrv_player_shutdown(&pl);
    return true;
}

/* -------------------------------------------------------------------------
 * V22: Dynamic scene-to-BGM routing
 * ------------------------------------------------------------------------- */

int fmdrv_scene_track(FmdrvScene scene) {
    switch (scene) {
        case FMDRV_SCENE_OPENING:    return 23; /* Opmusic.gp[1] main theme */
        case FMDRV_SCENE_MAP_SPRING: return 0;  /* Music.gp[0] */
        case FMDRV_SCENE_MAP_SUMMER: return 1;  /* Music.gp[1] */
        case FMDRV_SCENE_MAP_AUTUMN: return 2;  /* Music.gp[2] */
        case FMDRV_SCENE_MAP_WINTER: return 3;  /* Music.gp[3] */
        case FMDRV_SCENE_COUNCIL:    return 4;  /* Music.gp[4] */
        case FMDRV_SCENE_EVENT:      return 6;  /* Music.gp[6] */
        case FMDRV_SCENE_BATTLE:     return 8;  /* Music.gp[8] */
        case FMDRV_SCENE_DUEL:       return 10; /* Music.gp[10] */
        case FMDRV_SCENE_ENDING:     return 24; /* Edmusic.gp[0] main ending */
        default:                     return 0;
    }
}

const char *fmdrv_scene_name(FmdrvScene scene) {
    switch (scene) {
        case FMDRV_SCENE_OPENING:    return "opening";
        case FMDRV_SCENE_MAP_SPRING: return "map_spring";
        case FMDRV_SCENE_MAP_SUMMER: return "map_summer";
        case FMDRV_SCENE_MAP_AUTUMN: return "map_autumn";
        case FMDRV_SCENE_MAP_WINTER: return "map_winter";
        case FMDRV_SCENE_COUNCIL:    return "council";
        case FMDRV_SCENE_EVENT:      return "event";
        case FMDRV_SCENE_BATTLE:     return "battle";
        case FMDRV_SCENE_DUEL:       return "duel";
        case FMDRV_SCENE_ENDING:     return "ending";
        default:                     return "unknown";
    }
}

FmdrvScene fmdrv_map_scene_for_month(int month) {
    if (month >= 3 && month <= 5)  return FMDRV_SCENE_MAP_SPRING;
    if (month >= 6 && month <= 8)  return FMDRV_SCENE_MAP_SUMMER;
    if (month >= 9 && month <= 11) return FMDRV_SCENE_MAP_AUTUMN;
    return FMDRV_SCENE_MAP_WINTER;
}

bool fmdrv_player_sync_scene(FmdrvPlayer *pl, const FmdrvBank *bank, FmdrvScene scene) {
    if (!pl || !bank || bank->num_tracks <= 0) return false;
    int target = fmdrv_scene_track(scene);
    if (target < 0 || target >= bank->num_tracks) target = 0;
    if (pl->playing && pl->current_track == target) return false;
    return fmdrv_play_track(pl, bank, target, true);
}

bool fmdrv_play_se(FmdrvPlayer *pl, Opl2SeId se, bool enabled) {
    if (!pl || !enabled) return false;
    int16_t tmp[FMDRV_SE_MAX_FRAMES];
    size_t n = opl2_render_se_pcm(se, pl->sample_rate, tmp, FMDRV_SE_MAX_FRAMES);
    if (n == 0) return false;

    if (pl->audio_open) SDL_LockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    memcpy(pl->se_pcm, tmp, n * sizeof(int16_t));
    pl->se_len = n;
    pl->se_pos = 0;
    if (pl->audio_open) SDL_UnlockAudioDevice((SDL_AudioDeviceID)pl->audio_dev_id);
    return true;
}
