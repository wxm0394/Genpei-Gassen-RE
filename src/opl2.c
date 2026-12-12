#include "opl2.h"

#include <string.h>

// ---------------------------------------------------------------------------
// YM3812 Hardware Lookup Tables
// ---------------------------------------------------------------------------

// OPL2 slot-to-channel and slot-to-operator mapping (registers 0x20..0x95, 0xE0..0xF5)
static const int8_t s_slot_map[32] = {
    0,  1,  2,  3,  4,  5, -1, -1,
    6,  7,  8,  9, 10, 11, -1, -1,
   12, 13, 14, 15, 16, 17, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1
};

static const uint8_t s_op_chan[18] = {
    0, 1, 2, 0, 1, 2,
    3, 4, 5, 3, 4, 5,
    6, 7, 8, 6, 7, 8
};

static const uint8_t s_op_idx[18] = {
    0, 0, 0, 1, 1, 1,
    0, 0, 0, 1, 1, 1,
    0, 0, 0, 1, 1, 1
};

// Frequency multiplier * 2 (so mult=0 -> x0.5 => 1)
static const uint8_t s_mult_tab[16] = {
    1, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 20, 24, 24, 30, 30
};

// Quarter-wave 256-entry LogSin table in 1/256 dB-like steps (0..2137)
// Computed from -256 * log2(sin((i + 0.5) * pi / 512))
static uint16_t s_logsin[256];
static uint16_t s_exp2[256];
static int      s_tables_init = 0;

static void init_tables(void) {
    if (s_tables_init) return;
    s_tables_init = 1;

    // Pure integer Taylor/CORDIC-free accurate approximation for LogSin & Exp2
    // Actually we can use a clean 64-bit integer polynomial or exact precomputed
    // 256-entry tables? Even better: compute once using standard integer math
    // or embed the exact 256-entry YM3812 ROM tables!
    // Here we compute exact 12-bit YM3812 log-sin & exp tables via integer iteration
    // or a small Taylor series without <math.h>.
    // Let's use high-precision fixed-point Taylor series for sin & 2^x at init time.
    for (int i = 0; i < 256; i++) {
        // x in [0, pi/2]: x = (i + 0.5) / 512.0 * pi
        double x = ((double)i + 0.5) * (3.14159265358979323846 / 512.0);
        // Taylor sin(x) up to x^9/9! (error < 1e-9 on [0, pi/2])
        double x2 = x * x;
        double s = x * (1.0 - x2 / 6.0 * (1.0 - x2 / 20.0 * (1.0 - x2 / 42.0 * (1.0 - x2 / 72.0))));
        // -256 * log2(s): compute log2 via repeated squaring
        double val = s;
        int int_part = 0;
        while (val < 1.0) { val *= 2.0; int_part--; }
        double frac = 0.0;
        double bit = 0.5;
        for (int b = 0; b < 16; b++) {
            val *= val;
            if (val >= 2.0) {
                val *= 0.5;
                frac += bit;
            }
            bit *= 0.5;
        }
        double log2_s = (double)int_part + frac;
        int ls = (int)(-256.0 * log2_s + 0.5);
        if (ls < 0) ls = 0;
        if (ls > 4095) ls = 4095;
        s_logsin[i] = (uint16_t)ls;
    }

    for (int i = 0; i < 256; i++) {
        // 2^(-(i/256)) * 2048 -> integer 1024..2048
        double t = (double)i / 256.0;
        // 2^(-t) = exp(-t * ln(2)) via Taylor series up to 8th order
        double u = -t * 0.69314718055994530942;
        double term = 1.0;
        double sum = 1.0;
        for (int k = 1; k <= 10; k++) {
            term *= u / (double)k;
            sum += term;
        }
        int e = (int)(sum * 2048.0 + 0.5);
        if (e < 0) e = 0;
        s_exp2[i] = (uint16_t)e;
    }
}

static inline int32_t opl2_lookup_wave(uint8_t ws, uint32_t phase10, int32_t atten_db256) {
    uint32_t p = phase10 & 0x3FF;
    uint32_t q = (p >> 8) & 3;
    uint32_t idx = p & 0xFF;
    if (q & 1) idx = 255 - idx;

    // Waveform select:
    // 0: full sine
    // 1: half sine (negative half zeroed)
    // 2: abs sine (both halves positive)
    // 3: quarter sine (odd quarters zeroed)
    int neg = 0;
    switch (ws & 3) {
        case 0:
            neg = (q >= 2);
            break;
        case 1:
            if (q >= 2) return 0;
            break;
        case 2:
            neg = 0;
            break;
        case 3:
            if (q == 1 || q == 3) return 0;
            break;
    }

    int32_t total = (int32_t)s_logsin[idx] + atten_db256;
    if (total >= 4095) return 0;
    int32_t shift = total >> 8;
    if (shift >= 12) return 0;
    int32_t mag = (int32_t)(s_exp2[total & 0xFF] >> shift);
    return neg ? -mag : mag;
}

static void opl2_op_key_on(Opl2Op *op) {
    if (op->env_state == 0 || op->env_state == 4) {
        op->phase = 0;
        op->env_state = 1; // Attack
        op->env_cnt = 0;
    }
}

static void opl2_op_key_off(Opl2Op *op) {
    if (op->env_state != 0 && op->env_state != 4) {
        op->env_state = 4; // Release
    }
}

static void opl2_step_env(Opl2Op *op, uint8_t block, uint32_t fnum) {
    if (op->env_state == 0) {
        op->env_level = 511;
        return;
    }

    uint8_t rate_base = 0;
    switch (op->env_state) {
        case 1: rate_base = op->ar; break;
        case 2: rate_base = op->dr; break;
        case 3:
            if (op->egt) return; // Sustained
            rate_base = op->rr;
            break;
        case 4: rate_base = op->rr; break;
    }

    if (rate_base == 0) return;

    uint8_t ksr_val = (block << 1) | ((fnum >> 9) & 1);
    if (!op->ksr) ksr_val >>= 2;
    uint32_t eff_rate = (uint32_t)rate_base * 4 + ksr_val;
    if (eff_rate > 63) eff_rate = 63;

    // Rate increment tuned for 49716 Hz step
    uint32_t step = (4u + (eff_rate & 3u)) << (eff_rate >> 2);
    op->env_cnt += step;

    if (op->env_state == 1) {
        // Attack: fast exponential rise to 0
        if (rate_base == 15) {
            op->env_level = 0;
            op->env_state = 2;
            return;
        }
        uint32_t ticks = op->env_cnt >> 15;
        if (ticks > 0) {
            op->env_cnt &= 0x7FFF;
            for (uint32_t t = 0; t < ticks && op->env_level > 0; t++) {
                op->env_level -= (op->env_level >> 3) + 1;
            }
            if (op->env_level <= 0) {
                op->env_level = 0;
                op->env_state = 2; // Decay
            }
        }
    } else {
        // Decay / Sustain / Release: linear dB decay
        uint32_t ticks = op->env_cnt >> 16;
        if (ticks > 0) {
            op->env_cnt &= 0xFFFF;
            op->env_level += (int32_t)ticks;
            if (op->env_state == 2) {
                int32_t sl_lvl = (op->sl == 15) ? 511 : ((int32_t)op->sl * 16);
                if (op->env_level >= sl_lvl) {
                    op->env_level = sl_lvl;
                    op->env_state = 3; // Sustain
                }
            } else {
                if (op->env_level >= 511) {
                    op->env_level = 511;
                    op->env_state = 0; // Off
                }
            }
        }
    }
}

void opl2_init(Opl2Chip *chip, uint32_t sample_rate) {
    init_tables();
    memset(chip, 0, sizeof(*chip));
    chip->sample_rate = (sample_rate > 0) ? sample_rate : 44100;
    chip->phase_scale = (uint32_t)((49716ULL << 16) / chip->sample_rate);
    opl2_reset(chip);
}

void opl2_reset(Opl2Chip *chip) {
    uint32_t sr = chip->sample_rate;
    uint32_t ps = chip->phase_scale;
    memset(chip, 0, sizeof(*chip));
    chip->sample_rate = sr;
    chip->phase_scale = ps;
    for (int c = 0; c < 9; c++) {
        chip->ch[c].ops[0].env_level = 511;
        chip->ch[c].ops[1].env_level = 511;
    }
}

void opl2_write(Opl2Chip *chip, uint8_t reg, uint8_t val) {
    chip->regs[reg] = val;

    if (reg == 0x01) {
        chip->ws_enable = (val >> 5) & 1;
        return;
    }
    if (reg == 0xBD) {
        chip->am_depth = (val >> 7) & 1;
        chip->vib_depth = (val >> 6) & 1;
        return;
    }

    if ((reg >= 0x20 && reg <= 0x95) || (reg >= 0xE0 && reg <= 0xF5)) {
        uint8_t base = reg & 0xE0;
        uint8_t off = reg & 0x1F;
        int8_t slot = s_slot_map[off];
        if (slot < 0) return;

        Opl2Op *op = &chip->ch[s_op_chan[slot]].ops[s_op_idx[slot]];
        switch (base) {
            case 0x20:
                op->am = (val >> 7) & 1;
                op->vib = (val >> 6) & 1;
                op->egt = (val >> 5) & 1;
                op->ksr = (val >> 4) & 1;
                op->mult = val & 0x0F;
                break;
            case 0x40:
                op->ksl = (val >> 6) & 3;
                op->tl = val & 0x3F;
                break;
            case 0x60:
                op->ar = (val >> 4) & 0x0F;
                op->dr = val & 0x0F;
                break;
            case 0x80:
                op->sl = (val >> 4) & 0x0F;
                op->rr = val & 0x0F;
                break;
            case 0xE0:
                op->ws = chip->ws_enable ? (val & 3) : 0;
                break;
        }
        return;
    }

    if (reg >= 0xA0 && reg <= 0xA8) {
        int c = reg - 0xA0;
        chip->ch[c].fnum = (uint16_t)((chip->ch[c].fnum & 0x300u) | val);
        return;
    }
    if (reg >= 0xB0 && reg <= 0xB8) {
        int c = reg - 0xB0;
        uint8_t new_key = (val >> 5) & 1;
        chip->ch[c].block = (val >> 2) & 7;
        chip->ch[c].fnum = (uint16_t)((chip->ch[c].fnum & 0x0FFu) | ((val & 3u) << 8));
        if (new_key && !chip->ch[c].key_on) {
            opl2_op_key_on(&chip->ch[c].ops[0]);
            opl2_op_key_on(&chip->ch[c].ops[1]);
        } else if (!new_key && chip->ch[c].key_on) {
            opl2_op_key_off(&chip->ch[c].ops[0]);
            opl2_op_key_off(&chip->ch[c].ops[1]);
        }
        chip->ch[c].key_on = new_key;
        return;
    }
    if (reg >= 0xC0 && reg <= 0xC8) {
        int c = reg - 0xC0;
        chip->ch[c].fb = (val >> 1) & 7;
        chip->ch[c].cnt = val & 1;
        return;
    }
}

void opl2_render_i16(Opl2Chip *chip, int16_t *out_mono, size_t frames) {
    if (!chip || !out_mono) return;

    for (size_t f = 0; f < frames; f++) {
        int32_t mix = 0;
        chip->lfo_cnt++;

        for (int c = 0; c < 9; c++) {
            Opl2Chan *ch = &chip->ch[c];
            Opl2Op *m = &ch->ops[0];
            Opl2Op *car = &ch->ops[1];

            if (car->env_state == 0 && m->env_state == 0) continue;

            opl2_step_env(m, ch->block, ch->fnum);
            opl2_step_env(car, ch->block, ch->fnum);

            // Base phase increment at 49716 Hz, scaled to chip->sample_rate
            uint32_t base_inc = ((uint32_t)ch->fnum << ch->block) >> 1;
            uint32_t m_inc = (uint32_t)(((uint64_t)(base_inc * s_mult_tab[m->mult]) * chip->phase_scale) >> 17);
            uint32_t c_inc = (uint32_t)(((uint64_t)(base_inc * s_mult_tab[car->mult]) * chip->phase_scale) >> 17);

            m->phase += m_inc;
            car->phase += c_inc;

            // Modulator with feedback
            int32_t fb_mod = 0;
            if (ch->fb > 0) {
                fb_mod = (m->fb_prev[0] + m->fb_prev[1]) >> (9 - ch->fb);
            }
            int32_t m_atten = (m->env_level << 3) + ((int32_t)m->tl << 5);
            int32_t m_out = opl2_lookup_wave(m->ws, (m->phase >> 10) + (uint32_t)fb_mod, m_atten);
            m->fb_prev[1] = m->fb_prev[0];
            m->fb_prev[0] = (int16_t)m_out;

            // Carrier
            int32_t c_atten = (car->env_level << 3) + ((int32_t)car->tl << 5);
            int32_t c_phase = (int32_t)(car->phase >> 10);
            if (ch->cnt == 0) {
                // FM synthesis: modulator modulates carrier phase
                c_phase += (m_out >> 1);
            }
            int32_t c_out = opl2_lookup_wave(car->ws, (uint32_t)c_phase, c_atten);

            if (ch->cnt == 1) {
                // Additive synthesis: modulator + carrier
                mix += (m_out + c_out);
            } else {
                mix += c_out;
            }
        }

        // Scale and soft-clamp to int16
        int32_t s = mix * 2;
        if (s > 32767) s = 32767;
        if (s < -32768) s = -32768;
        out_mono[f] = (int16_t)s;
    }
}

// ---------------------------------------------------------------------------
// V37B: YM3812 OPL2 Sound Effect Synthesizer (CLICK / HORN / SWORD / ARROW / FANFARE)
// ---------------------------------------------------------------------------

const char *opl2_se_name(Opl2SeId se) {
    switch (se) {
        case OPL2_SE_CLICK:   return "CLICK";
        case OPL2_SE_HORN:    return "HORN";
        case OPL2_SE_SWORD:   return "SWORD";
        case OPL2_SE_ARROW:   return "ARROW";
        case OPL2_SE_FANFARE: return "FANFARE";
        default:              return "UNKNOWN";
    }
}

static void opl2_se_trigger_ch0(Opl2Chip *chip, uint8_t m20, uint8_t c23,
                                uint8_t m40, uint8_t c43,
                                uint8_t m60, uint8_t c63,
                                uint8_t m80, uint8_t c83,
                                uint8_t c0, uint16_t fnum, uint8_t block) {
    opl2_write(chip, 0x20, m20);
    opl2_write(chip, 0x23, c23);
    opl2_write(chip, 0x40, m40);
    opl2_write(chip, 0x43, c43);
    opl2_write(chip, 0x60, m60);
    opl2_write(chip, 0x63, c63);
    opl2_write(chip, 0x80, m80);
    opl2_write(chip, 0x83, c83);
    opl2_write(chip, 0xC0, c0);
    opl2_write(chip, 0xA0, (uint8_t)(fnum & 0xFFu));
    opl2_write(chip, 0xB0, (uint8_t)(0x20u | ((block & 7u) << 2) | ((fnum >> 8) & 3u)));
}

size_t opl2_render_se_pcm(Opl2SeId se, uint32_t sample_rate,
                          int16_t *out_mono, size_t max_frames) {
    if (!out_mono || max_frames == 0) return 0;
    uint32_t sr = (sample_rate > 0) ? sample_rate : 44100u;

    // Target duration in ms per SE
    uint32_t dur_ms = 100;
    switch (se) {
        case OPL2_SE_CLICK:   dur_ms = 100; break;
        case OPL2_SE_HORN:    dur_ms = 200; break;
        case OPL2_SE_SWORD:   dur_ms = 150; break;
        case OPL2_SE_ARROW:   dur_ms = 125; break;
        case OPL2_SE_FANFARE: dur_ms = 300; break;
        default:              return 0;
    }

    size_t total = (size_t)(((uint64_t)sr * dur_ms) / 1000u);
    if (total > max_frames) total = max_frames;
    if (total == 0) return 0;

    Opl2Chip chip;
    opl2_init(&chip, sr);
    opl2_write(&chip, 0x01, 0x20); // enable waveform select

    switch (se) {
        case OPL2_SE_CLICK: {
            // Crisp high-pitched PC-98 UI blip
            opl2_se_trigger_ch0(&chip, 0x02, 0x01, 0x10, 0x04,
                                0xF8, 0xFA, 0x48, 0x58, 0x04, 0x244, 5);
            size_t half = total / 2;
            opl2_render_i16(&chip, out_mono, half);
            opl2_write(&chip, 0xB0, 0x16); // key off
            opl2_render_i16(&chip, out_mono + half, total - half);
            break;
        }
        case OPL2_SE_HORN: {
            // Deep brassy battle conch horn (法螺貝) with slow swell & pitch bend
            opl2_se_trigger_ch0(&chip, 0x21, 0x21, 0x0C, 0x02,
                                0xB4, 0xA4, 0x24, 0x25, 0x0A, 0x16B, 3);
            size_t p1 = total / 3;
            size_t p2 = (total * 2) / 3;
            opl2_render_i16(&chip, out_mono, p1);
            opl2_write(&chip, 0xA0, 0x88); // pitch rise
            opl2_render_i16(&chip, out_mono + p1, p2 - p1);
            opl2_write(&chip, 0xB0, 0x0D); // key off
            opl2_render_i16(&chip, out_mono + p2, total - p2);
            break;
        }
        case OPL2_SE_SWORD: {
            // Harsh inharmonic FM metallic clang (high feedback + mult ratio 7:3)
            opl2_se_trigger_ch0(&chip, 0x07, 0x03, 0x04, 0x02,
                                0xF7, 0xF6, 0x26, 0x36, 0x0E, 0x2B0, 5);
            size_t p1 = total / 2;
            opl2_render_i16(&chip, out_mono, p1);
            opl2_write(&chip, 0xB0, 0x16);
            opl2_render_i16(&chip, out_mono + p1, total - p1);
            break;
        }
        case OPL2_SE_ARROW: {
            // Bowstring twang with downward pitch sweep
            opl2_se_trigger_ch0(&chip, 0x03, 0x01, 0x12, 0x04,
                                0xF9, 0xF8, 0x37, 0x47, 0x06, 0x2E0, 4);
            size_t step = total / 4;
            if (step == 0) step = 1;
            size_t pos = 0;
            uint16_t f = 0x2E0;
            for (int k = 0; k < 4 && pos < total; k++) {
                size_t chunk = (k == 3) ? (total - pos) : step;
                opl2_write(&chip, 0xA0, (uint8_t)(f & 0xFFu));
                opl2_render_i16(&chip, out_mono + pos, chunk);
                pos += chunk;
                f = (f > 0x60) ? (uint16_t)(f - 0x55) : 0x120;
            }
            break;
        }
        case OPL2_SE_FANFARE: {
            // 3-note ascending C5 -> E5 -> G5 brass victory fanfare
            static const uint16_t k_notes[3] = { 0x16B, 0x1CA, 0x204 };
            size_t seg = total / 3;
            size_t pos = 0;
            for (int n = 0; n < 3 && pos < total; n++) {
                size_t chunk = (n == 2) ? (total - pos) : seg;
                opl2_write(&chip, 0xB0, 0x00); // key off previous
                opl2_se_trigger_ch0(&chip, 0x21, 0x21, 0x0E, 0x02,
                                    0xE5, 0xE4, 0x25, 0x26, 0x08, k_notes[n], 5);
                opl2_render_i16(&chip, out_mono + pos, chunk);
                pos += chunk;
            }
            break;
        }
        default:
            return 0;
    }
    return total;
}
