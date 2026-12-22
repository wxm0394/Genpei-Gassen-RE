#include "movie.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hal_video.h"

// ---------------------------------------------------------------------------
// Internal canvas blitting & embedded PC-98 palette helpers
// ---------------------------------------------------------------------------

static void canvas_clear(MovieState *m, uint8_t color_idx) {
    if (!m || !m->canvas) return;
    memset(m->canvas, color_idx, (size_t)MOVIE_CANVAS_W * MOVIE_CANVAS_H);
}

static void canvas_blit(MovieState *m, const ImageDecoded *img,
                        int dst_x, int dst_y, bool transparent_zero) {
    if (!m || !m->canvas || !img || !img->pixels) return;
    for (int y = 0; y < img->height; y++) {
        int py = dst_y + y;
        if (py < 0 || py >= MOVIE_CANVAS_H) continue;
        const uint8_t *src_row = img->pixels + y * img->width;
        uint8_t *dst_row = m->canvas + py * MOVIE_CANVAS_W;
        for (int x = 0; x < img->width; x++) {
            int px = dst_x + x;
            if (px < 0 || px >= MOVIE_CANVAS_W) continue;
            uint8_t v = src_row[x];
            if (transparent_zero && v == 0) continue;
            dst_row[px] = v;
        }
    }
}

static bool blit_pack_block(MovieState *m, const NpkFile *pack, int blk_idx,
                            int dst_x, int dst_y, bool transparent_zero) {
    if (!m || !pack || blk_idx < 0 || blk_idx >= pack->count) return false;
    ImageDecoded tmp;
    memset(&tmp, 0, sizeof(tmp));
    if (!npk_decode(pack, blk_idx, &tmp)) return false;
    canvas_blit(m, &tmp, dst_x, dst_y, transparent_zero);
    free_decoded_image(&tmp);
    return true;
}

static void load_embedded_palettes(MovieState *m) {
    if (!m || !m->pack.data || m->pack.count <= 0) return;
    size_t first_off = m->pack.offsets[0];
    int num_pals = (int)(first_off / 48u);
    if (num_pals > MOVIE_MAX_PALETTES) num_pals = MOVIE_MAX_PALETTES;
    m->palette_count = num_pals;
    for (int i = 0; i < num_pals; i++) {
        memcpy(m->palettes[i], m->pack.data + (size_t)i * 48u, 48u);
    }
}

// ---------------------------------------------------------------------------
// Authentic Open.exe (4 Acts, 416 total frames = 52 blocks * 8 frames/block)
// Exact block pairs, cutout coordinates, and palette cycles from disassembly
// ---------------------------------------------------------------------------

static void compose_open_storyboard(MovieState *m) {
    int f = m->frame;
    int scene_id = 0;
    int pal_idx = 0;
    int fade = 256;

    if (f < 48) {
        // Act 1A (0x7FF4): Full-screen blk[0]+[1] + PAL[0..7] 8-step cycle
        m->current_act = 1;
        scene_id = 10;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 0, 0, 0, false);
            blit_pack_block(m, &m->pack, 1, 0, 200, false);
            m->last_scene_id = scene_id;
        }
        pal_idx = (f / 6) % 8;
        fade = (f < 8) ? (f * 32) : 256;
    } else if (f < 96) {
        // Act 1B (0x82B0): Full-screen blk[2]+[3] + PAL[8..15] + blk[18] calligraphy
        m->current_act = 1;
        int lf = f - 48;
        scene_id = (lf < 24) ? 11 : 12;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 2, 0, 0, false);
            blit_pack_block(m, &m->pack, 3, 0, 200, false);
            if (lf >= 24) {
                blit_pack_block(m, &m->pack, 18, 464, 8, true);
            }
            m->last_scene_id = scene_id;
        }
        pal_idx = 8 + ((lf / 6) % 8);
    } else if (f < 128) {
        // Act 1C (0x82B0 pt2): Full-screen blk[4]+[5] + PAL[16]
        m->current_act = 1;
        int lf = f - 96;
        scene_id = 13;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 4, 0, 0, false);
            blit_pack_block(m, &m->pack, 5, 0, 200, false);
            m->last_scene_id = scene_id;
        }
        pal_idx = 16;
        fade = (lf < 8) ? (lf * 32) : 256;
    } else if (f < 216) {
        // Act 2 (0x86C0): L/R 320x400 backdrop blk[12]+[13] + 15-frame blk[19..33]
        //                 + vertical narration calligraphy strips blk[14..17]
        m->current_act = 2;
        int lf = f - 128;
        int anim_idx = (lf / 5) % 15;
        int strip_idx = lf / 22;
        if (strip_idx > 3) strip_idx = 3;
        scene_id = 200 + anim_idx * 4 + strip_idx;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 12, 0, 0, false);
            blit_pack_block(m, &m->pack, 13, 320, 0, false);
            blit_pack_block(m, &m->pack, 19 + anim_idx, 148, 104, false);
            blit_pack_block(m, &m->pack, 14 + strip_idx, 560, 16, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = 16;
    } else if (f < 304) {
        // Act 3 (0x8942..0x8D64): Full-screen blk[6]+[7] + PAL[17] -> sequential
        // cutouts blk[34]@(360,56), blk[35]@(16,152), blk[36]@(184,184) + PAL[18..24]
        m->current_act = 3;
        int lf = f - 216;
        int stage = (lf < 16) ? 0 : (lf < 36) ? 1 : (lf < 56) ? 2 : 3;
        scene_id = 30 + stage;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 6, 0, 0, false);
            blit_pack_block(m, &m->pack, 7, 0, 200, false);
            if (stage >= 1) blit_pack_block(m, &m->pack, 34, 360, 56, true);
            if (stage >= 2) blit_pack_block(m, &m->pack, 35, 16, 152, true);
            if (stage >= 3) blit_pack_block(m, &m->pack, 36, 184, 184, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = (lf < 56) ? 17 : (18 + (((lf - 56) / 4) % 7));
    } else if (f < 344) {
        // Act 4A (0x8FA2/0x906C/0x90DC): blk[8]+[9] + blk[37..39]@(72,64) + PAL[25..28]
        m->current_act = 4;
        int lf = f - 304;
        int cut = (lf / 13) % 3;
        scene_id = 40 + cut;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 8, 0, 0, false);
            blit_pack_block(m, &m->pack, 9, 0, 200, false);
            blit_pack_block(m, &m->pack, 37 + cut, 72, 64, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = 25 + ((lf / 10) % 4);
    } else if (f < 376) {
        // Act 4B (0x914C/0x92CC): blk[10]+[11] + blk[40]@(280,176) + blk[41]@(160,152)
        m->current_act = 4;
        int lf = f - 344;
        int stage = (lf < 16) ? 0 : 1;
        scene_id = 45 + stage;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 10, 0, 0, false);
            blit_pack_block(m, &m->pack, 11, 0, 200, false);
            blit_pack_block(m, &m->pack, 40, 280, 176, true);
            if (stage >= 1) blit_pack_block(m, &m->pack, 41, 160, 152, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = (stage == 0) ? (29 + ((lf / 4) % 4)) : (25 + (((lf - 16) / 4) % 4));
    } else {
        // Act 4C (0x93A6/0x9428): Title Finale blk[42]+[43] + overlays blk[44..51]
        //                         + PAL[33..36] -> PAL[37..40]
        m->current_act = 4;
        int lf = f - 376;
        int ov = lf / 5;
        if (ov > 7) ov = 7;
        scene_id = 50 + ov;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 42, 0, 0, false);
            blit_pack_block(m, &m->pack, 43, 0, 200, false);
            for (int k = 0; k <= ov && (44 + k) < m->pack.count; k++) {
                int ox = (k < 4) ? (80 + k * 120) : (120 + (k - 4) * 112);
                int oy = (k < 4) ? 48 : 224;
                blit_pack_block(m, &m->pack, 44 + k, ox, oy, true);
            }
            m->last_scene_id = scene_id;
        }
        pal_idx = (lf < 20) ? (33 + ((lf / 5) % 4)) : (37 + (((lf - 20) / 5) % 4));
        if (lf > 32) {
            fade = 256 - (lf - 32) * 28;
            if (fade < 32) fade = 32;
        }
    }

    if (m->palette_count > 0) {
        if (pal_idx >= m->palette_count) pal_idx = m->palette_count - 1;
        m->active_pal_idx = pal_idx;
    }
    m->fade_level = fade;
}

// ---------------------------------------------------------------------------
// Authentic End.exe (6 Acts, 672 total frames = 84 blocks * 8 frames/block)
// Exact framed scenes, vignettes, staff roll, 3 ending variants, Logo.gp finale
// ---------------------------------------------------------------------------

static void compose_end_storyboard(MovieState *m) {
    int f = m->frame;
    int scene_id = 0;
    int pal_idx = 0;
    int fade = 256;

    if (f < 88) {
        // Act 1 (0x8856): Framed 576x352 scene blk[9]@(32,24) + blk[10]@(32,200), PAL[9]
        m->current_act = 1;
        scene_id = 10;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 9, 32, 24, false);
            blit_pack_block(m, &m->pack, 10, 32, 200, false);
            m->last_scene_id = scene_id;
        }
        pal_idx = 9;
        fade = (f < 16) ? (f * 16) : 256;
    } else if (f < 216) {
        // Act 2 (0x8E86): Full-screen blk[0]+[1] (PAL[0..2]) + vignettes blk[11..16]
        m->current_act = 2;
        int lf = f - 88;
        int vig = lf / 22;
        if (vig > 5) vig = 5;
        scene_id = 20 + vig;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 0, 0, 0, false);
            blit_pack_block(m, &m->pack, 1, 0, 200, false);
            blit_pack_block(m, &m->pack, 11 + vig, 128, 96, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = (lf / 16) % 3;
    } else if (f < 344) {
        // Act 3 (0x9916): Full-screen blk[2]+[3] (PAL[3..5]) + vignettes blk[17..23]
        //                 + 64x64 animated emblem blk[30..39]
        m->current_act = 3;
        int lf = f - 216;
        int vig = lf / 19;
        if (vig > 6) vig = 6;
        int emb = (lf / 4) % 10;
        scene_id = 300 + vig * 10 + emb;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 2, 0, 0, false);
            blit_pack_block(m, &m->pack, 3, 0, 200, false);
            blit_pack_block(m, &m->pack, 17 + vig, 144, 96, true);
            blit_pack_block(m, &m->pack, 30 + emb, 544, 304, true);
            m->last_scene_id = scene_id;
        }
        pal_idx = 3 + ((lf / 16) % 3);
    } else if (f < 488) {
        // Act 4 (0x9A20/0x9F9E): Full-screen blk[4]+[5] (PAL[6..8]) + 640x16 frame
        //                        bars blk[42]@(0,0), blk[43]@(0,384) + staff roll
        m->current_act = 4;
        int lf = f - 344;
        int col = lf / 9;
        if (col > 15) col = 15;
        scene_id = 400 + col;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, 4, 0, 0, false);
            blit_pack_block(m, &m->pack, 5, 0, 200, false);
            blit_pack_block(m, &m->pack, 42, 0, 0, false);
            blit_pack_block(m, &m->pack, 43, 0, 384, false);
            // Vertical staff roll strip (blk[40..41, 44..51]) + calligraphy blk[68..83]
            int strip_blk = (col < 2) ? (40 + col) : (44 + ((col - 2) % 8));
            blit_pack_block(m, &m->pack, strip_blk, 48 + (col % 6) * 80, 16, true);
            if (68 + col < m->pack.count) {
                blit_pack_block(m, &m->pack, 68 + col, 544, 24, true);
            }
            m->last_scene_id = scene_id;
        }
        pal_idx = 6 + ((lf / 24) % 3);
    } else if (f < 600) {
        // Act 5 (0x9FAE): Ending Variant CG (576x176 top+bottom at (32,24)/(32,200))
        //   Variant 0 (Minamoto): blk[24]+[25], PAL[11]
        //   Variant 1 (Taira):    blk[28]+[29], PAL[13]
        //   Variant 2 (Other):    blk[26]+[27], PAL[12]
        m->current_act = 5;
        int lf = f - 488;
        int var = m->ending_variant;
        int top_blk = 24, bot_blk = 25;
        pal_idx = 11;
        if (var == MOVIE_END_VARIANT_TAIRA) {
            top_blk = 28; bot_blk = 29; pal_idx = 13;
        } else if (var == MOVIE_END_VARIANT_OTHER) {
            top_blk = 26; bot_blk = 27; pal_idx = 12;
        }
        scene_id = 50 + var;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            blit_pack_block(m, &m->pack, top_blk, 32, 24, false);
            blit_pack_block(m, &m->pack, bot_blk, 32, 200, false);
            m->last_scene_id = scene_id;
        }
        if (lf < 16) fade = lf * 16;
        else if (lf > 96) fade = (112 - lf) * 16;
        if (fade < 0) fade = 0;
        if (fade > 256) fade = 256;
    } else {
        // Act 6 (0xA0EA): KOEI Logo finale (Logo.gp):
        //   blk[0] (208x112) at (216, 96) + blk[1] (272x104) at (184, 224)
        m->current_act = 6;
        int lf = f - 600;
        scene_id = 60;
        if (m->last_scene_id != scene_id) {
            canvas_clear(m, 0);
            if (m->has_logo && m->logo_pack.count >= 2) {
                blit_pack_block(m, &m->logo_pack, 0, 216, 96, false);
                blit_pack_block(m, &m->logo_pack, 1, 184, 224, false);
            } else {
                blit_pack_block(m, &m->pack, 66, 0, 0, false);
                blit_pack_block(m, &m->pack, 67, 0, 200, false);
            }
            m->last_scene_id = scene_id;
        }
        pal_idx = 9;
        if (lf < 16) fade = lf * 16;
        else if (lf > 56) fade = (72 - lf) * 16;
        if (fade < 0) fade = 0;
        if (fade > 256) fade = 256;
    }

    if (m->palette_count > 0) {
        if (pal_idx >= m->palette_count) pal_idx = m->palette_count - 1;
        m->active_pal_idx = pal_idx;
    }
    m->fade_level = fade;
}

static void compose_current_frame(MovieState *m) {
    if (!m || !m->active) return;
    if (m->kind == MOVIE_KIND_END) {
        compose_end_storyboard(m);
    } else {
        compose_open_storyboard(m);
    }
}

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

const char *movie_pack_name(int kind) {
    return (kind == MOVIE_KIND_END) ? "Enddat.gp" : "Opendat.gp";
}

int movie_palette_bank(const MovieState *m) {
    return m ? m->palette_bank : 0;
}

int movie_ending_variant_for_faction(int faction_id) {
    if (faction_id == 0) return MOVIE_END_VARIANT_MINAMOTO;
    if (faction_id == 1) return MOVIE_END_VARIANT_TAIRA;
    return MOVIE_END_VARIANT_OTHER;
}

void movie_set_ending_variant(MovieState *m, int variant) {
    if (!m) return;
    if (variant < 0 || variant > 2) variant = MOVIE_END_VARIANT_MINAMOTO;
    m->ending_variant = variant;
    if (m->active && m->kind == MOVIE_KIND_END && m->current_act == 5) {
        m->last_scene_id = -1;
        compose_current_frame(m);
    }
}

int movie_current_act(const MovieState *m) {
    return m ? m->current_act : 0;
}

const char *movie_act_label(int kind, int act) {
    if (kind == MOVIE_KIND_END) {
        switch (act) {
            case 1: return "ACT 1: PROLOGUE (0x8856)";
            case 2: return "ACT 2: EPILOGUE I (0x8E86)";
            case 3: return "ACT 3: EPILOGUE II (0x9916)";
            case 4: return "ACT 4: STAFF ROLL (0x9A20)";
            case 5: return "ACT 5: CLAN FINALE (0x9FAE)";
            case 6: return "ACT 6: KOEI LOGO (0xA0EA)";
            default: return "END.EXE";
        }
    }
    switch (act) {
        case 1: return "ACT 1: GENPEI DAWN (0x94D6)";
        case 2: return "ACT 2: SCROLL & CALLIGRAPHY (0x94F0)";
        case 3: return "ACT 3: HEROES RISE (0x950E)";
        case 4: return "ACT 4: TITLE FINALE (0x9528)";
        default: return "OPEN.EXE";
    }
}

int movie_palette_count(const MovieState *m) {
    return m ? m->palette_count : 0;
}

bool movie_has_logo(const MovieState *m) {
    return m ? m->has_logo : false;
}

int movie_canvas_nonzero_pixels(const MovieState *m) {
    if (!m || !m->canvas) return 0;
    int nz = 0;
    const int total = MOVIE_CANVAS_W * MOVIE_CANVAS_H;
    for (int i = 0; i < total; i++) {
        if (m->canvas[i] != 0) nz++;
    }
    return nz;
}

void movie_apply_palette(const MovieState *m) {
    if (!m || !m->active || m->palette_count <= 0) return;
    int idx = m->active_pal_idx;
    if (idx < 0 || idx >= m->palette_count) idx = 0;
    const uint8_t *pal = m->palettes[idx];
    int fade = m->fade_level;
    if (fade < 0) fade = 0;
    if (fade > 256) fade = 256;

    // Embedded PC-98 48-byte palette format (same as Mainpal.pld):
    // [c*3] = B (0..15), [c*3+1] = R (0..15), [c*3+2] = G (0..15)
    for (int c = 0; c < 16; c++) {
        uint8_t b_raw = pal[c * 3 + 0] & 0x0Fu;
        uint8_t r_raw = pal[c * 3 + 1] & 0x0Fu;
        uint8_t g_raw = pal[c * 3 + 2] & 0x0Fu;
        uint8_t r = (uint8_t)((((int)((r_raw << 4) | r_raw)) * fade) >> 8);
        uint8_t g = (uint8_t)((((int)((g_raw << 4) | g_raw)) * fade) >> 8);
        uint8_t b = (uint8_t)((((int)((b_raw << 4) | b_raw)) * fade) >> 8);
        hal_video_set_palette_entry(c, r, g, b);
    }
}

void movie_init(MovieState *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->loaded_block = -1;
    m->last_scene_id = -1;
    m->fade_level = 256;
}

void movie_free(MovieState *m) {
    if (!m) return;
    free_decoded_image(&m->img);
    npk_free(&m->pack);
    if (m->has_logo) {
        npk_free(&m->logo_pack);
    }
    if (m->canvas) {
        free(m->canvas);
    }
    memset(m, 0, sizeof(*m));
    m->loaded_block = -1;
    m->last_scene_id = -1;
    m->fade_level = 256;
}

void movie_stop(MovieState *m) {
    if (!m || !m->active) return;
    printf("[MOVIE] stop file=%s frame=%d\n", movie_pack_name(m->kind),
           m->frame);
    m->active = false;
}

bool movie_start(MovieState *m, int kind, bool loop, const char *asset_dir) {
    if (!m) return false;
    int saved_variant = m->ending_variant;
    movie_free(m);
    movie_init(m);
    m->ending_variant = saved_variant;

    const char *file = movie_pack_name(kind);
    if (!npk_load(&m->pack, asset_dir, file)) {
        fprintf(stderr, "[ERROR] cannot load movie pack '%s'\n", file);
        return false;
    }
    if (m->pack.count <= 0) {
        fprintf(stderr, "[ERROR] movie pack '%s' has no blocks\n", file);
        movie_free(m);
        return false;
    }
    if (!npk_decode(&m->pack, 0, &m->img)) {
        fprintf(stderr, "[ERROR] cannot decode first frame of '%s'\n", file);
        movie_free(m);
        return false;
    }

    m->canvas = (uint8_t *)calloc((size_t)MOVIE_CANVAS_W * MOVIE_CANVAS_H, 1u);
    if (!m->canvas) {
        fprintf(stderr, "[ERROR] cannot allocate movie canvas\n");
        movie_free(m);
        return false;
    }

    load_embedded_palettes(m);

    if (kind == MOVIE_KIND_END && asset_dir) {
        if (npk_load(&m->logo_pack, asset_dir, "Logo.gp") && m->logo_pack.count >= 2) {
            m->has_logo = true;
        }
    }

    m->kind = kind;
    m->loop = loop;
    m->count = m->pack.count;
    m->block = 0;
    m->loaded_block = 0;
    m->frame = 0;
    m->palette_bank = 0;
    m->current_act = 1;
    m->last_scene_id = -1;
    m->fade_level = 256;
    m->active = true;

    compose_current_frame(m);

    printf("[MOVIE] start file=%s blocks=%d loop=%d\n", file, m->count,
           loop ? 1 : 0);
    printf("[MOVIE] block=0/%d frame=0 palette=0\n", m->count);
    return true;
}

bool movie_update(MovieState *m) {
    if (!m || !m->active) return false;

    m->frame++;
    int total = m->count * MOVIE_FRAMES_PER_BLOCK;
    if (m->frame >= total) {
        if (m->loop) {
            m->frame = 0;
            m->last_scene_id = -1;
        } else {
            printf("[MOVIE] done file=%s blocks=%d frames=%d\n",
                   movie_pack_name(m->kind), m->count, total);
            m->active = false;
            return false;
        }
    }

    m->block = m->frame / MOVIE_FRAMES_PER_BLOCK;
    if (m->block >= m->count) m->block = m->count - 1;
    m->palette_bank = (m->frame / MOVIE_PALETTE_FRAMES) % 4;

    if (m->block != m->loaded_block) {
        ImageDecoded next;
        memset(&next, 0, sizeof(next));
        if (npk_decode(&m->pack, m->block, &next)) {
            free_decoded_image(&m->img);
            m->img = next;
            m->loaded_block = m->block;
            printf("[MOVIE] block=%d/%d frame=%d palette=%d\n",
                   m->block, m->count, m->frame, m->palette_bank);
        }
    }

    compose_current_frame(m);
    return true;
}

void movie_render(const MovieState *m) {
    if (!m || !m->active) return;
    movie_apply_palette(m);
    if (m->canvas) {
        hal_video_blit_indexed(0, 0, MOVIE_CANVAS_W, MOVIE_CANVAS_H,
                               m->canvas, MOVIE_CANVAS_W);
    } else if (m->img.pixels) {
        hal_video_fill_rect(0, 0, PC98_WIDTH, 400, 0);
        int x = (PC98_WIDTH - m->img.width) / 2;
        int y = (400 - m->img.height) / 2;
        hal_video_blit_indexed(x, y, m->img.width, m->img.height,
                               m->img.pixels, m->img.width);
    }
}
