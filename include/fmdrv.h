#ifndef YPHZ_FMDRV_H
#define YPHZ_FMDRV_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "opl2.h"

// ---------------------------------------------------------------------------
// Fmdrv.com + Music.gp / Opmusic.gp / Edmusic.gp native FM music driver.
//
// Reverse-engineered from games/yphz/Fmdrv.com (4774-byte DOS TSR, INT 66h)
// driving an AdLib/YM3812 (OPL2) FM chip at ports 0x388/0x389.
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
    uint8_t  tie_mode;          // 0xF8 / 0xF9
    uint8_t  volume;            // 0..127 (default 0x0E..0x40)
    uint8_t  last_dur;          // default 0x30 (48 ticks)
    uint8_t  last_gate;         // default 0x2D (45 ticks)
    uint8_t  dur_cnt;
    uint8_t  gate_cnt;
    uint8_t  last_note;

    int8_t   transpose;         // patch +0x0B
    uint8_t  patch_valid;
    uint8_t  patch[22];         // current 22-byte OPL2 instrument patch
    uint16_t last_fnum_block;
} FmdrvChannel;

typedef struct {
    Opl2Chip      opl;
    FmdrvChannel  ch[FMDRV_NUM_CHANNELS];
    const uint8_t *track_data;
    uint32_t      track_size;
    int           current_track;
    uint8_t       tempo;
    uint32_t      sample_rate;
    uint32_t      tick_accum;   // fixed-point sample -> tick accumulator
    uint32_t      samples_per_tick;
    uint64_t      total_ticks;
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

// Start / stop playback of a track from bank.
bool fmdrv_play_track(FmdrvPlayer *pl, const FmdrvBank *bank, int track_idx, bool loop);
void fmdrv_stop(FmdrvPlayer *pl);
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
