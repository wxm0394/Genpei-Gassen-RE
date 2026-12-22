#ifndef YPHZ_MOVIE_H
#define YPHZ_MOVIE_H

#include <stdbool.h>
#include <stdint.h>

#include "decompress.h"
#include "npk.h"

// ---------------------------------------------------------------------------
// Authentic decompiled Open.exe / End.exe storyboard player
//
// Open.exe (Opendat.gp: 41 PC-98 B,R,G palettes + 52 NPK016 blocks, 4 Acts):
//   Act 1 (0x94D6): Full-screen 640x400 paired scenes blk[0]+[1] (PAL[0..7]),
//                   blk[2]+[3] (PAL[8..15]) + blk[18], blk[4]+[5] (PAL[16])
//   Act 2 (0x94F0): L/R 320x400 backdrop blk[12]+[13] + 15-frame blk[19..33]
//                   animation + vertical calligraphy strips blk[14..17]
//   Act 3 (0x950E): Full-screen blk[6]+[7] (PAL[17]) + sequential cutouts
//                   blk[34]@(360,56), blk[35]@(16,152), blk[36]@(184,184)
//                   + PAL[18..24] cycle (0x8D64)
//   Act 4 (0x9528): Full-screen blk[8]+[9] + blk[37..39]@(72,64) (PAL[25..28]),
//                   blk[10]+[11] + blk[40]@(280,176), blk[41]@(160,152)
//                   (PAL[29..32]), Title finale blk[42]+[43] + crest/title
//                   overlays blk[44..51] (PAL[33..36] -> PAL[37..40])
//
// End.exe (Enddat.gp: 14 PC-98 B,R,G palettes + 84 NPK016 blocks + Logo.gp, 6 Acts):
//   Act 1 (0x8856): Framed 576x352 scene blk[9]@(32,24) + blk[10]@(32,200) (PAL[9])
//   Act 2 (0x8E86): Full-screen blk[0]+[1] (PAL[0..2]) + epilogue vignettes blk[11..16]
//   Act 3 (0x9916): Full-screen blk[2]+[3] (PAL[3..5]) + vignettes blk[17..23]
//                   + 64x64 animated emblem blk[30..39]
//   Act 4 (0x9A20): Full-screen blk[4]+[5] (PAL[6..8]) + 640x16 frame bars
//                   blk[42]@(0,0), blk[43]@(0,384) + staff roll blk[40..51,68..83]
//   Act 5 (0x9FAE): Ending variant CG (576x176 top+bottom at (32,24)/(32,200)):
//                   Variant 0 (Minamoto): blk[24]+[25], PAL[11]
//                   Variant 1 (Taira):    blk[28]+[29], PAL[13]
//                   Variant 2 (Other):    blk[26]+[27], PAL[12]
//   Act 6 (0xA0EA): KOEI Logo finale (Logo.gp):
//                   blk[0] (208x112)@(216,96) + blk[1] (272x104)@(184,224)
// ---------------------------------------------------------------------------

#define MOVIE_KIND_OPEN 0
#define MOVIE_KIND_END  1

#define MOVIE_END_VARIANT_MINAMOTO 0
#define MOVIE_END_VARIANT_TAIRA    1
#define MOVIE_END_VARIANT_OTHER    2

#define MOVIE_FRAMES_PER_BLOCK 8
#define MOVIE_PALETTE_FRAMES   16

#define MOVIE_MAX_PALETTES     48
#define MOVIE_CANVAS_W         640
#define MOVIE_CANVAS_H         400

typedef struct {
    bool         active;
    int          kind;
    bool         loop;
    int          ending_variant;   // 0=Minamoto, 1=Taira, 2=Other (End.exe Act 5)
    NpkFile      pack;
    NpkFile      logo_pack;        // Logo.gp for End.exe Act 6 finale
    bool         has_logo;
    ImageDecoded img;              // Last decoded block (for legacy compatibility)
    uint8_t     *canvas;           // 640x400 indexed compositing framebuffer
    uint8_t      palettes[MOVIE_MAX_PALETTES][48]; // Embedded PC-98 B,R,G palettes
    int          palette_count;    // 41 for Opendat.gp, 14 for Enddat.gp
    int          active_pal_idx;   // Current embedded palette index (0..palette_count-1)
    int          fade_level;       // Fixed-point 0..256 brightness for palette fade
    int          current_act;      // 1..4 (Open.exe) or 1..6 (End.exe)
    int          last_scene_id;    // Tracks scene transitions for canvas composition
    int          block;
    int          loaded_block;
    int          frame;
    int          palette_bank;
    int          count;
} MovieState;

void movie_init(MovieState *m);
bool movie_start(MovieState *m, int kind, bool loop, const char *asset_dir);
bool movie_update(MovieState *m);   // false when a non-looping movie finished
void movie_render(const MovieState *m);
void movie_stop(MovieState *m);
void movie_free(MovieState *m);

const char *movie_pack_name(int kind);
int  movie_palette_bank(const MovieState *m);
void movie_set_ending_variant(MovieState *m, int variant);
int  movie_ending_variant_for_faction(int faction_id);
void movie_apply_palette(const MovieState *m);
int  movie_current_act(const MovieState *m);
const char *movie_act_label(int kind, int act);
int  movie_palette_count(const MovieState *m);
bool movie_has_logo(const MovieState *m);
int  movie_canvas_nonzero_pixels(const MovieState *m);

#endif // YPHZ_MOVIE_H
