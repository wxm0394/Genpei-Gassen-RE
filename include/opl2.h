#ifndef YPHZ_OPL2_H
#define YPHZ_OPL2_H

#include <stdint.h>
#include <stddef.h>

// ---------------------------------------------------------------------------
// Hardware-accurate YM3812 (OPL2) 9-channel 2-operator FM synthesizer.
// Uses pure integer LogSin / Exp lookup tables (no libm dependency).
// ---------------------------------------------------------------------------

typedef struct {
    // Register fields
    uint8_t am;       // 0..1
    uint8_t vib;      // 0..1
    uint8_t egt;      // 0..1 (sustain type: 1=sustained, 0=percussive)
    uint8_t ksr;      // 0..1
    uint8_t mult;     // 0..15 (x0.5..x15 table)
    uint8_t ksl;      // 0..3
    uint8_t tl;       // 0..63 (total level attenuation)
    uint8_t ar;       // 0..15
    uint8_t dr;       // 0..15
    uint8_t sl;       // 0..15
    uint8_t rr;       // 0..15
    uint8_t ws;       // 0..3 (waveform select)

    // Runtime phase & ADSR envelope state
    uint32_t phase;       // 20-bit fixed point (10.10)
    int32_t  env_level;   // 0..511 (0 = max volume, 511 = silence, 0.1875dB steps)
    uint8_t  env_state;   // 0=off, 1=attack, 2=decay, 3=sustain, 4=release
    uint32_t env_cnt;     // rate accumulator
    int16_t  fb_prev[2];  // previous two outputs for modulator self-feedback
} Opl2Op;

typedef struct {
    Opl2Op  ops[2];   // [0] = Modulator, [1] = Carrier
    uint16_t fnum;    // 10-bit F-Number (0..1023)
    uint8_t  block;   // 3-bit Octave/Block (0..7)
    uint8_t  key_on;  // 0..1
    uint8_t  fb;      // 0..7 feedback depth
    uint8_t  cnt;     // 0=FM (mod->car), 1=Additive (mod+car)
} Opl2Chan;

typedef struct {
    Opl2Chan ch[9];
    uint8_t  regs[256];
    uint32_t sample_rate;
    uint32_t phase_scale; // (49716 << 16) / sample_rate
    uint32_t lfo_cnt;
    uint8_t  am_depth;
    uint8_t  vib_depth;
    uint8_t  ws_enable;
} Opl2Chip;

void opl2_init(Opl2Chip *chip, uint32_t sample_rate);
void opl2_reset(Opl2Chip *chip);
void opl2_write(Opl2Chip *chip, uint8_t reg, uint8_t val);
void opl2_render_i16(Opl2Chip *chip, int16_t *out_mono, size_t frames);


// V37B: Hardware-synthesized YM3812 OPL2 Sound Effects (zero external audio deps)
typedef enum {
    OPL2_SE_CLICK = 0,   // UI cursor / confirm blip
    OPL2_SE_HORN,        // Battle conch / horagai (法螺貝)
    OPL2_SE_SWORD,       // Metallic sword clash (斬撃)
    OPL2_SE_ARROW,       // Bowstring twang / volley (矢)
    OPL2_SE_FANFARE,     // Victory / castle capture 3-note fanfare
    OPL2_SE_COUNT
} Opl2SeId;

const char *opl2_se_name(Opl2SeId se);
size_t      opl2_render_se_pcm(Opl2SeId se, uint32_t sample_rate,
                               int16_t *out_mono, size_t max_frames);

#endif // YPHZ_OPL2_H
