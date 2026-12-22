#ifndef YPHZ_FMDRV_H
#define YPHZ_FMDRV_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "opl2.h"

// ---------------------------------------------------------------------------
// Fmdrv.com + Music.gp / Opmusic.gp / Edmusic.gp native FM music driver.
//
// Fully reverse-engineered from games/yphz/Fmdrv.com (4,774-byte KOEI DOS TSR,
// "Sound Blaster BGM Driver Version 1.00", INT 66h) driving YM3812 (OPL2):
//   - 0xF0 exact attenuation volume (0=loudest..127=silent, shr 1 -> TL)
//   - 0xF4 22-byte patch loader (p[0..10] OPL2 regs, p[11] transpose,
//        p[12..21] 5-waveform software LFO for pitch vibrato & AM tremolo)
//   - 0xF8 / 0xF9 software LFO enable/disable (with 0x0724 PMS table)
//   - 0xF6 / 0xF7 pitch bend / portamento (with 0x070A 13-semitone table)
//   - 0xEE / 0xEF OPL2 register 0xBD AM/VIB depth control
//   - Master fade-out engine (Fmdrv.com 0x105E + 0x08F3)
//
// Track bank layout:
//   Tracks  0..21 : Music.gp   (u16 count=22 + 22 x 6-byte {u32 off, u16 sz})
//   Tracks 22..23 : Opmusic.gp (2 x 6-byte {u32 off, u16 sz})
//   Tracks 24..25 : Edmusic.gp (2 x 6-byte {u32 off, u16 sz})
// ---------------------------------------------------------------------------

#define FMDRV_MAX_TRACKS     32
#define FMDRV_NUM_CHANNELS   7
#define FMDRV_SAMPLE_RATE    44100
#define FMDRV_SE_MAX_FRAMES  16384

// Channel flag bits matching Fmdrv.com [di+0x04]
#define FMDRV_CH_FLAG_PORTA      0x02u
#define FMDRV_CH_FLAG_PATCH_LFO  0x04u
#define FMDRV_CH_FLAG_LFO_ON     0x08u
#define FMDRV_CH_FLAG_TIE        0x20u
#define FMDRV_CH_FLAG_KEY_ON     0x80u

// Channel LFO state bits matching Fmdrv.com [di+0x1B]
#define FMDRV_LFO_STATE_MASK     0x03u
#define FMDRV_LFO_PORTA_DOWN     0x04u
#define FMDRV_LFO_ACTIVE         0x80u

typedef struct {
    char     source_name[32];
    int      sub_index;
    uint32_t data_size;
    uint8_t *data;              // owned raw track chunk
    uint16_t ch_ptrs[FMDRV_NUM_CHANNELS];
    int      num_instruments;   // estimated 22-byte OPL2 patch count before min ptr
    uint8_t  initial_tempo;
} FmdrvTrackInfo;

typedef struct {
    FmdrvTrackInfo tracks[FMDRV_MAX_TRACKS];
    int            num_tracks;
} FmdrvBank;

typedef struct {
    uint16_t cur_ptr;
    uint16_t start_ptr;
    uint16_t loop_ptr;          // set by 0xFE
    uint16_t repeat_start;      // set by 0xD0
    uint16_t repeat_ret;        // set by 0xD1..0xDF
    uint8_t  repeat_cnt;

    uint8_t  active;            // 1 while playing
    uint8_t  key_on;
    uint8_t  tie_mode;          // gate > dur (Fmdrv.com [di+0x04] bit 0x20)
    uint8_t  flags;             // Fmdrv.com [di+0x04] flags
    uint8_t  volume;            // 0..127 attenuation (0=loudest, 127=silent)
    uint8_t  last_dur;          // default 0x30 (48 ticks)
    uint8_t  last_gate;         // default 0x2D (45 ticks)
    uint8_t  dur_cnt;
    uint8_t  gate_cnt;
    uint8_t  last_note;

    int8_t   transpose;         // patch +0x0B
    uint8_t  patch_valid;
    uint8_t  patch[22];         // current 22-byte OPL2 + LFO instrument patch
    uint16_t last_fnum_block;   // base (unmodulated) F-Number + Block [di+0x10]

    // Fmdrv.com [di+0x1B..0x25] software LFO & portamento state
    uint8_t  lfo_state;         // bit 7=active, bit 2=porta_down, bits 0..1=phase
    uint16_t lfo_speed;         // [di+0x1C] patch[12..13] or porta step
    uint16_t lfo_pms_scale;     // [di+0x1E] s_pms_scale_tab[p[16]&0xF] or porta scale
    uint16_t lfo_counter;       // [di+0x20] delay countdown / phase tick
    int16_t  lfo_dir;           // [di+0x22] +1 / -1 direction
    int16_t  lfo_val;           // [di+0x24] current signed 16-bit LFO output
    uint8_t  lfo_tl_mod[2];     // [di+0x14..0x15] per-op tremolo TL delta
} FmdrvChannel;

typedef struct {
    Opl2Chip      opl;
    FmdrvChannel  ch[FMDRV_NUM_CHANNELS];
    const uint8_t *track_data;
    uint32_t      track_size;
    int           current_track;
    uint8_t       tempo;
    uint8_t       reg_bd;       // OPL2 0xBD shadow (0xEE AM depth, 0xEF VIB depth)
    uint16_t      lfo_rng;      // Fmdrv.com ds:0x06F6 S&H PRNG state
    uint8_t       fade_active;  // Fmdrv.com ds:0x06FE master fade-out enabled
    uint8_t       fade_speed;   // ticks per attenuation step (1..16)
    uint8_t       fade_sub;     // Fmdrv.com ds:0x06FF sub-tick counter
    uint8_t       fade_atten;   // Fmdrv.com ds:0x0700 master fade attenuation (0..127)
    uint32_t      sample_rate;
    uint32_t      tick_accum;   // fixed-point sample -> tick accumulator
    uint32_t      samples_per_tick;
    uint64_t      total_ticks;
    uint32_t      lfo_mod_ticks; // telemetry: ticks with active software LFO modulation
    uint32_t      porta_ticks;   // telemetry: ticks with active 0xF6/0xF7 portamento
    uint32_t      bd_writes;     // telemetry: 0xEE/0xEF writes to OPL2 0xBD
    bool          playing;
    bool          loop_enabled;
    bool          muted;
    bool          audio_open;
    uint32_t      audio_dev_id; // SDL_AudioDeviceID
    int16_t       se_pcm[FMDRV_SE_MAX_FRAMES];
    size_t        se_len;
    size_t        se_pos;
} FmdrvPlayer;

// Load Music.gp, Opmusic.gp, and Edmusic.gp from asset_dir.
bool fmdrv_bank_load(FmdrvBank *bank, const char *asset_dir);
void fmdrv_bank_free(FmdrvBank *bank);

// Initialize / shutdown player (optionally opening SDL2 audio device).
void fmdrv_player_init(FmdrvPlayer *pl, uint32_t sample_rate, bool open_sdl_audio);
void fmdrv_player_shutdown(FmdrvPlayer *pl);

// Start / stop / fade playback of a track from bank.
bool fmdrv_play_track(FmdrvPlayer *pl, const FmdrvBank *bank, int track_idx, bool loop);
void fmdrv_stop(FmdrvPlayer *pl);
void fmdrv_start_fade(FmdrvPlayer *pl, uint8_t speed);
void fmdrv_set_muted(FmdrvPlayer *pl, bool muted);

// Advance sequencer & render PCM frames (thread-safe when audio_open).
void fmdrv_render_samples(FmdrvPlayer *pl, int16_t *out_mono, size_t frames);

// Offline render `seconds` of a track to a 16-bit mono WAV file.
// Optionally reports peak amplitude and RMS energy.
bool fmdrv_render_wav(const FmdrvBank *bank, int track_idx, const char *wav_path,
                      int seconds, int *out_peak, double *out_rms);


/* V22: Dynamic scene-to-BGM routing across Music/Opmusic/Edmusic (26 tracks) */
typedef enum {
    FMDRV_SCENE_OPENING = 0,
    FMDRV_SCENE_MAP_SPRING,
    FMDRV_SCENE_MAP_SUMMER,
    FMDRV_SCENE_MAP_AUTUMN,
    FMDRV_SCENE_MAP_WINTER,
    FMDRV_SCENE_COUNCIL,
    FMDRV_SCENE_EVENT,
    FMDRV_SCENE_BATTLE,
    FMDRV_SCENE_DUEL,
    FMDRV_SCENE_ENDING,
    FMDRV_SCENE_COUNT
} FmdrvScene;

int         fmdrv_scene_track(FmdrvScene scene);
const char *fmdrv_scene_name(FmdrvScene scene);
FmdrvScene  fmdrv_map_scene_for_month(int month);
bool        fmdrv_player_sync_scene(FmdrvPlayer *pl, const FmdrvBank *bank, FmdrvScene scene);


// V38B: Trigger a hardware-synthesized YM3812 OPL2 sound effect into the live audio mixer
bool fmdrv_play_se(FmdrvPlayer *pl, Opl2SeId se, bool enabled);

#endif // YPHZ_FMDRV_H
