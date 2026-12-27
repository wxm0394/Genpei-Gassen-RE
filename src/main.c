#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>

#include "sdl_compat.h"
#include "hal_video.h"
#include "input.h"
#include "decompress.h"
#include "message.h"
#include "turn.h"
#include "kassen.h"
#include "ai.h"
#include "event.h"
#include "opl2.h"
#include "save.h"
#include "opening.h"
#include "npk.h"
#include "scenario.h"
#include "treasure.h"
#include "dos_save.h"
#include "raw_sprite.h"
#include "encoding.h"
#include "hud.h"
#include "movie.h"
#include "fmdrv.h"
#include "vm38cd.h"
#include "pcode_decomp.h"

static char s_asset_dir[256] = "games/yphz";

static bool file_exists(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f) fclose(f);
    return f != NULL;
}

static uint8_t* load_file(const char *rel_path, size_t *out_size) {
    char path[512];
    snprintf(path, sizeof(path), "%s/%s", s_asset_dir, rel_path);
    FILE *f = fopen(path, "rb");
    if (!f) {
        f = fopen(rel_path, "rb");
        if (!f) {
            fprintf(stderr, "[ERROR] Cannot open file: %s\n", rel_path);
            return NULL;
        }
    }
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = (uint8_t*)malloc(sz);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, sz, f) != sz) { free(buf); fclose(f); return NULL; }
    fclose(f);
    if (out_size) *out_size = sz;
    return buf;
}

static void decode_officer_portrait(int officer_id, const Scenario *sc, const uint8_t *kao_data, size_t kao_size, const uint32_t *officer_offsets, ImageDecoded *out) {
    if (!out) return;
    free_decoded_image(out);
    if (!sc || officer_id < 0 || officer_id >= sc->num_officers) return;
    int fid = sc->officers[officer_id].face_id;
    int use_fid = (fid >= 0 && fid < 90) ? fid : (officer_id % 15) + 40;
    kaodata_decompress_officer(kao_data, kao_size, officer_offsets[use_fid], out);
}

static void refresh_officer_portrait(int cur_officer, const Scenario *sc, const uint8_t *kao_data, size_t kao_size, const uint32_t *officer_offsets, ImageDecoded *cur_kao) {
    decode_officer_portrait(cur_officer, sc, kao_data, kao_size, officer_offsets, cur_kao);
}

// Populate the report dialogue state from a domestic-command result.
static void show_turn_result(const TurnResult *r, bool *show_dialog,
                             bool *dlg_custom, int *dlg_officer,
                             char *dlg_text, size_t dlg_sz, ImageDecoded *dlg_kao,
                             const Scenario *sc, const uint8_t *kao_data,
                             size_t kao_size, const uint32_t *officer_offsets) {
    *dlg_custom = true;
    *dlg_officer = r->officer_id;
    snprintf(dlg_text, dlg_sz, "%s", r->text);
    *show_dialog = true;
    if (r->officer_id >= 0) {
        decode_officer_portrait(r->officer_id, sc, kao_data, kao_size,
                                officer_offsets, dlg_kao);
    }
}

static void update_window_title(int cur_officer, bool use_mask, int bg_mode, bool map_mode, int camera_x, int scenario_idx, const Scenario *sc, int cur_castle) {
    char title[256];
    if (map_mode) {
        const char *c_name = (sc && cur_castle >= 0 && cur_castle < sc->num_castles) ? sc->castles[cur_castle].name_sjis : "";
        snprintf(title, sizeof(title),
                 "《源平合战》[剧本%d] 选城:%s | 视口X:%04d/1056 | 左右:平移 ［］:换城 1-4:换剧本 C:详情 T:会话 M:武将 O:查看城主 B:家宝",
                 scenario_idx + 1, c_name, camera_x);
    } else {
        const char *bg_names[] = {"纯黑展台", "军议大殿(640x400)", "野战军营(288x176)"};
        const ScenarioOfficer *off = (sc && cur_officer >= 0 && cur_officer < sc->num_officers) ? &sc->officers[cur_officer] : NULL;
        const char *name = off ? off->full_name_sjis : "武将";
        int fid = off ? off->face_id : -1;
        snprintf(title, sizeof(title),
                 "《源平合战》[剧本%d 武将 %03d/401] %s (%s) | 遮罩:%s | 背景:%s | 左右:换人 上下:±10 F:名将 1-4:剧本 M:地图",
                 scenario_idx + 1,
                 cur_officer + 1,
                 name,
                 (fid >= 0) ? "专属立绘" : "通用立绘",
                 use_mask ? "开" : "关",
                 bg_names[bg_mode % 3]);
    }
    hal_video_set_title(title);
}

// ---------------------------------------------------------------------------
// Strategic map interaction helpers
// ---------------------------------------------------------------------------

// The 1696x360 map panorama is blitted at y = 20 (below the 20px status bar),
// so screen y + this offset == world (map image) y.
#define MAP_VIEW_Y_OFFSET 20

static int clamp_camera_x(int x, int map_w) {
    if (x < 0) return 0;
    if (x > map_w - PC98_WIDTH) return map_w - PC98_WIDTH;
    return x;
}

// Hit-test the 39 castle markers against a click given in *logical* (640x400)
// coordinates. The clickable box is centred on the pennant/pole drawn for each
// castle, so it covers the flag and its selection reticle. Returns the castle
// index, or -1 when nothing was hit.
static int map_castle_hit_test(const Scenario *sc, int camera_x, int mouse_x, int mouse_y) {
    int world_x = mouse_x + camera_x;
    int world_y = mouse_y - MAP_VIEW_Y_OFFSET;
    for (int i = 0; i < sc->num_castles; i++) {
        int dx = world_x - sc->castles[i].map_x;
        int dy = world_y - sc->castles[i].map_y;
        if (dx >= -16 && dx <= 16 && dy >= -18 && dy <= 12) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Koei-style dialogue box
// ---------------------------------------------------------------------------

// Draw a Shift-JIS string with soft wrapping at max_w (full-width glyphs are
// 16px, half-width 8px). Explicit '\n' always breaks the line.
static void draw_wrapped_sjis(int x, int y, int max_w, int line_h,
                              const char *sjis, uint8_t color_idx) {
    if (!sjis) return;
    const uint8_t *p = (const uint8_t*)sjis;
    char line[512];
    int li = 0;
    int lw = 0;
    int cy = y;

    while (*p) {
        uint8_t c = *p;
        if (c == '\n') {
            line[li] = '\0';
            if (li > 0) hal_video_draw_text_sjis(x, cy, line, color_idx);
            cy += line_h; li = 0; lw = 0; p++;
            continue;
        }

        int is_full = ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC));
        int byte_count = (is_full && p[1]) ? 2 : 1;
        int adv = is_full ? 16 : 8;

        if (lw + adv > max_w && li > 0) {
            line[li] = '\0';
            hal_video_draw_text_sjis(x, cy, line, color_idx);
            cy += line_h; li = 0; lw = 0;
        }
        if (li + byte_count < (int)sizeof(line)) {
            line[li++] = (char)c;
            if (byte_count == 2) line[li++] = (char)p[1];
        }
        lw += adv;
        p += byte_count;
    }

    if (li > 0) {
        line[li] = '\0';
        hal_video_draw_text_sjis(x, cy, line, color_idx);
    }
}

// ---------------------------------------------------------------------------
// Domestic-affairs UI (command menu / officer roster / result dialogue)
// ---------------------------------------------------------------------------

#define SJIS_CMD_TITLE "\x8e\x77\x97\xdf"                   // 指令
#define SJIS_RESULT    "\x81\x79\x95\x5d\x92\xe8\x81\x7a"   // 【評定】
#define SJIS_ROSTER    "\x95\x90\x8f\xab\x88\xea\x97\x97"   // 武将一覧
#define SJIS_LEAD      "\x93\x9d\x97\xa6"                   // 統率
#define SJIS_WAR       "\x95\x90\x97\xcd"                   // 武力
#define SJIS_INTEL     "\x92\x6d\x96\x64"                   // 知謀

// 子任务 8: save / load feedback.
#define SJIS_SAVE      "\x95\xdb\x91\xb6"                   // 保存
#define SJIS_LOAD      "\x95\x9c\x8c\xb3"                   // 復元
#define SJIS_DONE      "\x8a\xae\x97\xb9"                   // 完了
#define SJIS_FAIL      "\x8e\xb8\x94\x73"                   // 失敗

#define CMD_MENU_X        496
#define CMD_MENU_Y        40
#define CMD_MENU_W        128
#define CMD_MENU_TITLE_H  22
#define CMD_MENU_ITEM_H   26
#define CMD_MENU_ITEMS    7
#define CMD_MENU_H        (CMD_MENU_TITLE_H + CMD_MENU_ITEMS * CMD_MENU_ITEM_H + 8)

#define ROSTER_X          52
#define ROSTER_Y          40
#define ROSTER_W          436
#define ROSTER_H          310
#define ROSTER_ROWS_TOP   52
#define ROSTER_ROW_H      22
#define ROSTER_ROWS       11

// 子任务 6: castle picker panel (移動 / 出陣 destination list).
#define LIST_X            180
#define LIST_Y            110
#define LIST_W            280
#define LIST_ROW_H        24
#define LIST_TOP          (LIST_Y + 30)

// 子任务 6: castle picker (移動/出陣) and battle plan limits.
#define MAX_CASTLE_CONNS  8
#define MAX_BATTLE_PLAN   16

static int sjis_width(const char *s) {
    int w = 0;
    const uint8_t *p = (const uint8_t*)s;
    while (p && *p) {
        if (*p == '\n') { p++; continue; }
        if (((*p >= 0x81 && *p <= 0x9F) || (*p >= 0xE0 && *p <= 0xFC)) && p[1]) {
            w += 16; p += 2;
        } else {
            w += 8; p++;
        }
    }
    return w;
}

// Which command-menu row is under the pointer? -1 when outside.
static int cmd_menu_hit(int mouse_x, int mouse_y) {
    if (mouse_x < CMD_MENU_X || mouse_x >= CMD_MENU_X + CMD_MENU_W) return -1;
    int top = CMD_MENU_Y + CMD_MENU_TITLE_H;
    if (mouse_y < top) return -1;
    int idx = (mouse_y - top) / CMD_MENU_ITEM_H;
    if (idx < 0 || idx >= CMD_MENU_ITEMS) return -1;
    return idx;
}

// Hit-test the 移動 / 出陣 castle picker rows.
static int list_panel_hit(int mouse_x, int mouse_y, int count) {
    if (mouse_x < LIST_X || mouse_x >= LIST_X + LIST_W) return -1;
    if (mouse_y < LIST_TOP) return -1;
    int idx = (mouse_y - LIST_TOP) / LIST_ROW_H;
    if (idx < 0 || idx >= count) return -1;
    return idx;
}

static void draw_command_menu(int hover) {
    static const char *labels[CMD_MENU_ITEMS] = {
        "\x8a\x4a\x94\xad",   // 開発
        "\x92\xa5\x95\xba",   // 徴兵
        "\x92\xa5\x90\xc5",   // 徴税
        "\x88\xda\x93\xae",   // 移動
        "\x8f\x6f\x90\x77",   // 出陣
        "\x95\x90\x8f\xab",   // 武将
        "\x8f\x49\x97\xb9"    // 終了
    };

    hal_video_fill_rect(CMD_MENU_X, CMD_MENU_Y, CMD_MENU_W, CMD_MENU_H, 1);
    hal_video_draw_rect(CMD_MENU_X, CMD_MENU_Y, CMD_MENU_W, CMD_MENU_H, 6);
    hal_video_draw_rect(CMD_MENU_X + 2, CMD_MENU_Y + 2,
                        CMD_MENU_W - 4, CMD_MENU_H - 4, 7);
    hal_video_draw_text_sjis(CMD_MENU_X + 10, CMD_MENU_Y + 4, SJIS_CMD_TITLE, 6);

    for (int i = 0; i < CMD_MENU_ITEMS; i++) {
        int iy = CMD_MENU_Y + CMD_MENU_TITLE_H + i * CMD_MENU_ITEM_H;
        bool hl = (i == hover);
        if (hl) {
            hal_video_fill_rect(CMD_MENU_X + 5, iy, CMD_MENU_W - 10,
                                CMD_MENU_ITEM_H - 2, 6);
        }
        uint8_t fg = hl ? 1 : 7;
        char num[8];
        snprintf(num, sizeof(num), "%d", i + 1);
        hal_video_draw_text_sjis(CMD_MENU_X + 10, iy + 5, num, fg);
        hal_video_draw_text_sjis(CMD_MENU_X + 26, iy + 5, labels[i], fg);
    }
}

static void draw_officer_roster(const Scenario *sc, const TurnState *ts,
                               const int *ids, int count, int scroll,
                               const char *title) {
    hal_video_fill_rect(ROSTER_X, ROSTER_Y, ROSTER_W, ROSTER_H, 1);
    hal_video_draw_rect(ROSTER_X, ROSTER_Y, ROSTER_W, ROSTER_H, 6);
    hal_video_draw_rect(ROSTER_X + 2, ROSTER_Y + 2,
                        ROSTER_W - 4, ROSTER_H - 4, 7);

    hal_video_draw_text_sjis(ROSTER_X + 12, ROSTER_Y + 6, title, 6);

    char counted[32];
    snprintf(counted, sizeof(counted), "%d", count);
    hal_video_draw_text_sjis(ROSTER_X + ROSTER_W - 24 - sjis_width(counted),
                             ROSTER_Y + 6, counted, 7);

    hal_video_draw_text_sjis(ROSTER_X + 232, ROSTER_Y + 30,
                             SJIS_LEAD "    " SJIS_WAR "    " SJIS_INTEL, 6);
    hal_video_draw_rect(ROSTER_X + 10, ROSTER_Y + 48, ROSTER_W - 20, 1, 7);

    for (int r = 0; r < ROSTER_ROWS; r++) {
        int i = scroll + r;
        if (i >= count) break;
        const ScenarioOfficer *o = &sc->officers[ids[i]];
        int ry = ROSTER_Y + ROSTER_ROWS_TOP + r * ROSTER_ROW_H;
        uint8_t fg = turn_officer_has_acted(ts, o->id) ? 5 : 7;

        hal_video_draw_text_sjis(ROSTER_X + 14, ry, o->full_name_sjis, fg);
        char stats[64];
        snprintf(stats, sizeof(stats), "%3d / %3d / %3d", o->lead, o->war, o->intel);
        hal_video_draw_text_sjis(ROSTER_X + 232, ry, stats, fg);
    }
}

static void draw_dialog_box(const char *text, const char *tag,
                            const ImageDecoded *portrait) {
    const int cx = 16;
    const int cy = portrait ? 200 : 286;
    const int cw = 608;
    const int ch = portrait ? 178 : 92;

    hal_video_fill_rect(cx, cy, cw, ch, 1);                       // navy panel
    hal_video_draw_rect(cx, cy, cw, ch, 6);                       // gold outer
    hal_video_draw_rect(cx + 2, cy + 2, cw - 4, ch - 4, 7);       // white inner

    int tx = cx + 18;
    int ty = cy + 14;
    int tw = cw - 36;

    if (portrait && portrait->pixels) {
        int px = cx + 8;
        int py = cy + 9;
        hal_video_draw_rect(px - 2, py - 2, portrait->width + 4, portrait->height + 4, 6);
        if (portrait->mask) {
            hal_video_blit_masked(px, py, portrait->width, portrait->height,
                                  portrait->pixels, portrait->mask, portrait->width);
        } else {
            hal_video_blit_indexed(px, py, portrait->width, portrait->height,
                                   portrait->pixels, portrait->width);
        }
        tx = px + portrait->width + 16;
        tw = cx + cw - tx - 18;
    }

    draw_wrapped_sjis(tx, ty, tw, 18, text, 7);

    // Right-aligned source/label tag. The PC-98 half-width font only renders
    // upper-case ASCII reliably, so labels use SJIS with ASCII indices.
    if (tag && tag[0]) {
        int tag_x = cx + cw - 16 - sjis_width(tag);
        hal_video_draw_text_sjis(tag_x, cy + ch - 20, tag, 6);
    }
}

// ---------------------------------------------------------------------------
// NPK016 gallery (L) / item viewer (I) and headless click injection
// ---------------------------------------------------------------------------

#define MAX_CLICKS 32

typedef struct {
    int x, y;
    int frame;
    bool right;     // 'r' prefix: inject a right-click instead
} ClickEvent;

static const char *const GALLERY_PACKS[] = {
    "Logo.gp", "Mainevt.gp", "Mainitem.gp", "Mainstl.gp",
    "Maincmd2.gp", "Hkeshiki.gp", "Hkumi.gp", "Hikback.gp",
    // 子任务 13: opening / ending multi-pack containers.
    "Opendat.gp", "Enddat.gp"
};
#define GALLERY_PACK_COUNT ((int)(sizeof(GALLERY_PACKS) / sizeof(GALLERY_PACKS[0])))

// PC-98 FONT.CHR renders lower-case ASCII unreliably; labels stay upper-case.
static void ascii_upper(char *s) {
    for (; s && *s; s++) {
        if (*s >= 'a' && *s <= 'z') *s = (char)(*s - 'a' + 'A');
    }
}

static void draw_centered_image(const ImageDecoded *img) {
    if (!img || !img->pixels) return;
    int px = (PC98_WIDTH - img->width) / 2;
    int py = (PC98_HEIGHT - img->height) / 2;
    if (px < 0) px = 0;
    if (py < 0) py = 0;
    hal_video_blit_indexed(px, py, img->width, img->height,
                           img->pixels, img->width);
}

// Load/decode the requested pack block, caching the last decoded image.
// `block` is clamped to the pack's range; *cur_block reports the result.
static bool gallery_update(int pack, int *block,
                           NpkFile *npk, ImageDecoded *img,
                           int *cur_pack, int *cur_block) {
    if (pack < 0 || pack >= GALLERY_PACK_COUNT) return false;
    if (pack == *cur_pack && *block == *cur_block && img->pixels) return true;

    npk_free(npk);
    free_decoded_image(img);
    *cur_pack = -1;
    *cur_block = -1;

    if (!npk_load(npk, s_asset_dir, GALLERY_PACKS[pack])) return false;
    if (*block < 0) *block = 0;
    if (*block >= npk->count) *block = npk->count - 1;
    if (!npk_decode(npk, *block, img)) return false;
    *cur_pack = pack;
    *cur_block = *block;
    return true;
}

static void draw_gallery_overlay(int pack, int block, int count,
                                 int img_w, int img_h) {
    hal_video_fill_rect(0, 0, PC98_WIDTH, 20, 1);
    hal_video_draw_rect(0, 0, PC98_WIDTH, 20, 7);

    char hdr[128];
    char pack_name[64];
    snprintf(pack_name, sizeof(pack_name), "%s", GALLERY_PACKS[pack]);
    ascii_upper(pack_name);
    snprintf(hdr, sizeof(hdr), "NPK %s  BLOCK %d/%d  %dx%d",
             pack_name, block + 1, count, img_w, img_h);
    hal_video_draw_text_sjis(16, 2, hdr, 7);

    hal_video_fill_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 1);
    hal_video_draw_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 7);
    hal_video_draw_text_sjis(16, PC98_HEIGHT - 18,
        "LEFT/RIGHT:BLOCK  UP/DOWN:PACK  L/ESC:CLOSE", 6);
}

// ---------------------------------------------------------------------------
// 子任务 9: 家宝 (Mainitem.gp) + strategic road overlay
// ---------------------------------------------------------------------------

#define TREASURE_GRID_COLS 5
#define TREASURE_GRID_X    150
#define TREASURE_GRID_Y    36
#define TREASURE_CELL      68
#define TREASURE_PANEL_X   110
#define TREASURE_PANEL_Y   14
#define TREASURE_PANEL_W   420
#define TREASURE_PANEL_H   364

static NpkFile      s_item_pack;
static ImageDecoded s_item_img[TREASURE_COUNT];
static bool         s_items_ready = false;

static bool ensure_items_loaded(void) {
    if (s_items_ready) return true;
    if (!npk_load(&s_item_pack, s_asset_dir, "Mainitem.gp")) {
        fprintf(stderr, "[WARN] Mainitem.gp unavailable; 家宝 icons disabled\n");
        return false;
    }
    int n = s_item_pack.count;
    if (n > TREASURE_COUNT) n = TREASURE_COUNT;
    for (int i = 0; i < n; i++) {
        npk_decode(&s_item_pack, i, &s_item_img[i]);
    }
    s_items_ready = true;
    printf("[+] Loaded Mainitem.gp: %d heirloom icons (64x64)\n",
           s_item_pack.count);
    return true;
}

// Space-separated list of the heirlooms granted to `officer`. Returns count.
static int treasure_names_for_officer(const TreasureState *tr, int officer,
                                      char *out, size_t out_sz) {
    if (!out || out_sz == 0) return 0;
    out[0] = 0;
    int n = 0;
    for (int i = 0; i < TREASURE_COUNT; i++) {
        if (!tr || tr->owner_officer[i] != officer) continue;
        if (n > 0) strncat(out, " ", out_sz - strlen(out) - 1);
        strncat(out, treasure_name_sjis(i), out_sz - strlen(out) - 1);
        n++;
    }
    return n;
}

// Deep-copy an already decoded image (used to show an item icon inside the
// dialogue box without sharing ownership of the cached pixels).
static void image_copy_into(ImageDecoded *dst, const ImageDecoded *src) {
    if (!dst) return;
    free_decoded_image(dst);
    if (!src || !src->pixels) return;
    dst->width = src->width;
    dst->height = src->height;
    size_t n = (size_t)src->width * (size_t)src->height;
    dst->pixels = (uint8_t*)malloc(n);
    if (dst->pixels) memcpy(dst->pixels, src->pixels, n);
    if (src->mask) {
        dst->mask = (uint8_t*)malloc(n);
        if (dst->mask) memcpy(dst->mask, src->mask, n);
    }
    memcpy(dst->palette, src->palette, sizeof(dst->palette));
}

// Bresenham dashed line with optional vertical thickness, clipped to the
// 640x400 logical framebuffer. dash <= 0 draws a solid line.
static void draw_dashed_line(int x0, int y0, int x1, int y1,
                             uint8_t color, int dash, int thickness) {
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    int n = 0;
    for (;;) {
        if (dash <= 0 || ((n / dash) % 2) == 0) {
            for (int t = 0; t < thickness; t++) {
                int py = y0 + t;
                if (x0 >= 0 && x0 < PC98_WIDTH && py >= 0 && py < PC98_HEIGHT) {
                    hal_video_draw_pixel(x0, py, color);
                }
            }
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
        n++;
    }
}

// Draw the 39-castle road graph on the map panorama. `bright` draws solid
// white lanes (--show-roads); otherwise the lanes are dashed gold. When
// `highlight_from` is valid, lanes to the picker's `targets` are highlighted.
static void draw_map_roads(const Scenario *sc, int camera_x, bool bright,
                           int highlight_from, const int *targets,
                           int ntargets) {
    if (!sc) return;
    uint8_t lane = bright ? 7 : 6;
    int dash = bright ? 0 : 4;
    int thick = bright ? 2 : 1;

    for (int i = 0; i < sc->num_castles; i++) {
        const ScenarioCastle *a = &sc->castles[i];
        int ax = a->map_x - camera_x;
        int ay = a->map_y + MAP_VIEW_Y_OFFSET;
        for (int k = 0; k < a->num_conns; k++) {
            int j = a->conns[k];
            if (j <= i || j >= sc->num_castles) continue;
            const ScenarioCastle *b = &sc->castles[j];
            int bx = b->map_x - camera_x;
            int by = b->map_y + MAP_VIEW_Y_OFFSET;
            if ((ax < -8 && bx < -8) ||
                (ax > PC98_WIDTH + 8 && bx > PC98_WIDTH + 8)) continue;
            draw_dashed_line(ax, ay, bx, by, lane, dash, thick);
        }
        if (bright && ax >= 0 && ax < PC98_WIDTH) {
            // Junction dot + tiny id for --show-roads verification.
            hal_video_fill_rect(ax - 2, ay - 2, 5, 5, 7);
            char idbuf[8];
            snprintf(idbuf, sizeof(idbuf), "%d", i);
            hal_video_draw_text_sjis(ax + 4, ay + 2, idbuf, 7);
        }
    }

    if (highlight_from >= 0 && highlight_from < sc->num_castles && targets) {
        const ScenarioCastle *a = &sc->castles[highlight_from];
        int ax = a->map_x - camera_x;
        int ay = a->map_y + MAP_VIEW_Y_OFFSET;
        for (int t = 0; t < ntargets; t++) {
            int j = targets[t];
            if (j < 0 || j >= sc->num_castles) continue;
            const ScenarioCastle *b = &sc->castles[j];
            int bx = b->map_x - camera_x;
            int by = b->map_y + MAP_VIEW_Y_OFFSET;
            draw_dashed_line(ax, ay, bx, by, 7, 0, 2);
            hal_video_draw_rect(bx - 14, by - 11, 28, 22, 7);
        }
    }
}

// 19-icon 家宝 panel. `sel` is the highlighted item, `msg` an optional status
// line (grant feedback). Draws ownership borders and the selected item's
// name / bonuses / holder.
static void draw_treasure_panel(const TreasureState *tr, int sel,
                                const char *msg) {
    hal_video_fill_rect(TREASURE_PANEL_X, TREASURE_PANEL_Y,
                        TREASURE_PANEL_W, TREASURE_PANEL_H, 1);
    hal_video_draw_rect(TREASURE_PANEL_X, TREASURE_PANEL_Y,
                        TREASURE_PANEL_W, TREASURE_PANEL_H, 6);
    hal_video_draw_rect(TREASURE_PANEL_X + 2, TREASURE_PANEL_Y + 2,
                        TREASURE_PANEL_W - 4, TREASURE_PANEL_H - 4, 7);

    hal_video_draw_text_sjis(TREASURE_PANEL_X + 14, TREASURE_PANEL_Y + 5,
                             "\x89\xc6\x95\xf3\x88\xea\x97\x97", 6); // 家宝一覧
    hal_video_draw_text_sjis(TREASURE_PANEL_X + TREASURE_PANEL_W - 190,
                             TREASURE_PANEL_Y + 5,
                             "G:\x8e\xf6\x97\x5e  ESC:\x96\xdf\x82\xe9", 7);

    for (int i = 0; i < TREASURE_COUNT; i++) {
        int col = i % TREASURE_GRID_COLS;
        int row = i / TREASURE_GRID_COLS;
        int cx = TREASURE_GRID_X + col * TREASURE_CELL;
        int cy = TREASURE_GRID_Y + row * TREASURE_CELL;

        uint8_t border = 5; // unowned / unknown: dark grey
        if (tr && tr->owner_faction[i] >= 0) {
            const FactionDef *fd = scenario_get_faction(tr->owner_faction[i]);
            border = fd ? fd->flag_color : 7;
        }

        hal_video_fill_rect(cx, cy, TREASURE_CELL - 4, TREASURE_CELL - 4, 0);
        hal_video_draw_rect(cx, cy, TREASURE_CELL - 4, TREASURE_CELL - 4, border);
        if (i == sel) {
            hal_video_draw_rect(cx - 2, cy - 2, TREASURE_CELL, TREASURE_CELL, 7);
            hal_video_draw_rect(cx - 3, cy - 3, TREASURE_CELL + 2, TREASURE_CELL + 2, 6);
        }
        if (s_items_ready && s_item_img[i].pixels) {
            hal_video_blit_indexed(cx + 2, cy + 2, s_item_img[i].width,
                                   s_item_img[i].height,
                                   s_item_img[i].pixels, s_item_img[i].width);
        }
        char idx[8];
        snprintf(idx, sizeof(idx), "%02d", i + 1);
        hal_video_draw_text_sjis(cx + 3, cy + TREASURE_CELL - 16, idx, 7);
    }

    int iy = TREASURE_PANEL_Y + 298;
    if (sel >= 0 && sel < TREASURE_COUNT) {
        TreasureBonus b = treasure_bonus(sel);
        hal_video_draw_text_sjis(TREASURE_PANEL_X + 14, iy,
                                 treasure_name_sjis(sel), 6);
        char bonus[128];
        snprintf(bonus, sizeof(bonus),
                 "\x93\x9d\x97\xa6+%d  \x95\x90\x97\xcd+%d  \x92\x6d\x96\x64+%d  \x90\xad\x8e\xa1+%d",
                 b.lead, b.war, b.intel, b.politics);
        hal_video_draw_text_sjis(TREASURE_PANEL_X + 14, iy + 18, bonus, 7);

        if (msg && msg[0]) {
            hal_video_draw_text_sjis(TREASURE_PANEL_X + 14, iy + 36, msg, 6);
        } else {
            char owner[160];
            int f = tr ? tr->owner_faction[sel] : -1;
            const FactionDef *fd = (f >= 0) ? scenario_get_faction(f) : NULL;
            if (fd) {
                snprintf(owner, sizeof(owner),
                         "\x8f\x8a\x8e\x9d\x81\x46%s(%s)", fd->name_sjis, fd->flag_sjis);
            } else {
                snprintf(owner, sizeof(owner), "\x8f\x8a\x8e\x9d\x81\x46\x82\xc8\x82\xb5"); // 所持：なし
            }
            hal_video_draw_text_sjis(TREASURE_PANEL_X + 14, iy + 36, owner, 7);
        }
    }
}



// ---------------------------------------------------------------------------
// 合戦 (Kassen) battle mode: assets, input and rendering
// ---------------------------------------------------------------------------

#define SJIS_KASSEN   "\x8d\x87\x90\xed"  // 合戦
#define SJIS_ATT_SIDE "\x8d\x55\x95\xfb"  // 攻方
#define SJIS_DEF_SIDE "\x8e\xe7\x95\xfb"  // 守方
#define SJIS_VICTORY  "\x8f\x9f\x97\x98"  // 勝利
#define SJIS_DEFEAT   "\x94\x73\x96\x6b"  // 敗北
#define SJIS_RETREAT  "\x91\xde\x8b\x70"  // 退却
#define SJIS_DUEL     "\x88\xea\x8b\x52\x93\xa2" // 一騎討
#define SJIS_TROOPS   "\x95\xba\x97\xcd"  // 兵力
#define SJIS_MORALE   "\x8e\x6d\x8b\x43"  // 士気
#define SJIS_DEFENSE  "\x8f\xe9\x96\x68"  // 城防
#define SJIS_UNIFIED  "\x93\x56\x89\xba\x93\x9d\x88\xea" // 天下統一

#define BATTLE_CMD_X    8
#define BATTLE_CMD_Y    360
#define BATTLE_CMD_W    150
#define BATTLE_CMD_H    30
#define BATTLE_CMD_GAP  6

static KassenState g_kassen;
static bool        g_battle_mode = false;
static bool        g_battle_grid_mode = false;
static KassenGridState g_kassen_grid;
static int         g_battle_finished_frame = -1;
static int         g_battle_frame = 0;   // frames elapsed since the battle began
static TurnState   g_turn;               // shared turn/家宝 state (子任务 9)
// 子任务 14/15: continuous opening/ending/testbench animation.
static MovieState  g_movie;
static int         g_last_movie_bank = -1;
static int          g_treasure_popup = -1; // item id to announce after a siege
static NpkFile     s_hke_pack;
static NpkFile     s_hkumi_pack;
static NpkFile     s_hikback_pack;
static ImageDecoded s_battle_bg;
static ImageDecoded preview_raw_img;      // 子任务 10 part 2
static ImageDecoded s_battle_duel;
static int          s_battle_duel_key = -1;   // pack*1000 + block
static ImageDecoded s_battle_kao[2];

// 天下統一 ending (forced with --unified or reached by capturing the last
// enemy castle).  Uses a Mainevt.gp illustration as the ending CG.
static bool         g_ending_mode = false;
static FmdrvPlayer       *s_live_fmdrv     = NULL;
static GameSettings      *s_live_settings  = NULL;
static CampaignChronicle *s_live_chronicle = NULL;
static NpkFile      s_ending_pack;
static ImageDecoded s_ending_img;
static int          s_ending_block = 4;

static void ending_enter(void) {
    if (g_ending_mode) return;
    if (!s_ending_pack.data) {
        npk_load(&s_ending_pack, s_asset_dir, "Mainevt.gp");
    }
    free_decoded_image(&s_ending_img);
    if (!npk_decode(&s_ending_pack, s_ending_block, &s_ending_img)) {
        fprintf(stderr, "[WARN] ending CG Mainevt.gp block %d unavailable\n",
                s_ending_block);
    }
    g_ending_mode = true;
    if (s_live_fmdrv && s_live_settings) {
        fmdrv_play_se(s_live_fmdrv, OPL2_SE_FANFARE, s_live_settings->se_enabled);
    }
    if (s_live_chronicle) {
        event_chronicle_add(s_live_chronicle, g_turn.year, g_turn.month, 1, "Unified Japan");
    }
    printf("[ENDING] 天下統一 CG: Mainevt.gp block %d (%dx%d)\n",
           s_ending_block, s_ending_img.width, s_ending_img.height);

    // 子任务 15: the unification sequence plays the 84-frame Enddat.gp
    // animation before the static ending CG. It is skippable like the intro.
    movie_set_ending_variant(&g_movie, movie_ending_variant_for_faction(g_turn.player_faction));
    if (movie_start(&g_movie, MOVIE_KIND_END, false, s_asset_dir)) {
        g_last_movie_bank = -1;
        printf("[ENDING] play Enddat.gp blocks=%d frames=%d\n",
               g_movie.count, g_movie.count * MOVIE_FRAMES_PER_BLOCK);
    }
}

static void render_ending(const Scenario *sc, const TurnState *ts) {
    hal_video_clear(1);
    hal_video_fill_rect(0, 0, PC98_WIDTH, 20, 1);
    hal_video_draw_rect(0, 0, PC98_WIDTH, 20, 6);
    hal_video_draw_text_sjis(270, 2, "\x93\x56\x89\xba\x93\x9d\x88\xea", 6);

    if (s_ending_img.pixels) {
        int w = s_ending_img.width;
        int h = s_ending_img.height;
        int x = (PC98_WIDTH - w) / 2;
        int y = 100;
        hal_video_fill_rect(x - 8, y - 8, w + 16, h + 16, 0);
        hal_video_draw_rect(x - 8, y - 8, w + 16, h + 16, 6);
        hal_video_draw_rect(x - 6, y - 6, w + 12, h + 12, 7);
        hal_video_blit_indexed(x, y, w, h, s_ending_img.pixels, w);
    }

    EndingEvaluation ev;
    event_eval_ending_variant(sc, ts ? ts->player_faction : 0,
                              1180, 9, ts ? ts->year : 1185, ts ? ts->month : 3, &ev);
    char end_title[96];
    snprintf(end_title, sizeof(end_title), "%s  [%s]",
             event_ending_sjis(ev.variant), event_ending_name(ev.variant));
    char end_score[96];
    snprintf(end_score, sizeof(end_score), "SCORE:%d  GRADE:%c  MONTHS:%d  CASTLES:%d",
             ev.score, ev.grade, ev.months_elapsed, ev.castles_held);
    hal_video_draw_rect(140, 296, 360, 1, 6);
    hal_video_draw_text_sjis(190, 306, end_title, 6);
    hal_video_draw_text_sjis(150, 332, end_score, 7);
    hal_video_draw_text_sjis(250, 368, "THE END - CLICK / ANY KEY", 6);
}

// ---------------------------------------------------------------------------
// 歴史絵巻 (historical event) overlay: Mainevt.gp CG + Message.gp narration.
// ---------------------------------------------------------------------------

#define SJIS_EVENT   "\x8e\x96\x8c\x8f"  // 事件
#define SJIS_NARRATE "\x95\x91\x8f\x8a"  // 物語

static bool         g_event_mode = false;
static int          g_event_index = -1;
static NpkFile      s_event_pack;
static ImageDecoded s_event_img;
static int          s_event_block = -1;
static char         s_event_text[1024];
static int          g_queued_event = -1;   // shown once the dialogue closes

// Scan Message.gp for a string containing `keyword`; returns byte count or 0.
static size_t find_message_keyword(const MessageFile *msgs, const char *keyword,
                                   char *dst, size_t dst_size) {
    if (!msgs || !msgs->loaded || !keyword || !keyword[0]) return 0;
    for (int e = 0; e < msgs->num_entries; e++) {
        int n = message_string_count(msgs, e);
        for (int i = 0; i < n; i++) {
            char buf[1024];
            size_t got = message_get_text(msgs, e, i, buf, sizeof(buf));
            if (got > 0 && strstr(buf, keyword)) {
                snprintf(dst, dst_size, "%s", buf);
                return got;
            }
        }
    }
    return 0;
}

static void event_enter(int index, const MessageFile *msgs) {
    const HistoricalEvent *e = event_at(index);
    if (!e) return;

    if (!s_event_pack.data) {
        npk_load(&s_event_pack, s_asset_dir, "Mainevt.gp");
    }
    if (index != g_event_index) {
        free_decoded_image(&s_event_img);
        s_event_block = -1;
    }
    if (npk_decode(&s_event_pack, e->block, &s_event_img)) {
        s_event_block = e->block;
    } else {
        fprintf(stderr, "[WARN] Mainevt.gp block %d unavailable for event %d\n",
                e->block, index);
    }

    s_event_text[0] = '\0';
    if (find_message_keyword(msgs, e->keyword_sjis, s_event_text,
                             sizeof(s_event_text)) == 0) {
        snprintf(s_event_text, sizeof(s_event_text), "%s", e->name_sjis);
    }

    g_event_index = index;
    g_event_mode = true;
    printf("[EVENT] index=%d block=%d name=%s cg=%dx%d\n",
           index, e->block, e->name_ascii, s_event_img.width, s_event_img.height);
}

static void render_event(void) {
    const HistoricalEvent *e = event_at(g_event_index);

    hal_video_clear(1);

    // Top banner: 事件 title.
    hal_video_fill_rect(0, 0, PC98_WIDTH, 20, 1);
    hal_video_draw_rect(0, 0, PC98_WIDTH, 20, 6);
    char hdr[128];
    snprintf(hdr, sizeof(hdr), "%s  %s", SJIS_EVENT,
             e ? e->name_sjis : "");
    hal_video_draw_text_sjis(16, 2, hdr, 6);

    // Centered illustration.
    if (s_event_img.pixels) {
        int w = s_event_img.width;
        int h = s_event_img.height;
        int x = (PC98_WIDTH - w) / 2;
        int y = 60;
        hal_video_fill_rect(x - 8, y - 8, w + 16, h + 16, 0);
        hal_video_draw_rect(x - 8, y - 8, w + 16, h + 16, 6);
        hal_video_draw_rect(x - 6, y - 6, w + 12, h + 12, 7);
        hal_video_blit_indexed(x, y, w, h, s_event_img.pixels, w);
    }

    // Narration box across the foot of the screen.
    draw_dialog_box(s_event_text, SJIS_NARRATE, NULL);
    hal_video_draw_text_sjis(250, 380, "CLICK / ANY KEY", 6);
}


static int battle_cmd_hit(int mx, int my) {
    for (int i = 0; i < 4; i++) {
        int x = BATTLE_CMD_X + i * (BATTLE_CMD_W + BATTLE_CMD_GAP);
        if (mx >= x && mx < x + BATTLE_CMD_W &&
            my >= BATTLE_CMD_Y && my < BATTLE_CMD_Y + BATTLE_CMD_H) {
            return i;
        }
    }
    return -1;
}

static void blit_portrait_frame(const ImageDecoded *img, int x, int y) {
    hal_video_fill_rect(x, y, 128, 160, 1);
    hal_video_draw_rect(x, y, 128, 160, 6);
    hal_video_draw_rect(x + 2, y + 2, 124, 156, 7);
    if (!img || !img->pixels) return;
    int px = x + (128 - img->width) / 2;
    int py = y + (160 - img->height) / 2;
    if (img->mask) {
        hal_video_blit_masked(px, py, img->width, img->height,
                              img->pixels, img->mask, img->width);
    } else {
        hal_video_blit_indexed(px, py, img->width, img->height,
                               img->pixels, img->width);
    }
}

static void draw_bar(int x, int y, int w, int h, int value, int maxv,
                     uint8_t color) {
    hal_video_fill_rect(x, y, w, h, 0);
    hal_video_draw_rect(x, y, w, h, 7);
    int fill = (maxv > 0) ? (value * (w - 2)) / maxv : 0;
    if (fill < 0) fill = 0;
    if (fill > w - 2) fill = w - 2;
    if (fill > 0) hal_video_fill_rect(x + 1, y + 1, fill, h - 2, color);
}

// Decode the Hkumi/Hikback close-up for the current duel, caching by block.
static void battle_ensure_duel(void) {
    if (!g_kassen.duel_active) return;
    int which = g_kassen.duel_bg;   // 0 = Hkumi, 1 = Hikback
    NpkFile *pack = (which == 1) ? &s_hikback_pack : &s_hkumi_pack;
    if (!pack->data) return;
    int block = (which == 1) ? 0 : (g_kassen.turn % pack->count);
    int key = which * 1000 + block;
    if (s_battle_duel_key == key && s_battle_duel.pixels) return;

    free_decoded_image(&s_battle_duel);
    s_battle_duel_key = -1;
    if (npk_decode(pack, block, &s_battle_duel)) {
        s_battle_duel_key = key;
    }
}

static bool battle_enter(Scenario *sc, int from, int to, int officer,
                         const uint8_t *kao_data, size_t kao_size,
                         const uint32_t *offsets, bool defense) {
    if (!sc) return false;
    if (from < 0 || from >= sc->num_castles ||
        to < 0 || to >= sc->num_castles) return false;

    // 子任务 9: marches are confined to the road network.
    if (!scenario_are_adjacent(sc, from, to)) {
        fprintf(stderr, "[ERROR] battle: castles %d and %d are not adjacent\n",
                from, to);
        return false;
    }

    if (!s_hke_pack.data)     npk_load(&s_hke_pack, s_asset_dir, "Hkeshiki.gp");
    if (!s_hkumi_pack.data)   npk_load(&s_hkumi_pack, s_asset_dir, "Hkumi.gp");
    if (!s_hikback_pack.data) npk_load(&s_hikback_pack, s_asset_dir, "Hikback.gp");

    // 子任务 10 part 2: raw 4-plane unit pattern bank (Hunitpat.gp).
    if (kassen_units_loaded() == 0) {
        char unit_path[512];
        snprintf(unit_path, sizeof(unit_path), "%s/Hunitpat.gp", s_asset_dir);
        if (kassen_units_load(unit_path)) {
            printf("[+] Unit patterns: %d rows of %d px, sprites %dx%d "
                   "(Hunitpat.gp)\n",
                   kassen_units_loaded(), RAW_SPRITE_WIDTH,
                   KASSEN_UNIT_TILE_W, KASSEN_UNIT_TILE_H);
        } else {
            kassen_units_load("Hunitpat.gp");
        }
    }
    if (!kassen_terrain_loaded()) {
        char chikei_path[512];
        snprintf(chikei_path, sizeof(chikei_path), "%s/Hchikei.gp", s_asset_dir);
        if (!kassen_terrain_load(chikei_path)) {
            kassen_terrain_load("Hchikei.gp");
        }
    }

    if (defense) {
        kassen_begin_defense(&g_kassen, sc, from, to, officer);
    } else {
        kassen_begin(&g_kassen, sc, from, to, officer);
    }

    free_decoded_image(&s_battle_bg);
    if (!npk_decode(&s_hke_pack, g_kassen.bg, &s_battle_bg)) {
        fprintf(stderr, "[WARN] Hkeshiki.gp block %d unavailable\n", g_kassen.bg);
    }

    free_decoded_image(&s_battle_duel);
    s_battle_duel_key = -1;
    for (int i = 0; i < 2; i++) {
        free_decoded_image(&s_battle_kao[i]);
        int oid = (i == 0) ? g_kassen.attacker_officer
                           : g_kassen.defender_officer;
        if (oid >= 0) {
            decode_officer_portrait(oid, sc, kao_data, kao_size, offsets,
                                    &s_battle_kao[i]);
        }
    }

    g_battle_mode = true;
    g_battle_grid_mode = false;
    kassen_grid_init(&g_kassen_grid, &g_kassen);
    g_battle_finished_frame = -1;
    g_battle_frame = 0;
    printf("[KASSEN] begin%s from=%d to=%d officer=%d defender=%d "
           "att=%d def=%d defense=%d morale=%d/%d bg=%d\n",
           defense ? " (defence)" : "",
           from, to, g_kassen.attacker_officer, g_kassen.defender_officer,
           g_kassen.att_troops, g_kassen.def_troops, g_kassen.defense,
           g_kassen.att_morale, g_kassen.def_morale, g_kassen.bg);
    return true;
}

static void battle_leave(Scenario *sc) {
    if (!g_battle_mode) return;
    int to = g_kassen.to_castle;
    int from = g_kassen.from_castle;
    bool victory = g_kassen.victory;
    bool retreated = g_kassen.retreated;
    bool player_defends = g_kassen.player_defends;
    int defender_faction = (to >= 0 && to < sc->num_castles)
                               ? sc->castles[to].faction_id : -1;
    int victor_faction = (from >= 0 && from < sc->num_castles)
                             ? sc->castles[from].faction_id : -1;
    kassen_apply_result(&g_kassen, sc);

    // 子任务 9: a captured castle may yield the defender's heirloom.
    if (victory && !player_defends && defender_faction >= 0 &&
        defender_faction != victor_faction) {
        uint32_t seed = (uint32_t)(to * 131 + g_turn.year * 7 +
                                   g_turn.month * 13 + g_battle_frame);
        int item = treasure_seize(&g_turn.treasures, defender_faction,
                                  victor_faction, seed);
        if (item >= 0) {
            printf("[ITEM] seized item=%d faction %d -> %d (seed=%u)\n",
                   item, defender_faction, victor_faction, seed);
            if (victor_faction == g_turn.player_faction) {
                g_treasure_popup = item;
            }
        }
    }

    if (victory) {
        if (s_live_fmdrv && s_live_settings) {
            fmdrv_play_se(s_live_fmdrv, OPL2_SE_FANFARE, s_live_settings->se_enabled);
        }
        if (s_live_chronicle) {
            char clog[64];
            snprintf(clog, sizeof(clog), "Battle Victory C#%d", to);
            event_chronicle_add(s_live_chronicle, g_turn.year, g_turn.month, 1, clog);
        }
        int ev = event_match_castle_fall(to);
        if (ev >= 0) {
            g_queued_event = ev;
            printf("[EVENT] queued castle-fall event %d (castle %d)\n", ev, to);
        }
    }
    g_battle_mode = false;
    g_battle_finished_frame = -1;
    printf("[KASSEN] end to=%d victory=%d retreated=%d new_faction=%d "
           "troops=%d defense=%d unified=%d\n",
           to, victory ? 1 : 0, retreated ? 1 : 0, sc->castles[to].faction_id,
           sc->castles[to].troops, sc->castles[to].defense,
           kassen_is_unified(sc) ? 1 : 0);
    free_decoded_image(&s_battle_bg);
    free_decoded_image(&s_battle_duel);
    s_battle_duel_key = -1;
    free_decoded_image(&s_battle_kao[0]);
    free_decoded_image(&s_battle_kao[1]);
    kassen_units_free();
    kassen_terrain_free();
}

// One frame of battle input. Returns true when the caller should stop
// processing further (non-battle) input this frame.
static void battle_apply_command(Scenario *sc, KassenCommand cmd) {
    if (!g_battle_mode || cmd == KASSEN_CMD_NONE) return;
    if (s_live_fmdrv && s_live_settings) {
        fmdrv_play_se(s_live_fmdrv, (Opl2SeId)kassen_se_for_command(cmd), s_live_settings->se_enabled);
    }
    if (g_kassen.player_defends) {
        // Defensive battle: the AI attacker commits a tactic and the human's
        // garrison answers with the chosen command (both resolve this turn).
        kassen_defense_round(&g_kassen, sc, cmd);
    } else {
        kassen_command(&g_kassen, sc, cmd);
    }
    printf("[KASSEN] turn=%d cmd=%s att_loss=%d def_loss=%d "
           "att=%d def=%d defense=%d morale=%d/%d finished=%d\n",
           g_kassen.turn, kassen_command_ascii(cmd),
           g_kassen.last_att_loss, g_kassen.last_def_loss,
           g_kassen.att_troops, g_kassen.def_troops, g_kassen.defense,
           g_kassen.att_morale, g_kassen.def_morale,
           g_kassen.finished ? 1 : 0);
    if (g_kassen.finished) {
        printf("[KASSEN] result victory=%d retreated=%d att=%d def=%d defense=%d\n",
               g_kassen.victory ? 1 : 0, g_kassen.retreated ? 1 : 0,
               g_kassen.att_troops, g_kassen.def_troops, g_kassen.defense);
    }
}

// Map a 0..3 button slot to a command for the current battle perspective:
// attacking side keeps 退却 in slot 3, the garrison swaps it for 籠城.
static KassenCommand battle_slot_command(int slot) {
    static const KassenCommand def_map[4] = {
        KASSEN_CMD_CHARGE, KASSEN_CMD_VOLLEY, KASSEN_CMD_DUEL, KASSEN_CMD_HOLD
    };
    if (slot < 0 || slot > 3) return KASSEN_CMD_NONE;
    if (g_kassen.player_defends) return def_map[slot];
    return (KassenCommand)(KASSEN_CMD_CHARGE + slot);
}

static bool battle_input(Scenario *sc, const InputState *in, YphzKey key) {
    if (g_kassen.finished) {
        if (in->lbutton_pressed || in->rbutton_pressed ||
            key != YPHZ_KEY_NONE) {
            battle_leave(sc);
        }
        return true;
    }

    if (key == 'g' || key == 'G') {
        g_battle_grid_mode = !g_battle_grid_mode;
        return true;
    }
    if (g_battle_grid_mode) {
        int side = g_kassen.player_defends ? 1 : 0;
        if (key == YPHZ_KEY_LEFT || key == 'a' || key == 'A') {
            kassen_grid_move_unit(&g_kassen_grid, &g_kassen, g_kassen_grid.selected_unit, -1, 0);
        } else if (key == YPHZ_KEY_RIGHT || key == 'd' || key == 'D') {
            kassen_grid_move_unit(&g_kassen_grid, &g_kassen, g_kassen_grid.selected_unit, 1, 0);
        } else if (key == YPHZ_KEY_UP || key == 'w' || key == 'W') {
            kassen_grid_move_unit(&g_kassen_grid, &g_kassen, g_kassen_grid.selected_unit, 0, -1);
        } else if (key == YPHZ_KEY_DOWN || key == 's' || key == 'S') {
            kassen_grid_move_unit(&g_kassen_grid, &g_kassen, g_kassen_grid.selected_unit, 0, 1);
        } else if (key == YPHZ_KEY_TAB) {
            kassen_grid_select_next(&g_kassen_grid, side);
        } else if (key == 'f' || key == 'F') {
            kassen_grid_cycle_formation(&g_kassen_grid, g_kassen_grid.selected_unit);
        } else if (key == 'r' || key == 'R') {
            g_kassen_grid.realtime = !g_kassen_grid.realtime;
        } else if (key == YPHZ_KEY_1) {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_FIRE);
        } else if (key == YPHZ_KEY_2) {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_FEINT);
        } else if (key == YPHZ_KEY_3) {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_AGITATE);
        } else if (key == YPHZ_KEY_4) {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_SCATTER);
        } else if (key == '5') {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_LURE);
        } else if (key == '6') {
            kassen_grid_use_skill(&g_kassen_grid, &g_kassen, sc, g_kassen_grid.selected_unit, KASSEN_SKILL_HUNT_STRAGGLERS);
        } else if (key == YPHZ_KEY_ENTER || key == YPHZ_KEY_SPACE) {
            kassen_grid_ai_step(&g_kassen_grid, &g_kassen);
        } else if (key == YPHZ_KEY_ESCAPE) {
            g_battle_grid_mode = false;
        }
        return true;
    }

    KassenCommand cmd = KASSEN_CMD_NONE;
    if (key >= YPHZ_KEY_1 && key <= YPHZ_KEY_4) {
        cmd = battle_slot_command(key - YPHZ_KEY_1);
    } else if (key == YPHZ_KEY_ESCAPE) {
        cmd = g_kassen.player_defends ? KASSEN_CMD_HOLD : KASSEN_CMD_RETREAT;
    }
    if (in->lbutton_pressed && in->mouse_inside) {
        int h = battle_cmd_hit(in->mouse_x, in->mouse_y);
        if (h >= 0) cmd = battle_slot_command(h);
    }
    if (cmd != KASSEN_CMD_NONE) {
        battle_apply_command(sc, cmd);
    }
    return true;
}

static RawSpriteBank s_hground_bank = {0};
static RawSpriteBank s_hikuchi_bank = {0};
static RawSprite     s_hkei_sheet   = {0};
static RawSprite     s_mainanm_sheet = {0};
static RawSpriteBank s_haikei_bank   = {0};
static uint32_t      s_v21_anim_tick = 0;

static void render_battle(const Scenario *sc) {
    if (s_battle_bg.pixels) {
        hal_video_blit_indexed(0, 0, s_battle_bg.width, s_battle_bg.height,
                               s_battle_bg.pixels, s_battle_bg.width);
    } else {
        hal_video_clear(1);
    }

    const char *att_name = (g_kassen.attacker_officer >= 0)
        ? sc->officers[g_kassen.attacker_officer].full_name_sjis
        : sc->castles[g_kassen.from_castle].name_sjis;
    const char *def_name = (g_kassen.defender_officer >= 0)
        ? sc->officers[g_kassen.defender_officer].full_name_sjis
        : sc->castles[g_kassen.to_castle].name_sjis;

    // Side headers.
    char hdr[96];
    snprintf(hdr, sizeof(hdr), SJIS_ATT_SIDE " %s", att_name);
    hal_video_fill_rect(8, 22, 200, 18, 1);
    hal_video_draw_rect(8, 22, 200, 18, 6);
    hal_video_draw_text_sjis(14, 24, hdr, 7);

    snprintf(hdr, sizeof(hdr), SJIS_DEF_SIDE " %s", def_name);
    hal_video_fill_rect(432, 22, 200, 18, 1);
    hal_video_draw_rect(432, 22, 200, 18, 6);
    hal_video_draw_text_sjis(438, 24, hdr, 7);

    // Portraits.
    blit_portrait_frame(&s_battle_kao[0], 8, 44);
    blit_portrait_frame(&s_battle_kao[1], 504, 44);

    // Unit formations (子任务 10 part 2): the number of 16x16 sprites on each
    // side scales with the current troop count.
    kassen_units_draw(g_kassen.att_troops, g_kassen.def_troops,
                      g_kassen.attacker_officer, g_kassen.defender_officer);
    if (kassen_terrain_loaded()) {
        int tx = 0, ty = 0, tbonus = 0;
        uint8_t ttile = 0;
        kassen_get_battle_terrain(&g_kassen, &tx, &ty, &ttile, &tbonus);
        kassen_terrain_draw_minimap(290, 210, &g_kassen);
        if (s_hground_bank.count > 0) {
            int gidx = (int)(ttile % (uint8_t)s_hground_bank.count);
            const RawSprite *gt = &s_hground_bank.tiles[gidx];
            if (gt->pixels && gt->width == 48 && gt->height == 48) {
                hal_video_draw_rect(235, 209, 50, 50, 6);
                hal_video_blit_indexed(236, 210, 48, 48, gt->pixels, 48);
            }
        }
        char tinfo[64];
        snprintf(tinfo, sizeof(tinfo), "%s +%d%%",
                 kassen_terrain_name(ttile), tbonus);
        hal_video_fill_rect(288, 262, 88, 16, 1);
        hal_video_draw_text_sjis(290, 263, tinfo, 6);
    }

    // Troop / morale / defense readouts.
    char line[96];
    snprintf(line, sizeof(line), SJIS_TROOPS " %d", g_kassen.att_troops);
    hal_video_fill_rect(8, 208, 128, 16, 1);
    hal_video_draw_text_sjis(12, 209, line, 7);
    draw_bar(8, 226, 128, 10, g_kassen.att_troops, 600, 4);
    snprintf(line, sizeof(line), SJIS_MORALE " %d", g_kassen.att_morale);
    hal_video_draw_text_sjis(8, 240, line, 6);

    snprintf(line, sizeof(line), SJIS_TROOPS " %d", g_kassen.def_troops);
    hal_video_fill_rect(504, 208, 128, 16, 1);
    hal_video_draw_text_sjis(508, 209, line, 7);
    draw_bar(504, 226, 128, 10, g_kassen.def_troops, 600, 3);
    snprintf(line, sizeof(line), SJIS_MORALE " %d", g_kassen.def_morale);
    hal_video_draw_text_sjis(504, 240, line, 6);
    snprintf(line, sizeof(line), SJIS_DEFENSE " %d", g_kassen.defense);
    hal_video_draw_text_sjis(504, 254, line, 6);

    if (s_hkei_sheet.pixels && s_hkei_sheet.width >= 48 && s_hkei_sheet.height >= 48) {
        hal_video_draw_rect(163, 43, 50, 50, 6);
        hal_video_blit_indexed(164, 44, 48, 48, s_hkei_sheet.pixels, s_hkei_sheet.width);
    }

    // Turn counter.
    snprintf(line, sizeof(line), SJIS_KASSEN " T%d %s", g_kassen.turn + 1, kassen_siege_stage_name(g_kassen.siege_stage));
    hal_video_fill_rect(216, 4, 208, 16, 1);
    hal_video_draw_rect(216, 4, 208, 16, 6);
    hal_video_draw_text_sjis(272, 5, line, 7);

    // Battle log over the dark centre of the scenery.
    hal_video_fill_rect(176, 168, 288, 104, 1);
    hal_video_draw_rect(176, 168, 288, 104, 6);
    hal_video_draw_rect(178, 170, 284, 100, 7);
    for (int i = 0; i < g_kassen.log_count; i++) {
        hal_video_draw_text_sjis(186, 176 + i * 18, g_kassen.log[i], 7);
    }

    // Command buttons (slot 3 is 退却 for the attacker, 籠城 for the garrison).
    for (int i = 0; i < 4; i++) {
        KassenCommand cmd = battle_slot_command(i);
        int x = BATTLE_CMD_X + i * (BATTLE_CMD_W + BATTLE_CMD_GAP);
        hal_video_fill_rect(x, BATTLE_CMD_Y, BATTLE_CMD_W, BATTLE_CMD_H, 1);
        hal_video_draw_rect(x, BATTLE_CMD_Y, BATTLE_CMD_W, BATTLE_CMD_H, 6);
        hal_video_draw_rect(x + 2, BATTLE_CMD_Y + 2,
                            BATTLE_CMD_W - 4, BATTLE_CMD_H - 4, 7);
        char label[64];
        snprintf(label, sizeof(label), "%d %s", i + 1, kassen_command_name(cmd));
        hal_video_draw_text_sjis(x + 12, BATTLE_CMD_Y + 7, label, 7);
    }

    // Duel close-up overlay.
    battle_ensure_duel();
    if (g_kassen.duel_active && s_battle_duel.pixels) {
        int w = s_battle_duel.width;
        int h = s_battle_duel.height;
        int x = (PC98_WIDTH - w) / 2;
        int y = (PC98_HEIGHT - h) / 2 - 24;
        hal_video_fill_rect(x - 3, y - 3, w + 6, h + 6, 1);
        hal_video_draw_rect(x - 3, y - 3, w + 6, h + 6, 6);
        hal_video_blit_indexed(x, y, w, h, s_battle_duel.pixels, w);
        if (s_hikuchi_bank.count > 0) {
            int df = kassen_duel_anim_frame((KassenDuelBranch)g_kassen.duel_branch,
                                            s_v21_anim_tick, s_hikuchi_bank.count);
            const RawSprite *ds = &s_hikuchi_bank.tiles[df];
            if (ds->pixels && ds->width == 80 && ds->height == 48) {
                hal_video_blit_transparent(x + w - 84, y + h - 52, 80, 48,
                                           ds->pixels, 80, 0);
            }
        }
        char banner[64];
        snprintf(banner, sizeof(banner), SJIS_DUEL "[%s] %s " SJIS_VICTORY,
                 kassen_duel_branch_name((KassenDuelBranch)g_kassen.duel_branch),
                 g_kassen.duel_winner == 0 ? SJIS_ATT_SIDE : SJIS_DEF_SIDE);
        hal_video_fill_rect(x, y + h + 4, w, 20, 1);
        hal_video_draw_rect(x, y + h + 4, w, 20, 7);
        hal_video_draw_text_sjis(x + 10, y + h + 7, banner, 6);
    }

    s_v21_anim_tick++;

    if (g_battle_grid_mode && g_kassen_grid.active) {
        if (g_kassen_grid.realtime && !g_kassen.finished) {
            kassen_grid_rt_tick(&g_kassen_grid, &g_kassen);
        }
        kassen_grid_render_textured(160, 80, &g_kassen_grid, &g_kassen, &s_hground_bank);
    }

    // Result overlay.
    if (g_kassen.finished) {
        int w = 400, h = 190;
        int x = (PC98_WIDTH - w) / 2;
        int y = (PC98_HEIGHT - h) / 2 - 24;
        hal_video_fill_rect(x, y, w, h, 1);
        hal_video_draw_rect(x, y, w, h, 6);
        hal_video_draw_rect(x + 2, y + 2, w - 4, h - 4, 7);

        const char *title;
        bool player_wins;
        if (g_kassen.player_defends) {
            // The human holds the castle: the assault failing is a victory.
            player_wins = !g_kassen.victory;
            title = g_kassen.victory ? SJIS_DEFEAT : SJIS_VICTORY;
        } else {
            player_wins = g_kassen.victory;
            title = g_kassen.victory ? SJIS_VICTORY
                  : (g_kassen.retreated ? SJIS_RETREAT : SJIS_DEFEAT);
        }
        hal_video_draw_text_sjis(x + 20, y + 16, title, player_wins ? 6 : 3);
        hal_video_draw_rect(x + 16, y + 40, w - 32, 1, 7);

        char l1[128], l2[128], l3[128];
        snprintf(l1, sizeof(l1), SJIS_ATT_SIDE "  %s  " SJIS_TROOPS " %d",
                 att_name, g_kassen.att_troops);
        snprintf(l2, sizeof(l2), SJIS_DEF_SIDE "  %s  " SJIS_TROOPS " %d",
                 def_name, g_kassen.def_troops);
        snprintf(l3, sizeof(l3), SJIS_DEFENSE " %d", g_kassen.defense);
        hal_video_draw_text_sjis(x + 24, y + 52, l1, 7);
        hal_video_draw_text_sjis(x + 24, y + 76, l2, 7);
        hal_video_draw_text_sjis(x + 24, y + 100, l3, 6);

        if (g_kassen.victory && kassen_is_unified(sc)) {
            hal_video_draw_text_sjis(x + 24, y + 128, SJIS_UNIFIED, 6);
        }
        hal_video_draw_text_sjis(x + 24, y + h - 28,
                                 "CLICK / ANY KEY", 6);
    }
}

// ASCII command name for headless logs.
static const char* turn_cmd_ascii(TurnCommand cmd) {
    return turn_command_ascii(cmd);
}

static void print_ai_report(const AiReport *rep) {
    for (int i = 0; i < rep->log_count; i++) {
        printf("[AI] %s\n", rep->log[i]);
    }
}

#define SJIS_AI_TITLE    "\x8f\x94\x90\xa8\x97\xcd\x93\xae\x90\xc3" // 諸勢力動静
#define SJIS_AI_DOMESTIC "\x93\xe0\x90\xad"                          // 内政
#define SJIS_AI_ATTACK   "\x90\x4e\x8d\x55"                          // 侵攻
#define SJIS_AI_CAPTURE  "\x97\x8e\x8f\xe9"                          // 落城

static void build_ai_summary(const AiReport *rep, char *dst, size_t n) {
    snprintf(dst, n, "%s\n%s %d   %s %d   %s %d",
             SJIS_AI_TITLE, SJIS_AI_DOMESTIC, rep->domestic,
             SJIS_AI_ATTACK, rep->attacks, SJIS_AI_CAPTURE, rep->captures);
}

// ---------------------------------------------------------------------------
// 子任务 12: UTF-8 / Simplified Chinese text dumps
// ---------------------------------------------------------------------------

static void dump_officer_table(const Scenario *sc) {
    printf("[OFFICERS] scenario=%d date=%d/%d officers=%d castles=%d lang=%s\n",
           sc->scenario_idx + 1, sc->year, sc->month,
           sc->num_officers, sc->num_castles, encoding_lang_code());

    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        char name[256], kana[256], faction[128], castle[128];

        encoding_sjis_to_display(o->full_name_sjis, name, sizeof(name));

        const FactionDef *f = (o->faction_id >= 0) ? scenario_get_faction(o->faction_id) : NULL;
        encoding_sjis_to_display(f ? f->name_sjis : "", faction, sizeof(faction));

        const ScenarioCastle *cs = (o->castle_id >= 0 && o->castle_id < sc->num_castles)
                                       ? &sc->castles[o->castle_id] : NULL;
        encoding_sjis_to_display(cs ? cs->name_sjis : "", castle, sizeof(castle));

        char kana_sjis[64];
        snprintf(kana_sjis, sizeof(kana_sjis), "%s %s", o->family_kana, o->given_kana);
        encoding_sjis_to_display(kana_sjis, kana, sizeof(kana));

        printf(" %03d name=%s", i, name);
        if (!encoding_is_zh()) printf(" kana=%s", kana);
        printf(" faction=%d(%s) castle=%d(%s) age=%d lead=%d war=%d int=%d"
               " pol=%d cha=%d loyalty=%d troops=%d active=%d\n",
               o->faction_id, faction, o->castle_id, castle, o->age,
               o->lead, o->war, o->intel, o->politics, o->charm, o->loyalty,
               o->troops, o->is_active ? 1 : 0);
    }

    printf("[CASTLES] count=%d lang=%s\n", sc->num_castles, encoding_lang_code());
    for (int i = 0; i < sc->num_castles; i++) {
        const ScenarioCastle *cs = &sc->castles[i];
        char name[128], kana[128], faction[128], lord[256], circuit[128], conns[64];

        encoding_sjis_to_display(cs->name_sjis, name, sizeof(name));
        encoding_sjis_to_display(cs->kana, kana, sizeof(kana));

        const FactionDef *f = (cs->faction_id >= 0) ? scenario_get_faction(cs->faction_id) : NULL;
        encoding_sjis_to_display(f ? f->name_sjis : "", faction, sizeof(faction));

        if (cs->lord_officer_id >= 0 && cs->lord_officer_id < sc->num_officers) {
            encoding_sjis_to_display(sc->officers[cs->lord_officer_id].full_name_sjis,
                                     lord, sizeof(lord));
        } else {
            snprintf(lord, sizeof(lord), "-");
        }
        encoding_sjis_to_display(scenario_get_circuit_name(cs->circuit_id),
                                 circuit, sizeof(circuit));

        conns[0] = '\0';
        size_t used = 0;
        for (int k = 0; k < cs->num_conns && used + 8 < sizeof(conns); k++) {
            int w = snprintf(conns + used, sizeof(conns) - used, "%s%d",
                             k ? "," : "", cs->conns[k]);
            if (w < 0) break;
            used += (size_t)w;
        }
        if (cs->num_conns == 0) snprintf(conns, sizeof(conns), "-");

        printf(" %03d name=%s", i, name);
        if (!encoding_is_zh()) printf(" kana=%s", kana);
        printf(" faction=%d(%s) lord=%d(%s) circuit=%d(%s) x=%d y=%d"
               " rice=%d gold=%d troops=%d defense=%d morale=%d training=%d conns=%s\n",
               cs->faction_id, faction, cs->lord_officer_id, lord, cs->circuit_id,
               circuit, cs->map_x, cs->map_y, cs->rice, cs->gold, cs->troops,
               cs->defense, cs->morale, cs->training, conns);
    }
    printf("[OFFICERS] done officers=%d castles=%d\n",
           sc->num_officers, sc->num_castles);
}

static void dump_message_table(const MessageFile *msgs) {
    int total = 0;
    for (int e = 0; e < msgs->num_entries; e++) total += message_string_count(msgs, e);
    printf("[MSG] entries=%d strings=%d lang=%s\n",
           msgs->num_entries, total, encoding_lang_code());

    for (int e = 0; e < msgs->num_entries; e++) {
        int n = message_string_count(msgs, e);
        for (int i = 0; i < n; i++) {
            char sjis[1024];
            char text[3072];
            sjis[0] = '\0';
            message_get_text(msgs, e, i, sjis, sizeof(sjis));
            encoding_sjis_to_display(sjis, text, sizeof(text));
            for (char *q = text; *q; q++) {
                if (*q == '\n') *q = ' '; // keep one dump line per string
            }
            printf("[MSG %d:%04d] %s\n", e, i, text);
        }
    }
    printf("[MSG] done entries=%d strings=%d\n", msgs->num_entries, total);
}

static void dump_code_table(const char *which) {
    static const struct { const char *name; uint16_t probe; } probes[] = {
        { "koei", 0xD19F },  // KOEI code for 鎌; cp932 would use 0x8A99
        { "gbk",  0xB0A1 },  // GBK 啊
        { "big5", 0xA440 },  // Big5 一
    };
    bool found = false;
    for (int i = 0; i < encoding_table_count(); i++) {
        const EncodingTableInfo *info = encoding_table_info(i);
        if (!info) continue;
        if (strcmp(which, "all") != 0 && strcmp(which, info->name) != 0) continue;
        found = true;
        printf("[TABLE] name=%s path=%s source=%s lines=%u entries=%u"
               " skipped=%u loaded=%d\n",
               info->name, info->path, info->source_encoding,
               info->lines, info->entries, info->skipped, info->loaded ? 1 : 0);
        if (!info->loaded) continue;

        uint16_t probe = 0;
        for (size_t k = 0; k < sizeof(probes) / sizeof(probes[0]); k++) {
            if (strcmp(probes[k].name, info->name) == 0) probe = probes[k].probe;
        }
        if (probe != 0) {
            uint32_t cp = encoding_table_lookup(info->name, probe);
            char u8[8] = {0};
            if (cp != 0) encoding_utf8_encode(cp, u8, sizeof(u8));
            printf("[TABLE] probe=0x%04X cp=U+%04X char=%s\n",
                   probe, cp, cp ? u8 : "?");
        }
    }
    if (!found) {
        fprintf(stderr, "[WARN] unknown --dump-code-table '%s' (koei|gbk|big5|all)\n",
                which);
    }
}

// ---------------------------------------------------------------------------
// 子任务 13: remaining containers and raw assets
// ---------------------------------------------------------------------------

// Resolve `name` against the asset directory first, then the current directory.
static bool resolve_asset_file(const char *name, char *out, size_t out_size) {
    if (!name || !out || out_size == 0) return false;
    snprintf(out, out_size, "%s/%s", s_asset_dir, name);
    if (file_exists(out)) return true;
    snprintf(out, out_size, "%s", name);
    return file_exists(out);
}

static void dump_pack_file(const char *file) {
    char path[512];
    if (!resolve_asset_file(file, path, sizeof(path))) {
        fprintf(stderr, "[WARN] --dump-packs: cannot open '%s'\n", file);
        return;
    }

    NpkFile pack = {0};
    if (!npk_load_path(&pack, path)) {
        fprintf(stderr, "[WARN] --dump-packs: no NPK016 block in '%s'\n", file);
        return;
    }

    printf("[PACK] file=%s size=%zu blocks=%d\n", file, pack.size, pack.count);
    size_t total = 0;
    for (int i = 0; i < pack.count; i++) {
        uint16_t w = 0, h = 0;
        size_t block_size = 0;
        npk_block_info(&pack, i, &w, &h, &block_size);
        total += block_size;
        printf("[PACK]  %03d off=0x%06zx size=%zu dims=%ux%u\n",
               i, pack.offsets[i], block_size, w, h);
    }
    printf("[PACK] done file=%s blocks=%d payload=%zu\n", file, pack.count, total);
    npk_free(&pack);
}

static void dump_packs(const char *which) {
    if (strcmp(which, "all") == 0) {
        dump_pack_file("Opendat.gp");
        dump_pack_file("Enddat.gp");
        return;
    }
    dump_pack_file(which);
}

static void dump_disk_labels(void) {
    for (int i = 1; i <= 5; i++) {
        char name[32];
        snprintf(name, sizeof(name), "Disk-%d.gp", i);

        size_t size = 0;
        uint8_t *data = load_file(name, &size);
        if (!data) {
            printf("[DISK] file=%s status=missing\n", name);
            continue;
        }

        // The files are an 18 byte DOS volume label: cp932 text + CR + NULs.
        char sjis[64];
        size_t n = 0;
        while (n < size && n + 1 < sizeof(sjis) &&
               data[n] != '\r' && data[n] != '\n' && data[n] != '\0') {
            sjis[n] = (char)data[n];
            n++;
        }
        sjis[n] = '\0';

        char utf8[192];
        encoding_sjis_to_display(sjis, utf8, sizeof(utf8));
        printf("[DISK] file=%s size=%zu label=\"%s\"\n", name, size, utf8);
        free(data);
    }
}

static void dump_chikei(void) {
    size_t size = 0;
    uint8_t *data = load_file("Hchikei.gp", &size);
    if (!data) {
        fprintf(stderr, "[WARN] --dump-chikei: cannot open Hchikei.gp\n");
        return;
    }
    if (size < CHIKEI_GRID_BYTES) {
        fprintf(stderr, "[WARN] --dump-chikei: %zu bytes, expected >= %d\n",
                size, CHIKEI_GRID_BYTES);
        free(data);
        return;
    }

    int counts[256] = {0};
    for (int i = 0; i < CHIKEI_GRID_BYTES; i++) counts[data[i]]++;

    int ids = 0;
    for (int i = 0; i < 256; i++) {
        if (counts[i] > 0) ids++;
    }

    size_t formation = size - CHIKEI_GRID_BYTES;
    printf("[CHIKEI] file=Hchikei.gp size=%zu grid=%dx%d formation=%zuB ids=%d\n",
           size, CHIKEI_GRID_W, CHIKEI_GRID_H, formation, ids);

    printf("[CHIKEI] id counts:");
    for (int i = 0; i < 256; i++) {
        if (counts[i] > 0) printf(" %d=%d", i, counts[i]);
    }
    printf("\n");

    char row[CHIKEI_GRID_W + 1];
    for (int y = 0; y < CHIKEI_GRID_H; y++) {
        const uint8_t *src = data + y * CHIKEI_GRID_W;
        for (int x = 0; x < CHIKEI_GRID_W; x++) {
            row[x] = (src[x] < 16) ? "0123456789ABCDEF"[src[x]] : '?';
        }
        row[CHIKEI_GRID_W] = '\0';
        printf("[CHIKEI] row %02d %s\n", y, row);
    }

    if (formation > 0) {
        printf("[CHIKEI] formation:");
        for (size_t i = 0; i < formation; i++) {
            printf(" %02X", data[CHIKEI_GRID_BYTES + i]);
        }
        printf("\n");
    }
    free(data);
}


// ---------------------------------------------------------------------------
// 子任务 14: headless + interactive testbench actions.
// The context bundles the few locals of main() the actions need, so the same
// code path is used by --testbench-action and by the F2 overlay.
// ---------------------------------------------------------------------------

typedef struct {
    Scenario       *sc;
    TurnState      *ts;
    const char     *snd_path;
    const char     *data_dir;
    MessageFile    *msgs;
    const uint8_t  *kao_data;
    size_t          kao_size;
    const uint32_t *officer_offsets;
    MovieState     *movie;
    int            *cur_castle;
    int            *cur_officer;
    int            *cur_scenario;
    int            *player_faction;
    bool           *show_dialog;
    bool           *dlg_custom;
    int            *dlg_officer;
    char           *dlg_text;
    size_t          dlg_size;
    ImageDecoded   *dlg_kao;
    ImageDecoded   *cur_kao;
} TestbenchCtx;

static int tb_first_castle(const Scenario *sc, int faction) {
    if (!sc) return 0;
    for (int i = 0; i < sc->num_castles; i++) {
        if (sc->castles[i].faction_id == faction) return i;
    }
    return 0;
}

static int tb_adjacent_enemy(const Scenario *sc, int castle, int faction) {
    if (!sc || castle < 0 || castle >= sc->num_castles) return -1;
    for (int k = 0; k < sc->castles[castle].num_conns; k++) {
        int cc = sc->castles[castle].conns[k];
        if (cc >= 0 && cc < sc->num_castles &&
            sc->castles[cc].faction_id != faction) {
            return cc;
        }
    }
    return -1;
}

static TurnCommand tb_command_for_action(int action) {
    switch (action) {
        case HUD_TB_DEVELOP:        return TURN_CMD_DEVELOP;
        case HUD_TB_RECRUIT:        return TURN_CMD_RECRUIT;
        case HUD_TB_TAX:            return TURN_CMD_TAX;
        case HUD_TB_DIPLOMACY:      return TURN_CMD_DIPLOMACY;
        case HUD_TB_ESPIONAGE:      return TURN_CMD_ENTICE;
        case HUD_TB_RECRUIT_OFFICER:return TURN_CMD_RECRUIT_OFFICER;
        default:                    return TURN_CMD_NONE;
    }
}

static void tb_run_battle(TestbenchCtx *c, int action) {
    Scenario *sc = c->sc;
    TurnState *ts = c->ts;
    int castle = *c->cur_castle;
    if (castle < 0 || castle >= sc->num_castles) castle = 0;

    int from = castle;
    int to = -1;
    bool defense = (action == HUD_TB_DEFEND);

    if (defense) {
        int enemy = tb_adjacent_enemy(sc, castle, ts->player_faction);
        if (enemy < 0) {
            // Deterministic fallback for the standard map: 伊豆 -> 鎌倉.
            from = 29;
            to = 30;
        } else {
            from = enemy;
            to = castle;
        }
    } else {
        int targets[MAX_CASTLE_CONNS];
        int n = kassen_list_targets(sc, castle, ts->player_faction,
                                    targets, MAX_CASTLE_CONNS);
        to = (n > 0) ? targets[0] : -1;
        if (to < 0) {
            if (castle == 30) to = 29;
            else if (castle == 29) to = 30;
            else to = -1;
        }
        if (to < 0) {
            printf("[TESTBENCH] ATTACK castle=%d no_adjacent_enemy\n", castle);
            return;
        }
    }

    int officer = turn_find_attack_officer(sc, ts, from);
    if (officer < 0) officer = sc->castles[from].lord_officer_id;

    if (action == HUD_TB_AUTO_RESOLVE) {
        KassenState ks;
        memset(&ks, 0, sizeof(ks));
        bool win = kassen_auto_resolve(sc, from, to, officer, &ks);
        printf("[TESTBENCH] AUTO from=%d to=%d officer=%d victory=%d "
               "new_faction=%d\n", from, to, officer, win ? 1 : 0,
               sc->castles[to].faction_id);
        *c->cur_castle = to;
        return;
    }

    if (!battle_enter(sc, from, to, officer, c->kao_data, c->kao_size,
                      c->officer_offsets, defense)) {
        printf("[TESTBENCH] BATTLE failed from=%d to=%d\n", from, to);
        return;
    }
    if (officer >= 0) ts->acted[officer] = 1;
    *c->cur_castle = to;

    if (action == HUD_TB_DUEL || action == HUD_TB_GRAPPLE) {
        g_kassen.duel_active = true;
        g_kassen.duel_bg = (action == HUD_TB_DUEL) ? 1 : 0;
        g_kassen.duel_winner = 0;
        printf("[TESTBENCH] %s bg=%s\n",
               action == HUD_TB_DUEL ? "DUEL" : "GRAPPLE",
               action == HUD_TB_DUEL ? "Hikback" : "Hkumi");
    } else {
        printf("[TESTBENCH] %s from=%d to=%d officer=%d\n",
               defense ? "DEFEND" : "ATTACK", from, to, officer);
    }
}

static void run_testbench_action(TestbenchCtx *c, int action) {
    if (!c || !c->sc || !c->ts) return;
    Scenario *sc = c->sc;
    TurnState *ts = c->ts;
    int castle = *c->cur_castle;

    if (action >= HUD_TB_EVENT_BASE && action < HUD_TB_EVENT_BASE + 100) {
        int idx = action - HUD_TB_EVENT_BASE;
        if (idx >= 0 && idx < event_count()) {
            event_enter(idx, c->msgs);
            printf("[TESTBENCH] EVENT index=%d\n", idx);
        }
        return;
    }
    if (action >= HUD_TB_SCENARIO_BASE && action < HUD_TB_SCENARIO_BASE + 100) {
        int idx = action - HUD_TB_SCENARIO_BASE;
        if (idx < 0 || idx >= MAX_SCENARIOS) return;
        if (scenario_load(c->snd_path, idx, sc)) {
            *c->cur_scenario = idx;
            int f = ts->player_faction;
            if (scenario_faction_leader(sc, f) < 0) f = 0;
            turn_init(ts, sc, f);
            *c->player_faction = f;
            if (*c->cur_officer < 0 || *c->cur_officer >= sc->num_officers) {
                *c->cur_officer = scenario_faction_leader(sc, f);
                if (*c->cur_officer < 0) *c->cur_officer = 0;
            }
            *c->cur_castle = tb_first_castle(sc, f);
            refresh_officer_portrait(*c->cur_officer, sc, c->kao_data,
                                     c->kao_size, c->officer_offsets,
                                     c->cur_kao);
            printf("[TESTBENCH] SCENARIO %d castles=%d faction=%d castle=%d\n",
                   idx + 1, sc->num_castles, f, *c->cur_castle);
        }
        return;
    }
    if (action >= HUD_TB_FACTION_BASE && action < HUD_TB_FACTION_BASE + 100) {
        int f = action - HUD_TB_FACTION_BASE;
        if (f < 0 || f >= MAX_FACTIONS) return;
        ts->player_faction = f;
        *c->player_faction = f;
        *c->cur_castle = tb_first_castle(sc, f);
        int leader = scenario_faction_leader(sc, f);
        if (leader >= 0) *c->cur_officer = leader;
        if (*c->cur_officer < 0 || *c->cur_officer >= sc->num_officers) {
            *c->cur_officer = 0;
        }
        refresh_officer_portrait(*c->cur_officer, sc, c->kao_data,
                                 c->kao_size, c->officer_offsets, c->cur_kao);
        printf("[TESTBENCH] FACTION %d castle=%d officer=%d\n",
               f, *c->cur_castle, *c->cur_officer);
        return;
    }

    switch (action) {
        case HUD_TB_MAX_RESOURCES:
            turn_cheat_max(ts, sc, castle);
            printf("[TESTBENCH] MAX castle=%d gold=%d rice=%d troops=%d "
                   "morale=%d defense=%d\n", castle,
                   sc->castles[castle].gold, sc->castles[castle].rice,
                   sc->castles[castle].troops, sc->castles[castle].morale,
                   sc->castles[castle].defense);
            return;
        case HUD_TB_RESET_ACTIONS:
            turn_cheat_reset_actions(ts);
            printf("[TESTBENCH] RESET actions=0\n");
            return;
        case HUD_TB_MOVIE_OPEN:
        case HUD_TB_MOVIE_END: {
            int kind = (action == HUD_TB_MOVIE_OPEN) ? MOVIE_KIND_OPEN
                                                    : MOVIE_KIND_END;
            if (movie_start(c->movie, kind, true, c->data_dir)) {
                g_last_movie_bank = -1;
                printf("[TESTBENCH] MOVIE file=%s\n",
                       movie_pack_name(kind));
            }
            return;
        }
        case HUD_TB_ATTACK:
        case HUD_TB_DEFEND:
        case HUD_TB_DUEL:
        case HUD_TB_GRAPPLE:
        case HUD_TB_AUTO_RESOLVE:
            tb_run_battle(c, action);
            return;
        default:
            break;
    }

    TurnCommand cmd = tb_command_for_action(action);
    if (cmd == TURN_CMD_NONE) return;
    TurnResult r;
    memset(&r, 0, sizeof(r));
    turn_run_command(ts, sc, castle, cmd, &r);
    printf("[TESTBENCH] CMD %s castle=%d officer=%d ok=%d "
           "gold=%+d rice=%+d troops=%+d morale=%+d\n",
           turn_command_ascii(cmd), castle, r.officer_id, r.ok ? 1 : 0,
           r.d_gold, r.d_rice, r.d_troops, r.d_morale);
    if (r.ok && c->show_dialog) {
        show_turn_result(&r, c->show_dialog, c->dlg_custom, c->dlg_officer,
                         c->dlg_text, c->dlg_size, c->dlg_kao, sc,
                         c->kao_data, c->kao_size, c->officer_offsets);
    }
}

static int tb_parse_action(const char *name) {
    if (!name) return HUD_TB_NONE;
    static const struct { const char *n; int a; } map[] = {
        {"develop", HUD_TB_DEVELOP}, {"recruit", HUD_TB_RECRUIT},
        {"tax", HUD_TB_TAX}, {"diplomacy", HUD_TB_DIPLOMACY},
        {"espionage", HUD_TB_ESPIONAGE}, {"entice", HUD_TB_ESPIONAGE},
        {"officer", HUD_TB_RECRUIT_OFFICER},
        {"max", HUD_TB_MAX_RESOURCES}, {"reset", HUD_TB_RESET_ACTIONS},
        {"attack", HUD_TB_ATTACK}, {"defend", HUD_TB_DEFEND},
        {"duel", HUD_TB_DUEL}, {"grapple", HUD_TB_GRAPPLE},
        {"auto", HUD_TB_AUTO_RESOLVE},
        {"movie-open", HUD_TB_MOVIE_OPEN}, {"movie-end", HUD_TB_MOVIE_END}
    };
    for (size_t i = 0; i < sizeof(map) / sizeof(map[0]); i++) {
        if (strcmp(name, map[i].n) == 0) return map[i].a;
    }
    if (strncmp(name, "event", 5) == 0) {
        int idx = atoi(name + 5);
        if (idx >= 0 && idx < event_count()) return HUD_TB_EVENT_BASE + idx;
    }
    if (strncmp(name, "scenario", 8) == 0) {
        int idx = atoi(name + 8);
        if (idx >= 1 && idx <= MAX_SCENARIOS) {
            return HUD_TB_SCENARIO_BASE + (idx - 1);
        }
    }
    if (strncmp(name, "faction", 7) == 0) {
        int f = atoi(name + 7);
        if (f >= 0 && f < MAX_FACTIONS) return HUD_TB_FACTION_BASE + f;
    }
    return HUD_TB_NONE;
}

static void v9_selftest_run(void) {
    ScenarioCastle c;
    memset(&c, 0, sizeof(c));

    c.rice = 500; c.gold = 100;
    castle_set_gold_bounded(&c, 800);
    printf("[V9] gold_set=%d\n", c.gold);

    c.rice = 500; c.gold = 400;
    castle_sub_gold(&c, 100);
    printf("[V9] gold_sub=%d\n", c.gold);

    c.rice = 1000; c.gold = 500;
    castle_calc_53c4(&c, 150);
    printf("[V9] rule53c4=%d\n", c.gold);
    c.gold = 100;
    castle_calc_53c4(&c, 150);
    printf("[V9] rule53c4_low=%d\n", c.gold);

    c.troops = 1200;
    castle_set_troops(&c, c.troops);
    printf("[V9] troops_set=%d\n", c.troops);
    castle_add_troops(&c, 20);
    printf("[V9] troops_add=%d\n", c.troops);
    castle_sub_troops(&c, 1000);
    printf("[V9] troops_sub=%d\n", c.troops);

    c.training = 120;
    castle_set_training(&c, c.training);
    printf("[V9] training_set=%d\n", c.training);
    castle_add_training(&c, 10);
    printf("[V9] training_add=%d\n", c.training);
    castle_sub_training(&c, 200);
    printf("[V9] training_sub=%d\n", c.training);

    c.defense = 300; c.morale = 250;
    castle_add_morale_capped_by_def(&c, 100);
    printf("[V9] morale_defcap=%d\n", c.morale);
    castle_sub_morale(&c, 100);
    printf("[V9] morale_sub=%d\n", c.morale);
    castle_set_morale(&c, 1200);
    printf("[V9] morale_set=%d\n", c.morale);

    printf("[V9] officer1887=%d\n",
           officer_same_location_1887(1, 2, 2, 9) ? 1 : 0);
    uint16_t bits = officer_status_bits_set_1957(0x0008, 0x0010);
    printf("[V9] status_bits=0x%04X test=%d clear=0x%04X test2=%d\n",
           bits, officer_status_bits_test_1999(bits, 0x0010) ? 1 : 0,
           officer_status_bits_clear_1977(bits, 0x0010),
           officer_status_bits_test_1999(
               officer_status_bits_clear_1977(bits, 0x0010), 0x0010) ? 1 : 0);

    int size = 0;
    const uint8_t *tpl = kassen_original_template(0, &size);
    printf("[V9] templates count=%d size=%d first=%02x%02x%02x%02x\n",
           KASSEN_ORIGINAL_TEMPLATE_COUNT, size,
           tpl ? tpl[0] : 0, tpl ? tpl[1] : 0,
           tpl ? tpl[2] : 0, tpl ? tpl[3] : 0);

    printf("[V9] decay0=%d decay5=%d decay10=%d\n",
           kassen_original_low_troop_decay(100, 0),
           kassen_original_low_troop_decay(100, 5),
           kassen_original_low_troop_decay(100, 10));

    KassenOriginalUnit units[10];
    memset(units, 0, sizeof(units));
    units[0].status = 1; units[0].troops = 10; units[0].hp = 11;
    units[1].status = 1; units[1].troops = 20; units[1].hp = 22;
    units[5].status = 1; units[5].troops = 30; units[5].hp = 33;
    printf("[V9] side_avg=%d reserve_hp=%d\n",
           kassen_original_side_average_troops(units, 10),
           kassen_original_side_reserve_hp(units, 10));

    KassenOriginalUnit actor;
    memset(&actor, 0, sizeof(actor));
    actor.side = 0; actor.type = 1; actor.leader_type = 1;
    actor.action = 1; actor.status = 1; actor.hp = 100;
    actor.stat31 = 100; actor.stat42 = 100;
    KassenOriginalUnit target = actor;
    target.side = 1; target.action = 5; target.hp = 100;
    target.stat31 = 0; target.stat42 = 0;
    int power[2] = {100, 100};
    uint32_t rng = 1;
    printf("[V9] target_choice=%d\n",
           kassen_original_target_choice(&actor, &target, 1, power, &rng) ? 1 : 0);
}

// ---------------------------------------------------------------------------
// V10 self-test: distance / nearest-castle ports and the 0x22856 selector.
// Uses a synthetic 39-castle graph so the expected byte distances are fixed;
// an optional real-Sndata block prints values for the shipped scenario.
// ---------------------------------------------------------------------------

static void v10_link(Scenario *sc, int a, int b) {
    if (a < 0 || a >= MAX_CASTLES || b < 0 || b >= MAX_CASTLES) return;
    ScenarioCastle *ca = &sc->castles[a];
    ScenarioCastle *cb = &sc->castles[b];
    if (ca->num_conns < 8 && cb->num_conns < 8) {
        ca->conns[ca->num_conns++] = b;
        cb->conns[cb->num_conns++] = a;
    }
}

static void v10_castle(Scenario *sc, int id, int faction, int officers) {
    sc->castles[id].faction_id = faction;
    for (int i = 0; i < officers; i++) {
        if (sc->num_officers >= MAX_OFFICERS) return;
        ScenarioOfficer *o = &sc->officers[sc->num_officers];
        memset(o, 0, sizeof(*o));
        o->id = sc->num_officers;
        o->castle_id = id;
        o->faction_id = faction;
        o->is_active = true;
        sc->num_officers++;
    }
}

static int v10_score_stub(const Scenario *sc, int castle_id, void *user) {
    (void)sc;
    const int *ids = (const int *)user;
    if (castle_id == ids[0]) return 10;
    if (castle_id == ids[1]) return 5;
    return 0;
}

static void v10_selftest_run(void) {
    static Scenario sc;
    memset(&sc, 0, sizeof(sc));
    sc.num_castles = MAX_CASTLES;
    for (int i = 0; i < MAX_CASTLES; i++) {
        sc.castles[i].id = i;
        sc.castles[i].faction_id = -1;
        sc.castles[i].num_conns = 0;
    }

    // Base chain 0-1-2-3-4, isolated 5, pair 6-7, and 6-8.
    v10_link(&sc, 0, 1);
    v10_link(&sc, 1, 2);
    v10_link(&sc, 2, 3);
    v10_link(&sc, 3, 4);
    v10_link(&sc, 6, 7);
    v10_link(&sc, 6, 8);
    v10_castle(&sc, 0, 0, 1);
    v10_castle(&sc, 1, 1, 1);
    v10_castle(&sc, 2, 0, 1);
    v10_castle(&sc, 3, 1, 1);
    v10_castle(&sc, 4, 0, 1);
    v10_castle(&sc, 6, 2, 1);
    v10_castle(&sc, 7, -1, 1);
    v10_castle(&sc, 8, 0, 1);

    // Selector A: 10 (actor) - 11/12/13/14, 11 - 20.
    v10_link(&sc, 10, 11);
    v10_link(&sc, 10, 12);
    v10_link(&sc, 10, 13);
    v10_link(&sc, 10, 14);
    v10_link(&sc, 11, 20);
    v10_castle(&sc, 10, 0, 1);
    v10_castle(&sc, 11, 0, 2);
    v10_castle(&sc, 12, 1, 1);
    v10_castle(&sc, 13, -1, 1);
    v10_castle(&sc, 14, 0, 15);
    v10_castle(&sc, 20, 0, 1);

    // Score tie-break: 15 - 16/17 - 18.
    v10_link(&sc, 15, 16);
    v10_link(&sc, 15, 17);
    v10_link(&sc, 16, 18);
    v10_link(&sc, 17, 18);
    v10_castle(&sc, 15, 0, 1);
    v10_castle(&sc, 16, 0, 2);
    v10_castle(&sc, 17, 0, 2);
    v10_castle(&sc, 18, 0, 1);

    // Unowned/enemy/15-officer gate around actor 20.
    v10_link(&sc, 20, 21);
    v10_link(&sc, 20, 22);
    v10_link(&sc, 20, 23);
    v10_link(&sc, 20, 26);
    v10_link(&sc, 26, 24);
    v10_link(&sc, 22, 25);
    v10_castle(&sc, 21, 1, 1);
    v10_castle(&sc, 22, -1, 1);
    v10_castle(&sc, 23, 0, 15);
    v10_castle(&sc, 24, 0, 1);
    v10_castle(&sc, 25, 1, 1);
    v10_castle(&sc, 26, 0, 1);

    // Stay-put case: refs at distance 2, both neighbours at distance 3.
    v10_link(&sc, 27, 28);
    v10_link(&sc, 27, 29);
    v10_link(&sc, 27, 34);
    v10_link(&sc, 34, 32);
    v10_link(&sc, 34, 33);
    v10_castle(&sc, 27, 1, 1);
    v10_castle(&sc, 28, 1, 1);
    v10_castle(&sc, 29, 1, 1);
    v10_castle(&sc, 32, 0, 1);
    v10_castle(&sc, 33, 0, 1);
    v10_castle(&sc, 34, 0, 1);

    printf("[V10] dist same=%d adj=%d chain=%d unreachable=%d rev=%d\n",
           scenario_castle_distance(&sc, 0, 0),
           scenario_castle_distance(&sc, 0, 1),
           scenario_castle_distance(&sc, 0, 4),
           scenario_castle_distance(&sc, 0, 5),
           scenario_castle_distance(&sc, 4, 0));

    static uint8_t matrix[MAX_CASTLES * MAX_CASTLES];
    bool matrix_ok = scenario_castle_distance_matrix(&sc, matrix,
                                                    MAX_CASTLES, MAX_CASTLES);
    printf("[V10] matrix ok=%d 0_2=%d 5_0=%d 4_3=%d\n",
           matrix_ok ? 1 : 0, matrix[0 * MAX_CASTLES + 2],
           matrix[5 * MAX_CASTLES + 0], matrix[4 * MAX_CASTLES + 3]);

    int matrix_sym = 1, matrix_diag = 1, max_dist = 0, unreachable = 0;
    for (int a = 0; a < MAX_CASTLES; a++) {
        for (int b = 0; b < MAX_CASTLES; b++) {
            uint8_t d = matrix[a * MAX_CASTLES + b];
            if (d != matrix[b * MAX_CASTLES + a]) matrix_sym = 0;
            if (a == b && d != 0) matrix_diag = 0;
            if (d == CASTLE_DIST_UNREACHABLE) unreachable++;
            else if (d > max_dist) max_dist = d;
        }
    }
    printf("[V10] matrix sym=%d diag=%d max=%d unreachable_pairs=%d\n",
           matrix_sym, matrix_diag, max_dist, unreachable);

    printf("[V10] friend tie=%d f1=%d unreachable=%d badsrc=%d\n",
           scenario_nearest_friendly_castle(&sc, 0, 1),
           scenario_nearest_friendly_castle(&sc, 1, 0),
           scenario_nearest_friendly_castle(&sc, 2, 0),
           scenario_nearest_friendly_castle(&sc, 0, -1));

    printf("[V10] enemy from0=%d from6=%d unowned_src=%d badfac=%d\n",
           scenario_nearest_enemy_castle(&sc, 0, 0),
           scenario_nearest_enemy_castle(&sc, 2, 6),
           scenario_nearest_enemy_castle(&sc, 2, 7),
           scenario_nearest_enemy_castle(&sc, -1, 0));

    AiAdjacentTarget sel;
    int chosen = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 11, 20, 30, 20, NULL, NULL, &sel);
    printf("[V10] select basic=%d ref=%d dist=%d officers=%d\n",
           chosen, sel.reference, sel.distance, sel.officers);

    int score_ids[2] = {16, 17};
    chosen = ai_choose_adjacent_target_22856(
        &sc, 15, 0, 18, 19, 30, 20, v10_score_stub, score_ids, &sel);
    printf("[V10] select score_tie=%d ratio=%d\n", chosen, sel.ratio);

    chosen = ai_choose_adjacent_target_22856(
        &sc, 20, 0, 24, 25, 30, 20, NULL, NULL, &sel);
    printf("[V10] select unowned=%d ref=%d dist=%d\n",
           chosen, sel.reference, sel.distance);

    int g8 = ai_choose_adjacent_target_22856(
        &sc, 20, -1, 24, 25, 30, 20, NULL, NULL, &sel);
    printf("[V10] select ownneg=%d\n", g8);

    chosen = ai_choose_adjacent_target_22856(
        &sc, 27, 1, 32, 33, 30, 20, NULL, NULL, &sel);
    printf("[V10] select stay=%d\n", chosen);

    chosen = ai_choose_adjacent_target_22856(
        &sc, 5, 0, 0, 1, 30, 20, NULL, NULL, &sel);
    int g1 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 11, 20, -1, 20, NULL, NULL, &sel);
    int g2 = ai_choose_adjacent_target_22856(
        &sc, 10, -1, 11, 20, 30, 20, NULL, NULL, &sel);
    int g3 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 10, 20, 30, 20, NULL, NULL, &sel);
    int g4 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 11, -1, 30, 20, NULL, NULL, &sel);
    int g5 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, MAX_CASTLES, 20, 30, 20, NULL, NULL, &sel);
    int g6 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 11, MAX_CASTLES, 30, 20, NULL, NULL, &sel);
    int g7 = ai_choose_adjacent_target_22856(
        &sc, 10, 0, 11, 20, MAX_CASTLES, 20, NULL, NULL, &sel);
    printf("[V10] select no_officers=%d guards=%d,%d,%d,%d,%d,%d,%d\n",
           chosen, g1, g2, g3, g4, g5, g6, g7);

    // Optional real-scenario probe: uses the shipped Sndata.gp when present.
    Scenario *real = (Scenario *)malloc(sizeof(Scenario));
    if (real && file_exists("games/yphz/Sndata.gp") &&
        scenario_load("games/yphz/Sndata.gp", 0, real)) {
        printf("[V10] real d30_29=%d d30_0=%d friend30=%d enemy30=%d ratio5bc8=%d\n",
               scenario_castle_distance(real, 30, 29),
               scenario_castle_distance(real, 30, 0),
               scenario_nearest_friendly_castle(
                   real, real->castles[30].faction_id, 30),
               scenario_nearest_enemy_castle(
                   real, real->castles[30].faction_id, 30),
               ai_calc_ratio_5bc8(100, 100));

        // V13 Dispatch and Domestic verification
        TurnState ts;
        turn_init(&ts, real, 0);
        int d_cnt = ai_dispatch_army_22d82(&ts, real, 30, 29, 4, 80);
        AiReport rep;
        memset(&rep, 0, sizeof(rep));
        int dom_branch = ai_domestic_eval_and_act_2303c(&ts, real, 0, 30, &rep);
        printf("[V13] dispatch30_29=%d domestic30=%d\n", d_cnt, dom_branch);
    } else {
        printf("[V10] real skipped\n");
    }
    free(real);
}



// V17: VM native-dispatch context builder, 6-way action dispatcher (Action 3
// training cap 100), and full original AI turn pipeline self-test.
static void v17_selftest_run(void) {
    Scenario *sc = (Scenario*)calloc(1, sizeof(Scenario));
    if (!sc) return;
    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);
    if (!scenario_load(sn_path, 0, sc)) {
        printf("[V17] scenario load failed\n");
        free(sc);
        return;
    }

    int owns0 = 0;
    for (int c = 0; c < sc->num_castles; c++) {
        if (sc->castles[c].faction_id == 0) owns0++;
    }
    AiContext9202 ctx;
    bool ok_ctx = ai_build_context_226e0(sc, 0, 30, owns0, &ctx);
    printf("[V17] ctx30 ok=%d faction=%d refA=%d refB=%d roi=%d stance=%d\n",
           ok_ctx ? 1 : 0, ctx.faction_id, ctx.ref_a, ctx.ref_b,
           ctx.roi_5bc8, ctx.stance);

    // Verify Action 3 (Drill) updates training and caps at 100 (live V17 trace)
    TurnState ts;
    turn_init(&ts, sc, 0);
    sc->castles[30].training = 95;
    sc->castles[30].rice = 1000;
    sc->castles[30].gold = 1000;
    AiReport rep;
    memset(&rep, 0, sizeof(rep));
    int r3 = ai_dispatch_action_2303c(&ts, sc, 0, 30, 3, &rep);
    printf("[V17] action3_drill ret=%d training_before=95 training_after=%d\n",
           r3, sc->castles[30].training);

    // Verify all 6 actions (0..5) dispatch cleanly on a prepared castle
    turn_init(&ts, sc, 0);
    sc->castles[30].morale = 60;
    sc->castles[30].defense = 400;
    sc->castles[30].training = 60;
    sc->castles[30].troops = 200;
    sc->castles[30].gold = 3000;
    sc->castles[30].rice = 3000;
    for (int i = 0; i < sc->num_officers; i++) {
        if (sc->officers[i].is_active && sc->officers[i].faction_id == 0 &&
            sc->officers[i].castle_id == 30) {
            sc->officers[i].loyalty = 70;
            break;
        }
    }
    int res[6];
    for (int a = 0; a < 6; a++) {
        res[a] = ai_dispatch_action_2303c(&ts, sc, 0, 30, a, &rep);
    }
    printf("[V17] actions0_5=%d,%d,%d,%d,%d,%d\n",
           res[0], res[1], res[2], res[3], res[4], res[5]);

    // Full V17 original AI turn on fresh Scenario 0
    Scenario *sc2 = (Scenario*)calloc(1, sizeof(Scenario));
    if (sc2 && scenario_load(sn_path, 0, sc2)) {
        TurnState ts2;
        turn_init(&ts2, sc2, 0);
        TurnResult tres;
        turn_end(&ts2, sc2, &tres);
        AiReport rep2;
        memset(&rep2, 0, sizeof(rep2));
        ai_run_turn_original(&ts2, sc2, &rep2);
        printf("[V17] original_turn domestic=%d attacks=%d captures=%d pending=%d\n",
               rep2.domestic, rep2.attacks, rep2.captures, rep2.pending_count);
    }
    free(sc2);
    free(sc);
}


static void dump_music_run(void) {
    FmdrvBank bank;
    if (!fmdrv_bank_load(&bank, s_asset_dir)) {
        printf("[FMDRV] failed to load music packs from %s\n", s_asset_dir);
        return;
    }
    printf("[FMDRV] loaded tracks=%d (Music.gp + Opmusic.gp + Edmusic.gp)\n",
           bank.num_tracks);
    for (int i = 0; i < bank.num_tracks; i++) {
        const FmdrvTrackInfo *ti = &bank.tracks[i];
        int active_ch = 0;
        for (int c = 0; c < FMDRV_NUM_CHANNELS; c++) {
            if (ti->ch_ptrs[c] >= 14) active_ch++;
        }
        printf("[FMDRV] track=%02d src=%s[%d] size=%u ch=%d patches=%d tempo=%u\n",
               i, ti->source_name, ti->sub_index, ti->data_size,
               active_ch, ti->num_instruments, ti->initial_tempo);
    }
    fmdrv_bank_free(&bank);
}

static void v18_selftest_run(void) {
    Opl2Chip opl;
    opl2_init(&opl, 44100);
    opl2_write(&opl, 0x01, 0x20);
    opl2_write(&opl, 0x20, 0x01);
    opl2_write(&opl, 0x23, 0x01);
    opl2_write(&opl, 0x40, 0x3F);
    opl2_write(&opl, 0x43, 0x00);
    opl2_write(&opl, 0x60, 0xF0);
    opl2_write(&opl, 0x63, 0xF0);
    opl2_write(&opl, 0x80, 0x77);
    opl2_write(&opl, 0x83, 0x77);
    opl2_write(&opl, 0xC0, 0x00);
    opl2_write(&opl, 0xA0, 0x98);
    opl2_write(&opl, 0xB0, 0x31);
    int16_t buf[2048];
    opl2_render_i16(&opl, buf, 2048);
    int opl_peak = 0;
    for (int i = 0; i < 2048; i++) {
        int a = buf[i] < 0 ? -buf[i] : buf[i];
        if (a > opl_peak) opl_peak = a;
    }
    printf("[V18] opl2_synth peak=%d\n", opl_peak);

    FmdrvBank bank;
    bool ok = fmdrv_bank_load(&bank, s_asset_dir);
    printf("[V18] bank_load ok=%d tracks=%d\n", ok ? 1 : 0, bank.num_tracks);
    if (!ok) return;

    int peaks[3] = {0, 0, 0};
    int tids[3] = {0, 22, 24};
    for (int ti = 0; ti < 3; ti++) {
        if (tids[ti] >= bank.num_tracks) continue;
        FmdrvPlayer pl;
        fmdrv_player_init(&pl, 44100, false);
        fmdrv_play_track(&pl, &bank, tids[ti], true);
        int16_t pcm[44100];
        fmdrv_render_samples(&pl, pcm, 44100);
        int pk = 0;
        for (int i = 0; i < 44100; i++) {
            int a = pcm[i] < 0 ? -pcm[i] : pcm[i];
            if (a > pk) pk = a;
        }
        peaks[ti] = pk;
        fmdrv_player_shutdown(&pl);
    }
    printf("[V18] render_1s music0_peak=%d op0_peak=%d ed0_peak=%d\n",
           peaks[0], peaks[1], peaks[2]);
    fmdrv_bank_free(&bank);
}


static void v19_selftest_run(void) {
    char chikei_path[512];
    snprintf(chikei_path, sizeof(chikei_path), "%s/Hchikei.gp", s_asset_dir);
    bool ok = kassen_terrain_load(chikei_path);
    int fcnt = kassen_terrain_formation_count();
    KassenFormationSlot sl0 = {0, 0, 0};
    kassen_terrain_formation_slot(0, &sl0);
    printf("[V19] chikei_load ok=%d form_slots=%d slot0=%u,%u,%u\n",
           ok ? 1 : 0, fcnt, sl0.a, sl0.b, sl0.c);

    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);
    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    if (sc && scenario_load(sn_path, 0, sc)) {
        KassenState ks;
        kassen_begin(&ks, sc, 30, 29, sc->castles[30].lord_officer_id);
        int x = 0, y = 0, bonus = 0;
        uint8_t tile = 0;
        kassen_get_battle_terrain(&ks, &x, &y, &tile, &bonus);
        printf("[V19] sector30_29 pos=%d,%d tile=%u bonus=%d%%\n",
               x, y, tile, bonus);

        for (int i = 0; i < 6 && !ks.finished; i++) {
            kassen_command(&ks, sc, KASSEN_CMD_CHARGE);
        }
        printf("[V19] battle_30_29 finished=%d victory=%d turns=%d att=%d def=%d\n",
               ks.finished ? 1 : 0, ks.victory ? 1 : 0, ks.turn,
               ks.att_troops, ks.def_troops);
    }
    free(sc);
    kassen_terrain_free();
}

static void dump_kisetsu_run(void) {
    char k_path[512];
    snprintf(k_path, sizeof(k_path), "%s/Kisetsu.gp", s_asset_dir);
    KisetsuBank kb;
    if (!hud_kisetsu_load(&kb, k_path)) {
        fprintf(stderr, "[WARN] --dump-kisetsu: cannot load %s\n", k_path);
        return;
    }
    printf("[KISETSU] frames=%d\n", kb.count);
    for (int i = 0; i < kb.count; i++) {
        const ImageDecoded *f = &kb.frames[i];
        int nz = 0;
        for (int p = 0; p < f->width * f->height; p++) {
            if (f->pixels[p] != 0) nz++;
        }
        printf("  frame[%2d]: %dx%d non_zero=%d\n", i, f->width, f->height, nz);
    }
    for (int m = 1; m <= 12; m++) {
        printf("  month %2d (%s) -> frame[%d]\n",
               m, hud_season_ascii(m), hud_kisetsu_block_for_month(m));
    }
    hud_kisetsu_free(&kb);
}

static void v20_selftest_run(void) {
    char k_path[512], m_path[512], mo_path[512];
    snprintf(k_path, sizeof(k_path), "%s/Kisetsu.gp", s_asset_dir);
    snprintf(m_path, sizeof(m_path), "%s/Maincmd.gp", s_asset_dir);
    snprintf(mo_path, sizeof(mo_path), "%s/Montage.gp", s_asset_dir);

    KisetsuBank kb;
    bool k_ok = hud_kisetsu_load(&kb, k_path);
    int k_cnt = kb.count;
    bool k_dims = (k_cnt == HUD_KISETSU_MAX_FRAMES);
    for (int i = 0; i < k_cnt; i++) {
        if (kb.frames[i].width != 160 || kb.frames[i].height != 128) k_dims = false;
    }
    bool k_map_ok = true;
    for (int m = 1; m <= 12; m++) {
        int b = hud_kisetsu_block_for_month(m);
        if (b < 0 || b >= k_cnt) k_map_ok = false;
    }
    printf("[V20] kisetsu ok=%d frames=%d dims160x128=%d month_map=%d\n",
           k_ok ? 1 : 0, k_cnt, k_dims ? 1 : 0, k_map_ok ? 1 : 0);

    RawSprite mc = {0};
    bool mc_ok = raw_sprite_load_sheet_width(m_path, 96, &mc);
    int mc_nz = 0;
    if (mc_ok && mc.pixels) {
        for (int i = 0; i < (int)mc.width * mc.height; i++) {
            if (mc.pixels[i] != 0) mc_nz++;
        }
    }
    printf("[V20] maincmd ok=%d size=%dx%d non_zero=%d\n",
           mc_ok ? 1 : 0, mc.width, mc.height, mc_nz);

    RawSpriteBank mo = {0};
    bool mo_ok = raw_sprite_load_tile_bank(mo_path, 96, 96, 64, &mo);
    int mo_nz = 0;
    if (mo_ok && mo.count > 0 && mo.tiles[0].pixels) {
        for (int i = 0; i < 96 * 96; i++) {
            if (mo.tiles[0].pixels[i] != 0) mo_nz++;
        }
    }
    printf("[V20] montage ok=%d tiles=%d tile0=%dx%d non_zero=%d\n",
           mo_ok ? 1 : 0, mo.count,
           mo.count > 0 ? mo.tiles[0].width : 0,
           mo.count > 0 ? mo.tiles[0].height : 0, mo_nz);

    if (k_ok && k_dims && k_map_ok && mc_ok && mc.width == 96 && mc.height == 1275 &&
        mc_nz > 0 && mo_ok && mo.count == 51 && mo_nz > 0) {
        printf("[V20-SELFTEST] ALL PASS\n");
    } else {
        printf("[V20-SELFTEST] FAIL\n");
    }

    hud_kisetsu_free(&kb);
    raw_sprite_free(&mc);
    raw_sprite_free_bank(&mo);
}

static void v21_selftest_run(void) {
    char hg_path[512], hk_path[512], hkei_path[512], ma_path[512];
    snprintf(hg_path, sizeof(hg_path), "%s/Hground.gp", s_asset_dir);
    snprintf(hk_path, sizeof(hk_path), "%s/Hikuchi.gp", s_asset_dir);
    snprintf(hkei_path, sizeof(hkei_path), "%s/Hkei.gp", s_asset_dir);
    snprintf(ma_path, sizeof(ma_path), "%s/Mainanm.gp", s_asset_dir);

    RawSpriteBank hg = {0}, hk = {0};
    RawSprite hkei = {0}, ma = {0};

    bool hg_ok = raw_sprite_load_tile_bank(hg_path, 48, 48, 128, &hg);
    int hg_nz = 0;
    if (hg_ok && hg.count > 0 && hg.tiles[0].pixels) {
        for (int i = 0; i < 48 * 48; i++) if (hg.tiles[0].pixels[i] != 0) hg_nz++;
    }
    printf("[V21] hground ok=%d tiles=%d size=%dx%d non_zero=%d\n",
           hg_ok ? 1 : 0, hg.count,
           hg.count > 0 ? hg.tiles[0].width : 0,
           hg.count > 0 ? hg.tiles[0].height : 0, hg_nz);

    bool hk_ok = raw_sprite_load_tile_bank_3plane(hk_path, 80, 48, 64, &hk);
    int hk_nz = 0;
    if (hk_ok && hk.count > 0 && hk.tiles[0].pixels) {
        for (int i = 0; i < 80 * 48; i++) if (hk.tiles[0].pixels[i] != 0) hk_nz++;
    }
    printf("[V21] hikuchi ok=%d frames=%d size=%dx%d non_zero=%d\n",
           hk_ok ? 1 : 0, hk.count,
           hk.count > 0 ? hk.tiles[0].width : 0,
           hk.count > 0 ? hk.tiles[0].height : 0, hk_nz);

    bool hkei_ok = raw_sprite_load_sheet_width_3plane(hkei_path, 192, &hkei);
    int hkei_nz = 0;
    if (hkei_ok && hkei.pixels) {
        for (int i = 0; i < (int)hkei.width * hkei.height; i++) if (hkei.pixels[i] != 0) hkei_nz++;
    }
    printf("[V21] hkei ok=%d size=%dx%d non_zero=%d\n",
           hkei_ok ? 1 : 0, hkei.width, hkei.height, hkei_nz);

    bool ma_ok = raw_sprite_load_sheet_width_3plane(ma_path, 320, &ma);
    int ma_nz = 0;
    if (ma_ok && ma.pixels) {
        for (int i = 0; i < (int)ma.width * ma.height; i++) if (ma.pixels[i] != 0) ma_nz++;
    }
    printf("[V21] mainanm ok=%d size=%dx%d non_zero=%d\n",
           ma_ok ? 1 : 0, ma.width, ma.height, ma_nz);

    if (hg_ok && hg.count == 99 && hg_nz > 0 &&
        hk_ok && hk.count == 36 && hk_nz > 0 &&
        hkei_ok && hkei.width == 192 && hkei.height == 96 && hkei_nz > 0 &&
        ma_ok && ma.width == 320 && ma.height == 1833 && ma_nz > 0) {
        printf("[V21-SELFTEST] ALL PASS\n");
    } else {
        printf("[V21-SELFTEST] FAIL\n");
    }

    raw_sprite_free_bank(&hg);
    raw_sprite_free_bank(&hk);
    raw_sprite_free(&hkei);
    raw_sprite_free(&ma);
}

static void v22_selftest_run(void) {
    char haikei_path[512];
    snprintf(haikei_path, sizeof(haikei_path), "%s/Haikei.gp", s_asset_dir);

    RawSpriteBank hk = {0};
    bool hk_ok = raw_sprite_load_tile_bank_3plane(haikei_path, 128, 96, 16, &hk);
    int hk_nz = 0;
    if (hk_ok && hk.count > 0 && hk.tiles[0].pixels) {
        for (int i = 0; i < 128 * 96; i++) if (hk.tiles[0].pixels[i] != 0) hk_nz++;
    }
    printf("[V22] haikei ok=%d scenes=%d size=%dx%d non_zero=%d\n",
           hk_ok ? 1 : 0, hk.count,
           hk.count > 0 ? hk.tiles[0].width : 0,
           hk.count > 0 ? hk.tiles[0].height : 0, hk_nz);

    FmdrvBank bank;
    bool b_ok = fmdrv_bank_load(&bank, s_asset_dir);
    FmdrvPlayer pl;
    fmdrv_player_init(&pl, FMDRV_SAMPLE_RATE, false);

    bool scenes_ok = b_ok;
    int switches = 0;
    int dedup_ok = 1;
    int peak_battle = 0;
    if (b_ok) {
        for (int s = 0; s < FMDRV_SCENE_COUNT; s++) {
            int t = fmdrv_scene_track((FmdrvScene)s);
            if (t < 0 || t >= bank.num_tracks) scenes_ok = false;
        }
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_OPENING)) switches++;
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_OPENING)) dedup_ok = 0;
        if (fmdrv_player_sync_scene(&pl, &bank, fmdrv_map_scene_for_month(4))) switches++;
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_COUNCIL)) switches++;
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_BATTLE)) switches++;
        int16_t buf[4410];
        fmdrv_render_samples(&pl, buf, 4410);
        for (int i = 0; i < 4410; i++) {
            int v = buf[i] < 0 ? -buf[i] : buf[i];
            if (v > peak_battle) peak_battle = v;
        }
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_DUEL)) switches++;
        if (fmdrv_player_sync_scene(&pl, &bank, FMDRV_SCENE_ENDING)) switches++;
    }
    printf("[V22] bgm_scenes ok=%d count=%d switches=%d dedup=%d battle_peak=%d\n",
           scenes_ok ? 1 : 0, FMDRV_SCENE_COUNT, switches, dedup_ok, peak_battle);

    if (hk_ok && hk.count == 10 && hk_nz > 0 &&
        scenes_ok && switches == 6 && dedup_ok == 1 && peak_battle > 0) {
        printf("[V22-SELFTEST] ALL PASS\n");
    } else {
        printf("[V22-SELFTEST] FAIL\n");
    }

    fmdrv_player_shutdown(&pl);
    if (b_ok) fmdrv_bank_free(&bank);
    raw_sprite_free_bank(&hk);
}

static void v23_selftest_run(void) {
    char chikei_path[512], sn_path[512];
    snprintf(chikei_path, sizeof(chikei_path), "%s/Hchikei.gp", s_asset_dir);
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);

    bool t_ok = kassen_terrain_load(chikei_path);
    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    if (t_ok && sc_ok) {
        KassenState ks;
        kassen_begin(&ks, sc, 30, 29, sc->castles[30].lord_officer_id);
        int init_att = ks.att_troops;
        int init_def = ks.def_troops;

        KassenGridState gs;
        kassen_grid_init(&gs, &ks);

        int sum_att = 0, sum_def = 0, alive_cnt = 0;
        for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
            if (gs.units[i].alive) alive_cnt++;
            if (gs.units[i].side == 0) sum_att += gs.units[i].troops;
            else                       sum_def += gs.units[i].troops;
        }
        bool conserve = (sum_att == init_att && sum_def == init_def);

        int x_before = gs.units[0].gx;
        int ap_before = gs.units[0].ap;
        bool moved = kassen_grid_move_unit(&gs, &ks, 0, 1, 0);
        int x_after = gs.units[0].gx;
        int ap_after = gs.units[0].ap;

        int f_before = gs.units[0].formation;
        kassen_grid_cycle_formation(&gs, 0);
        int f_after = gs.units[0].formation;

        printf("[V23] grid_init ok=1 units=%d conserve=%d move=%d dx=%d ap=%d->%d form=%s->%s\n",
               alive_cnt, conserve ? 1 : 0, moved ? 1 : 0, x_after - x_before,
               ap_before, ap_after,
               kassen_formation_ascii(f_before), kassen_formation_ascii(f_after));

        for (int r = 0; r < 18 && !ks.finished; r++) {
            kassen_grid_ai_step(&gs, &ks);
        }
        printf("[V23] grid_combat rounds=%d engagements=%d flanks=%d att=%d def=%d finished=%d\n",
               gs.round, gs.engagements, gs.flank_hits,
               ks.att_troops, ks.def_troops, ks.finished ? 1 : 0);

        if (alive_cnt == 12 && conserve && moved && (x_after == x_before + 1) &&
            (ap_after < ap_before) && (f_after != f_before) &&
            gs.engagements > 0 && (ks.att_troops < init_att || ks.def_troops < init_def)) {
            printf("[V23-SELFTEST] ALL PASS\n");
        } else {
            printf("[V23-SELFTEST] FAIL\n");
        }
    } else {
        printf("[V23-SELFTEST] FAIL (load)\n");
    }

    free(sc);
    kassen_terrain_free();
}

static void v24_selftest_run(void) {
    char chikei_path[512], sn_path[512], hg_path[512], unit_path[512];
    snprintf(chikei_path, sizeof(chikei_path), "%s/Hchikei.gp", s_asset_dir);
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);
    snprintf(hg_path, sizeof(hg_path), "%s/Hground.gp", s_asset_dir);
    snprintf(unit_path, sizeof(unit_path), "%s/Hunitpat.gp", s_asset_dir);

    bool t_ok = kassen_terrain_load(chikei_path);
    bool u_ok = kassen_units_load(unit_path);
    RawSpriteBank hg = {0};
    bool hg_ok = raw_sprite_load_tile_bank(hg_path, 48, 48, 128, &hg);
    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    bool rt_ok = false, skill_ok = false, naval_ok = false, court_ok = false;

    if (t_ok && sc_ok) {
        KassenState ks;
        kassen_begin(&ks, sc, 30, 29, sc->castles[30].lord_officer_id);
        KassenGridState gs;
        kassen_grid_init(&gs, &ks);

        // (a) Real-time 12-tick auto-step
        gs.realtime = true;
        int stepped = 0;
        for (int t = 0; t < 12; t++) {
            if (kassen_grid_rt_tick(&gs, &ks)) stepped++;
        }
        rt_ok = (gs.rt_tick == 12 && stepped == 1 && gs.round == 1);
        printf("[V24] rt_grid ticks=%d stepped=%d round=%d hground=%d hunitpat=%d\n",
               gs.rt_tick, stepped, gs.round, hg.count, u_ok ? kassen_units_loaded() : 0);

        // (b) Original battlefield skills (FIRE / FEINT / AGITATE)
        int def_before = ks.def_troops;
        bool s1 = kassen_grid_use_skill(&gs, &ks, sc, 0, KASSEN_SKILL_FIRE);
        bool s2 = kassen_grid_use_skill(&gs, &ks, sc, 1, KASSEN_SKILL_FEINT);
        bool s3 = kassen_grid_use_skill(&gs, &ks, sc, 2, KASSEN_SKILL_AGITATE);
        int confused_cnt = 0;
        for (int i = KASSEN_GRID_SIDE_UNITS; i < KASSEN_GRID_MAX_UNITS; i++) {
            if (gs.units[i].confused_turns > 0) confused_cnt++;
        }
        skill_ok = (s1 && s2 && s3 && gs.skill_uses == 3 &&
                    ks.def_troops < def_before && confused_cnt > 0);
        printf("[V24] skills fire=%d feint=%d agitate=%d uses=%d confused=%d def=%d->%d\n",
               s1 ? 1 : 0, s2 ? 1 : 0, s3 ? 1 : 0, gs.skill_uses,
               confused_cnt, def_before, ks.def_troops);

        // (c) Naval water terrain cost (tile==4)
        int land_cost = kassen_terrain_move_cost_unit(4, false);
        int naval_cost = kassen_terrain_move_cost_unit(4, true);
        naval_ok = (land_cost == 3 && naval_cost == 1 && gs.units[2].naval && !gs.units[0].naval);
        printf("[V24] naval water_cost=%d->%d squad2_naval=%d\n",
               land_cost, naval_cost, gs.units[2].naval ? 1 : 0);
    }

    // (d) Original Main.exe court rank table (0x4ce50..0x4cedf) & diplomacy/court eval
    int rel_after = turn_diplomacy_eval(80, 70, 500, 50);
    int rank_out = 0;
    int prest_after = turn_court_eval(85, 600, 750, &rank_out);
    const CourtRankDef *r0 = turn_court_rank_def(0);
    const CourtRankDef *r7 = turn_court_rank_def(7);
    court_ok = (rel_after > 50 && rel_after <= 100 &&
                prest_after >= 800 && rank_out == 7 &&
                r0->tier == 0x2f && r7->tier == 0x32 && r7->rank_sub == 0x14);
    printf("[V24] court_diplo ranks=%d r0=%s r7=%s rel=50->%d prest=750->%d(rank=%d)\n",
           TURN_COURT_RANK_COUNT, r0->name_ascii, r7->name_ascii,
           rel_after, prest_after, rank_out);

    if (t_ok && sc_ok && hg_ok && u_ok && rt_ok && skill_ok && naval_ok && court_ok) {
        printf("[V24-SELFTEST] ALL PASS\n");
    } else {
        printf("[V24-SELFTEST] FAIL\n");
    }

    free(sc);
    raw_sprite_free_bank(&hg);
    kassen_units_free();
    kassen_terrain_free();
}

static void v25_selftest_run(void) {
    char sn_path[512], hik_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);
    snprintf(hik_path, sizeof(hik_path), "%s/Hikuchi.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));
    RawSpriteBank hik = {0};
    bool hik_ok = raw_sprite_load_tile_bank_3plane(hik_path, 80, 48, 64, &hik);

    bool ev_ok = false, duel_ok = false, siege_ok = false;

    if (sc_ok) {
        // (a) Original Main.exe historical events (12 entries) + effect application
        int ecnt = event_count();
        int idx_edict = event_match_date(1181, 2);
        int idx_kichi = event_match_date(1182, 6);
        int prestige = 100;
        EventEffectResult er1 = {0}, er2 = {0};
        bool ap1 = event_apply_effect(idx_edict, sc, 0, &prestige, &er1);
        bool ap2 = event_apply_effect(idx_kichi, sc, 0, &prestige, &er2);
        ev_ok = (ecnt == 12 && idx_edict == 8 && idx_kichi == 10 &&
                 ap1 && ap2 && prestige == 135 && er2.d_gold == 400 &&
                 er1.affected_castles > 0);
        printf("[V25] events count=%d edict=%d kichi=%d prestige=100->%d gold+%d castles=%d\n",
               ecnt, idx_edict, idx_kichi, prestige, er2.d_gold, er1.affected_castles);

        // (b) 4-branch Main.exe duel state machine + Hikuchi.gp 36-frame branch slices
        KassenState ks;
        kassen_begin(&ks, sc, 30, 29, sc->castles[30].lord_officer_id);
        KassenDuelState ds;
        kassen_duel_init(&ds, KASSEN_DUEL_MELEE);
        int f_melee   = kassen_duel_anim_frame(KASSEN_DUEL_MELEE,   0, hik.count);
        int f_archery = kassen_duel_anim_frame(KASSEN_DUEL_ARCHERY, 0, hik.count);
        int f_special = kassen_duel_anim_frame(KASSEN_DUEL_SPECIAL, 0, hik.count);
        int f_guard   = kassen_duel_anim_frame(KASSEN_DUEL_GUARD,   0, hik.count);

        kassen_duel_step(&ds, &ks, sc, KASSEN_DUEL_MELEE);
        if (ds.winner < 0) kassen_duel_step(&ds, &ks, sc, KASSEN_DUEL_SPECIAL);
        if (ds.winner < 0) kassen_duel_step(&ds, &ks, sc, KASSEN_DUEL_ARCHERY);
        duel_ok = (hik_ok && hik.count == 36 &&
                   f_melee == 0 && f_archery == 9 && f_special == 18 && f_guard == 27 &&
                   ds.winner >= 0 && ds.exchange >= 1 && ds.exchange <= 3);
        printf("[V25] duel_branches slices=%d,%d,%d,%d exchanges=%d winner=%d hp=%d:%d\n",
               f_melee, f_archery, f_special, f_guard,
               ds.exchange, ds.winner, ds.att_hp, ds.def_hp);

        // (c) Multi-stage siege defense (OUTER-WALL -> CASTLE-GATE -> INNER-KEEP)
        KassenState ks2;
        kassen_begin(&ks2, sc, 30, 29, sc->castles[30].lord_officer_id);
        int s0 = ks2.siege_stage;
        ks2.defense = ks2.initial_defense / 2; // 50% -> GATE
        int s1 = kassen_siege_stage_eval(&ks2);
        int morale_before_keep = ks2.def_morale;
        ks2.defense = ks2.initial_defense / 5; // 20% -> INNER-KEEP
        int s2 = kassen_siege_stage_eval(&ks2);
        siege_ok = (s0 == KASSEN_STAGE_OUTER_WALL &&
                    s1 == KASSEN_STAGE_GATE &&
                    s2 == KASSEN_STAGE_INNER_KEEP &&
                    ks2.stage_transitions == 2 &&
                    ks2.def_morale >= morale_before_keep);
        printf("[V25] siege_stages %s->%s->%s transitions=%d rally_morale=%d->%d\n",
               kassen_siege_stage_ascii(s0),
               kassen_siege_stage_ascii(s1),
               kassen_siege_stage_ascii(s2),
               ks2.stage_transitions, morale_before_keep, ks2.def_morale);
    }

    if (sc_ok && hik_ok && ev_ok && duel_ok && siege_ok) {
        printf("[V25-SELFTEST] ALL PASS\n");
    } else {
        printf("[V25-SELFTEST] FAIL\n");
    }

    raw_sprite_free_bank(&hik);
    free(sc);
}

static void v26_selftest_run(void) {
    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    bool dev_ok = false, mkt_ok = false, trn_ok = false, pow_ok = false;

    if (sc_ok) {
        TurnState ts;
        turn_init(&ts, sc, 0);
        int cid = 30; // Kamakura (faction 0)
        sc->castles[cid].gold = 5000;
        sc->castles[cid].rice = 4000;
        sc->castles[cid].training = 50;

        // (a) 4-branch Main.exe domestic development
        TurnResult r1 = {0}, r2 = {0}, r3 = {0}, r4 = {0};
        turn_cheat_reset_actions(&ts);
        bool d1 = turn_run_develop_kind(&ts, sc, cid, -1, TURN_DEV_FARM, &r1);
        turn_cheat_reset_actions(&ts);
        bool d2 = turn_run_develop_kind(&ts, sc, cid, -1, TURN_DEV_COMMERCE, &r2);
        turn_cheat_reset_actions(&ts);
        bool d3 = turn_run_develop_kind(&ts, sc, cid, -1, TURN_DEV_SECURITY, &r3);
        turn_cheat_reset_actions(&ts);
        bool d4 = turn_run_develop_kind(&ts, sc, cid, -1, TURN_DEV_GOLDMINE, &r4);
        dev_ok = (d1 && d2 && d3 && d4 && r1.d_rice > 0 && r3.d_defense > 0 && r4.d_gold > 0);
        printf("[V26] dom_4way ok=1 farm_rice+%d sec_def+%d mine_net+%d\n",
               r1.d_rice, r3.d_defense, r4.d_gold);

        // (b) Rice market buy/sell
        int rate_spr = turn_rice_market_rate(4);
        int rate_aut = turn_rice_market_rate(9);
        TurnResult rb = {0}, rs = {0};
        turn_cheat_reset_actions(&ts);
        bool b_ok = turn_rice_trade(&ts, sc, cid, -1, true, 200, &rb);
        turn_cheat_reset_actions(&ts);
        bool s_ok = turn_rice_trade(&ts, sc, cid, -1, false, 200, &rs);
        mkt_ok = (rate_spr > rate_aut && b_ok && s_ok && rb.d_rice == 200 && rs.d_gold > 0);
        printf("[V26] rice_market rate_4=%d rate_9=%d buy+%d sell+%dG\n",
               rate_spr, rate_aut, rb.d_rice, rs.d_gold);

        // (c) Troop training (雑兵訓練 / 流鏑馬)
        int tr_before = sc->castles[cid].training;
        TurnResult rt = {0};
        turn_cheat_reset_actions(&ts);
        bool t_ok = turn_train_troops(&ts, sc, cid, -1, true, &rt);
        int tr_after = sc->castles[cid].training;
        trn_ok = (t_ok && tr_after > tr_before && tr_after <= 100);
        printf("[V26] train yabusame=1 training=%d->%d morale+%d\n",
               tr_before, tr_after, rt.d_morale);

        // (d) Post-battle prisoner disposition (捕虜: 登用する / 釈放する / 首を切る)
        int prestige = 100;
        int pow_id = sc->castles[29].lord_officer_id;
        if (pow_id < 0 || pow_id >= sc->num_officers) pow_id = 1;
        sc->officers[pow_id].loyalty = 70;
        bool p_rec = kassen_resolve_prisoner(sc, 0, cid, pow_id, KASSEN_POW_RECRUIT, &prestige);
        bool p_rel = kassen_resolve_prisoner(sc, 0, cid, pow_id, KASSEN_POW_RELEASE, &prestige);
        bool p_exe = kassen_resolve_prisoner(sc, 0, cid, pow_id, KASSEN_POW_EXECUTE, &prestige);
        pow_ok = (p_rec && p_rel && p_exe && prestige == 95 && !sc->officers[pow_id].is_active);
        printf("[V26] pow recruit=%d release=%d execute=%d prestige=100->%d active=%d\n",
               p_rec ? 1 : 0, p_rel ? 1 : 0, p_exe ? 1 : 0,
               prestige, sc->officers[pow_id].is_active ? 1 : 0);
    }

    if (sc_ok && dev_ok && mkt_ok && trn_ok && pow_ok) {
        printf("[V26-SELFTEST] ALL PASS\n");
    } else {
        printf("[V26-SELFTEST] FAIL\n");
    }

    free(sc);
}

static void v27_selftest_run(void) {
    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    bool harv_ok = false, dis_ok = false, cov_ok = false;

    if (sc_ok) {
        // (a) Harvest projection & bumper/poor harvest year application
        int proj_norm = turn_projected_harvest(&sc->castles[30], TURN_SEASON_NORMAL);
        int proj_bump = turn_projected_harvest(&sc->castles[30], TURN_SEASON_BUMPER);
        int proj_poor = turn_projected_harvest(&sc->castles[30], TURN_SEASON_POOR);

        TurnSeasonReport rep_b = {0}, rep_p = {0};
        turn_apply_season_event(sc, TURN_SEASON_BUMPER, -1, &rep_b);
        turn_apply_season_event(sc, TURN_SEASON_POOR,   -1, &rep_p);
        harv_ok = (proj_bump > proj_norm && proj_norm > proj_poor &&
                   rep_b.affected_castles == sc->num_castles && rep_b.total_d_rice > 0 &&
                   rep_p.total_d_rice < 0);
        printf("[V27] harvest proj=%d/%d/%d bumper_rice+%d poor_rice%d\n",
               proj_poor, proj_norm, proj_bump, rep_b.total_d_rice, rep_p.total_d_rice);

        // (b) Regional disasters (TYPHOON & PLAGUE) on circuit 6 (Kanto)
        TurnSeasonReport rep_ty = {0}, rep_pl = {0};
        turn_apply_season_event(sc, TURN_SEASON_TYPHOON, 6, &rep_ty);
        turn_apply_season_event(sc, TURN_SEASON_PLAGUE,  6, &rep_pl);
        dis_ok = (rep_ty.affected_castles > 0 && rep_ty.total_d_defense < 0 &&
                  rep_pl.affected_castles > 0 && rep_pl.total_d_troops < 0);
        printf("[V27] disasters circuit=6 typhoon_def%d plague_troops%d castles=%d\n",
               rep_ty.total_d_defense, rep_pl.total_d_troops, rep_ty.affected_castles);

        // (c) Covert ops: かむろ -> 密偵 -> 焼き討ち -> 兵奪
        TurnState ts;
        turn_init(&ts, sc, 0);
        int from_c = 30;
        int tgt_c  = 29;
        sc->castles[from_c].gold = 5000;
        sc->castles[tgt_c].rice = 2000;
        sc->castles[tgt_c].defense = 300;
        sc->castles[tgt_c].troops = 400;
        // Ensure high-intel officer for deterministic 95% covert pass
        int oid = turn_find_idle_officer(sc, &ts, from_c);
        if (oid >= 0) sc->officers[oid].intel = 95;

        TurnCovertResult r_kam = {0}, r_spy = {0}, r_ars = {0}, r_rai = {0};
        turn_cheat_reset_actions(&ts);
        bool k_ok = turn_run_covert_op(&ts, sc, from_c, tgt_c, oid, TURN_COVERT_KAMURO, &r_kam);
        turn_cheat_reset_actions(&ts);
        bool s_ok = turn_run_covert_op(&ts, sc, from_c, tgt_c, oid, TURN_COVERT_SPY, &r_spy);
        turn_cheat_reset_actions(&ts);
        bool a_ok = turn_run_covert_op(&ts, sc, from_c, tgt_c, oid, TURN_COVERT_ARSON, &r_ars);
        turn_cheat_reset_actions(&ts);
        bool rd_ok = turn_run_covert_op(&ts, sc, from_c, tgt_c, oid, TURN_COVERT_RAID, &r_rai);

        cov_ok = (k_ok && s_ok && a_ok && rd_ok &&
                  ts.kamuro_level == 1 && ts.scouted[tgt_c] == 1 &&
                  r_spy.success && r_ars.success && r_rai.success &&
                  r_ars.d_enemy_rice < 0 && r_ars.d_enemy_defense < 0 &&
                  r_rai.d_own_troops > 0);
        printf("[V27] covert kamuro=%d spy=%d arson_rice%d/def%d raid+%d\n",
               ts.kamuro_level, r_spy.success ? 1 : 0,
               r_ars.d_enemy_rice, r_ars.d_enemy_defense, r_rai.d_own_troops);
    }

    if (sc_ok && harv_ok && dis_ok && cov_ok) {
        printf("[V27-SELFTEST] ALL PASS\n");
    } else {
        printf("[V27-SELFTEST] FAIL\n");
    }

    free(sc);
}

static void v29_selftest_run(void) {
    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    bool tr_ok = false, wk_ok = false, sh_ok = false, mr_ok = false, hr_ok = false;

    if (sc_ok) {
        TurnState ts;
        turn_init(&ts, sc, 0);
        int c_from = 30; // Kamakura (faction 0)
        // Pick an adjacent castle and assign to faction 0 for logistics test
        int c_to = sc->castles[c_from].conns[0];
        sc->castles[c_to].faction_id = 0;
        sc->castles[c_from].gold = 5000;
        sc->castles[c_from].rice = 5000;
        sc->castles[c_from].troops = 800;
        int dst_rice_before = sc->castles[c_to].rice;
        int dst_troops_before = sc->castles[c_to].troops;

        // (a) Logistics transport (輸送)
        TurnResult r_tr = {0};
        turn_cheat_reset_actions(&ts);
        tr_ok = turn_transport_supplies(&ts, sc, c_from, c_to, -1, 300, 500, 150, &r_tr) &&
                (sc->castles[c_to].rice == dst_rice_before + 500) &&
                (sc->castles[c_to].troops == dst_troops_before + 150);
        printf("[V29] transport ok=%d rice+%d troops+%d\n",
               tr_ok ? 1 : 0, sc->castles[c_to].rice - dst_rice_before,
               sc->castles[c_to].troops - dst_troops_before);

        // (b) Waka poetry banquet (歌会を開く)
        int p_before = ts.prestige;
        TurnResult r_wk = {0};
        turn_cheat_reset_actions(&ts);
        wk_ok = turn_hold_waka_banquet(&ts, sc, c_from, -1, &r_wk) &&
                (ts.prestige > p_before);
        printf("[V29] waka_banquet ok=%d prestige=%d->%d\n",
               wk_ok ? 1 : 0, p_before, ts.prestige);

        // (c) Shrine pilgrimage (参拝 / 加護)
        TurnResult r_sh = {0};
        turn_cheat_reset_actions(&ts);
        sh_ok = turn_shrine_pilgrimage(&ts, sc, c_from, -1, &r_sh) &&
                (ts.blessing_turns == 3);
        printf("[V29] pilgrimage ok=%d blessing=%d morale+%d\n",
               sh_ok ? 1 : 0, ts.blessing_turns, r_sh.d_morale);

        // (d) Merchant treasure buy/grant/confiscate/sell (商人 / 珍宝 / 宝物没収)
        int item = -1;
        for (int i = 0; i < TREASURE_COUNT; i++) {
            if (ts.treasures.owner_faction[i] != 0) { item = i; break; }
        }
        int oid = turn_find_idle_officer(sc, &ts, c_from);
        if (oid < 0) { turn_cheat_reset_actions(&ts); oid = turn_find_idle_officer(sc, &ts, c_from); }
        TurnResult r_buy = {0}, r_sell = {0};
        turn_cheat_reset_actions(&ts);
        bool b_ok = (item >= 0) && turn_merchant_treasure(&ts, sc, c_from, oid, item, true, &r_buy);
        bool g_ok = b_ok && treasure_grant(&ts.treasures, sc, item, oid);
        bool c_ok = g_ok && treasure_confiscate(&ts.treasures, sc, item, 0);
        turn_cheat_reset_actions(&ts);
        bool s_ok = c_ok && turn_merchant_treasure(&ts, sc, c_from, oid, item, false, &r_sell);
        mr_ok = (b_ok && g_ok && c_ok && s_ok && ts.treasures.owner_faction[item] == -1);
        printf("[V29] merchant item=%d price=%d buy=%d conf=%d sell+%dG\n",
               item, treasure_price(item), b_ok ? 1 : 0, c_ok ? 1 : 0, r_sell.d_gold);

        // (e) Personnel appoint lord & dismiss officer (任命 / 解雇)
        int ids[16];
        int n_off = turn_list_castle_officers(sc, 0, c_from, ids, 16);
        int alt = -1;
        for (int i = 0; i < n_off; i++) {
            if (ids[i] != sc->castles[c_from].lord_officer_id) { alt = ids[i]; break; }
        }
        if (alt >= 0) {
            int orig_lord = sc->castles[c_from].lord_officer_id;
            TurnResult r_ap = {0}, r_dm = {0};
            bool ap_ok = turn_appoint_lord(&ts, sc, c_from, alt, &r_ap) &&
                         (sc->castles[c_from].lord_officer_id == alt);
            bool dm_ok = ap_ok && turn_dismiss_officer(&ts, sc, c_from, orig_lord, &r_dm) &&
                         (sc->officers[orig_lord].faction_id == -1);
            hr_ok = (ap_ok && dm_ok);
            printf("[V29] personnel appoint=%d dismiss=%d new_lord=%d\n",
                   ap_ok ? 1 : 0, dm_ok ? 1 : 0, sc->castles[c_from].lord_officer_id);
        }
    }

    if (sc_ok && tr_ok && wk_ok && sh_ok && mr_ok && hr_ok) {
        printf("[V29-SELFTEST] ALL PASS\n");
    } else {
        printf("[V29-SELFTEST] FAIL\n");
    }

    free(sc);
}

static bool council_dispatch_ext(HudCouncilExtAction ext, TurnState *ts,
                                 Scenario *sc, int castle_id, TurnResult *out) {
    if (!ts || !sc || !out || castle_id < 0 || castle_id >= sc->num_castles) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    out->castle_id = castle_id;
    out->officer_id = -1;

    const ScenarioCastle *cs = &sc->castles[castle_id];
    int adj_enemy = -1;
    int adj_ally  = -1;
    for (int i = 0; i < cs->num_conns; i++) {
        int nc = cs->conns[i];
        if (nc < 0 || nc >= sc->num_castles) continue;
        if (sc->castles[nc].faction_id != ts->player_faction && adj_enemy < 0) {
            adj_enemy = nc;
        } else if (sc->castles[nc].faction_id == ts->player_faction && adj_ally < 0) {
            adj_ally = nc;
        }
    }

    switch (ext) {
        case HUD_CO_EXT_RICE_TRADE: {
            bool buy = (cs->rice < 1500);
            return turn_rice_trade(ts, sc, castle_id, -1, buy, 200, out);
        }
        case HUD_CO_EXT_INSPECT_MINE:
            return turn_run_inspection(ts, sc, castle_id, -1, out);
        case HUD_CO_EXT_WAKA_BANQUET:
            return turn_hold_waka_banquet(ts, sc, castle_id, -1, out);
        case HUD_CO_EXT_NPC_COURT:
            return turn_run_npc_action(ts, sc, castle_id, -1, TURN_NPC_MASAKO, out);
        case HUD_CO_EXT_MERCHANT: {
            int item = -1;
            for (int i = 0; i < TREASURE_COUNT; i++) {
                if (ts->treasures.owner_faction[i] != ts->player_faction) {
                    item = i;
                    break;
                }
            }
            if (item < 0) return false;
            return turn_merchant_treasure(ts, sc, castle_id, -1, item, true, out);
        }
        case HUD_CO_EXT_COERCE:
            if (adj_enemy < 0) return false;
            return turn_coerce_vassal(ts, sc, castle_id, adj_enemy, -1, out);
        case HUD_CO_EXT_PILGRIMAGE:
            return turn_shrine_pilgrimage(ts, sc, castle_id, -1, out);
        case HUD_CO_EXT_DELEGATE: {
            bool next_d = !turn_is_castle_delegated(ts, castle_id);
            turn_set_castle_delegated(ts, castle_id, next_d);
            out->ok = true;
            snprintf(out->text, sizeof(out->text), "DELEGATE %s -> %s",
                     cs->name_sjis, next_d ? "ON" : "OFF");
            return true;
        }
        case HUD_CO_EXT_SPY:
        case HUD_CO_EXT_ARSON:
        case HUD_CO_EXT_RAID:
        case HUD_CO_EXT_KAMURO: {
            TurnCovertOp op = (ext == HUD_CO_EXT_SPY)    ? TURN_COVERT_SPY
                            : (ext == HUD_CO_EXT_ARSON)  ? TURN_COVERT_ARSON
                            : (ext == HUD_CO_EXT_RAID)   ? TURN_COVERT_RAID
                                                         : TURN_COVERT_KAMURO;
            if (op != TURN_COVERT_KAMURO && adj_enemy < 0) return false;
            TurnCovertResult cr;
            bool ok = turn_run_covert_op(ts, sc, castle_id, adj_enemy, -1, op, &cr);
            out->ok = ok;
            snprintf(out->text, sizeof(out->text), "%s", cr.text);
            return ok;
        }
        case HUD_CO_EXT_TRAIN:
            return turn_train_troops(ts, sc, castle_id, -1, true, out);
        case HUD_CO_EXT_TRANSPORT:
            if (adj_ally < 0) return false;
            return turn_transport_supplies(ts, sc, castle_id, adj_ally, -1,
                                           100, 100, 50, out);
        case HUD_CO_EXT_HUNT:
            return turn_run_npc_action(ts, sc, castle_id, -1, TURN_NPC_HUNT, out);
        default:
            return false;
    }
}

static void v30_selftest_run(void) {
    char sn_path[512], chikei_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);
    snprintf(chikei_path, sizeof(chikei_path), "%s/Hchikei.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));
    bool t_ok = kassen_terrain_load(chikei_path);

    bool coe_ok = false, adm_ok = false, npc_ok = false, sk_ok = false, mode_ok = false;

    if (sc_ok && t_ok) {
        TurnState ts;
        turn_init(&ts, sc, 0);
        int c_from = 30;
        int c_tgt  = 29;
        sc->castles[c_from].gold = 5000;
        sc->castles[c_from].troops = 5000;
        sc->castles[c_tgt].defense = 40;
        sc->castles[c_tgt].morale = 20;
        ts.prestige = 300;

        // (a) Coercion diplomacy (脅迫 / 服従要請)
        TurnResult r_coe = {0};
        turn_cheat_reset_actions(&ts);
        coe_ok = turn_coerce_vassal(&ts, sc, c_from, c_tgt, -1, &r_coe) &&
                 (sc->castles[c_tgt].faction_id == 0);
        printf("[V30] coerce ok=%d target_faction=%d\n",
               coe_ok ? 1 : 0, sc->castles[c_tgt].faction_id);

        // (b) Delegation (委任), Inspection (巡検), Troop Formation (編成)
        turn_set_castle_delegated(&ts, c_tgt, true);
        bool del_on = turn_is_castle_delegated(&ts, c_tgt);
        TurnResult r_ins = {0}, r_org = {0};
        turn_cheat_reset_actions(&ts);
        bool ins_ok = turn_run_inspection(&ts, sc, c_from, -1, &r_ins) && (r_ins.d_rice == 60);
        int oid = turn_find_idle_officer(sc, &ts, c_from);
        if (oid < 0) { turn_cheat_reset_actions(&ts); oid = turn_find_idle_officer(sc, &ts, c_from); }
        int p_before = sc->officers[oid].troops;
        bool org_ok = turn_reorganize_troops(&ts, sc, c_from, oid, 120, &r_org) &&
                      (sc->officers[oid].troops == p_before + 120);
        adm_ok = (del_on && ins_ok && org_ok);
        printf("[V30] admin delegate=%d inspect_rice+%d org+%d\n",
               del_on ? 1 : 0, r_ins.d_rice, sc->officers[oid].troops - p_before);

        // (c) Special NPC actions (白拍子 / 政子 / 狩猟)
        TurnResult r_n1 = {0}, r_n2 = {0}, r_n3 = {0};
        turn_cheat_reset_actions(&ts);
        bool n1 = turn_run_npc_action(&ts, sc, c_from, oid, TURN_NPC_SHIRABYOSHI, &r_n1);
        turn_cheat_reset_actions(&ts);
        int p_pre = ts.prestige;
        bool n2 = turn_run_npc_action(&ts, sc, c_from, oid, TURN_NPC_MASAKO, &r_n2);
        turn_cheat_reset_actions(&ts);
        int tr_pre = sc->castles[c_from].training;
        bool n3 = turn_run_npc_action(&ts, sc, c_from, oid, TURN_NPC_HUNT, &r_n3);
        npc_ok = (n1 && n2 && n3 && ts.prestige == p_pre + 20 && sc->castles[c_from].training >= tr_pre);
        printf("[V30] npc shira=%d masako=%d hunt=%d prest=%d->%d\n",
               n1 ? 1 : 0, n2 ? 1 : 0, n3 ? 1 : 0, p_pre, ts.prestige);

        // (d) Remaining 3 battlefield skills (散兵 / 誘兵 / 落武者狩り)
        sc->castles[c_tgt].faction_id = 1; // restore enemy for battle init
        KassenState ks;
        kassen_begin(&ks, sc, c_from, c_tgt, sc->castles[c_from].lord_officer_id);
        KassenGridState gs;
        kassen_grid_init(&gs, &ks);
        int u1_before = gs.units[1].troops;
        int def_before = ks.def_troops;
        bool s4 = kassen_grid_use_skill(&gs, &ks, sc, 0, KASSEN_SKILL_SCATTER);
        bool s5 = kassen_grid_use_skill(&gs, &ks, sc, 1, KASSEN_SKILL_LURE);
        bool s6 = kassen_grid_use_skill(&gs, &ks, sc, 2, KASSEN_SKILL_HUNT_STRAGGLERS);
        sk_ok = (s4 && s5 && s6 && gs.units[1].troops > u1_before && ks.def_troops < def_before);
        printf("[V30] skills2 scatter=%d lure=%d hunt=%d u1=%d->%d def=%d->%d\n",
               s4 ? 1 : 0, s5 ? 1 : 0, s6 ? 1 : 0,
               u1_before, gs.units[1].troops, def_before, ks.def_troops);

        // (e) Mirumiru AI-watch & 2P hotseat
        turn_set_mirumiru_mode(&ts, true);
        turn_set_player2_faction(&ts, 1);
        mode_ok = (ts.mirumiru_mode && ts.player2_faction == 1);
        printf("[V30] modes mirumiru=%d p2_faction=%d\n",
               ts.mirumiru_mode ? 1 : 0, ts.player2_faction);
    }

    if (sc_ok && t_ok && coe_ok && adm_ok && npc_ok && sk_ok && mode_ok) {
        printf("[V30-SELFTEST] ALL PASS\n");
    } else {
        printf("[V30-SELFTEST] FAIL\n");
    }

    free(sc);
    kassen_terrain_free();
}


// ---------------------------------------------------------------------------
// V33: Exact Main.exe 38CD P-Code formula verification selftest
// ---------------------------------------------------------------------------





typedef struct {
    uint16_t enemy_troops;
    uint16_t stat_a;
    uint16_t stat_b;
    uint16_t stat_c;
    uint16_t has_bonus;
    uint16_t captured_prob;
} Vm38cdTestCtx;

static Vm38cdStatus vm_test_43b3_1c2a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    *out_ret = (nargs > 0 && args[0] != 0) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_troops(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs;
    *out_ret = ((Vm38cdTestCtx *)ud)->enemy_troops;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_officer_id(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    *out_ret = (nargs > 0) ? args[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_stat_a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs;
    *out_ret = ((Vm38cdTestCtx *)ud)->stat_a;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_stat_b(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs;
    *out_ret = ((Vm38cdTestCtx *)ud)->stat_b;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_stat_c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs;
    *out_ret = ((Vm38cdTestCtx *)ud)->stat_c;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_has_bonus(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs;
    *out_ret = ((Vm38cdTestCtx *)ud)->has_bonus;
    return VM38CD_OK;
}

static Vm38cdStatus vm_test_roll_pct(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm;
    Vm38cdTestCtx *ctx = (Vm38cdTestCtx *)ud;
    uint16_t prob = (nargs > 0) ? args[0] : 0u;
    ctx->captured_prob = prob;
    *out_ret = (prob >= 20u) ? 1u : 0u;
    return VM38CD_OK;
}

static void vm38cd_selftest_run(void) {
    Vm38cd vm;
    if (!vm38cd_init(&vm)) {
        printf("[VM38CD-SELFTEST] FAIL (init)\n");
        return;
    }
    vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);

    Vm38cdStatus st = vm38cd_load_main_exe(&vm, "games/yphz/Main.exe");
    bool unpack_ok = (st == VM38CD_OK && vm.module_count == 27 && vm.func_count == 2118 &&
                      vm38cd_find_func(&vm, 0x18A8Eu) != NULL &&
                      vm38cd_find_func(&vm, 0x18E42u) != NULL &&
                      vm38cd_find_func(&vm, 0x18AA8u) != NULL &&
                      vm38cd_find_func(&vm, 0x26FEEu) != NULL);
    printf("[VM38CD] unpack status=%s mods=%d funcs=%d\n",
           vm38cd_status_str(st), vm.module_count, vm.func_count);

    /* 2. Pure P-Code identity: fn_18A6_002E @ 0x18A8E */
    uint16_t id_args[1] = { 0x1337u };
    uint32_t id_ret = 0;
    Vm38cdStatus st_id = vm38cd_call(&vm, 0x18A8Eu, id_args, 1, &id_ret);
    bool id_ok = (st_id == VM38CD_OK && id_ret == 0x1337u);
    printf("[VM38CD] pure_id status=%s ret=0x%04X\n", vm38cd_status_str(st_id), (unsigned)id_ret);

    /* 3. Real P-Code loop + DGROUP indexed array: fn_18A6_03E2 @ 0x18E42 */
    const uint16_t arr5_off = 0xE000u;
    const int16_t arr5[6] = { 10, 20, 30, 40, 50, -1 };
    for (int i = 0; i < 6; i++) {
        vm38cd_wr16(&vm, vm.ds, (uint16_t)(arr5_off + (uint16_t)i * 2u), (uint16_t)arr5[i]);
    }
    const uint16_t arr10_off = 0xE040u;
    for (int i = 0; i < 10; i++) {
        vm38cd_wr16(&vm, vm.ds, (uint16_t)(arr10_off + (uint16_t)i * 2u), (uint16_t)(100 + i));
    }
    uint32_t len5 = 0, len8 = 0;
    uint16_t a5[1] = { arr5_off }, a10[1] = { arr10_off };
    Vm38cdStatus st_l5 = vm38cd_call(&vm, 0x18E42u, a5, 1, &len5);
    Vm38cdStatus st_l8 = vm38cd_call(&vm, 0x18E42u, a10, 1, &len8);
    bool loop_ok = (st_l5 == VM38CD_OK && len5 == 5u && st_l8 == VM38CD_OK && len8 == 8u);
    printf("[VM38CD] loop_idx len5=%u len8=%u\n", (unsigned)len5, (unsigned)len8);

    /* 4. Native 8086 thunk bridge: fn_18A6_0048 @ 0x18AA8 -> CALLN_S 43B3:1C2A */
    vm38cd_register_native(&vm, 0x43B3u, 0x1C2Au, vm_test_43b3_1c2a, 1, VM38CD_RET_W16, "chk_flag", NULL);
    uint16_t t0[1] = { 0u }, t1[1] = { 7u };
    uint32_t r0 = 99u, r1 = 99u;
    Vm38cdStatus st_n0 = vm38cd_call(&vm, 0x18AA8u, t0, 1, &r0);
    Vm38cdStatus st_n1 = vm38cd_call(&vm, 0x18AA8u, t1, 1, &r1);
    bool thunk_ok = (st_n0 == VM38CD_OK && r0 == 0u && st_n1 == VM38CD_OK && r1 == 1u);
    printf("[VM38CD] thunk_bridge r0=%u r1=%u native_calls=%u\n",
           (unsigned)r0, (unsigned)r1, (unsigned)vm.native_calls);

    /* 5. Live battle P-Code: kassen_agitate_prob @ 0x26FEE (2078:686E) */
    vm38cd_register_default_natives(&vm);
    Vm38cdTestCtx ctx = { 80u, 80u, 60u, 72u, 1u, 0u };
    vm38cd_register_native(&vm, 0x43B3u, 0x3840u, vm_test_troops,     1, VM38CD_RET_W16, "unit_troops", &ctx);
    vm38cd_register_native(&vm, 0x43B3u, 0x35FAu, vm_test_officer_id, 1, VM38CD_RET_W16, "unit_officer", &ctx);
    vm38cd_register_native(&vm, 0x43B3u, 0x09D0u, vm_test_stat_a,     1, VM38CD_RET_W16, "stat_a", &ctx);
    vm38cd_register_native(&vm, 0x43B3u, 0x07D8u, vm_test_stat_b,     1, VM38CD_RET_W16, "stat_b", &ctx);
    vm38cd_register_native(&vm, 0x43B3u, 0x0D12u, vm_test_stat_c,     1, VM38CD_RET_W16, "stat_c", &ctx);
    vm38cd_register_native(&vm, 0x2078u, 0x6530u, vm_test_has_bonus,  1, VM38CD_RET_W16, "has_bonus", &ctx);
    vm38cd_register_native(&vm, 0x3B1Au, 0x5C02u, vm_test_roll_pct,   1, VM38CD_RET_W16, "roll_pct", &ctx);

    uint16_t ag_args[2] = { 1u, 2u };
    uint32_t ag_low = 99u, ag_hi = 99u;
    Vm38cdStatus st_ag0 = vm38cd_call(&vm, 0x26FEEu, ag_args, 2, &ag_low);
    ctx.enemy_troops = 500u;
    Vm38cdStatus st_ag1 = vm38cd_call(&vm, 0x26FEEu, ag_args, 2, &ag_hi);
    /* Expected prob: (max(80,60)>>2) + (72/6) = 20 + 12 = 32; + pct(32,15)=4 => 36 */
    bool battle_ok = (st_ag0 == VM38CD_OK && ag_low == 0u &&
                      st_ag1 == VM38CD_OK && ag_hi == 1u &&
                      ctx.captured_prob == 36u);
    printf("[VM38CD] kassen_agitate low=%u hi=%u prob=%u steps=%u\n",
           (unsigned)ag_low, (unsigned)ag_hi, (unsigned)ctx.captured_prob, (unsigned)vm.steps);

    vm38cd_destroy(&vm);

    if (unpack_ok && id_ok && loop_ok && thunk_ok && battle_ok) {
        printf("[VM38CD-SELFTEST] ALL PASS\n");
    } else {
        printf("[VM38CD-SELFTEST] FAIL (unpack=%d id=%d loop=%d thunk=%d battle=%d)\n",
               unpack_ok ? 1 : 0, id_ok ? 1 : 0, loop_ok ? 1 : 0, thunk_ok ? 1 : 0, battle_ok ? 1 : 0);
    }
}


static Vm38cdStatus vm_hal_test_bonus0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 1u;
    return VM38CD_OK;
}

static void vm38cd_hal_selftest_run(void) {
    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-HAL-SELFTEST] FAIL (init/load)\n");
        vm38cd_destroy(&vm);
        return;
    }

    vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    (void)vm38cd_hal_attach_messages(&vm, "games/yphz/Message.gp");

    /* 1. Verify Sndata.gp -> 0x556F / 0x5C72 / DGROUP mapping via live 43B3:* thunks */
    uint16_t yr = vm38cd_rd16(&vm, vm.ds, VM38CD_DS_YEAR);
    uint8_t  mo = vm38cd_rd8(&vm, vm.ds, VM38CD_DS_MONTH);
    uint16_t yoichi_arg[1] = { 40u };
    uint32_t yoichi_skl = 0u, yoichi_lead = 0u;
    vm38cd_call_native(&vm, 0x43B3u, 0x1092u, yoichi_arg, 1, &yoichi_skl);
    vm38cd_call_native(&vm, 0x43B3u, 0x07D8u, yoichi_arg, 1, &yoichi_lead);
    bool map_ok = (yr == 1180u && mo == 9u &&
                   ((yoichi_skl & SKILL_BIT_KYUJUTSU) != 0u) &&
                   (int)yoichi_lead == sc.officers[40].lead);
    printf("[VM38CD-HAL] sndata_map date=%u/%u yoichi_skl=0x%02X lead=%u\n",
           (unsigned)yr, (unsigned)mo, (unsigned)(yoichi_skl & 0xFFu), (unsigned)yoichi_lead);

    /* 2. Verify 43B3 castle adjacency + clamped write-back + Scenario sync */
    int c0 = 0;
    int adj_c = (sc.castles[c0].num_conns > 0) ? sc.castles[c0].conns[0] : 1;
    uint16_t adj_args[2] = { (uint16_t)c0, (uint16_t)adj_c };
    uint16_t non_args[2] = { 0u, 38u };
    uint32_t is_adj = 0u, is_non = 1u;
    vm38cd_call_native(&vm, 0x43B3u, 0x20F0u, adj_args, 2, &is_adj);
    vm38cd_call_native(&vm, 0x43B3u, 0x20F0u, non_args, 2, &is_non);

    uint16_t g_args[2] = { 0u, (uint16_t)(sc.castles[0].rice + 100) };
    uint16_t t_args[2] = { 0u, 150u };
    uint16_t m_args[2] = { 0u, 1200u };
    vm38cd_call_native(&vm, 0x43B3u, 0x5362u, g_args, 2, NULL);
    vm38cd_call_native(&vm, 0x43B3u, 0x5410u, t_args, 2, NULL);
    vm38cd_call_native(&vm, 0x43B3u, 0x5440u, m_args, 2, NULL);
    vm38cd_sync_scenario_from_ram(&vm, &sc);
    bool rw_ok = (is_adj == 1u && is_non == 0u &&
                  sc.castles[0].gold == sc.castles[0].rice &&
                  sc.castles[0].training == 100 &&
                  sc.castles[0].morale == MAX_CASTLE_MORALE);
    printf("[VM38CD-HAL] castle_rw adj=%u/%u gold=%d trn=%d mor=%d\n",
           (unsigned)is_adj, (unsigned)is_non,
           sc.castles[0].gold, sc.castles[0].training, sc.castles[0].morale);

    /* 3. Live 0x26FEE battle P-Code reading real Sndata Officer #40 + Unit[0..1] RAM */
    vm38cd_set_unit(&vm, 0, 40u, 0u, 400u, 90u, 1u);
    vm38cd_set_unit(&vm, 1, 1u,  1u,  80u, 70u, 1u);
    vm38cd_register_native(&vm, 0x2078u, 0x6530u, vm_hal_test_bonus0, 1, VM38CD_RET_W16, "has_bonus", NULL);
    uint16_t ag_args[2] = { 0u, 1u };
    uint32_t ag0 = 99u, ag1 = 99u;
    Vm38cdStatus st0 = vm38cd_call(&vm, 0x26FEEu, ag_args, 2, &ag0);
    vm38cd_set_unit(&vm, 1, 1u, 1u, 500u, 70u, 1u);
    Vm38cdStatus st1 = vm38cd_call(&vm, 0x26FEEu, ag_args, 2, &ag1);
    bool live_ok = (st0 == VM38CD_OK && ag0 == 0u && st1 == VM38CD_OK && (ag1 == 0u || ag1 == 1u));
    printf("[VM38CD-HAL] live_26fee st=%s/%s low=%u hi=%u\n",
           vm38cd_status_str(st0), vm38cd_status_str(st1), (unsigned)ag0, (unsigned)ag1);

    /* 4. PC-98 HAL thunks: hal_video + input queue + live FmdrvPlayer OPL2 SE mixer */
    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, false);
    Vm38cdHal hal = { &sc, NULL, &fmdrv, false, true };
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_hal_push_key(&vm, 0x000Du);
    vm38cd_hal_push_key(&vm, 0x001Bu);

    uint16_t v_arg[1] = { 1u };
    uint16_t se_arg[1] = { (uint16_t)OPL2_SE_FANFARE };
    uint16_t bgm_arg[1] = { 5u };
    uint32_t k1 = 0u, k2 = 0u;
    vm38cd_call_native(&vm, 0x1055u, 0x0E06u, v_arg, 1, NULL);
    vm38cd_call_native(&vm, 0x3B1Au, 0x71C2u, v_arg, 1, NULL);
    vm38cd_call_native(&vm, 0x3B1Au, 0x7F9Au, v_arg, 1, NULL);
    vm38cd_call_native(&vm, 0x1055u, 0x0E28u, v_arg, 1, &k1);
    vm38cd_call_native(&vm, 0x1055u, 0x0E28u, v_arg, 1, &k2);
    vm38cd_call_native(&vm, 0x3B1Au, 0x1690u, se_arg, 1, NULL);
    vm38cd_call_native(&vm, 0x3B1Au, 0x16B0u, bgm_arg, 1, NULL);

    int16_t pcm[256];
    fmdrv_render_samples(&fmdrv, pcm, 256);
    int peak = 0;
    for (int i = 0; i < 256; i++) {
        int a = pcm[i] < 0 ? -pcm[i] : pcm[i];
        if (a > peak) peak = a;
    }
    bool hal_ok = (vm.hal_video_ops == 3u && vm.hal_input_ops == 2u && vm.hal_audio_ops == 2u &&
                   k1 == 0x000Du && k2 == 0x001Bu && vm.last_bgm_track == 5u && peak > 0);
    printf("[VM38CD-HAL] pc98_hal vid=%u inp=%u aud=%u keys=0x%02X/0x%02X bgm=%u peak=%d\n",
           (unsigned)vm.hal_video_ops, (unsigned)vm.hal_input_ops, (unsigned)vm.hal_audio_ops,
           (unsigned)k1, (unsigned)k2, (unsigned)vm.last_bgm_track, peak);

    vm38cd_destroy(&vm);

    if (map_ok && rw_ok && live_ok && hal_ok) {
        printf("[VM38CD-HAL-SELFTEST] ALL PASS\n");
    } else {
        printf("[VM38CD-HAL-SELFTEST] FAIL (map=%d rw=%d live=%d hal=%d)\n",
               map_ok ? 1 : 0, rw_ok ? 1 : 0, live_ok ? 1 : 0, hal_ok ? 1 : 0);
    }
}



static void run_vm38cd_native_smoke(void) {
    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-NATIVE-SMOKE] ok=0 reason=init_load\n");
        vm38cd_destroy(&vm);
        return;
    }

    bool default_native = (vm38cd_get_exec_mode(&vm) == VM38CD_EXEC_NATIVE_ONLY);
    /* Before installing overrides, calling a P-Code entry must fail with INTERP_DISABLED */
    uint32_t probe_ret = 0u;
    uint16_t probe_arg[1] = { 0u };
    Vm38cdStatus guard_st = vm38cd_call(&vm, 0x18A8Eu, probe_arg, 1u, &probe_ret);
    bool guard_ok = (guard_st == VM38CD_ERR_INTERP_DISABLED && vm.interp_exec_hits == 0u);

    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, false);
    Vm38cdHal hal = { &sc, NULL, &fmdrv, false, true };
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    int installed = pcode_decomp_install_overrides(&vm);
    vm.probe_mode = true;
    vm.max_steps = 25000u;

    vm38cd_wr16(&vm, vm.ds, 0x9000u, 0u);
    vm38cd_wr16(&vm, vm.ds, 0x9002u, 1u);
    vm38cd_wr16(&vm, vm.ds, 0x9004u, 2u);
    vm38cd_wr16(&vm, vm.ds, 0x9006u, 0xFFFFu);
    vm38cd_set_unit(&vm, 0, 40u, 0u, 450u, 90u, 1u);
    vm38cd_set_unit(&vm, 1,  1u, 1u, 500u, 75u, 1u);

    static const struct { uint32_t lin; uint8_t nargs; uint16_t a[4]; } smoke_fns[] = {
        { 0x18A8Eu, 1, { 0x1337u, 0u, 0u, 0u } },
        { 0x1207Cu, 2, { 0u, 0xC000u, 0u, 0u } },
        { 0x26FEEu, 2, { 0u, 1u, 0u, 0u } },
        { 0x2A7DEu, 1, { 0u, 0u, 0u, 0u } },
        { 0x31CE6u, 2, { 0u, 100u, 0u, 0u } },
        { 0x2932Eu, 1, { 0u, 0u, 0u, 0u } },
        { 0x292F6u, 1, { 0u, 0u, 0u, 0u } },
        { 0x1CED8u, 0, { 0u, 0u, 0u, 0u } },
        { 0x1D04Cu, 0, { 0u, 0u, 0u, 0u } },
        { 0x1D150u, 0, { 0u, 0u, 0u, 0u } },
    };
    int ran = 0, ok_cnt = 0;
    for (size_t i = 0; i < sizeof(smoke_fns) / sizeof(smoke_fns[0]); i++) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(&vm, smoke_fns[i].lin, smoke_fns[i].a, smoke_fns[i].nargs, &r);
        ran++;
        if (st == VM38CD_OK) ok_cnt++;
    }

    bool all_ok = (default_native && guard_ok && installed == 2118 &&
                   ok_cnt == ran && vm.interp_exec_hits == 0u &&
                   vm.native_dispatch_hits >= (uint64_t)ran && vm.unhandled_count == 0);
    printf("[VM38CD-NATIVE-SMOKE] ok=%d mode=%s interp_compiled=%d guard=%d inst=%d ran=%d/%d native_hits=%llu interp_hits=%llu unh=%d\n",
           all_ok ? 1 : 0,
           vm38cd_exec_mode_str(vm38cd_get_exec_mode(&vm)),
           vm38cd_interpreter_compiled_in() ? 1 : 0,
           guard_ok ? 1 : 0,
           installed, ok_cnt, ran,
           (unsigned long long)vm.native_dispatch_hits,
           (unsigned long long)vm.interp_exec_hits,
           vm.unhandled_count);
    vm38cd_destroy(&vm);
}

static void run_vm38cd_turn(bool verify_interp) {
    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-TURN] FAIL (init/load)\n");
        vm38cd_destroy(&vm);
        return;
    }

    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, false);
    Vm38cdHal hal = { &sc, NULL, &fmdrv, false, true };
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    if (verify_interp) {
        vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);
    } else {
        (void)pcode_decomp_install_overrides(&vm);
    }
    vm.probe_mode = true;
    vm.max_steps = 25000u;
    /* Seed 0xFFFF-terminated ID list at DS:0x9000 for mod00/mod01 castle/officer list selectors */
    vm38cd_wr16(&vm, vm.ds, 0x9000u, 0u);
    vm38cd_wr16(&vm, vm.ds, 0x9002u, 1u);
    vm38cd_wr16(&vm, vm.ds, 0x9004u, 2u);
    vm38cd_wr16(&vm, vm.ds, 0x9006u, 0xFFFFu);

    static const struct { const char *name; uint32_t lin; uint8_t nargs; uint16_t a[5]; } turn_fns[] = {
        { "evt_kisegawa_check",      0x1CED8u, 0, { 0 } },
        { "evt_return_kyoto_check",  0x1D04Cu, 0, { 0 } },
        { "evt_kiyomori_death_check",0x1D150u, 0, { 0 } },
        { "evt_yoshinaka_kyoto_chk", 0x1D366u, 0, { 0 } },
        { "evt_fujikawa_check",      0x1D4EEu, 0, { 0 } },
        { "evt_fire_oxen_check",     0x1D58Cu, 0, { 0 } },
        { "evt_ichinotani_check",    0x1D61Cu, 0, { 0 } },
        { "evt_yashima_fan_check",   0x1D752u, 0, { 0 } },
        { "evt_asari_arrow_check",   0x1D832u, 0, { 0 } },
        { "cmd_yabusame_train",      0x330FAu, 1, { 0 } },
        { "cmd_shrine_pilgrimage",   0x33BF2u, 1, { 0 } },
        { "cmd_waka_banquet",        0x35230u, 1, { 0 } },
        { "cmd_develop_kaikon",      0x31E62u, 2, { 0, 0 } },
        { "strat_castle_tax_weight", 0x1C292u, 1, { 0 } },
        { "strat_monthly_clan_evt",  0x1CC3Eu, 1, { 0 } },
        { "strat_imperial_court",    0x21E34u, 0, { 0 } },
        { "strat_map_castle_scan",   0x120E4u, 2, { 0x9000, 0 } },
        { "strat_disaster_loop",     0x1C098u, 0, { 0 } },
        { "ai_officer_loyalty_eval", 0x34DFEu, 2, { 0, 254 } },
        { "ai_defection_eval",       0x35950u, 5, { 0, 0, 1, 2, 100 } },
        /* Mod 11/12 (28FD:*) court rank, strategic march confirm & historical event entries (21..30) */
        { "m12_march_confirm",       0x2C464u, 2, { 0, 1 } },
        { "m11_court_rank_grant",    0x2ADFEu, 2, { 0, 1 } },
        { "m12_yoshitsune_evt",      0x2A4A4u, 1, { 0 } },
        { "m11_saikai_rebuild_evt",  0x29F1Eu, 3, { 0, 0, 1 } },
        { "m11_merit_award_menu",    0x2B202u, 2, { 0, 1 } },
        { "m11_strategic_info",      0x2D2D2u, 3, { 0, 0, 0 } },
        { "m11_supply_expense",      0x2D6EAu, 4, { 0, 0, 0, 0 } },
        { "m11_clan_strat_eval",     0x2B626u, 1, { 0 } },
        { "m11_status_format",       0x2D4E2u, 2, { 0, 1 } },
        { "m12_treasure_select",     0x2ED58u, 1, { 0 } },
        /* Outermost mod00/mod01 (1055:*) world map, command menu, power map & army dispatch */
        { "m0_cmd_select_main",       0x1214Au, 1, { 0 } },
        { "m0_army_cmd_prompt",       0x1261Cu, 1, { 0 } },
        { "m0_strat_info_exp",        0x12780u, 1, { 0 } },
        { "m0_world_march_conf",      0x12BACu, 2, { 0, 1 } },
        { "m1_world_map_master",      0x12C36u, 2, { 0, 1 } },
        { "m0_faction_overview",      0x15F1Au, 1, { 0 } },
        { "m0_army_turn_dispatch",    0x160F8u, 1, { 0 } },
        { "m0_power_map_view",        0x16286u, 1, { 0 } },
        { "m1_castle_select_ui",      0x17B8Au, 1, { 0x9000u } },
        { "m0_officer_inspect",       0x1774Eu, 2, { 0x9000u, 0 } },
        /* Outermost mod02/mod04/mod05 (18A6:*) title menu, scenario init & C:SAVEDATA.GP UI */
        { "m5_game_start_menu",       0x1E070u, 0, { 0 } },
        { "m2_leader_select_ui",      0x1DB2Eu, 1, { 0 } },
        { "m2_user_assign_menu",      0x1EC8Cu, 0, { 0 } },
        { "m4_sndata_load_init",      0x1DE04u, 1, { 0 } },
        { "m5_savedata_slot_ui",      0x1E4FEu, 2, { 0, 0x9000u } },
        { "m4_savedata_check",        0x1E5B6u, 0, { 0 } },
        { "m4_savedata_load_ui",      0x1E6AEu, 0, { 0 } },
        { "m2_save_complete_msg",     0x1E45Cu, 0, { 0 } },
        { "m5_mainpal_load",          0x1B884u, 0, { 0 } },
        { "m2_clan_info_list",        0x18CDCu, 3, { 0x9000u, 0, 0 } },
    };

    int ran = 0, ok_cnt = 0;
    printf("[VM38CD-TURN] Running %zu Main.exe P-Code functions (Scenario 1: %d/%d, probe_mode=1)\n",
           sizeof(turn_fns) / sizeof(turn_fns[0]), sc.year, sc.month);
    for (size_t i = 0; i < sizeof(turn_fns) / sizeof(turn_fns[0]); i++) {
        uint32_t prev_steps = vm.steps;
        uint32_t ret = 0u;
        vm38cd_hal_push_key(&vm, 0x000Du);
        vm.osp = 0u; vm.depth = 0;
        Vm38cdStatus st = vm38cd_call(&vm, turn_fns[i].lin, turn_fns[i].a, turn_fns[i].nargs, &ret);
        uint32_t used = vm.steps - prev_steps;
        ran++;
        if (st == VM38CD_OK) ok_cnt++;
        if (st != VM38CD_OK) {
            printf("  %-26s @ 0x%05X -> %-14s op=0x%02X ext=0x%02X @0x%05X steps=%u\n",
                   turn_fns[i].name, (unsigned)turn_fns[i].lin,
                   vm38cd_status_str(st), (unsigned)vm.last_bad_op, (unsigned)vm.last_bad_ext,
                   (unsigned)vm.last_ip_lin, (unsigned)used);
        } else {
            printf("  %-26s @ 0x%05X -> %-14s ret=0x%04X steps=%u\n",
                   turn_fns[i].name, (unsigned)turn_fns[i].lin,
                   vm38cd_status_str(st), (unsigned)(ret & 0xFFFFu), (unsigned)used);
        }
    }

    vm38cd_sync_scenario_from_ram(&vm, &sc);
    vm38cd_print_unhandled(&vm);
    printf("[VM38CD-TURN] summary ran=%d ok=%d total_steps=%u native_calls=%u unhandled=%d mode=%s interp_hits=%llu\n",
           ran, ok_cnt, (unsigned)vm.steps, (unsigned)vm.native_calls, vm.unhandled_count,
           vm38cd_exec_mode_str(vm38cd_get_exec_mode(&vm)),
           (unsigned long long)vm.interp_exec_hits);
    vm38cd_destroy(&vm);
}

static void run_vm38cd_battle(bool verify_interp) {
    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-BATTLE] FAIL (init/load)\n");
        vm38cd_destroy(&vm);
        return;
    }

    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, false);
    Vm38cdHal hal = { &sc, NULL, &fmdrv, false, true };
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    if (verify_interp) {
        vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);
    } else {
        (void)pcode_decomp_install_overrides(&vm);
    }
    vm.probe_mode = true;
    vm.max_steps = 25000u;

    /* Populate live battle regiments in 0x5F81:0000 */
    vm38cd_set_unit(&vm, 0, 40u, 0u, 450u, 90u, 1u); /* Minamoto: Nasu no Yoichi #40 */
    vm38cd_set_unit(&vm, 1,  1u, 1u, 500u, 75u, 1u); /* Taira: Officer #1 */

    static const struct { const char *name; uint32_t lin; uint8_t nargs; uint16_t a[4]; } bat_fns[] = {
        { "kassen_agitate_prob",      0x26FEEu, 2, { 0, 1, 0, 0 } },
        { "kassen_field_recruit",     0x27766u, 2, { 0, 1, 0, 0 } },
        { "kassen_supply_desertion",  0x27A0Au, 2, { 0, 1, 0, 0 } },
        { "kassen_unit_turn_loop",    0x24CF6u, 0, { 0, 0, 0, 0 } },
        { "kassen_unit_march_check",  0x24B98u, 1, { 0, 0, 0, 0 } },
        { "kassen_ai_siege_supply",   0x27E9Cu, 1, { 0, 0, 0, 0 } },
        { "kassen_ai_morale_loss",    0x27F6Cu, 1, { 0, 0, 0, 0 } },
        { "kassen_siege_assault_eval",0x29C32u, 2, { 0, 0, 0, 0 } },
        { "kassen_cmd_entice",        0x27226u, 1, { 0, 0, 0, 0 } },
        { "kassen_cmd_scatter",       0x270F2u, 1, { 0, 0, 0, 0 } },
        { "kassen_cmd_assault_ex",    0x26CEAu, 2, { 0, 1, 0, 0 } },
        { "kassen_cmd_morale_clash",  0x26E84u, 2, { 0, 1, 0, 0 } },
        { "kassen_cmd_raid_clash",    0x26F7Cu, 2, { 0, 1, 0, 0 } },
        { "kassen_cmd_tactic_exec",   0x2708Au, 4, { 0, 1, 0, 1 } },
        { "kassen_cmd_flank_exec",    0x271A2u, 3, { 0, 1, 0, 0 } },
        { "kassen_cmd_select_main",   0x27870u, 1, { 0, 0, 0, 0 } },
        { "kassen_cmd_select_sub",    0x27B00u, 1, { 0, 0, 0, 0 } },
        { "kassen_ai_retreat_eval",   0x27BD6u, 1, { 0, 0, 0, 0 } },
        { "kassen_ai_siege_attrit",   0x27D28u, 1, { 0, 0, 0, 0 } },
        { "kassen_ai_morale_rout",    0x27E00u, 1, { 0, 0, 0, 0 } },
        /* Outermost 2078:* battle main loop & command orchestrators (21..30) */
        { "kassen_outer_attack_exec", 0x20E50u, 1, { 0, 0, 0, 0 } },
        { "kassen_outer_march_exec",  0x2113Eu, 1, { 0, 0, 0, 0 } },
        { "kassen_outer_strat_menu",  0x211ECu, 0, { 0, 0, 0, 0 } },
        { "kassen_outer_field_ai",    0x21360u, 1, { 0, 0, 0, 0 } },
        { "kassen_outer_phase_loop",  0x214E8u, 0, { 0, 0, 0, 0 } },
        { "kassen_outer_unit_cmd",    0x215B0u, 0, { 0, 0, 0, 0 } },
        { "kassen_outer_strike_loop", 0x2165Au, 0, { 0, 0, 0, 0 } },
        { "kassen_outer_end_check",   0x219C4u, 0, { 0, 0, 0, 0 } },
        { "kassen_outer_army_turn",   0x2208Au, 1, { 0, 0, 0, 0 } },
        { "kassen_outer_cmd_master",  0x2759Au, 1, { 0, 0, 0, 0 } },
    };

    int ran = 0, ok_cnt = 0;
    printf("[VM38CD-BATTLE] Running %zu Main.exe battle P-Code functions (Unit0=#40 450trp vs Unit1=#1 500trp)\n",
           sizeof(bat_fns) / sizeof(bat_fns[0]));
    for (size_t i = 0; i < sizeof(bat_fns) / sizeof(bat_fns[0]); i++) {
        uint32_t prev_steps = vm.steps;
        uint32_t ret = 0u;
        const uint16_t *args = bat_fns[i].a;
        vm38cd_hal_push_key(&vm, 0x000Du);
        vm.osp = 0u; vm.depth = 0;
        Vm38cdStatus st = vm38cd_call(&vm, bat_fns[i].lin, args, bat_fns[i].nargs, &ret);
        uint32_t used = vm.steps - prev_steps;
        ran++;
        if (st == VM38CD_OK) ok_cnt++;
        if (st != VM38CD_OK) {
            printf("  %-26s @ 0x%05X -> %-14s op=0x%02X ext=0x%02X @0x%05X steps=%u\n",
                   bat_fns[i].name, (unsigned)bat_fns[i].lin,
                   vm38cd_status_str(st), (unsigned)vm.last_bad_op, (unsigned)vm.last_bad_ext,
                   (unsigned)vm.last_ip_lin, (unsigned)used);
        } else {
            printf("  %-26s @ 0x%05X -> %-14s ret=0x%04X steps=%u\n",
                   bat_fns[i].name, (unsigned)bat_fns[i].lin,
                   vm38cd_status_str(st), (unsigned)(ret & 0xFFFFu), (unsigned)used);
        }
    }

    vm38cd_print_unhandled(&vm);
    printf("[VM38CD-BATTLE] summary ran=%d ok=%d total_steps=%u native_calls=%u unhandled=%d mode=%s interp_hits=%llu\n",
           ran, ok_cnt, (unsigned)vm.steps, (unsigned)vm.native_calls, vm.unhandled_count,
           vm38cd_exec_mode_str(vm38cd_get_exec_mode(&vm)),
           (unsigned long long)vm.interp_exec_hits);
    vm38cd_destroy(&vm);
}



static void run_vm38cd_campaign(int months, bool verify_interp) {
    if (months < 1) months = 6;
    if (months > 60) months = 60;

    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-CAMPAIGN] FAIL (init/load)\n");
        vm38cd_destroy(&vm);
        return;
    }

    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, false);
    Vm38cdHal hal = { &sc, NULL, &fmdrv, false, true };
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    if (verify_interp) {
        vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);
    } else {
        (void)pcode_decomp_install_overrides(&vm);
    }
    vm.probe_mode = true;
    vm.max_steps = 5000u;

    Vm38cdCampaign camp;
    if (!vm38cd_campaign_init(&camp, &vm, &sc, 0)) {
        printf("[VM38CD-CAMPAIGN] FAIL (campaign_init)\n");
        vm38cd_destroy(&vm);
        return;
    }

    printf("[VM38CD-CAMPAIGN] Starting %d-month Main.exe 38CD campaign (%u/%u, clans=%u, troops=%u)\n",
           months, (unsigned)camp.year, (unsigned)camp.month,
           (unsigned)camp.active_clans, (unsigned)camp.total_troops);

    int months_ok = 0;
    for (int m = 0; m < months; m++) {
        uint32_t prev_steps = vm.steps;
        uint32_t prev_nat   = vm.native_calls;
        uint16_t start_y = camp.year, start_m = camp.month;
        bool ok = vm38cd_campaign_step_month(&camp);
        if (ok) months_ok++;
        printf("  Month %02d (%u/%02u -> %u/%02u): %s  steps=%-5u nat=%-4u clans=%u trp=%u\n",
               m + 1, (unsigned)start_y, (unsigned)start_m,
               (unsigned)camp.year, (unsigned)camp.month,
               ok ? "OK  " : "WARN",
               (unsigned)(vm.steps - prev_steps),
               (unsigned)(vm.native_calls - prev_nat),
               (unsigned)camp.active_clans, (unsigned)camp.total_troops);
    }

    bool sc_sync = (sc.year == (int)camp.year && sc.month == (int)camp.month);
    vm38cd_print_unhandled(&vm);
    printf("[VM38CD-CAMPAIGN] summary months=%d/%d end_date=%u/%u pcode_ok=%u/%u total_steps=%u native_calls=%u sc_sync=%d unhandled=%d\n",
           months_ok, months, (unsigned)camp.year, (unsigned)camp.month,
           (unsigned)camp.total_pcode_ok, (unsigned)camp.total_pcode_calls,
           (unsigned)vm.steps, (unsigned)vm.native_calls,
           sc_sync ? 1 : 0, vm.unhandled_count);
    vm38cd_destroy(&vm);
}

static uint8_t *vm38cd_load_japan_map(int *out_w, int *out_h) {
    const int map_w = 1696, map_h = 360;
    if (out_w) *out_w = map_w;
    if (out_h) *out_h = map_h;
    size_t map_file_sz = 0;
    uint8_t *map_file_data = load_file("Mainmap.gp", &map_file_sz);
    if (!map_file_data) return NULL;
    uint8_t *px = (uint8_t *)calloc(1u, (size_t)map_w * (size_t)map_h);
    if (!px) { free(map_file_data); return NULL; }
    size_t off = 0;
    int cur_x = 0;
    for (int b = 0; b < 20; b++) {
        while (off + 6 <= map_file_sz && memcmp(map_file_data + off, "NPK016", 6) != 0) {
            off++;
        }
        if (off + 6 > map_file_sz) break;
        ImageDecoded blk = {0};
        size_t consumed = 0;
        if (nup4_decompress_block(map_file_data, map_file_sz, off, &blk, &consumed)) {
            if (b == 4 || b == 8 || b == 12 || b == 16) cur_x -= 16;
            for (int y = 0; y < blk.height && y < map_h; y++) {
                if (cur_x >= 0 && cur_x + blk.width <= map_w) {
                    memcpy(px + y * map_w + cur_x, blk.pixels + y * blk.width, (size_t)blk.width);
                }
            }
            cur_x += blk.width;
            free_decoded_image(&blk);
        }
        off += consumed;
    }
    free(map_file_data);
    return px;
}

static int vm38cd_draw_japan_map_overlay(const uint8_t *map_px,
                                         int map_w, int map_h,
                                         const Scenario *sc,
                                         const Vm38cd *vm,
                                         int scroll_x,
                                         int selected_castle,
                                         int dst_y, int view_h) {
    if (!map_px || !sc || !vm) return 0;
    if (scroll_x < 0) scroll_x = 0;
    if (scroll_x > map_w - PC98_WIDTH) scroll_x = map_w - PC98_WIDTH;

    /* Blit original PC-98 Mainmap.gp scaled vertically into [dst_y .. dst_y+view_h) */
    uint8_t *fb = hal_video_get_framebuffer();
    if (fb) {
        for (int vy = 0; vy < view_h; vy++) {
            int sy = (vy * map_h) / view_h;
            if (sy >= map_h) sy = map_h - 1;
            memcpy(fb + (dst_y + vy) * PC98_WIDTH,
                   map_px + sy * map_w + scroll_x,
                   PC98_WIDTH);
        }
    }

    /* Overlay all 39 castles read live from Main.exe 0x5C72 real-mode RAM */
    int drawn = 0;
    for (int cid = 0; cid < sc->num_castles && cid < VM38CD_MAX_CASTLES; cid++) {
        int sx = sc->castles[cid].map_x - scroll_x;
        int sy = dst_y + (sc->castles[cid].map_y * view_h) / map_h;
        if (sx < 8 || sx > PC98_WIDTH - 10 || sy < dst_y + 6 || sy > dst_y + view_h - 8) continue;

        uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
        uint16_t fac  = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x28u));
        uint8_t col = 7u;
        if (fac < (uint16_t)MAX_FACTIONS) {
            const FactionDef *fd = scenario_get_faction((int)fac);
            if (fd) col = fd->flag_color;
        }
        hal_video_fill_rect(sx - 5, sy - 5, 10, 10, col);
        hal_video_draw_rect(sx - 5, sy - 5, 10, 10, (cid == selected_castle) ? 6u : 7u);
        if (cid == selected_castle) {
            hal_video_draw_rect(sx - 7, sy - 7, 14, 14, 6u);
        }
        drawn++;
    }
    return drawn;
}


static int vm38cd_collect_march_targets(const Scenario *sc, const Vm38cd *vm,
                                        int cid, int out_targets[8], int *out_enemy_cnt) {
    if (out_enemy_cnt) *out_enemy_cnt = 0;
    if (!sc || !vm || !out_targets || cid < 0 || cid >= sc->num_castles) return 0;
    const ScenarioCastle *c = &sc->castles[cid];
    uint16_t my_fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                  (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE + 0x28u));
    int cnt = 0;
    for (int i = 0; i < c->num_conns && i < 8; i++) {
        int nb = c->conns[i];
        if (nb < 0 || nb >= sc->num_castles) continue;
        uint16_t nb_fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                      (uint16_t)((uint32_t)nb * VM38CD_CASTLE_STRIDE + 0x28u));
        if (nb_fac != my_fac) {
            out_targets[cnt++] = nb;
        }
    }
    if (out_enemy_cnt) *out_enemy_cnt = cnt;
    if (cnt == 0) {
        for (int i = 0; i < c->num_conns && i < 8; i++) {
            int nb = c->conns[i];
            if (nb >= 0 && nb < sc->num_castles) out_targets[cnt++] = nb;
        }
    }
    if (cnt == 0 && sc->num_castles > 1) {
        out_targets[cnt++] = (cid + 1) % sc->num_castles;
    }
    return cnt;
}

static void vm38cd_draw_march_link(int x0, int y0, int x1, int y1,
                                   int max_x, int min_y, int max_y, uint8_t color) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = (y1 > y0) ? -(y1 - y0) : -(y0 - y1);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    int step = 0;
    for (int guard = 0; guard < 1200; guard++) {
        if ((step % 6) < 4 && x0 >= 2 && x0 < max_x - 2 && y0 >= min_y + 2 && y0 < max_y - 2) {
            hal_video_draw_pixel(x0, y0, color);
            hal_video_draw_pixel(x0 + 1, y0, color);
            hal_video_draw_pixel(x0, y0 + 1, color);
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
        step++;
    }
}

typedef struct {
    int  from_cid;
    int  to_cid;
    int  faction_id;
    int  troops;
    bool is_naval;
    bool is_enemy;
    int  ttl;
} Vm38cdMapMarch;

static bool vm38cd_is_naval_route(const uint8_t *map_px, int map_w, int map_h,
                                  const Scenario *sc, int from_cid, int to_cid,
                                  int *out_sea_pct) {
    if (out_sea_pct) *out_sea_pct = 0;
    if (!map_px || !sc || map_w <= 0 || map_h <= 0) return false;
    if (from_cid < 0 || from_cid >= sc->num_castles || to_cid < 0 || to_cid >= sc->num_castles) return false;
    uint8_t sea_col = map_px[0]; /* Top-left corner of Mainmap.gp is open ocean */
    int x0 = sc->castles[from_cid].map_x;
    int y0 = sc->castles[from_cid].map_y;
    int x1 = sc->castles[to_cid].map_x;
    int y1 = sc->castles[to_cid].map_y;
    const int samples = 24;
    int sea_hits = 0;
    for (int i = 1; i < samples; i++) {
        int sx = x0 + ((x1 - x0) * i) / samples;
        int sy = y0 + ((y1 - y0) * i) / samples;
        if (sx >= 0 && sx < map_w && sy >= 0 && sy < map_h) {
            if (map_px[sy * map_w + sx] == sea_col) sea_hits++;
        }
    }
    int pct = (sea_hits * 100) / (samples - 1);
    if (out_sea_pct) *out_sea_pct = pct;
    return (sea_hits >= 5);
}

static void vm38cd_draw_animated_route(int x0, int y0, int x1, int y1,
                                       int max_x, int min_y, int max_y,
                                       uint8_t color, bool is_naval, uint32_t tick,
                                       int *out_tok_x, int *out_tok_y) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = (y1 > y0) ? -(y1 - y0) : -(y0 - y1);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    int step = 0;
    int phase = (int)(tick % 8u);
    int cx = x0, cy = y0;
    for (int guard = 0; guard < 1200; guard++) {
        int pat = (step - phase) & 7;
        bool draw_pt = is_naval ? (pat < 3 || pat == 5) : (pat < 5);
        if (draw_pt && cx >= 2 && cx < max_x - 2 && cy >= min_y + 2 && cy < max_y - 2) {
            int wave = is_naval ? (((step / 4) & 1) ? 1 : -1) : 0;
            int py = cy + wave;
            if (py >= min_y + 2 && py < max_y - 2) {
                hal_video_draw_pixel(cx, py, color);
                hal_video_draw_pixel(cx + 1, py, color);
                if (!is_naval) hal_video_draw_pixel(cx, py + 1, color);
            }
        }
        if (cx == x1 && cy == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; cx += sx; }
        if (e2 <= dx) { err += dx; cy += sy; }
        step++;
    }

    /* Animated moving army banner (land) or naval sail ship (sea) */
    int prog = (int)(tick % 40u);
    int tx = x0 + ((x1 - x0) * prog) / 40;
    int ty = y0 + ((y1 - y0) * prog) / 40;
    if (out_tok_x) *out_tok_x = tx;
    if (out_tok_y) *out_tok_y = ty;
    if (tx >= 8 && tx < max_x - 8 && ty >= min_y + 8 && ty < max_y - 8) {
        if (is_naval) {
            /* Ship hull (brown/gold) + white triangular sail + cyan wake */
            hal_video_fill_rect(tx - 4, ty + 1, 9, 3, 6u);
            hal_video_fill_rect(tx - 1, ty - 4, 2, 5, 7u);
            hal_video_fill_rect(tx + 1, ty - 3, 2, 4, 7u);
            hal_video_draw_pixel(tx - 5, ty + 3, 3u);
            hal_video_draw_pixel(tx + 5, ty + 3, 3u);
        } else {
            /* Marching army banner token */
            hal_video_fill_rect(tx - 3, ty - 3, 7, 7, color);
            hal_video_draw_rect(tx - 3, ty - 3, 7, 7, 7u);
            hal_video_fill_rect(tx, ty - 6, 1, 4, 7u);
            hal_video_fill_rect(tx + 1, ty - 6, 3, 2, color);
        }
    }
}

static int vm38cd_draw_map_routes_and_armies(const uint8_t *map_px, int map_w, int map_h,
                                             const Scenario *sc, const Vm38cd *vm,
                                             int scroll_x, int sel_castle,
                                             const int *tgts, int tgt_cnt, int cur_tgt,
                                             const Vm38cdMapMarch *marches, int march_cnt,
                                             uint32_t march_tick, bool highlight_attack,
                                             int *out_tok_x, int *out_tok_y) {
    if (!map_px || !sc || !vm || sel_castle < 0 || sel_castle >= sc->num_castles) return 0;
    const int dst_y = 32, view_h = 236, max_x = 432, max_y = dst_y + view_h;
    int sx0 = sc->castles[sel_castle].map_x - scroll_x;
    int sy0 = dst_y + (sc->castles[sel_castle].map_y * view_h) / map_h;
    int drawn = 0;

    /* Secondary adjacent routes (land=white/cyan, naval=blue-cyan wave) */
    for (int ti = 0; ti < tgt_cnt; ti++) {
        int cid = tgts[ti];
        if (cid == cur_tgt || cid < 0 || cid >= sc->num_castles) continue;
        int tx1 = sc->castles[cid].map_x - scroll_x;
        int ty1 = dst_y + (sc->castles[cid].map_y * view_h) / map_h;
        bool naval = vm38cd_is_naval_route(map_px, map_w, map_h, sc, sel_castle, cid, NULL);
        vm38cd_draw_march_link(sx0, sy0, tx1, ty1, max_x, dst_y, max_y, naval ? 3u : 7u);
        drawn++;
    }

    /* Active selected sortie route with real-time animated army/fleet token */
    bool cur_naval = false;
    int cur_sea_pct = 0;
    if (cur_tgt >= 0 && cur_tgt < sc->num_castles) {
        cur_naval = vm38cd_is_naval_route(map_px, map_w, map_h, sc, sel_castle, cur_tgt, &cur_sea_pct);
        int sx1 = sc->castles[cur_tgt].map_x - scroll_x;
        int sy1 = dst_y + (sc->castles[cur_tgt].map_y * view_h) / map_h;
        uint8_t rcol = highlight_attack ? 2u : (cur_naval ? 3u : 6u);
        vm38cd_draw_animated_route(sx0, sy0, sx1, sy1, max_x, dst_y, max_y,
                                   rcol, cur_naval, march_tick, out_tok_x, out_tok_y);
        drawn++;
    }

    /* Active AI invasion / regional march vectors */
    int threats = 0;
    for (int i = 0; i < march_cnt; i++) {
        if (marches[i].ttl <= 0) continue;
        int f = marches[i].from_cid, t = marches[i].to_cid;
        if (f < 0 || f >= sc->num_castles || t < 0 || t >= sc->num_castles) continue;
        int mx0 = sc->castles[f].map_x - scroll_x;
        int my0 = dst_y + (sc->castles[f].map_y * view_h) / map_h;
        int mx1 = sc->castles[t].map_x - scroll_x;
        int my1 = dst_y + (sc->castles[t].map_y * view_h) / map_h;
        vm38cd_draw_animated_route(mx0, my0, mx1, my1, max_x, dst_y, max_y,
                                   marches[i].is_enemy ? 2u : 4u, marches[i].is_naval,
                                   march_tick + (uint32_t)(i * 11), NULL, NULL);
        if (marches[i].is_enemy) threats++;
        drawn++;
    }

    /* Compact Route & Naval Legend Strip at bottom-left of map */
    hal_video_fill_rect(6, max_y - 20, 420, 18, 0u);
    hal_video_draw_rect(6, max_y - 20, 420, 18, cur_naval ? 3u : 6u);
    char rstrip[64];
    if (cur_naval) {
        snprintf(rstrip, sizeof(rstrip), "ROUTE C#%02d->C#%02d [NAVAL %d%%] THREAT:%d",
                 sel_castle, cur_tgt, cur_sea_pct, threats);
    } else {
        snprintf(rstrip, sizeof(rstrip), "ROUTE C#%02d->C#%02d [LAND] THREAT:%d",
                 sel_castle, cur_tgt, threats);
    }
    hal_video_draw_string_8x16(12, max_y - 19, rstrip, cur_naval ? 3u : 6u);
    return drawn;
}

/* V41: Mainobj.gp (24x32 4-plane map object sprites) & Mainstl.gp (NPK016 13-block stills)
 * rendered directly into the resident --vm38cd-sdl 640x400 PC-98 framebuffer. */
static int vm38cd_blit_mainobj_sprite(const RawSpriteBank *obj_bank, int tile_idx,
                                      int cx, int cy,
                                      int min_x, int max_x, int min_y, int max_y) {
    if (!obj_bank || obj_bank->count <= 0) return 0;
    int idx = tile_idx % obj_bank->count;
    if (idx < 0) idx += obj_bank->count;
    const RawSprite *spr = &obj_bank->tiles[idx];
    if (!spr->pixels || spr->width == 0 || spr->height == 0) return 0;
    int x0 = cx - (int)spr->width / 2;
    int y0 = cy - (int)spr->height / 2;
    int px_drawn = 0;
    for (int sy = 0; sy < (int)spr->height; sy++) {
        int dy = y0 + sy;
        if (dy < min_y || dy >= max_y) continue;
        const uint8_t *row = spr->pixels + (size_t)sy * spr->width;
        for (int sx = 0; sx < (int)spr->width; sx++) {
            int dx = x0 + sx;
            if (dx < min_x || dx >= max_x) continue;
            uint8_t col = row[sx];
            if (col == 0u) continue; /* PC-98 transparent key */
            hal_video_draw_pixel(dx, dy, col);
            px_drawn++;
        }
    }
    return px_drawn;
}

static int vm38cd_draw_mainobj_map_layer(const RawSpriteBank *obj_bank,
                                         const Scenario *sc, const Vm38cd *vm,
                                         int map_h, int scroll_x, int sel_castle,
                                         const Vm38cdMapMarch *marches, int march_cnt,
                                         uint32_t march_tick, int *out_pixels) {
    if (out_pixels) *out_pixels = 0;
    if (!obj_bank || obj_bank->count <= 0 || !sc || !vm || map_h <= 0) return 0;
    const int dst_y = 32, view_h = 236, max_x = 432, max_y = dst_y + view_h;
    int sprites_drawn = 0;
    int total_px = 0;

    /* Selected castle faction emblem / garrison object sprite from Mainobj.gp */
    if (sel_castle >= 0 && sel_castle < sc->num_castles) {
        int sx = sc->castles[sel_castle].map_x - scroll_x;
        int sy = dst_y + (sc->castles[sel_castle].map_y * view_h) / map_h;
        uint16_t fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                   (uint16_t)((uint32_t)sel_castle * VM38CD_CASTLE_STRIDE + 0x28u));
        int tile = (int)(fac % 12u);
        int px = vm38cd_blit_mainobj_sprite(obj_bank, tile, sx, sy - 6, 2, max_x - 2, dst_y + 2, max_y - 20);
        if (px > 0) {
            sprites_drawn++;
            total_px += px;
        }
    }

    /* Active marching armies & naval fleets rendered with Mainobj.gp 24x32 sprites */
    for (int i = 0; i < march_cnt; i++) {
        if (marches[i].ttl <= 0) continue;
        int f = marches[i].from_cid, t = marches[i].to_cid;
        if (f < 0 || f >= sc->num_castles || t < 0 || t >= sc->num_castles) continue;
        int mx0 = sc->castles[f].map_x - scroll_x;
        int my0 = dst_y + (sc->castles[f].map_y * view_h) / map_h;
        int mx1 = sc->castles[t].map_x - scroll_x;
        int my1 = dst_y + (sc->castles[t].map_y * view_h) / map_h;
        int prog = (int)((march_tick + (uint32_t)(i * 11)) % 40u);
        int tx = mx0 + ((mx1 - mx0) * prog) / 40;
        int ty = my0 + ((my1 - my0) * prog) / 40;
        int fac = (marches[i].faction_id >= 0) ? marches[i].faction_id : 0;
        int tile = marches[i].is_naval ? (36 + (fac % 8)) : (24 + (fac % 12));
        int px = vm38cd_blit_mainobj_sprite(obj_bank, tile, tx, ty, 2, max_x - 2, dst_y + 2, max_y - 20);
        if (px > 0) {
            sprites_drawn++;
            total_px += px;
        }
    }

    if (out_pixels) *out_pixels = total_px;
    return sprites_drawn;
}

static bool vm38cd_draw_mainstl_panel(const NpkFile *stl_pack, int faction_id,
                                      bool wide_banner,
                                      int dst_x, int dst_y, int dst_w, int dst_h,
                                      int *out_blk_w, int *out_blk_h, int *out_pixels) {
    if (out_blk_w) *out_blk_w = 0;
    if (out_blk_h) *out_blk_h = 0;
    if (out_pixels) *out_pixels = 0;
    if (!stl_pack || stl_pack->count <= 0 || dst_w <= 0 || dst_h <= 0) return false;
    int blk = wide_banner
                  ? ((stl_pack->count > 12) ? 12 : (stl_pack->count - 1))
                  : (((faction_id >= 0) ? faction_id : 0) % ((stl_pack->count >= 12) ? 12 : stl_pack->count));
    ImageDecoded img;
    memset(&img, 0, sizeof(img));
    if (!npk_decode(stl_pack, blk, &img) || !img.pixels || img.width <= 0 || img.height <= 0) {
        free_decoded_image(&img);
        return false;
    }
    int px_drawn = 0;
    for (int dy = 0; dy < dst_h; dy++) {
        int py = dst_y + dy;
        if (py < 0 || py >= PC98_HEIGHT) continue;
        int sy = (dy * img.height) / dst_h;
        if (sy >= img.height) sy = img.height - 1;
        const uint8_t *row = img.pixels + (size_t)sy * (size_t)img.width;
        for (int dx = 0; dx < dst_w; dx++) {
            int px = dst_x + dx;
            if (px < 0 || px >= PC98_WIDTH) continue;
            int sx = (dx * img.width) / dst_w;
            if (sx >= img.width) sx = img.width - 1;
            hal_video_draw_pixel(px, py, row[sx]);
            px_drawn++;
        }
    }
    hal_video_draw_rect(dst_x - 1, dst_y - 1, dst_w + 2, dst_h + 2, 7u);
    if (out_blk_w) *out_blk_w = img.width;
    if (out_blk_h) *out_blk_h = img.height;
    if (out_pixels) *out_pixels = px_drawn;
    free_decoded_image(&img);
    return (px_drawn > 0);
}

/* Native JIS.FNT + zh_hans_table bilingual text renderer for --vm38cd-sdl */
static void vm38cd_draw_ui_text(int x, int y, const char *ja_utf8, const char *zh_utf8, uint8_t color_idx) {
    const char *u8 = (encoding_is_zh() && zh_utf8 && zh_utf8[0] != '\0') ? zh_utf8 : ja_utf8;
    if (!u8 || u8[0] == '\0') return;
    char sjis[256];
    if (encoding_utf8_to_sjis(u8, sjis, sizeof(sjis)) > 0u) {
        hal_video_draw_text_sjis(x, y, sjis, color_idx);
    } else if (ja_utf8 && encoding_utf8_to_sjis(ja_utf8, sjis, sizeof(sjis)) > 0u) {
        hal_video_draw_text_sjis(x, y, sjis, color_idx);
    } else {
        hal_video_draw_string_8x16(x, y, u8, color_idx);
    }
}

static const char *vm38cd_faction_kanji(int fid) {
    static const char *const k_names[] = {
        "平家", "源頼朝", "木曾義仲", "奥州藤原",
        "佐竹", "武田", "新田", "北条",
        "三浦", "千葉", "上総", "河野",
        "菊池", "緒方", "山名", "足利"
    };
    int n = (int)(sizeof(k_names) / sizeof(k_names[0]));
    if (fid >= 0 && fid < n) return k_names[fid];
    return "諸侯";
}

static const char *vm38cd_scenario_kanji(int sc_idx) {
    static const char *const k_sc[4] = {
        "S1 1180/10 源平挙兵",
        "S2 1183/01 義仲上洛",
        "S3 1184/10 一ノ谷",
        "S4 1185/03 壇ノ浦"
    };
    return k_sc[sc_idx & 3];
}

static const char *vm38cd_court_rank_kanji(int rank) {
    static const char *const k_ranks[] = {
        "無位", "従五位下", "正五位下", "従四位下", "正四位下",
        "従三位", "正三位", "中納言", "大納言", "右大臣",
        "左大臣", "太政大臣", "征夷大将軍"
    };
    int n = (int)(sizeof(k_ranks) / sizeof(k_ranks[0]));
    if (rank < 0) rank = 0;
    if (rank >= n) rank = n - 1;
    return k_ranks[rank];
}

static void vm38cd_draw_castle_cmd_menu(const Scenario *sc, const Vm38cd *vm,
                                        int cid, int tgt_cid, int tgt_idx, int tgt_cnt,
                                        int cmd_sel) {
    if (!sc || !vm || cid < 0 || cid >= sc->num_castles) return;
    const ScenarioCastle *c = &sc->castles[cid];
    uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
    uint16_t fac  = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x28u));
    uint16_t gld  = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Cu));
    uint16_t trp  = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Eu));
    uint16_t def  = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x32u));

    /* Docked right-hand PC-98 Castle Domestic / March Command Panel */
    const int px = 432, py = 36, pw = 202, ph = 228;
    hal_video_fill_rect(px, py, pw, ph, 1u);
    hal_video_draw_rect(px, py, pw, ph, 7u);
    hal_video_draw_rect(px + 2, py + 2, pw - 4, ph - 4, 3u);

    char hdr[32], stat1[32], stat2[32];
    snprintf(hdr, sizeof(hdr), "C#%02d ", cid);
    hal_video_draw_string_8x16(px + 8, py + 6, hdr, 6u);
    if (c->name_sjis[0] != '\0') {
        hal_video_draw_text_sjis(px + 48, py + 6, c->name_sjis, 7u);
    }
    snprintf(stat1, sizeof(stat1), "勢:%02u 兵:%u", (unsigned)fac, (unsigned)trp);
    snprintf(stat2, sizeof(stat2), "金:%-5u 防:%u", (unsigned)gld, (unsigned)def);
    vm38cd_draw_ui_text(px + 8, py + 26, stat1, stat1, 7u);
    vm38cd_draw_ui_text(px + 8, py + 44, stat2, stat2, 5u);

    hal_video_draw_rect(px + 6, py + 64, pw - 12, 1, 3u);

    char march_lbl[64];
    snprintf(march_lbl, sizeof(march_lbl), "6:出陣->C#%02d %d/%d",
             tgt_cid, (tgt_cnt > 0) ? (tgt_idx + 1) : 1, (tgt_cnt > 0) ? tgt_cnt : 1);
    const char *labels_ja[6] = {
        "1:開墾 [内政]",
        "2:流鏑馬 [訓練]",
        "3:社寺参詣",
        "4:和歌宴",
        "5:徴税評価",
        march_lbl
    };
    for (int i = 0; i < 6; i++) {
        int ry = py + 70 + i * 22;
        if (i == cmd_sel) {
            hal_video_fill_rect(px + 6, ry - 2, pw - 12, 20, (i == 5) ? 2u : 3u);
        }
        vm38cd_draw_ui_text(px + 10, ry, labels_ja[i], labels_ja[i], (i == cmd_sel) ? 7u : 6u);
    }
    hal_video_fill_rect(px + 6, py + 204, pw - 12, 20, 4u);
    hal_video_draw_rect(px + 6, py + 204, pw - 12, 20, 6u);
    vm38cd_draw_ui_text(px + 12, py + 206, "[C] 月末進行->AI", "[C] 結束回合->AI", 6u);
}

static Vm38cdStatus vm38cd_exec_castle_cmd(Vm38cd *vm, Scenario *sc, int cid, int tgt_cid,
                                           int cmd_idx, uint32_t *out_ret, uint32_t *out_steps,
                                           char *out_log, size_t log_sz) {
    if (!vm || !sc || cid < 0 || cid >= sc->num_castles) return VM38CD_ERR_UNHANDLED_OP;
    int lord = sc->castles[cid].lord_officer_id;
    if (lord < 0 || lord >= sc->num_officers) lord = 0;
    int tgt = tgt_cid;
    if (tgt < 0 || tgt >= sc->num_castles) tgt = (cid + 1) % sc->num_castles;

    uint32_t prev_steps = vm->steps;
    uint32_t ret = 0u;
    Vm38cdStatus st = VM38CD_OK;
    const char *cname = "cmd";

    switch (cmd_idx) {
    case 0: { /* Kaikon / Develop */
        uint16_t a[2] = { (uint16_t)cid, (uint16_t)lord };
        st = vm38cd_call(vm, 0x31E62u, a, 2, &ret);
        cname = "Kaikon";
        break;
    }
    case 1: { /* Yabusame / Train */
        uint16_t a[1] = { (uint16_t)lord };
        st = vm38cd_call(vm, 0x330FAu, a, 1, &ret);
        cname = "Yabusame";
        break;
    }
    case 2: { /* Shrine Pilgrimage */
        uint16_t a[1] = { (uint16_t)lord };
        st = vm38cd_call(vm, 0x33BF2u, a, 1, &ret);
        cname = "Shrine";
        break;
    }
    case 3: { /* Waka Banquet */
        uint16_t a[1] = { (uint16_t)lord };
        st = vm38cd_call(vm, 0x35230u, a, 1, &ret);
        cname = "Waka";
        break;
    }
    case 4: { /* Tax Evaluation */
        uint16_t a[1] = { (uint16_t)cid };
        st = vm38cd_call(vm, 0x1C292u, a, 1, &ret);
        cname = "TaxEval";
        break;
    }
    case 5: { /* March / Siege Assault Eval against chosen adjacent target castle */
        int def_lord = sc->castles[tgt].lord_officer_id;
        if (def_lord < 0 || def_lord >= sc->num_officers) def_lord = 1;
        uint16_t att_fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                       (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE + 0x28u));
        uint16_t def_fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                       (uint16_t)((uint32_t)tgt * VM38CD_CASTLE_STRIDE + 0x28u));
        uint16_t att_trp = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                       (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE + 0x2Eu));
        uint16_t def_trp = vm38cd_rd16(vm, VM38CD_CASTLE_SEG,
                                       (uint16_t)((uint32_t)tgt * VM38CD_CASTLE_STRIDE + 0x2Eu));
        vm38cd_set_unit(vm, 0, (uint16_t)lord, att_fac, att_trp > 0u ? att_trp : 300u, 85u, 1u);
        vm38cd_set_unit(vm, 1, (uint16_t)def_lord, def_fac, def_trp > 0u ? def_trp : 300u, 80u, 1u);
        uint16_t m_a[1] = { 0u };
        uint32_t m_ret = 0u;
        Vm38cdStatus st1 = vm38cd_call(vm, 0x24B98u, m_a, 1, &m_ret);
        uint16_t s_a[2] = { (uint16_t)cid, (uint16_t)tgt };
        Vm38cdStatus st2 = vm38cd_call(vm, 0x29C32u, s_a, 2, &ret);
        st = (st1 == VM38CD_OK && st2 == VM38CD_OK) ? VM38CD_OK
             : (st1 != VM38CD_OK ? st1 : st2);
        cname = "March/Siege";
        break;
    }
    default:
        return VM38CD_ERR_UNHANDLED_OP;
    }

    vm38cd_sync_scenario_from_ram(vm, sc);
    uint32_t delta = vm->steps - prev_steps;
    if (out_ret) *out_ret = ret;
    if (out_steps) *out_steps = delta;
    if (out_log && log_sz > 0) {
        if (cmd_idx == 5) {
            snprintf(out_log, log_sz, "C#%02d->C#%02d %s -> %s ret=0x%04X (%u st)",
                     cid, tgt, cname, vm38cd_status_str(st), (unsigned)(ret & 0xFFFFu), (unsigned)delta);
        } else {
            snprintf(out_log, log_sz, "C#%02d %s (off#%d) -> %s ret=0x%04X (%u st)",
                     cid, cname, lord, vm38cd_status_str(st), (unsigned)(ret & 0xFFFFu), (unsigned)delta);
        }
    }
    return st;
}

typedef enum {
    VM38CD_BAT_CHARGE = 0,
    VM38CD_BAT_VOLLEY = 1,
    VM38CD_BAT_DUEL   = 2,
    VM38CD_BAT_FIRE   = 3,
    VM38CD_BAT_AGITATE= 4,
    VM38CD_BAT_RETREAT= 5,
    VM38CD_BAT_AUTO   = 6
} Vm38cdBattleAction;

/* Classic Genpei formation triangle: GYORIN > HOEN > KAKUYOKU > GYORIN */
static int vm38cd_formation_counter(int att_form, int def_form) {
    if (att_form == def_form) return 0;
    if ((att_form == KASSEN_FORM_GYORIN   && def_form == KASSEN_FORM_HOEN) ||
        (att_form == KASSEN_FORM_HOEN     && def_form == KASSEN_FORM_KAKUYOKU) ||
        (att_form == KASSEN_FORM_KAKUYOKU && def_form == KASSEN_FORM_GYORIN)) {
        return 1;
    }
    return -1;
}

static int vm38cd_defender_formation(const KassenState *ks) {
    if (!ks) return KASSEN_FORM_HOEN;
    if (ks->siege_stage == 0) return KASSEN_FORM_HOEN;      /* Outer wall: Square defense */
    if (ks->siege_stage == 1) return KASSEN_FORM_KAKUYOKU;  /* Gate: Flank skirmish */
    return KASSEN_FORM_GYORIN;                              /* Inner keep: Desperate counter-charge */
}

typedef struct {
    int  vm_att_loss;
    int  vm_def_loss;
    int  vm_att_mor_drop;
    int  vm_def_mor_drop;
    bool vm_takeover;
} Vm38cdBattleDelta;

static void vm38cd_seed_battle_unit(Vm38cd *vm, int uid, int oid, uint16_t fac,
                                    int troops, int morale) {
    uint16_t u_trp = (uint16_t)(troops > 0 ? (troops > 20000 ? 20000 : troops) : 1);
    uint16_t u_mor = (uint16_t)(morale > 0 ? (morale > 100 ? 100 : morale) : 1);
    vm38cd_set_unit(vm, uid, (uint16_t)oid, fac, u_trp, u_mor, 1u);
    uint16_t uoff = (uint16_t)((uint32_t)uid * VM38CD_UNIT_STRIDE);
    vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(uoff + 0x12u), (uint8_t)u_mor);
    if (oid >= 0 && oid < VM38CD_MAX_OFFICERS) {
        uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x2Bu), u_trp);
    }
}

static void vm38cd_measure_unit_delta(const Vm38cd *vm, int uid, int oid,
                                      uint16_t before_trp, uint16_t before_mor,
                                      int *out_loss, int *out_mor_drop) {
    uint16_t uoff = (uint16_t)((uint32_t)uid * VM38CD_UNIT_STRIDE);
    uint16_t after_u = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(uoff + 0x0Eu));
    uint16_t after_o = before_trp;
    if (oid >= 0 && oid < VM38CD_MAX_OFFICERS) {
        uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
        after_o = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x2Bu));
    }
    int d_u = (before_trp > after_u) ? (int)(before_trp - after_u) : 0;
    int d_o = (before_trp > after_o) ? (int)(before_trp - after_o) : 0;
    int loss = (d_u > d_o) ? d_u : d_o;
    uint8_t after_m12 = vm38cd_rd8(vm, VM38CD_UNIT_SEG, (uint16_t)(uoff + 0x12u));
    uint16_t after_m10 = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(uoff + 0x10u));
    int dm12 = (before_mor > after_m12) ? (int)(before_mor - after_m12) : 0;
    int dm10 = (before_mor > after_m10) ? (int)(before_mor - after_m10) : 0;
    if (out_loss)     *out_loss     = loss;
    if (out_mor_drop) *out_mor_drop = (dm12 > dm10) ? dm12 : dm10;
}

static bool vm38cd_is_naval_master_faction(int fid) {
    /* Authentic Sndata.gp Suigun clans: 1=平氏 (Taira), 11=熊野別当 (Kumano), 12=伊予河野氏 (Kono) */
    return (fid == 1 || fid == 11 || fid == 12);
}

static bool vm38cd_is_naval_battle_active(const KassenState *ks, const KassenGridState *gs) {
    if (ks && ks->bg == 3) return true;
    if (gs && gs->active && gs->units[0].naval && gs->units[KASSEN_GRID_SIDE_UNITS].naval) return true;
    return false;
}

static bool vm38cd_apply_naval_battle_setup(KassenState *ks, KassenGridState *gs,
                                            const Scenario *sc, bool is_naval,
                                            char *out_hint, size_t hint_sz) {
    if (out_hint && hint_sz > 0) out_hint[0] = '\0';
    if (!is_naval || !ks || !sc) return false;
    ks->bg = 3; /* PC-98 sea-battle backdrop / water arena */
    if (gs && gs->active) {
        for (int u = 0; u < KASSEN_GRID_MAX_UNITS; u++) {
            gs->units[u].naval = true;
        }
    }
    int att_fid = (ks->from_castle >= 0 && ks->from_castle < sc->num_castles)
                  ? sc->castles[ks->from_castle].faction_id : -1;
    int def_fid = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                  ? sc->castles[ks->to_castle].faction_id : -1;
    bool att_suigun = vm38cd_is_naval_master_faction(att_fid);
    bool def_suigun = vm38cd_is_naval_master_faction(def_fid);
    if (att_suigun) {
        ks->att_morale = (ks->att_morale + 10 <= 100) ? (ks->att_morale + 10) : 100;
    }
    if (def_suigun) {
        ks->def_morale = (ks->def_morale + 10 <= 100) ? (ks->def_morale + 10) : 100;
    }
    int max_logs = (int)(sizeof(ks->log) / sizeof(ks->log[0]));
    if (ks->log_count < max_logs) {
        snprintf(ks->log[ks->log_count], sizeof(ks->log[0]), "%s",
                 (att_suigun || def_suigun)
                 ? "NAVAL[SUIGUN +20%] SEA BATTLE"
                 : "NAVAL SEA BATTLE [WATER ARENA]");
        ks->log_count++;
    }
    if (out_hint && hint_sz > 0) {
        snprintf(out_hint, hint_sz, "%s C#%02d->C#%02d (WATER%s)",
                 (att_suigun || def_suigun) ? "NAVAL[SUIGUN+20%]" : "NAVAL",
                 ks->from_castle, ks->to_castle,
                 att_suigun ? " ATT+20%" : (def_suigun ? " DEF+20%" : ""));
    }
    return true;
}

typedef enum {
    VM38CD_FLEET_SEKIBUNE  = 0, /* 関船: Boarding/Charge +18%, counters Kohaya */
    VM38CD_FLEET_ATAKEBUNE = 1, /* 安宅船: Armored Volley +18%, counters Sekibune */
    VM38CD_FLEET_KOHAYA    = 2  /* 小早: Fire-Ship +25% / Agile Retreat, counters Atakebune */
} Vm38cdNavalFleet;

typedef enum {
    VM38CD_TIDE_SLACK    = 0, /* 潮止まり (turns 0, 3): neutral current, volley +5% */
    VM38CD_TIDE_FLOW_ATT = 1, /* 順潮 (turns 1, 2): attacker +15% dmg, -10% self-loss */
    VM38CD_TIDE_FLOW_DEF = 2  /* 逆潮 (turns 4, 5): attacker -12% dmg, +15% self-loss (halved for Suigun) */
} Vm38cdTidePhase;

static int vm38cd_naval_fleet_class(int form) {
    int f = (form >= 0) ? (form % 3) : 0;
    return f;
}

static const char *vm38cd_naval_fleet_ascii(int cls) {
    switch (vm38cd_naval_fleet_class(cls)) {
        case VM38CD_FLEET_SEKIBUNE:  return "SEKIBUNE";
        case VM38CD_FLEET_ATAKEBUNE: return "ATAKEBUNE";
        default:                     return "KOHAYA";
    }
}

static int vm38cd_naval_fleet_counter(int att_cls, int def_cls) {
    int a = vm38cd_naval_fleet_class(att_cls);
    int d = vm38cd_naval_fleet_class(def_cls);
    if (a == d) return 0;
    if ((a == VM38CD_FLEET_SEKIBUNE  && d == VM38CD_FLEET_KOHAYA) ||
        (a == VM38CD_FLEET_ATAKEBUNE && d == VM38CD_FLEET_SEKIBUNE) ||
        (a == VM38CD_FLEET_KOHAYA    && d == VM38CD_FLEET_ATAKEBUNE)) {
        return 1;
    }
    return -1;
}

static Vm38cdTidePhase vm38cd_naval_tide_phase(int turn) {
    int cyc = (turn >= 0 ? turn : 0) % 6;
    if (cyc == 1 || cyc == 2) return VM38CD_TIDE_FLOW_ATT;
    if (cyc == 4 || cyc == 5) return VM38CD_TIDE_FLOW_DEF;
    return VM38CD_TIDE_SLACK;
}

static const char *vm38cd_naval_tide_ascii(Vm38cdTidePhase phase) {
    switch (phase) {
        case VM38CD_TIDE_FLOW_ATT: return "FLOW+15%";
        case VM38CD_TIDE_FLOW_DEF: return "EBB-12%";
        default:                   return "SLACK 0%";
    }
}

static bool vm38cd_handle_tide_shift(KassenState *ks, int prev_turn,
                                     FmdrvPlayer *fmdrv, bool sound_on,
                                     char *out_msg, size_t msg_sz) {
    if (out_msg && msg_sz > 0) out_msg[0] = '\0';
    if (!ks) return false;
    Vm38cdTidePhase p0 = vm38cd_naval_tide_phase(prev_turn);
    Vm38cdTidePhase p1 = vm38cd_naval_tide_phase(ks->turn);
    if (p0 == p1) return false;
    const char *lbl = (p1 == VM38CD_TIDE_FLOW_ATT) ? "TIDE SHIFT -> FLOW (ATT+15%)"
                      : ((p1 == VM38CD_TIDE_FLOW_DEF) ? "TIDE SHIFT -> EBB (DEF+15%)"
                                                      : "TIDE SHIFT -> SLACK (CALM)");
    int max_logs = (int)(sizeof(ks->log) / sizeof(ks->log[0]));
    if (ks->log_count < max_logs) {
        snprintf(ks->log[ks->log_count], sizeof(ks->log[0]), "%s", lbl);
        ks->log_count++;
    } else if (max_logs > 1) {
        for (int i = 1; i < max_logs; i++) {
            snprintf(ks->log[i - 1], sizeof(ks->log[0]), "%s", ks->log[i]);
        }
        snprintf(ks->log[max_logs - 1], sizeof(ks->log[0]), "%s", lbl);
    }
    if (fmdrv && p1 != VM38CD_TIDE_SLACK) {
        fmdrv_play_se(fmdrv, OPL2_SE_HORN, sound_on);
    }
    if (out_msg && msg_sz > 0) {
        snprintf(out_msg, msg_sz, "%s", lbl);
    }
    return true;
}

typedef enum {
    VM38CD_HNAV_NONE        = 0,
    VM38CD_HNAV_DAN_NO_URA  = 1, /* 壇ノ浦の戦い (下関#8 <-> 彦島#3) */
    VM38CD_HNAV_YASHIMA     = 2, /* 屋島の戦い (屋島#6) */
    VM38CD_HNAV_MIZUSHIMA   = 3, /* 水島の戦い (備中国府#12 / 備後国府#11) */
    VM38CD_HNAV_ITSUKUSHIMA = 4  /* 厳島海戦 (厳島#10 / 伊予国府#4) */
} Vm38cdHistNavalId;

static Vm38cdHistNavalId vm38cd_match_hist_naval_battle(const KassenState *ks, const KassenGridState *gs) {
    if (!ks || !vm38cd_is_naval_battle_active(ks, gs)) return VM38CD_HNAV_NONE;
    int a = ks->from_castle, b = ks->to_castle;
    if (a == 3 || b == 3 || a == 8 || b == 8) return VM38CD_HNAV_DAN_NO_URA;
    if (a == 6 || b == 6) return VM38CD_HNAV_YASHIMA;
    if (a == 12 || b == 12 || a == 11 || b == 11) return VM38CD_HNAV_MIZUSHIMA;
    if (a == 10 || b == 10 || a == 4 || b == 4) return VM38CD_HNAV_ITSUKUSHIMA;
    return VM38CD_HNAV_NONE;
}

static int vm38cd_hist_naval_cg_block(Vm38cdHistNavalId hid) {
    switch (hid) {
        case VM38CD_HNAV_DAN_NO_URA:  return 5; /* Mainevt.gp[5] DANNNOURA */
        case VM38CD_HNAV_YASHIMA:     return 4; /* Mainevt.gp[4] YASHIMA */
        case VM38CD_HNAV_MIZUSHIMA:   return 3; /* Mainevt.gp[3] ICHINOTANI / Setouchi */
        case VM38CD_HNAV_ITSUKUSHIMA: return 4; /* Mainevt.gp[4] Setouchi naval */
        default:                      return -1;
    }
}

static const char *vm38cd_hist_naval_title_jp(Vm38cdHistNavalId hid) {
    switch (hid) {
        case VM38CD_HNAV_DAN_NO_URA:  return "壇ノ浦海戦";
        case VM38CD_HNAV_YASHIMA:     return "屋島海戦";
        case VM38CD_HNAV_MIZUSHIMA:   return "水島海戦";
        case VM38CD_HNAV_ITSUKUSHIMA: return "厳島海戦";
        default:                      return "海戦";
    }
}

static Vm38cdHistNavalId vm38cd_eval_hist_naval_event(Vm38cd *vm,
                                                      const Scenario *sc,
                                                      KassenState *ks,
                                                      const KassenGridState *gs,
                                                      uint8_t *fired_mask,
                                                      FmdrvPlayer *fmdrv,
                                                      bool sound_on,
                                                      CampaignChronicle *chron,
                                                      int year, int month,
                                                      char *out_log, size_t log_sz) {
    if (out_log && log_sz > 0) out_log[0] = '\0';
    if (!vm || !sc || !ks || !fired_mask) return VM38CD_HNAV_NONE;
    Vm38cdHistNavalId hid = vm38cd_match_hist_naval_battle(ks, gs);
    if (hid == VM38CD_HNAV_NONE) return VM38CD_HNAV_NONE;
    uint8_t bit = (uint8_t)(1u << (unsigned)hid);
    if ((*fired_mask & bit) != 0u) return VM38CD_HNAV_NONE;
    *fired_mask |= bit;

    int att_fid = (ks->from_castle >= 0 && ks->from_castle < sc->num_castles)
                  ? sc->castles[ks->from_castle].faction_id : -1;
    int def_fid = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                  ? sc->castles[ks->to_castle].faction_id : -1;
    bool att_suigun = vm38cd_is_naval_master_faction(att_fid);
    bool def_suigun = vm38cd_is_naval_master_faction(def_fid);

    const char *chron_txt = NULL;
    const char *log_txt = NULL;
    Opl2SeId se = OPL2_SE_FANFARE;
    if (hid == VM38CD_HNAV_DAN_NO_URA) {
        /* 壇ノ浦の戦い: 潮流反転 & 熊野水軍寝返り */
        ks->att_morale = (ks->att_morale + 15 <= 100) ? (ks->att_morale + 15) : 100;
        ks->def_morale = (ks->def_morale > 20) ? (ks->def_morale - 20) : 0;
        chron_txt = "Hist Naval: Dan-no-ura (Tide Reversal & Kumano Defection)";
        log_txt   = "HIST NAVAL: DAN-NO-URA TIDE REVERSAL!";
        se = OPL2_SE_FANFARE;
    } else if (hid == VM38CD_HNAV_YASHIMA) {
        /* 屋島の戦い: 那須与一の扇の的 */
        ks->att_morale = (ks->att_morale + 15 <= 100) ? (ks->att_morale + 15) : 100;
        ks->def_morale = (ks->def_morale > 12) ? (ks->def_morale - 12) : 0;
        chron_txt = "Hist Naval: Yashima (Nasu no Yoichi Fan Shot)";
        log_txt   = "HIST NAVAL: YASHIMA FAN OF YOICHI!";
        se = OPL2_SE_FANFARE;
    } else if (hid == VM38CD_HNAV_MIZUSHIMA) {
        /* 水島の戦い: 平家連環船と日食 */
        if (att_suigun && !def_suigun) {
            ks->att_morale = (ks->att_morale + 15 <= 100) ? (ks->att_morale + 15) : 100;
            ks->def_morale = (ks->def_morale > 15) ? (ks->def_morale - 15) : 0;
        } else if (def_suigun && !att_suigun) {
            ks->def_morale = (ks->def_morale + 15 <= 100) ? (ks->def_morale + 15) : 100;
            ks->att_morale = (ks->att_morale > 15) ? (ks->att_morale - 15) : 0;
        } else {
            ks->att_morale = (ks->att_morale + 10 <= 100) ? (ks->att_morale + 10) : 100;
        }
        chron_txt = "Hist Naval: Mizushima (Taira Chained Fleet & Eclipse)";
        log_txt   = "HIST NAVAL: MIZUSHIMA CHAINED FLEET!";
        se = OPL2_SE_HORN;
    } else {
        /* 厳島海戦: 瀬戸内水軍決戦 */
        ks->att_morale = (ks->att_morale + 12 <= 100) ? (ks->att_morale + 12) : 100;
        chron_txt = "Hist Naval: Itsukushima (Setouchi Suigun Clash)";
        log_txt   = "HIST NAVAL: ITSUKUSHIMA SUIGUN CLASH!";
        se = OPL2_SE_HORN;
    }

    int max_logs = (int)(sizeof(ks->log) / sizeof(ks->log[0]));
    if (log_txt) {
        if (ks->log_count < max_logs) {
            snprintf(ks->log[ks->log_count], sizeof(ks->log[0]), "%s", log_txt);
            ks->log_count++;
        } else if (max_logs > 1) {
            for (int i = 1; i < max_logs; i++) {
                snprintf(ks->log[i - 1], sizeof(ks->log[0]), "%s", ks->log[i]);
            }
            snprintf(ks->log[max_logs - 1], sizeof(ks->log[0]), "%s", log_txt);
        }
    }

    /* Decode authentic Message.gp battle narration via 0x2CCC2 */
    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = true;
    vm->enable_ret_quote    = true;
    uint16_t a_msg[2] = { 4u, 0u };
    uint32_t r_msg = 0u;
    vm->osp = 0u;
    vm38cd_call(vm, 0x2CCC2u, a_msg, 2, &r_msg);
    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;

    if (fmdrv) fmdrv_play_se(fmdrv, se, sound_on);
    if (chron && chron_txt) {
        event_chronicle_add(chron, year, month, 1, chron_txt);
    }
    if (out_log && log_sz > 0 && log_txt) {
        snprintf(out_log, log_sz, "%s", log_txt);
    }
    return hid;
}

static bool vm38cd_battle_step_vm(Vm38cd *vm, Scenario *sc, KassenState *ks,
                                  KassenGridState *gs, const TreasureState *tr,
                                  Vm38cdBattleAction act,
                                  int att_form, uint32_t *out_steps,
                                  Vm38cdBattleDelta *out_delta,
                                  char *out_detail, size_t detail_sz) {
    if (!vm || !sc || !ks || ks->finished) return false;
    int att_off = (ks->attacker_officer >= 0) ? ks->attacker_officer : 0;
    int def_off = (ks->defender_officer >= 0) ? ks->defender_officer : 1;
    TreasureBattleMod att_tm = treasure_officer_battle_mod(tr, att_off);
    TreasureBattleMod def_tm = treasure_officer_battle_mod(tr, def_off);
    int att_intel = (att_off >= 0 && att_off < sc->num_officers) ? sc->officers[att_off].intel : 60;
    att_intel += att_tm.intel_bonus;
    if (att_intel < 30) att_intel = 30;

    uint16_t att_fac = (uint16_t)sc->castles[ks->from_castle].faction_id;
    uint16_t def_fac = (uint16_t)sc->castles[ks->to_castle].faction_id;
    uint16_t pre_att_trp = (uint16_t)(ks->att_troops > 0 ? (ks->att_troops > 20000 ? 20000 : ks->att_troops) : 1);
    uint16_t pre_def_trp = (uint16_t)(ks->def_troops > 0 ? (ks->def_troops > 20000 ? 20000 : ks->def_troops) : 1);
    uint16_t pre_att_mor = (uint16_t)(ks->att_morale > 0 ? (ks->att_morale > 100 ? 100 : ks->att_morale) : 1);
    uint16_t pre_def_mor = (uint16_t)(ks->def_morale > 0 ? (ks->def_morale > 100 ? 100 : ks->def_morale) : 1);

    vm38cd_seed_battle_unit(vm, 0, att_off, att_fac, pre_att_trp, pre_att_mor);
    vm38cd_seed_battle_unit(vm, 1, def_off, def_fac, pre_def_trp, pre_def_mor);
    /* Run outermost Main.exe battle command master (0x2759A) before executing turn action */
    {
        uint16_t a_cmd[1] = { 0u };
        uint32_t r_cmd = 0u;
        vm38cd_hal_push_key(vm, 0x000Du);
        vm->osp = 0u;
        vm38cd_call(vm, 0x2759Au, a_cmd, 1, &r_cmd);
    }

    int def_form = vm38cd_defender_formation(ks);
    int f_adv = vm38cd_formation_counter(att_form, def_form);

    uint32_t prev = vm->steps;
    uint32_t r0 = 0u, r1 = 0u;
    Vm38cdBattleDelta bd;
    memset(&bd, 0, sizeof(bd));
    if (out_detail && detail_sz > 0) out_detail[0] = '\0';

    if (act == VM38CD_BAT_FIRE) {
        uint16_t a1[1] = { 1u };
        uint16_t a2[2] = { 0u, 1u };
        vm38cd_call(vm, 0x27E9Cu, a1, 1, &r0);
        vm38cd_call(vm, 0x270F2u, a1, 1, &r0);
        vm38cd_call(vm, 0x27A0Au, a2, 2, &r1);
        vm38cd_measure_unit_delta(vm, 0, att_off, pre_att_trp, pre_att_mor, &bd.vm_att_loss, &bd.vm_att_mor_drop);
        vm38cd_measure_unit_delta(vm, 1, def_off, pre_def_trp, pre_def_mor, &bd.vm_def_loss, &bd.vm_def_mor_drop);

        ks->turn++;
        int x0 = 0, y0 = 0;
        kassen_terrain_sector(ks->from_castle, ks->to_castle, &x0, &y0);
        uint8_t tile = kassen_terrain_loaded() ? kassen_terrain_at(x0 + 10, y0 + 8) : 0u;
        bool is_naval_bat = vm38cd_is_naval_battle_active(ks, gs);
        bool att_suigun = is_naval_bat && vm38cd_is_naval_master_faction((int)att_fac);
        int att_fleet = vm38cd_naval_fleet_class(att_form);
        int def_fleet = vm38cd_naval_fleet_class(def_form);
        int flt_adv = vm38cd_naval_fleet_counter(att_fleet, def_fleet);
        Vm38cdTidePhase tide = vm38cd_naval_tide_phase(ks->turn - 1);
        int fire_dmg = (bd.vm_def_loss > 0) ? bd.vm_def_loss : (28 + att_intel / 3);
        if (bd.vm_def_loss > 0) bd.vm_takeover = true;
        if (f_adv > 0) fire_dmg += 12;
        int wall_dmg = 22 + att_intel / 6 + (att_tm.intel_bonus / 2);
        if (is_naval_bat) {
            /* 火船 (Fire Ship) + Kohaya raiding bonus + Tidal current modifier */
            int min_fship = 24 + att_intel / 4;
            if (fire_dmg < min_fship) fire_dmg = min_fship;
            fire_dmg = (fire_dmg * 120) / 100;
            if (att_suigun) fire_dmg = (fire_dmg * 115) / 100;
            if (att_fleet == VM38CD_FLEET_KOHAYA) fire_dmg = (fire_dmg * 125) / 100;
            if (flt_adv > 0) fire_dmg = (fire_dmg * 115) / 100;
            else if (flt_adv < 0) fire_dmg = (fire_dmg * 88) / 100;
            if (tide == VM38CD_TIDE_FLOW_ATT) fire_dmg = (fire_dmg * 115) / 100;
            else if (tide == VM38CD_TIDE_FLOW_DEF) fire_dmg = (fire_dmg * (att_suigun ? 94 : 88)) / 100;
            wall_dmg = (wall_dmg * 3) / 4;
        } else if (tile == 2u) {
            fire_dmg = (fire_dmg * 3) / 2;
            wall_dmg += 10;
        } else if (tile == 4u) {
            fire_dmg /= 2;
            wall_dmg /= 2;
        }
        if (fire_dmg > ks->def_troops) fire_dmg = ks->def_troops;
        int mor_loss = (bd.vm_def_mor_drop > 0) ? bd.vm_def_mor_drop : 10;
        if (is_naval_bat && att_fleet == VM38CD_FLEET_KOHAYA) mor_loss += 5;
        ks->def_troops -= fire_dmg;
        ks->defense = (ks->defense > wall_dmg) ? (ks->defense - wall_dmg) : 0;
        ks->def_morale = (ks->def_morale > mor_loss) ? (ks->def_morale - mor_loss) : 0;
        ks->last_att_loss = 0;
        ks->last_def_loss = fire_dmg;
        if (gs && gs->active) {
            gs->units[0].ap = 3;
            kassen_grid_use_skill(gs, ks, sc, 0, KASSEN_SKILL_FIRE);
            gs->round++;
        }
        kassen_siege_stage_eval(ks);
        if (ks->def_troops <= 0 || ks->defense <= 0) {
            ks->finished = true;
            ks->victory = true;
        }
        if (out_detail && detail_sz > 0) {
            if (is_naval_bat) {
                snprintf(out_detail, detail_sz, "FSHIP%s%s: DEF-%d W-%d M-%d",
                         bd.vm_takeover ? "[VM]" : "", att_suigun ? "[SUIGUN]" : "",
                         fire_dmg, wall_dmg, mor_loss);
            } else {
                snprintf(out_detail, detail_sz, "FIRE%s: DEF-%d W-%d M-%d",
                         bd.vm_takeover ? "[VM]" : "", fire_dmg, wall_dmg, mor_loss);
            }
        }
    } else if (act == VM38CD_BAT_AGITATE) {
        uint16_t a2[2] = { 0u, 1u };
        uint16_t a1[1] = { 1u };
        vm38cd_call(vm, 0x26FEEu, a2, 2, &r0);
        vm38cd_call(vm, 0x26E84u, a2, 2, &r1);
        vm38cd_call(vm, 0x27E00u, a1, 1, &r1);
        vm38cd_call(vm, 0x27A0Au, a2, 2, &r1);
        vm38cd_measure_unit_delta(vm, 0, att_off, pre_att_trp, pre_att_mor, &bd.vm_att_loss, &bd.vm_att_mor_drop);
        vm38cd_measure_unit_delta(vm, 1, def_off, pre_def_trp, pre_def_mor, &bd.vm_def_loss, &bd.vm_def_mor_drop);

        ks->turn++;
        int prob = (int)(r0 & 0xFFu);
        if (prob < 20) prob = 35 + att_intel / 3;
        if (f_adv > 0) prob += 15;
        if (prob > 95) prob = 95;
        int mor_drop = (bd.vm_def_mor_drop > 0) ? bd.vm_def_mor_drop : (12 + prob / 6);
        int desert = (bd.vm_def_loss > 0) ? bd.vm_def_loss : (18 + prob / 3);
        if (bd.vm_def_loss > 0 || bd.vm_def_mor_drop > 0) bd.vm_takeover = true;
        if (desert > ks->def_troops) desert = ks->def_troops;
        ks->def_troops -= desert;
        ks->def_morale = (ks->def_morale > mor_drop) ? (ks->def_morale - mor_drop) : 0;
        ks->att_morale = (ks->att_morale + 8 <= 100) ? (ks->att_morale + 8) : 100;
        ks->last_att_loss = 0;
        ks->last_def_loss = desert;
        if (gs && gs->active) {
            gs->units[0].ap = 3;
            kassen_grid_use_skill(gs, ks, sc, 0, KASSEN_SKILL_AGITATE);
            gs->round++;
        }
        if (ks->def_troops <= 0 || ks->def_morale <= 0) {
            ks->finished = true;
            ks->victory = true;
        }
        if (out_detail && detail_sz > 0) {
            snprintf(out_detail, detail_sz, "AGIT%s(p=%d%%): DEF-%d M-%d",
                     bd.vm_takeover ? "[VM]" : "", prob, desert, mor_drop);
        }
    } else {
        KassenCommand kcmd = KASSEN_CMD_CHARGE;
        if (act == VM38CD_BAT_CHARGE) {
            uint16_t a2[2] = { 0u, 1u };
            uint16_t a0[1] = { 0u };
            uint16_t a1[1] = { 1u };
            vm38cd_call(vm, 0x24CF6u, NULL, 0, &r0);
            vm38cd_call(vm, 0x26CEAu, a2, 2, &r0);
            vm38cd_call(vm, 0x27D28u, a1, 1, &r1);
            vm38cd_call(vm, 0x27F6Cu, a0, 1, &r0);
            vm38cd_call(vm, 0x27F6Cu, a1, 1, &r1);
            kcmd = KASSEN_CMD_CHARGE;
        } else if (act == VM38CD_BAT_VOLLEY) {
            uint16_t a2[2] = { 0u, 1u };
            uint16_t a3[3] = { 0u, 1u, 0u };
            uint16_t a4[4] = { 0u, 1u, 0u, 1u };
            uint16_t a1[1] = { 1u };
            vm38cd_call(vm, 0x26FEEu, a2, 2, &r0);
            vm38cd_call(vm, 0x2708Au, a4, 4, &r1);
            vm38cd_call(vm, 0x271A2u, a3, 3, &r1);
            vm38cd_call(vm, 0x27E9Cu, a1, 1, &r0);
            vm38cd_call(vm, 0x27A0Au, a2, 2, &r1);
            kcmd = KASSEN_CMD_VOLLEY;
        } else if (act == VM38CD_BAT_DUEL) {
            uint16_t a1[1] = { 1u };
            vm38cd_call(vm, 0x27226u, a1, 1, &r0);
            kcmd = KASSEN_CMD_DUEL;
        } else {
            uint16_t a0[1] = { 0u };
            vm38cd_call(vm, 0x270F2u, a0, 1, &r0);
            vm38cd_call(vm, 0x27BD6u, a0, 1, &r1);
            vm38cd_call(vm, 0x27E00u, a0, 1, &r1);
            kcmd = KASSEN_CMD_RETREAT;
        }

        vm38cd_measure_unit_delta(vm, 0, att_off, pre_att_trp, pre_att_mor, &bd.vm_att_loss, &bd.vm_att_mor_drop);
        vm38cd_measure_unit_delta(vm, 1, def_off, pre_def_trp, pre_def_mor, &bd.vm_def_loss, &bd.vm_def_mor_drop);

        int prev_def = ks->def_troops;
        int prev_att = ks->att_troops;
        int prev_def_mor = ks->def_morale;
        int prev_att_mor = ks->att_morale;
        uint8_t saved_att_war = 0u, saved_def_war = 0u;
        bool patched_att_war = false, patched_def_war = false;
        if (kcmd == KASSEN_CMD_DUEL && tr != NULL) {
            if (att_off >= 0 && att_off < sc->num_officers && att_tm.duel_war_bonus > 0) {
                saved_att_war = sc->officers[att_off].war;
                int nw = (int)saved_att_war + att_tm.duel_war_bonus;
                sc->officers[att_off].war = (uint8_t)(nw > 120 ? 120 : nw);
                patched_att_war = true;
            }
            if (def_off >= 0 && def_off < sc->num_officers && def_tm.duel_war_bonus > 0) {
                saved_def_war = sc->officers[def_off].war;
                int nw = (int)saved_def_war + def_tm.duel_war_bonus;
                sc->officers[def_off].war = (uint8_t)(nw > 120 ? 120 : nw);
                patched_def_war = true;
            }
        }
        kassen_command(ks, sc, kcmd);
        if (patched_att_war) sc->officers[att_off].war = saved_att_war;
        if (patched_def_war) sc->officers[def_off].war = saved_def_war;

        if (kcmd == KASSEN_CMD_DUEL && out_detail && detail_sz > 0) {
            const char *dw_str = (ks->duel_winner == 0) ? "ATT WIN" : "DEF WIN";
            if (att_tm.duel_war_bonus > 0) {
                snprintf(out_detail, detail_sz, "DUEL[W+%d]: %s D-%d A-%d",
                         att_tm.duel_war_bonus, dw_str, ks->last_def_loss, ks->last_att_loss);
            } else {
                snprintf(out_detail, detail_sz, "DUEL: %s D-%d A-%d",
                         dw_str, ks->last_def_loss, ks->last_att_loss);
            }
        } else if (kcmd == KASSEN_CMD_RETREAT && tr != NULL) {
            if (att_tm.has_famous_horse) {
                ks->last_att_loss = 0;
                ks->att_morale = (ks->att_morale + 5 <= 100) ? (ks->att_morale + 5) : 100;
                if (out_detail && detail_sz > 0) {
                    snprintf(out_detail, detail_sz, "RETREAT[HORSE:SAFE]: A-0");
                }
            } else {
                int ploss = (ks->att_troops * att_tm.retreat_loss_pct) / 100;
                if (vm38cd_is_naval_battle_active(ks, gs) &&
                    vm38cd_naval_fleet_class(att_form) == VM38CD_FLEET_KOHAYA) {
                    ploss /= 2;
                }
                if (ploss >= ks->att_troops) ploss = (ks->att_troops > 1) ? (ks->att_troops - 1) : 0;
                ks->att_troops -= ploss;
                ks->last_att_loss = ploss;
                if (out_detail && detail_sz > 0) {
                    snprintf(out_detail, detail_sz, "RETREAT[PURSUIT]: A-%d", ploss);
                }
            }
        }

        /* Direct Main.exe P-Code Casualty & Morale Takeover when VM mutates 0x5F81/0x556F */
        if (kcmd == KASSEN_CMD_CHARGE || kcmd == KASSEN_CMD_VOLLEY) {
            int def_dmg = prev_def - ks->def_troops;
            int att_dmg = prev_att - ks->att_troops;
            if (bd.vm_def_loss > 0 || bd.vm_att_loss > 0) {
                bd.vm_takeover = true;
                if (bd.vm_def_loss > 0) {
                    def_dmg = (bd.vm_def_loss > prev_def / 2 && prev_def > 300) ? (prev_def / 2) : bd.vm_def_loss;
                }
                if (bd.vm_att_loss > 0) {
                    att_dmg = (bd.vm_att_loss > prev_att / 2 && prev_att > 300) ? (prev_att / 2) : bd.vm_att_loss;
                }
            }
            if (bd.vm_def_mor_drop > 0) {
                bd.vm_takeover = true;
                int nm = prev_def_mor - bd.vm_def_mor_drop;
                ks->def_morale = (nm > 0) ? nm : 0;
            }
            if (bd.vm_att_mor_drop > 0) {
                bd.vm_takeover = true;
                int nm = prev_att_mor - bd.vm_att_mor_drop;
                ks->att_morale = (nm > 0) ? nm : 0;
            }

            /* Apply PC-98 Formation Counter & Inherent Traits on top of VM/base damage */
            if (f_adv > 0) {
                def_dmg += def_dmg / 4;
                att_dmg -= att_dmg / 10;
            } else if (f_adv < 0) {
                def_dmg -= def_dmg / 6;
            }
            if (att_form == KASSEN_FORM_GYORIN && kcmd == KASSEN_CMD_CHARGE) {
                def_dmg += def_dmg / 7;
                if (ks->defense > 6) ks->defense -= 6;
            } else if (att_form == KASSEN_FORM_KAKUYOKU && kcmd == KASSEN_CMD_VOLLEY) {
                def_dmg += def_dmg / 7;
            } else if (att_form == KASSEN_FORM_HOEN) {
                att_dmg -= att_dmg / 5;
            }

            /* Apply equipped Heirloom & Famous Horse combat modifiers */
            if (tr != NULL) {
                if (kcmd == KASSEN_CMD_CHARGE) {
                    if (att_tm.charge_dmg_pct > 0) {
                        def_dmg = (def_dmg * (100 + att_tm.charge_dmg_pct)) / 100;
                    }
                    if (att_tm.has_famous_horse) {
                        att_dmg = (att_dmg * 85) / 100;
                        if (ks->defense > 5) ks->defense -= 5;
                    }
                    int def_mit = def_tm.lead_bonus + def_tm.war_bonus;
                    if (def_mit > 25) def_mit = 25;
                    if (def_mit > 0) {
                        def_dmg = (def_dmg * (100 - def_mit)) / 100;
                    }
                    if (def_tm.war_bonus > 0) {
                        att_dmg = (att_dmg * (100 + def_tm.war_bonus * 2)) / 100;
                    }
                } else if (kcmd == KASSEN_CMD_VOLLEY) {
                    int vol_pct = (att_tm.war_bonus + att_tm.intel_bonus) * 2;
                    if (vol_pct > 40) vol_pct = 40;
                    if (vol_pct > 0) {
                        def_dmg = (def_dmg * (100 + vol_pct)) / 100;
                    }
                    int def_vmit = def_tm.lead_bonus * 2;
                    if (def_vmit > 20) def_vmit = 20;
                    if (def_vmit > 0) {
                        def_dmg = (def_dmg * (100 - def_vmit)) / 100;
                    }
                }
            }

            /* Apply Naval Battle: Suigun (+20%/-15%), Fleet Composition (Sekibune/Atakebune/Kohaya) & Tide */
            bool is_naval_bat = vm38cd_is_naval_battle_active(ks, gs);
            bool att_suigun = is_naval_bat && vm38cd_is_naval_master_faction((int)att_fac);
            bool def_suigun = is_naval_bat && vm38cd_is_naval_master_faction((int)def_fac);
            int att_fleet = vm38cd_naval_fleet_class(att_form);
            int def_fleet = vm38cd_naval_fleet_class(def_form);
            int flt_adv = vm38cd_naval_fleet_counter(att_fleet, def_fleet);
            Vm38cdTidePhase tide = vm38cd_naval_tide_phase(ks->turn - 1);
            if (is_naval_bat) {
                if (att_suigun) {
                    def_dmg = (def_dmg * 120) / 100;
                    att_dmg = (att_dmg * 85) / 100;
                }
                if (def_suigun) {
                    def_dmg = (def_dmg * 85) / 100;
                    att_dmg = (att_dmg * 120) / 100;
                }
                /* Fleet class specialty & rock-paper-scissors counter */
                if (att_fleet == VM38CD_FLEET_SEKIBUNE && kcmd == KASSEN_CMD_CHARGE) {
                    def_dmg = (def_dmg * 118) / 100;
                    att_dmg = (att_dmg * 90) / 100;
                } else if (att_fleet == VM38CD_FLEET_ATAKEBUNE && kcmd == KASSEN_CMD_VOLLEY) {
                    def_dmg = (def_dmg * 118) / 100;
                    att_dmg = (att_dmg * 88) / 100;
                }
                if (flt_adv > 0) {
                    def_dmg = (def_dmg * 115) / 100;
                    att_dmg = (att_dmg * 92) / 100;
                } else if (flt_adv < 0) {
                    def_dmg = (def_dmg * 88) / 100;
                }
                /* Tidal current turn modifier (Dan-no-ura 6-turn cycle) */
                if (tide == VM38CD_TIDE_FLOW_ATT) {
                    def_dmg = (def_dmg * 115) / 100;
                    att_dmg = (att_dmg * 90) / 100;
                } else if (tide == VM38CD_TIDE_FLOW_DEF) {
                    def_dmg = (def_dmg * (att_suigun ? 94 : 88)) / 100;
                    att_dmg = (att_dmg * (att_suigun ? 108 : 115)) / 100;
                } else if (kcmd == KASSEN_CMD_VOLLEY) {
                    def_dmg = (def_dmg * 105) / 100; /* Calm slack-water archery */
                }
            }

            if (def_dmg < 0) def_dmg = 0;
            if (att_dmg < 0) att_dmg = 0;
            if (def_dmg > prev_def) def_dmg = prev_def;
            if (att_dmg > prev_att) att_dmg = prev_att;
            ks->def_troops = prev_def - def_dmg;
            ks->att_troops = prev_att - att_dmg;
            ks->last_def_loss = def_dmg;
            ks->last_att_loss = att_dmg;

            kassen_siege_stage_eval(ks);
            if (ks->def_troops <= 0 || ks->defense <= 0) {
                ks->finished = true;
                ks->victory = true;
            } else if (ks->att_troops <= 0) {
                ks->finished = true;
                ks->victory = false;
            }
            if (out_detail && detail_sz > 0) {
                if (is_naval_bat) {
                    snprintf(out_detail, detail_sz, "%s%s[%s/%s]: D-%d A-%d",
                             (kcmd == KASSEN_CMD_CHARGE) ? "CHG" : "VOL",
                             (att_suigun || def_suigun) ? "[SG]" : "[SEA]",
                             vm38cd_naval_fleet_ascii(att_fleet),
                             vm38cd_naval_tide_ascii(tide),
                             ks->last_def_loss, ks->last_att_loss);
                } else {
                    snprintf(out_detail, detail_sz, "%s%s[%s/%s]: D-%d A-%d",
                             (kcmd == KASSEN_CMD_CHARGE) ? "CHG" : "VOL",
                             bd.vm_takeover ? "[VM]" : "",
                             kassen_formation_ascii(att_form),
                             (f_adv > 0) ? "ADV" : ((f_adv < 0) ? "DIS" : "EQ"),
                             ks->last_def_loss, ks->last_att_loss);
                }
            }
        }
        if (gs && gs->active) {
            gs->round++;
            for (int u = 0; u < KASSEN_GRID_SIDE_UNITS; u++) {
                gs->units[u].formation = att_form;
                if (gs->units[u].alive && gs->units[u].gx < KASSEN_SECTOR_W - 4) {
                    gs->units[u].gx++;
                }
            }
        }
    }

    if (ks->finished) {
        kassen_apply_result(ks, sc);
        vm38cd_map_scenario(vm, sc);
    }
    if (out_steps) *out_steps = vm->steps - prev;
    if (out_delta) *out_delta = bd;
    return true;
}

static int vm38cd_handle_siege_stage_transition(Vm38cd *vm, const Scenario *sc,
                                                const KassenState *ks, int prev_stage,
                                                FmdrvPlayer *fmdrv, bool sound_on,
                                                CampaignChronicle *chron, int year, int month,
                                                char *out_log, size_t log_sz) {
    if (!vm || !sc || !ks || ks->siege_stage <= prev_stage) return -1;
    int new_stage = ks->siege_stage;
    Opl2SeId se = (new_stage >= KASSEN_STAGE_INNER_KEEP) ? OPL2_SE_FANFARE : OPL2_SE_HORN;
    if (fmdrv) {
        fmdrv_play_se(fmdrv, se, sound_on);
    }

    /* Decode authentic Message.gp breach line under cooperative yield guard */
    {
        bool prev_yield = vm->yield_on_event_poll;
        bool prev_sw = vm->enable_switch_w;
        bool prev_rq = vm->enable_ret_quote;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w = true;
        vm->enable_ret_quote = true;
        uint16_t att_o = (uint16_t)(ks->attacker_officer >= 0 ? ks->attacker_officer : 0);
        uint16_t def_o = (uint16_t)(ks->defender_officer >= 0 ? ks->defender_officer : 1);
        vm38cd_hal_set_msg_context(vm, (uint16_t)(ks->to_castle >= 0 ? ks->to_castle : 0),
                                   att_o, def_o,
                                   (uint32_t)(ks->defense > 0 ? ks->defense : 0),
                                   (uint32_t)new_stage, NULL, NULL);
        uint16_t ma[1] = { 3000u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
        vm->yield_on_event_poll = prev_yield;
        vm->enable_switch_w = prev_sw;
        vm->enable_ret_quote = prev_rq;
    }

    const char *st_ascii = (new_stage >= KASSEN_STAGE_INNER_KEEP) ? "INNER-KEEP" : "CASTLE-GATE";
    if (chron) {
        char cline[64];
        snprintf(cline, sizeof(cline), "Siege C#%02d: %s breached (DEF=%d)",
                 ks->to_castle, st_ascii, ks->defense);
        event_chronicle_add(chron, year, month, 1, cline);
    }
    if (out_log && log_sz > 0) {
        if (new_stage >= KASSEN_STAGE_INNER_KEEP) {
            snprintf(out_log, log_sz, "STAGE->本丸決戦! DEF MOR+10 (DEF=%d/%d)",
                     ks->defense, ks->initial_defense > 0 ? ks->initial_defense : 1);
        } else {
            snprintf(out_log, log_sz, "STAGE->城門突破! (DEF=%d/%d)",
                     ks->defense, ks->initial_defense > 0 ? ks->initial_defense : 1);
        }
    }
    return (int)se;
}

static void vm38cd_draw_battle_modal(const Scenario *sc, const Vm38cd *vm,
                                     const KassenState *ks, const KassenGridState *gs,
                                     const TreasureState *tr,
                                     int bat_cmd_sel, int att_form) {
    if (!sc || !vm || !ks) return;
    const int mx = 14, my = 36, mw = 612, mh = 228;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    /* Left: live PC-98 Hchikei.gp tactical battle terrain (20x16 @ 6px = 120x96) */
    const int tx = mx + 12, ty = my + 28, sc_px = 6;
    const int tw = KASSEN_SECTOR_W * sc_px, th = KASSEN_SECTOR_H * sc_px;
    hal_video_fill_rect(tx - 2, ty - 2, tw + 4, th + 4, 0u);
    hal_video_draw_rect(tx - 2, ty - 2, tw + 4, th + 4, 7u);
    bool is_naval_bat = vm38cd_is_naval_battle_active(ks, gs);
    int att_fid_m = (ks->from_castle >= 0 && ks->from_castle < sc->num_castles)
                    ? sc->castles[ks->from_castle].faction_id : -1;
    int def_fid_m = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                    ? sc->castles[ks->to_castle].faction_id : -1;
    bool att_suigun_m = is_naval_bat && vm38cd_is_naval_master_faction(att_fid_m);
    bool def_suigun_m = is_naval_bat && vm38cd_is_naval_master_faction(def_fid_m);
    int x0 = 0, y0 = 0;
    kassen_terrain_sector(ks->from_castle, ks->to_castle, &x0, &y0);
    for (int gy = 0; gy < KASSEN_SECTOR_H; gy++) {
        for (int gx = 0; gx < KASSEN_SECTOR_W; gx++) {
            uint8_t t = kassen_terrain_loaded() ? kassen_terrain_at(x0 + gx, y0 + gy) : 0u;
            uint8_t col = 4u;
            if (is_naval_bat) {
                Vm38cdTidePhase tph = vm38cd_naval_tide_phase(ks->turn);
                int wshift = (tph == VM38CD_TIDE_FLOW_ATT) ? -ks->turn
                             : ((tph == VM38CD_TIDE_FLOW_DEF) ? ks->turn : 0);
                if (gx <= 1) col = 6u; /* Attacker landing beach */
                else if (gx >= KASSEN_SECTOR_W - 2 && gy >= 4 && gy <= 11) col = 7u; /* Coastal keep */
                else if (t == 3u && gx >= 7 && gx <= 12 && gy >= 6 && gy <= 9) col = 5u; /* Shoal/islet */
                else col = ((((gx + gy + wshift) & 3) == 0)) ? 1u : 3u; /* Open sea + tidal wave drift */
            } else {
                if (t == 1u) col = 6u;
                else if (t == 3u) col = 5u;
                else if (t == 4u) col = 3u;
                else if (t >= 5u) col = 7u;
            }
            hal_video_fill_rect(tx + gx * sc_px, ty + gy * sc_px, sc_px, sc_px, col);
        }
    }
    if (gs && gs->active) {
        for (int u = 0; u < KASSEN_GRID_MAX_UNITS; u++) {
            if (!gs->units[u].alive) continue;
            int ux = tx + gs->units[u].gx * sc_px + 1;
            int uy = ty + gs->units[u].gy * sc_px + 1;
            uint8_t ucol = (gs->units[u].side == 0) ? 6u : 2u;
            hal_video_fill_rect(ux, uy, 4, 4, ucol);
            hal_video_draw_rect(ux - 1, uy - 1, 6, 6, 7u);
        }
    }
    if (is_naval_bat) {
        vm38cd_draw_ui_text(tx, my + 8, "海戦図[水軍]", "海战图[水军]", 3u);
    } else {
        vm38cd_draw_ui_text(tx, my + 8, "合戦図", "合戦図", 6u);
    }
    char m_sub[28], m_skl[28];
    snprintf(m_sub, sizeof(m_sub), "TURN:%d STP:%u", ks->turn, (unsigned)vm->steps);
    snprintf(m_skl, sizeof(m_skl), "SKILLS:%d", gs ? gs->skill_uses : 0);
    hal_video_draw_string_8x16(tx - 2, ty + th + 6,  m_sub, 7u);
    hal_video_draw_string_8x16(tx - 2, ty + th + 24, m_skl, 5u);
    if (is_naval_bat) {
        Vm38cdTidePhase tph = vm38cd_naval_tide_phase(ks->turn);
        const char *nv_tag = att_suigun_m ? "SUIGUN ATT+20%"
                             : (def_suigun_m ? "SUIGUN DEF+20%" : "SEA:FSHIP+20%");
        const char *td_tag = (tph == VM38CD_TIDE_FLOW_ATT) ? "TIDE:FLOW +15%"
                             : ((tph == VM38CD_TIDE_FLOW_DEF) ? "TIDE:EBB  -12%" : "TIDE:SLACK 0%");
        uint8_t td_col = (tph == VM38CD_TIDE_FLOW_ATT) ? 4u
                         : ((tph == VM38CD_TIDE_FLOW_DEF) ? 2u : 3u);
        hal_video_draw_string_8x16(tx - 2, ty + th + 42, nv_tag, def_suigun_m ? 2u : 3u);
        hal_video_draw_string_8x16(tx - 2, ty + th + 60, td_tag, td_col);
    } else if (tr != NULL) {
        TreasureBattleMod htm = treasure_officer_battle_mod(tr, ks->attacker_officer);
        if (htm.charge_dmg_pct > 0 || htm.duel_war_bonus > 0 || htm.has_famous_horse) {
            char m_tr1[48], m_tr2[48];
            snprintf(m_tr1, sizeof(m_tr1), "TR:C+%d%% W+%d", htm.charge_dmg_pct, htm.duel_war_bonus);
            snprintf(m_tr2, sizeof(m_tr2), "%s%s",
                     htm.has_famous_horse ? "[HORSE]" : "",
                     htm.has_famous_blade ? "[BLADE]" : "");
            hal_video_draw_string_8x16(tx - 2, ty + th + 42, m_tr1, 6u);
            if (m_tr2[0] != '\0') {
                hal_video_draw_string_8x16(tx - 2, ty + th + 60, m_tr2, 6u);
            }
        }
    }

    /* Center: Siege status, formation counter matchup, troop/defense gauges, log */
    const int cx = tx + tw + 14;
    const char *stg = (ks->siege_stage == 0) ? "外曲輪" : ((ks->siege_stage == 1) ? "城門" : "本丸");
    int def_form = vm38cd_defender_formation(ks);
    int f_adv = vm38cd_formation_counter(att_form, def_form);
    const char *adv_s = (f_adv > 0) ? "ADV+25%" : ((f_adv < 0) ? "DIS-16%" : "EVEN");

    char b_hdr[64], b_frm[48], b_att[48], b_def[48];
    Vm38cdHistNavalId hnav_m = vm38cd_match_hist_naval_battle(ks, gs);
    const char *b_mode = is_naval_bat
                         ? ((hnav_m != VM38CD_HNAV_NONE)
                            ? vm38cd_hist_naval_title_jp(hnav_m)
                            : ((att_suigun_m || def_suigun_m) ? "海戦・水軍+20%" : "海戦"))
                         : (ks->player_defends ? "防衛戦" : "攻城戦");
    snprintf(b_hdr, sizeof(b_hdr), "%s C#%02d->C#%02d [%s]",
             b_mode, ks->from_castle, ks->to_castle, stg);
    int flt_adv_m = vm38cd_naval_fleet_counter(att_form, def_form);
    if (is_naval_bat) {
        const char *fadv_s = (flt_adv_m > 0) ? "ADV+15%" : ((flt_adv_m < 0) ? "DIS-12%" : "EVEN");
        snprintf(b_frm, sizeof(b_frm), "FLT:%s vs %s [%s]",
                 vm38cd_naval_fleet_ascii(att_form), vm38cd_naval_fleet_ascii(def_form), fadv_s);
    } else {
        snprintf(b_frm, sizeof(b_frm), "F:%s vs %s [%s]",
                 kassen_formation_ascii(att_form), kassen_formation_ascii(def_form), adv_s);
    }
    snprintf(b_att, sizeof(b_att), "ATT TRP:%-4d MOR:%-3d", ks->att_troops, ks->att_morale);
    snprintf(b_def, sizeof(b_def), "DEF TRP:%-4d DEF:%-3d", ks->def_troops, ks->defense);
    vm38cd_draw_ui_text(cx, my + 6, b_hdr, b_hdr, is_naval_bat ? 3u : 6u);
    int show_adv = is_naval_bat ? flt_adv_m : f_adv;
    hal_video_draw_string_8x16(cx, my + 24, b_frm, (show_adv > 0) ? 4u : ((show_adv < 0) ? 2u : 7u));
    hal_video_draw_string_8x16(cx, my + 44, b_att, 3u);
    hal_video_draw_string_8x16(cx, my + 62, b_def, 2u);

    int att_bar = (ks->att_troops > 0) ? (ks->att_troops * 120) / 1000 : 0;
    int def_bar = (ks->def_troops > 0) ? (ks->def_troops * 120) / 1000 : 0;
    if (att_bar > 220) att_bar = 220;
    if (def_bar > 220) def_bar = 220;
    hal_video_fill_rect(cx, my + 80, 220, 6, 0u);
    if (att_bar > 0) hal_video_fill_rect(cx, my + 80, att_bar, 6, 3u);
    hal_video_fill_rect(cx, my + 89, 220, 6, 0u);
    if (def_bar > 0) hal_video_fill_rect(cx, my + 89, def_bar, 6, 2u);

    /* 3-Stage Castle Defense Gauge (33% Inner Keep / 66% Gate ticks) */
    int init_def = (ks->initial_defense > 0) ? ks->initial_defense : 1;
    int def_pct = (ks->defense > 0) ? (ks->defense * 100) / init_def : 0;
    if (def_pct > 100) def_pct = 100;
    int wall_bar = (def_pct * 220) / 100;
    uint8_t stg_col = (ks->siege_stage == 0) ? 4u : ((ks->siege_stage == 1) ? 6u : 2u);
    hal_video_fill_rect(cx, my + 98, 220, 8, 0u);
    if (wall_bar > 0) hal_video_fill_rect(cx, my + 98, wall_bar, 8, stg_col);
    hal_video_draw_rect(cx, my + 98, 220, 8, 7u);
    hal_video_fill_rect(cx + 73,  my + 98, 1, 8, 7u); /* 33% 本丸 threshold */
    hal_video_fill_rect(cx + 146, my + 98, 1, 8, 7u); /* 66% 城門 threshold */
    char pct_s[16];
    snprintf(pct_s, sizeof(pct_s), "%3d%%", def_pct);
    hal_video_draw_string_8x16(cx + 224, my + 94, pct_s, stg_col);

    /* 3-Stage Progression Breadcrumb: 外曲輪 -> 城門 -> 本丸 */
    uint8_t c0 = (ks->siege_stage == 0) ? 4u : 5u;
    uint8_t c1 = (ks->siege_stage == 1) ? 6u : ((ks->siege_stage > 1) ? 5u : 7u);
    uint8_t c2 = (ks->siege_stage >= 2) ? 2u : 7u;
    vm38cd_draw_ui_text(cx,       my + 111, "1:外曲輪", "1:外曲轮", c0);
    hal_video_draw_string_8x16(cx + 76,  my + 111, ">", 7u);
    vm38cd_draw_ui_text(cx + 88,  my + 111, "2:城門",   "2:城门",   c1);
    hal_video_draw_string_8x16(cx + 150, my + 111, ">", 7u);
    vm38cd_draw_ui_text(cx + 162, my + 111, "3:本丸",   "3:本丸",   c2);

    hal_video_draw_rect(cx, my + 128, 286, 1, 3u);
    int log_start = (ks->log_count > 2) ? (ks->log_count - 2) : 0;
    for (int i = log_start; i < ks->log_count; i++) {
        int ly = my + 132 + (i - log_start) * 16;
        char line[36];
        snprintf(line, sizeof(line), "%.34s", ks->log[i]);
        hal_video_draw_string_8x16(cx, ly, line, 7u);
    }

    if (ks->finished) {
        const char *res_txt = ks->player_defends
                             ? (ks->victory ? "敗北: 居城陥落!" : "勝利: 敵軍撃退!")
                             : (ks->victory ? "勝利: 落城!"
                                            : (ks->retreated ? "撤退: 本城帰還" : "敗北: 撃退"));
        uint8_t rcol = (ks->player_defends ? !ks->victory : ks->victory) ? 6u : 2u;
        hal_video_fill_rect(cx, my + 168, 286, 46, 0u);
        hal_video_draw_rect(cx, my + 168, 286, 46, rcol);
        vm38cd_draw_ui_text(cx + 8, my + 172,
                            (vm->msg_last_text[0] != '\0') ? vm->msg_last_text : res_txt,
                            (vm->msg_last_text[0] != '\0') ? vm->msg_last_text : res_txt, rcol);
        hal_video_draw_string_8x16(cx + 8, my + 194, "ENTER/ESC: Return to Map", 7u);
    } else if (vm->msg_last_text[0] != '\0') {
        hal_video_fill_rect(cx, my + 168, 286, 46, 0u);
        hal_video_draw_rect(cx, my + 168, 286, 46, 6u);
        vm38cd_draw_ui_text(cx + 8, my + 174, vm->msg_last_text, vm->msg_last_text, 7u);
    }

    /* Right: 7-item Tactical Command Menu (Charge/Volley/Duel/Fire/Agitate/Retreat/Auto) */
    const int rx = mx + mw - 156;
    hal_video_fill_rect(rx, my + 8, 146, mh - 16, 0u);
    hal_video_draw_rect(rx, my + 8, 146, mh - 16, 7u);
    vm38cd_draw_ui_text(rx + 8, my + 12, "戦術命令", "戦術命令", 6u);
    const char *bcmds[7] = {
        "1:突撃",
        "2:斉射",
        "3:一騎討",
        is_naval_bat ? "4:火船[海]" : "4:火計[計]",
        "5:扇動[計]",
        "6:退却",
        "7:自動攻城"
    };
    for (int i = 0; i < 7; i++) {
        int ry = my + 34 + i * 23;
        if (i == bat_cmd_sel && !ks->finished) {
            hal_video_fill_rect(rx + 4, ry - 2, 138, 20, (i == 3 || i == 4) ? 5u : ((i == 6) ? 2u : 3u));
        }
        vm38cd_draw_ui_text(rx + 8, ry, bcmds[i], bcmds[i],
                            (i == bat_cmd_sel && !ks->finished) ? 7u : 6u);
    }
    hal_video_draw_string_8x16(rx + 8, my + 198, is_naval_bat ? "1-7 F:Fleet A:Au" : "1-7 F:Form A:Au", 3u);
}

static bool vm38cd_duel_exchange_vm(Vm38cd *vm, Scenario *sc, KassenState *ks,
                                    KassenDuelState *ds, const TreasureState *tr,
                                    KassenDuelBranch branch, uint32_t *out_steps,
                                    char *out_detail, size_t detail_sz) {
    if (!vm || !sc || !ks || !ds || ks->finished || ds->winner >= 0) return false;
    int att_off = (ks->attacker_officer >= 0 && ks->attacker_officer < sc->num_officers) ? ks->attacker_officer : 0;
    int def_off = (ks->defender_officer >= 0 && ks->defender_officer < sc->num_officers) ? ks->defender_officer : 1;
    TreasureBattleMod att_tm = treasure_officer_battle_mod(tr, att_off);
    TreasureBattleMod def_tm = treasure_officer_battle_mod(tr, def_off);

    uint32_t prev = vm->steps;
    uint16_t a1[1] = { 1u };
    uint32_t r0 = 0u;
    vm38cd_call(vm, 0x27226u, a1, 1, &r0);

    uint8_t saved_att_war = sc->officers[att_off].war;
    uint8_t saved_def_war = sc->officers[def_off].war;
    if (tr != NULL) {
        if (att_tm.duel_war_bonus > 0) {
            int nw = (int)saved_att_war + att_tm.duel_war_bonus;
            sc->officers[att_off].war = (uint8_t)(nw > 120 ? 120 : nw);
        }
        if (def_tm.duel_war_bonus > 0) {
            int nw = (int)saved_def_war + def_tm.duel_war_bonus;
            sc->officers[def_off].war = (uint8_t)(nw > 120 ? 120 : nw);
        }
    }

    bool ongoing = kassen_duel_step(ds, ks, sc, branch);

    sc->officers[att_off].war = saved_att_war;
    sc->officers[def_off].war = saved_def_war;

    if (!ongoing && ds->winner >= 0) {
        int a_war = (int)saved_att_war + (tr ? att_tm.duel_war_bonus : 0);
        int d_war = (int)saved_def_war + (tr ? def_tm.duel_war_bonus : 0);
        ks->turn++;
        ks->duel_winner = ds->winner;
        ks->defense = (ks->defense > 8) ? (ks->defense - 8) : 0;
        int def_loss = 0, att_loss = 0;
        if (ds->winner == 0) {
            def_loss = 60 + a_war;
            att_loss = 30 + d_war / 2;
            ks->att_morale = (ks->att_morale + 18 <= 100) ? (ks->att_morale + 18) : 100;
            ks->def_morale = (ks->def_morale > 22) ? (ks->def_morale - 22) : 0;
        } else {
            att_loss = 60 + d_war;
            def_loss = 30 + a_war / 2;
            ks->def_morale = (ks->def_morale + 18 <= 100) ? (ks->def_morale + 18) : 100;
            ks->att_morale = (ks->att_morale > 22) ? (ks->att_morale - 22) : 0;
        }
        if (def_loss > ks->def_troops) def_loss = ks->def_troops;
        if (att_loss > ks->att_troops) att_loss = ks->att_troops;
        ks->def_troops -= def_loss;
        ks->att_troops -= att_loss;
        ks->last_def_loss = def_loss;
        ks->last_att_loss = att_loss;
        kassen_siege_stage_eval(ks);
        if (ks->def_troops <= 0 || ks->defense <= 0 || ks->def_morale <= 0) {
            ks->finished = true;
            ks->victory = true;
        } else if (ks->att_troops <= 0 || ks->att_morale <= 0) {
            ks->finished = true;
            ks->victory = false;
        }
        if (ks->finished) {
            kassen_apply_result(ks, sc);
            vm38cd_map_scenario(vm, sc);
        }
    }

    if (out_steps) *out_steps = vm->steps - prev;
    if (out_detail && detail_sz > 0) {
        if (ds->winner >= 0) {
            snprintf(out_detail, detail_sz, "DUEL[%s] %s (HP %d:%d, D-%d A-%d)",
                     kassen_duel_branch_ascii(branch),
                     (ds->winner == 0) ? "ATT WIN" : "DEF WIN",
                     ds->att_hp, ds->def_hp, ks->last_def_loss, ks->last_att_loss);
        } else {
            snprintf(out_detail, detail_sz, "DUEL EX#%d [%s] HP ATT:%d DEF:%d",
                     ds->exchange, kassen_duel_branch_ascii(branch), ds->att_hp, ds->def_hp);
        }
    }
    return true;
}

static void vm38cd_draw_duel_modal(const Scenario *sc, const KassenState *ks,
                                   const KassenDuelState *ds, const TreasureState *tr,
                                   const NpkFile *hkumi_pack, const NpkFile *hikback_pack,
                                   const RawSpriteBank *hikuchi_bank,
                                   int branch_sel, uint32_t anim_tick) {
    if (!sc || !ks || !ds) return;
    const int mx = 24, my = 30, mw = 592, mh = 250;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    /* Header */
    char dhdr[72];
    snprintf(dhdr, sizeof(dhdr), "一騎討 [0x214E8] EX:%d/3 %s",
             ds->exchange, kassen_duel_branch_ascii((KassenDuelBranch)ds->branch));
    vm38cd_draw_ui_text(mx + 12, my + 8, dhdr, dhdr, 6u);

    /* Left: Close-up backdrop (Hkumi.gp 208x160 or Hikback.gp 288x176) + Hikuchi.gp animation frame */
    const int vx = mx + 12, vy = my + 30, vw = 288, vh = 160;
    hal_video_fill_rect(vx - 2, vy - 2, vw + 4, vh + 4, 0u);
    hal_video_draw_rect(vx - 2, vy - 2, vw + 4, vh + 4, 7u);

    const NpkFile *bg_pack = (ks->duel_bg == 0 && hkumi_pack && hkumi_pack->data)
                             ? hkumi_pack
                             : ((hikback_pack && hikback_pack->data) ? hikback_pack : hkumi_pack);
    if (bg_pack && bg_pack->data && bg_pack->count > 0) {
        int bidx = (ds->exchange % bg_pack->count);
        ImageDecoded bg_img;
        memset(&bg_img, 0, sizeof(bg_img));
        if (npk_decode(bg_pack, bidx, &bg_img) && bg_img.pixels && bg_img.width > 0 && bg_img.height > 0) {
            int dw = (bg_img.width > vw) ? vw : bg_img.width;
            int dh = (bg_img.height > vh) ? vh : bg_img.height;
            int ox = vx + (vw - dw) / 2;
            int oy = vy + (vh - dh) / 2;
            hal_video_blit_indexed(ox, oy, dw, dh, bg_img.pixels, bg_img.width);
            free_decoded_image(&bg_img);
        }
    }

    int af = 0;
    if (hikuchi_bank && hikuchi_bank->count > 0) {
        af = kassen_duel_anim_frame((KassenDuelBranch)ds->branch, anim_tick, hikuchi_bank->count);
        const RawSprite *sp = &hikuchi_bank->tiles[af];
        if (sp->pixels && sp->width > 0 && sp->height > 0) {
            int aw = (sp->width > 128) ? 128 : sp->width;
            int ah = (sp->height > 128) ? 128 : sp->height;
            int ax = vx + vw - aw - 6;
            int ay = vy + vh - ah - 6;
            hal_video_draw_rect(ax - 1, ay - 1, aw + 2, ah + 2, 6u);
            hal_video_blit_indexed(ax, ay, aw, ah, sp->pixels, sp->width);
        }
    }

    /* Bottom-left HP gauges & Heirloom blade bonus */
    TreasureBattleMod att_tm = treasure_officer_battle_mod(tr, ks->attacker_officer);
    char hp_att[48], hp_def[48], f_info[48];
    snprintf(hp_att, sizeof(hp_att), "ATT HP:%3d/100 %s", ds->att_hp,
             (att_tm.duel_war_bonus > 0) ? "[BLADE]" : "");
    snprintf(hp_def, sizeof(hp_def), "DEF HP:%3d/100", ds->def_hp);
    snprintf(f_info, sizeof(f_info), "%s F#%02d W+%d",
             (ks->duel_bg == 0) ? "HKUMI" : "HIKBACK", af, att_tm.duel_war_bonus);
    hal_video_draw_string_8x16(vx, vy + vh + 8,  hp_att, 3u);
    hal_video_draw_string_8x16(vx, vy + vh + 26, hp_def, 2u);
    hal_video_draw_string_8x16(vx + 150, vy + vh + 26, f_info, 6u);

    int ab = (ds->att_hp * 120) / 100;
    int db = (ds->def_hp * 120) / 100;
    if (ab < 0) ab = 0;
    if (ab > 120) ab = 120;
    if (db < 0) db = 0;
    if (db > 120) db = 120;
    hal_video_fill_rect(vx + 160, vy + vh + 12, 120, 8, 0u);
    if (ab > 0) hal_video_fill_rect(vx + 160, vy + vh + 12, ab, 8, 3u);
    hal_video_fill_rect(vx + 160, vy + vh + 44, 120, 6, 0u);
    if (db > 0) hal_video_fill_rect(vx + 160, vy + vh + 44, db, 6, 2u);

    /* Right: 4-Branch Duel Stance Selector (0x5236c..0x5237b) */
    const int rx = vx + vw + 14;
    const int rw = mw - (rx - mx) - 12;
    hal_video_fill_rect(rx, my + 28, rw, mh - 40, 0u);
    hal_video_draw_rect(rx, my + 28, rw, mh - 40, 7u);
    vm38cd_draw_ui_text(rx + 10, my + 34, "一騎討 招式選択", "一骑讨 招式选择", 6u);

    const char *dcmds[4] = {
        "1:肉弾 [MELEE]  >特殊",
        "2:弓矢 [ARCHERY]>防御",
        "3:特殊 [SPECIAL]>弓矢",
        "4:防御 [GUARD]  >肉弾"
    };
    for (int i = 0; i < 4; i++) {
        int ry = my + 60 + i * 28;
        if (i == branch_sel && ds->winner < 0) {
            hal_video_fill_rect(rx + 6, ry - 2, rw - 12, 22, 3u);
        }
        vm38cd_draw_ui_text(rx + 10, ry, dcmds[i], dcmds[i],
                            (i == branch_sel && ds->winner < 0) ? 7u : 6u);
    }

    if (ds->winner >= 0) {
        const char *wtxt = (ds->winner == 0) ? "一騎討 勝利!" : "一騎討 敗北!";
        uint8_t wcol = (ds->winner == 0) ? 6u : 2u;
        hal_video_fill_rect(rx + 6, my + 178, rw - 12, 48, 1u);
        hal_video_draw_rect(rx + 6, my + 178, rw - 12, 48, wcol);
        vm38cd_draw_ui_text(rx + 14, my + 184, wtxt, wtxt, wcol);
        hal_video_draw_string_8x16(rx + 14, my + 204, "ENTER/ESC: Return", 7u);
    } else {
        hal_video_draw_string_8x16(rx + 10, my + 184, "1-4 / Click: Strike", 3u);
        hal_video_draw_string_8x16(rx + 10, my + 204, "ESC: Return Battle", 7u);
    }
}

static bool vm38cd_exec_prisoner_action(Vm38cd *vm, Scenario *sc,
                                        int victor_fid, int victor_cid, int pow_oid,
                                        KassenPrisonerAction action,
                                        int *prestige_inout, int *rank_inout,
                                        CampaignChronicle *chron, int year, int month,
                                        char *out_log, size_t log_sz) {
    if (!vm || !sc || pow_oid < 0 || pow_oid >= sc->num_officers) return false;
    bool ok = kassen_resolve_prisoner(sc, victor_fid, victor_cid, pow_oid, action, prestige_inout);
    if (ok) {
        if (prestige_inout && rank_inout) {
            *rank_inout = turn_court_rank_for_prestige(*prestige_inout);
        }
        vm38cd_map_scenario(vm, sc);
    }

    /* Decode authentic Message.gp dialogue under cooperative yield guard */
    {
        bool prev_yield = vm->yield_on_event_poll;
        bool prev_sw = vm->enable_switch_w;
        bool prev_rq = vm->enable_ret_quote;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w = true;
        vm->enable_ret_quote = true;
        uint32_t prest_v = prestige_inout ? (uint32_t)(*prestige_inout) : 0u;
        vm38cd_hal_set_msg_context(vm, (uint16_t)(victor_cid >= 0 ? victor_cid : 0),
                                   (uint16_t)pow_oid, (uint16_t)pow_oid,
                                   prest_v, (uint32_t)sc->officers[pow_oid].loyalty, NULL, NULL);
        uint16_t ma[1] = { 4u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
        vm->yield_on_event_poll = prev_yield;
        vm->enable_switch_w = prev_sw;
        vm->enable_ret_quote = prev_rq;
    }

    const char *act_str = kassen_pow_action_ascii(action);
    if (ok && chron) {
        char cline[64];
        snprintf(cline, sizeof(cline), "POW OFF#%03d: %s (C#%02d)", pow_oid, act_str, victor_cid);
        event_chronicle_add(chron, year, month, 1, cline);
    }
    if (out_log && log_sz > 0) {
        if (ok) {
            snprintf(out_log, log_sz, "POW OFF#%03d %s OK (C#%02d PREST=%d)",
                     pow_oid, act_str, victor_cid, prestige_inout ? *prestige_inout : 0);
        } else {
            snprintf(out_log, log_sz, "POW OFF#%03d REFUSED %s (LOY=%d>=92)",
                     pow_oid, act_str, (int)sc->officers[pow_oid].loyalty);
        }
    }
    return ok;
}

static void vm38cd_draw_pow_modal(const Scenario *sc, const Vm38cd *vm,
                                  int victor_cid, int pow_oid, int pow_sel,
                                  bool pow_done, int prestige,
                                  const ImageDecoded *portrait, const char *status_txt) {
    if (!sc || !vm || pow_oid < 0 || pow_oid >= sc->num_officers) return;
    const int mx = 48, my = 44, mw = 544, mh = 224;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    char hdr[72];
    snprintf(hdr, sizeof(hdr), "捕虜処遇 [0x214E8 落城] OFF#%03d C#%02d", pow_oid, victor_cid);
    vm38cd_draw_ui_text(mx + 12, my + 8, hdr, hdr, 6u);

    /* Left: Officer portrait + stats */
    const int px = mx + 14, py = my + 34;
    hal_video_fill_rect(px - 2, py - 2, 68, 84, 0u);
    hal_video_draw_rect(px - 2, py - 2, 68, 84, 7u);
    if (portrait && portrait->pixels && portrait->width > 0 && portrait->height > 0) {
        int pw = (portrait->width > 64) ? 64 : portrait->width;
        int ph = (portrait->height > 80) ? 80 : portrait->height;
        hal_video_blit_indexed(px, py, pw, ph, portrait->pixels, portrait->width);
    }

    const ScenarioOfficer *o = &sc->officers[pow_oid];
    char st1[48], st2[48], st3[48];
    snprintf(st1, sizeof(st1), "LEAD:%-3d WAR:%-3d", (int)o->lead, (int)o->war);
    snprintf(st2, sizeof(st2), "INT :%-3d POL:%-3d", (int)o->intel, (int)o->politics);
    snprintf(st3, sizeof(st3), "LOY :%-3d PREST:%d", (int)o->loyalty, prestige);
    hal_video_draw_string_8x16(px + 76, py + 4,  st1, 7u);
    hal_video_draw_string_8x16(px + 76, py + 24, st2, 7u);
    hal_video_draw_string_8x16(px + 76, py + 44, st3, (o->loyalty >= 92) ? 2u : 6u);
    hal_video_draw_string_8x16(px + 76, py + 66,
                               (o->loyalty >= 92) ? "NOTE: High Loy (>=92)" : "NOTE: Recruitable",
                               (o->loyalty >= 92) ? 2u : 4u);

    /* Right: 3 Prisoner Disposition Choices */
    const int rx = mx + 296, ry0 = my + 32, rw = mw - 310;
    hal_video_fill_rect(rx, ry0, rw, 118, 0u);
    hal_video_draw_rect(rx, ry0, rw, 118, 7u);
    const char *pcmds[3] = {
        "1:登用する [RECRUIT]",
        "2:釈放する [P+10]",
        "3:首を切る [P-15]"
    };
    for (int i = 0; i < 3; i++) {
        int ry = ry0 + 10 + i * 34;
        if (i == pow_sel && !pow_done) {
            hal_video_fill_rect(rx + 6, ry - 2, rw - 12, 24, (i == 2) ? 2u : 3u);
        }
        vm38cd_draw_ui_text(rx + 10, ry, pcmds[i], pcmds[i],
                            (i == pow_sel && !pow_done) ? 7u : 6u);
    }

    /* Bottom status / prompt */
    hal_video_fill_rect(mx + 12, my + 160, mw - 24, 52, 0u);
    hal_video_draw_rect(mx + 12, my + 160, mw - 24, 52, pow_done ? 6u : 3u);
    const char *msg_line = (status_txt && status_txt[0] != '\0')
                           ? status_txt
                           : ((vm->msg_last_text[0] != '\0') ? vm->msg_last_text : "Choose prisoner disposition (1-3)");
    vm38cd_draw_ui_text(mx + 20, my + 166, msg_line, msg_line, 7u);
    hal_video_draw_string_8x16(mx + 20, my + 188,
                               pow_done ? "ENTER/ESC: Return to Battle Summary" : "1-3 / Click: Decide  ESC: Close",
                               pow_done ? 6u : 3u);
}

static int vm38cd_collect_castle_officers(const Scenario *sc, const Vm38cd *vm,
                                          int cid, int out_oids[32]) {
    if (!sc || !vm || !out_oids || cid < 0 || cid >= sc->num_castles) return 0;
    int cnt = 0;
    for (int i = 0; i < sc->num_officers && i < VM38CD_MAX_OFFICERS && cnt < 32; i++) {
        if (!sc->officers[i].is_active) continue;
        uint16_t off = (uint16_t)((uint32_t)i * VM38CD_OFFICER_STRIDE);
        uint8_t ocid = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 64u));
        if ((int)ocid == cid) {
            out_oids[cnt++] = i;
        }
    }
    return cnt;
}

static bool vm38cd_switch_scenario(Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp, int sc_idx) {
    if (!vm || !sc || !camp || sc_idx < 0 || sc_idx >= MAX_SCENARIOS) return false;
    if (!scenario_load("games/yphz/Sndata.gp", sc_idx, sc)) return false;
    if (!vm38cd_map_sndata_file(vm, "games/yphz/Sndata.gp", sc_idx)) return false;
    vm38cd_campaign_init(camp, vm, sc, sc_idx);
    return true;
}

static void vm38cd_draw_officer_modal(const Scenario *sc, const Vm38cd *vm,
                                      int cid, int tgt_cid,
                                      const int *oids, int noff,
                                      int off_sel, int act_sel,
                                      const ImageDecoded *portrait) {
    if (!sc || !vm) return;
    const int mx = 14, my = 36, mw = 612, mh = 228;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 3u);

    char hdr[64];
    uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
    uint16_t cgld = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Cu));
    uint16_t ctrp = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Eu));
    snprintf(hdr, sizeof(hdr), "武将一覧 C#%02d (%d)  金:%u 兵:%u",
             cid, noff, (unsigned)cgld, (unsigned)ctrp);
    vm38cd_draw_ui_text(mx + 12, my + 8, hdr, hdr, 6u);

    /* Left list: up to 9 stationed officers */
    hal_video_fill_rect(mx + 10, my + 30, 336, 174, 0u);
    hal_video_draw_rect(mx + 10, my + 30, 336, 174, 7u);
    if (noff <= 0) {
        hal_video_draw_string_8x16(mx + 20, my + 50, "No stationed officers in castle.", 5u);
    } else {
        int vis = 9;
        int scroll = 0;
        if (off_sel >= vis) scroll = off_sel - vis + 1;
        for (int r = 0; r < vis && (scroll + r) < noff; r++) {
            int idx = scroll + r;
            int oid = oids[idx];
            int ry = my + 36 + r * 18;
            if (idx == off_sel) {
                hal_video_fill_rect(mx + 12, ry - 1, 332, 18, 3u);
            }
            uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
            uint8_t loy = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u));
            uint16_t otrp = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 66u));
            char idbuf[16], sbuf[32];
            snprintf(idbuf, sizeof(idbuf), "#%03d", oid);
            hal_video_draw_string_8x16(mx + 14, ry, idbuf, (idx == off_sel) ? 0u : 6u);
            if (sc->officers[oid].full_name_sjis[0] != '\0') {
                hal_video_draw_text_sjis(mx + 50, ry, sc->officers[oid].full_name_sjis,
                                         (idx == off_sel) ? 0u : 7u);
            }
            snprintf(sbuf, sizeof(sbuf), "L%02d LY%03u T%u",
                     sc->officers[oid].lead, (unsigned)loy, (unsigned)otrp);
            hal_video_draw_string_8x16(mx + 204, ry, sbuf, (idx == off_sel) ? 0u : 7u);
        }
    }

    /* Center: Authentic PC-98 Kaodata.gp 64x80 Officer Portrait */
    const int px_k = mx + 352, py_k = my + 34;
    hal_video_fill_rect(px_k - 2, py_k - 2, 68, 84, 0u);
    hal_video_draw_rect(px_k - 2, py_k - 2, 68, 84, 6u);
    if (portrait && portrait->pixels && portrait->width > 0 && portrait->height > 0) {
        for (int dy = 0; dy < 80; dy++) {
            int sy = (dy * portrait->height) / 80;
            for (int dx = 0; dx < 64; dx++) {
                int sx = (dx * portrait->width) / 64;
                uint8_t cpx = portrait->pixels[sy * portrait->width + sx];
                hal_video_draw_pixel(px_k + dx, py_k + dy, cpx);
            }
        }
    }
    if (noff > 0 && off_sel >= 0 && off_sel < noff) {
        const ScenarioOfficer *so = &sc->officers[oids[off_sel]];
        char p1[16], p2[16], p3[16];
        snprintf(p1, sizeof(p1), "W:%02d I:%02d", so->war, so->intel);
        snprintf(p2, sizeof(p2), "P:%02d C:%02d", so->politics, so->charm);
        snprintf(p3, sizeof(p3), "AGE:%02d", so->age);
        hal_video_draw_string_8x16(px_k - 2, py_k + 88,  p1, 7u);
        hal_video_draw_string_8x16(px_k - 2, py_k + 106, p2, 7u);
        hal_video_draw_string_8x16(px_k - 2, py_k + 124, p3, 6u);
    }

    /* Right panel: Personnel / Reward / Draft / Transfer actions */
    const int rx = mx + 426;
    hal_video_fill_rect(rx, my + 30, 176, 174, 0u);
    hal_video_draw_rect(rx, my + 30, 176, 174, 7u);
    vm38cd_draw_ui_text(rx + 8, my + 36, "人事命令", "人事命令", 6u);
    char mv_lbl[40];
    snprintf(mv_lbl, sizeof(mv_lbl), "3:移動->C#%02d", tgt_cid);
    const char *acts_ja[4] = {
        "1:褒美(+忠)",
        "2:徴兵(+兵)",
        mv_lbl,
        "4:家宝授与(+能)"
    };
    const char *acts_zh[4] = {
        "1:褒奖(+忠)",
        "2:征兵(+兵)",
        mv_lbl,
        "4:家宝授予(+能)"
    };
    for (int i = 0; i < 4; i++) {
        int ry = my + 60 + i * 26;
        if (i == act_sel) {
            hal_video_fill_rect(rx + 6, ry - 2, 164, 22, 3u);
        }
        vm38cd_draw_ui_text(rx + 10, ry, acts_ja[i], acts_zh[i], (i == act_sel) ? 0u : 7u);
    }
    hal_video_draw_string_8x16(rx + 8, my + 166, "1-4/ENT:Run 5:Conf", 5u);
    hal_video_draw_string_8x16(rx + 8, my + 184, "UP/DN:Off  O/ESC", 3u);
    hal_video_draw_string_8x16(mx + 12, my + 208, "LIVE 0x556F RAM PERSONNEL + 38CD P-CODE", 3u);
}

static Vm38cdStatus vm38cd_exec_officer_action(Vm38cd *vm, Scenario *sc,
                                               int cid, int tgt_cid, int oid, int act_idx,
                                               uint32_t *out_steps,
                                               char *out_log, size_t log_sz) {
    if (!vm || !sc || oid < 0 || oid >= sc->num_officers || cid < 0 || cid >= sc->num_castles) {
        return VM38CD_ERR_UNHANDLED_OP;
    }
    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = false;
    vm->enable_ret_quote    = false;

    uint32_t prev = vm->steps;
    uint32_t ret = 0u;
    Vm38cdStatus st = VM38CD_OK;
    uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
    uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
    uint32_t msg_val = 50u;

    if (act_idx == 0) { /* Reward (+LOY via 0x34DFE + 0x35230) */
        uint16_t a_eval[2] = { (uint16_t)oid, 254u };
        Vm38cdStatus st1 = vm38cd_call(vm, 0x34DFEu, a_eval, 2, &ret);
        uint16_t a_waka[1] = { (uint16_t)oid };
        Vm38cdStatus st2 = vm38cd_call(vm, 0x35230u, a_waka, 1, &ret);
        st = (st1 == VM38CD_OK && st2 == VM38CD_OK) ? VM38CD_OK : (st1 != VM38CD_OK ? st1 : st2);

        uint8_t loy = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u));
        uint8_t nloy = (loy <= 90u) ? (uint8_t)(loy + 10u) : 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u), nloy);
        uint16_t gld = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Cu));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Cu), (gld >= 50u) ? (uint16_t)(gld - 50u) : 0u);
        vm38cd_sync_scenario_from_ram(vm, sc);
        if (out_log && log_sz > 0) {
            snprintf(out_log, log_sz, "REWARD #%03d: LOY %u->%u (-50G, %u st)",
                     oid, (unsigned)loy, (unsigned)nloy, (unsigned)(vm->steps - prev));
        }
    } else if (act_idx == 1) { /* Draft troops (+TRP via 0x330FA) */
        uint16_t a_trn[1] = { (uint16_t)oid };
        st = vm38cd_call(vm, 0x330FAu, a_trn, 1, &ret);
        uint16_t ctrp = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Eu));
        uint16_t otrp = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 66u));
        uint16_t add = (ctrp >= 100u) ? 100u : ctrp;
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Eu), (uint16_t)(ctrp - add));
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 66u), (uint16_t)(otrp + add));
        vm38cd_sync_scenario_from_ram(vm, sc);
        if (out_log && log_sz > 0) {
            snprintf(out_log, log_sz, "DRAFT #%03d: TRP %u->%u (C#%02d=%u, %u st)",
                     oid, (unsigned)otrp, (unsigned)(otrp + add), cid,
                     (unsigned)(ctrp - add), (unsigned)(vm->steps - prev));
        }
    } else if (act_idx == 2) { /* Transfer officer to tgt_cid */
        int dst = (tgt_cid >= 0 && tgt_cid < sc->num_castles) ? tgt_cid : ((cid + 1) % sc->num_castles);
        uint16_t a_tax[1] = { (uint16_t)dst };
        st = vm38cd_call(vm, 0x1C292u, a_tax, 1, &ret);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 64u), (uint8_t)dst);
        vm38cd_sync_scenario_from_ram(vm, sc);
        if (out_log && log_sz > 0) {
            snprintf(out_log, log_sz, "TRANSFER #%03d: C#%02d -> C#%02d (%u st)",
                     oid, cid, dst, (unsigned)(vm->steps - prev));
        }
    } else {
        vm->yield_on_event_poll = prev_yield;
        vm->enable_switch_w     = prev_sw;
        vm->enable_ret_quote    = prev_rq;
        return VM38CD_ERR_UNHANDLED_OP;
    }

    /* Decode authentic Message.gp dialogue for officer personnel action */
    if (st == VM38CD_OK) {
        if (act_idx == 0) msg_val = (uint32_t)vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u));
        else if (act_idx == 1) msg_val = (uint32_t)vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 66u));
        else msg_val = (uint32_t)((tgt_cid >= 0 && tgt_cid < sc->num_castles) ? tgt_cid : 0);
        uint16_t lord = (sc->castles[cid].lord_officer_id >= 0) ? (uint16_t)sc->castles[cid].lord_officer_id : (uint16_t)oid;
        vm38cd_hal_set_msg_context(vm, (uint16_t)cid, (uint16_t)oid, lord, msg_val, 100u, NULL, NULL);
        vm->enable_switch_w  = true;
        vm->enable_ret_quote = true;
        uint16_t ma[1] = { 0u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    }

    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;
    if (out_steps) *out_steps = vm->steps - prev;
    return st;
}

static void vm38cd_treasure_slot_path(const char *save_path, int slot_idx,
                                      char *out_path, size_t cap) {
    if (!out_path || cap == 0) return;
    const char *base = (save_path && save_path[0] != '\0') ? save_path : "saves/Savedata.gp";
    if (slot_idx >= 0) {
        snprintf(out_path, cap, "%s.s%02d.treasures", base, slot_idx + 1);
    } else {
        snprintf(out_path, cap, "%s.treasures", base);
    }
}

static bool vm38cd_treasure_save_slot(const TreasureState *tr,
                                      const char *save_path, int slot_idx) {
    if (!tr) return false;
    char tpath[256];
    vm38cd_treasure_slot_path(save_path, slot_idx, tpath, sizeof(tpath));
    FILE *fp = fopen(tpath, "wb");
    if (!fp) return false;
    fprintf(fp, "TRv1 %d\n", TREASURE_COUNT);
    for (int i = 0; i < TREASURE_COUNT; i++) {
        fprintf(fp, "%d %d\n", (int)tr->owner_faction[i], (int)tr->owner_officer[i]);
    }
    fclose(fp);
    return true;
}

static bool vm38cd_treasure_load_slot(TreasureState *tr, const Scenario *sc,
                                      const char *save_path, int slot_idx) {
    if (!tr) return false;
    char tpath[256];
    vm38cd_treasure_slot_path(save_path, slot_idx, tpath, sizeof(tpath));
    FILE *fp = fopen(tpath, "rb");
    if (!fp) {
        if (sc) treasure_init(tr, sc);
        return false;
    }
    int cnt = 0;
    bool ok = (fscanf(fp, "TRv1 %d", &cnt) == 1 && cnt == TREASURE_COUNT);
    if (ok) {
        for (int i = 0; i < TREASURE_COUNT; i++) {
            int f = -1, o = -1;
            if (fscanf(fp, "%d %d", &f, &o) != 2) { ok = false; break; }
            tr->owner_faction[i] = (int32_t)f;
            tr->owner_officer[i] = (int32_t)o;
        }
    }
    fclose(fp);
    if (!ok) {
        if (sc) treasure_init(tr, sc);
        return false;
    }
    return true;
}

static int vm38cd_try_seize_eliminated_clan_treasure(const Scenario *sc,
                                                     TreasureState *tr,
                                                     int defeated_fid,
                                                     int victor_fid,
                                                     CampaignChronicle *chron,
                                                     int year,
                                                     int month,
                                                     uint32_t seed,
                                                     int *out_first_item) {
    if (out_first_item) *out_first_item = -1;
    if (!sc || !tr || defeated_fid < 0 || victor_fid < 0 || defeated_fid == victor_fid) return 0;
    for (int ci = 0; ci < sc->num_castles; ci++) {
        if (sc->castles[ci].faction_id == defeated_fid) return 0; /* clan still survives */
    }
    int seized = 0;
    for (int k = 0; k < TREASURE_COUNT; k++) {
        int item = treasure_seize(tr, defeated_fid, victor_fid, seed + (uint32_t)k);
        if (item < 0) break;
        if (seized == 0 && out_first_item) *out_first_item = item;
        seized++;
    }
    if (seized > 0 && chron) {
        char cbuf[64];
        snprintf(cbuf, sizeof(cbuf), "Seized %d heirloom(s) from fallen F#%02d", seized, defeated_fid);
        event_chronicle_add(chron, year, month, 1, cbuf);
    }
    return seized;
}

static void vm38cd_draw_officer_treasure_badge(const TreasureState *tr,
                                               const NpkFile *item_pack,
                                               int fid, int oid) {
    if (!tr) return;
    int cnt = treasure_faction_item_count(tr, fid);
    TreasureBonus tb = (oid >= 0) ? treasure_officer_bonus(tr, oid) : (TreasureBonus){0, 0, 0, 0};
    int show_item = -1;
    for (int i = 0; i < TREASURE_COUNT; i++) {
        if (oid >= 0 && tr->owner_officer[i] == oid) { show_item = i; break; }
    }
    if (show_item < 0) {
        for (int i = 0; i < TREASURE_COUNT; i++) {
            if (tr->owner_faction[i] == fid) { show_item = i; break; }
        }
    }
    hal_video_fill_rect(26, 240, 588, 22, 1u);
    int tx = 26;
    if (show_item >= 0 && item_pack && item_pack->data) {
        ImageDecoded ic;
        memset(&ic, 0, sizeof(ic));
        if (npk_decode(item_pack, show_item, &ic) && ic.pixels && ic.width > 0 && ic.height > 0) {
            for (int dy = 0; dy < 18; dy++) {
                int sy = (dy * ic.height) / 18;
                for (int dx = 0; dx < 18; dx++) {
                    int sx = (dx * ic.width) / 18;
                    hal_video_draw_pixel(28 + dx, 242 + dy, ic.pixels[sy * ic.width + sx]);
                }
            }
            hal_video_draw_rect(27, 241, 20, 20, 6u);
            tx = 52;
            free_decoded_image(&ic);
        }
    }
    char buf[72];
    snprintf(buf, sizeof(buf), "HEIRLOOMS:%d  BONUS:+L%d/+W%d/+I%d/+P%d",
             cnt, tb.lead, tb.war, tb.intel, tb.politics);
    hal_video_draw_string_8x16(tx, 244, buf, 6u);
}

static Vm38cdStatus vm38cd_exec_officer_treasure(Vm38cd *vm, Scenario *sc,
                                                 TreasureState *tr,
                                                 int cid, int oid,
                                                 CampaignChronicle *chron,
                                                 int year, int month,
                                                 uint32_t *out_steps,
                                                 int *out_item_id,
                                                 char *out_log, size_t log_sz) {
    if (out_item_id) *out_item_id = -1;
    if (!vm || !sc || !tr || oid < 0 || oid >= sc->num_officers || cid < 0 || cid >= sc->num_castles) {
        return VM38CD_ERR_UNHANDLED_OP;
    }
    int fid = sc->officers[oid].faction_id;
    if (fid < 0 || fid >= MAX_FACTIONS) fid = sc->castles[cid].faction_id;

    int pick = -1;
    for (int i = 0; i < TREASURE_COUNT; i++) {
        if (tr->owner_faction[i] == fid && tr->owner_officer[i] < 0) {
            pick = i;
            break;
        }
    }
    if (pick < 0) {
        for (int i = 0; i < TREASURE_COUNT; i++) {
            if (tr->owner_faction[i] == fid && tr->owner_officer[i] != oid) {
                pick = i;
                break;
            }
        }
    }
    if (pick < 0 || !treasure_grant(tr, sc, pick, oid)) {
        if (out_log && log_sz > 0) {
            snprintf(out_log, log_sz, "TREASURE #%03d: no ungranted heirloom in F#%02d vault", oid, fid);
        }
        return VM38CD_OK;
    }

    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = false;
    vm->enable_ret_quote    = false;

    uint32_t prev = vm->steps;
    uint32_t ret = 0u;
    uint16_t a_eval[2] = { (uint16_t)oid, 254u };
    Vm38cdStatus st1 = vm38cd_call(vm, 0x34DFEu, a_eval, 2, &ret);
    uint16_t a_waka[1] = { (uint16_t)oid };
    Vm38cdStatus st2 = vm38cd_call(vm, 0x35230u, a_waka, 1, &ret);
    Vm38cdStatus st = (st1 == VM38CD_OK && st2 == VM38CD_OK) ? VM38CD_OK : (st1 != VM38CD_OK ? st1 : st2);

    uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
    uint8_t loy = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u));
    uint8_t nloy = (loy <= 85u) ? (uint8_t)(loy + 15u) : 100u;
    vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u), nloy);
    vm38cd_sync_scenario_from_ram(vm, sc);

    TreasureBonus tb = treasure_bonus(pick);
    if (sc->officers[oid].lead + tb.lead <= 100) sc->officers[oid].lead += tb.lead; else sc->officers[oid].lead = 100;
    if (sc->officers[oid].war + tb.war <= 100) sc->officers[oid].war += tb.war; else sc->officers[oid].war = 100;
    if (sc->officers[oid].intel + tb.intel <= 100) sc->officers[oid].intel += tb.intel; else sc->officers[oid].intel = 100;
    if (sc->officers[oid].politics + tb.politics <= 100) sc->officers[oid].politics += tb.politics; else sc->officers[oid].politics = 100;

    if (st == VM38CD_OK) {
        uint16_t lord = (sc->castles[cid].lord_officer_id >= 0) ? (uint16_t)sc->castles[cid].lord_officer_id : (uint16_t)oid;
        vm38cd_hal_set_msg_context(vm, (uint16_t)cid, (uint16_t)oid, lord,
                                   (uint32_t)nloy, (uint32_t)treasure_price(pick), NULL, NULL);
        vm->enable_switch_w  = true;
        vm->enable_ret_quote = true;
        uint16_t ma[1] = { 0u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    }

    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;

    if (out_steps) *out_steps = vm->steps - prev;
    if (out_item_id) *out_item_id = pick;
    if (chron) {
        char cbuf[64];
        snprintf(cbuf, sizeof(cbuf), "Granted heirloom #%d to officer #%03d", pick, oid);
        event_chronicle_add(chron, year, month, 2, cbuf);
    }
    if (out_log && log_sz > 0) {
        snprintf(out_log, log_sz, "HEIRLOOM #%d -> OFF#%03d: LOY %u->%u (+L%d/+W%d/+I%d/+P%d)",
                 pick, oid, (unsigned)loy, (unsigned)nloy, tb.lead, tb.war, tb.intel, tb.politics);
    }
    return st;
}

static bool vm38cd_quicksave(const Vm38cd *vm, Scenario *sc, const Vm38cdCampaign *camp,
                             const char *path, uint32_t *out_hash, size_t *out_bytes) {
    if (!vm || !sc || !camp || !path) return false;
    vm38cd_sync_scenario_from_ram(vm, sc);
    sc->year  = (int)camp->year;
    sc->month = (int)camp->month;
    TurnState ts;
    turn_init(&ts, sc, 0);
    ts.year  = sc->year;
    ts.month = sc->month;
    if (!save_game(path, sc, &ts)) return false;
    if (out_hash)  *out_hash  = save_state_hash(sc, &ts);
    if (out_bytes) *out_bytes = save_snapshot_size();
    return true;
}

static bool vm38cd_quickload(Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp,
                             const char *path, uint32_t *out_hash) {
    if (!vm || !sc || !camp || !path) return false;
    TurnState ts;
    turn_init(&ts, sc, 0);
    if (!load_game(path, sc, &ts)) return false;
    vm38cd_map_scenario(vm, sc);
    vm38cd_wr16(vm, vm->ds, 0x396Au, (uint16_t)sc->year);
    vm38cd_wr16(vm, vm->ds, 0x3968u, (uint16_t)sc->month);
    camp->year  = (uint16_t)sc->year;
    camp->month = (uint16_t)sc->month;
    uint32_t tot_trp = 0u;
    bool fac_seen[MAX_FACTIONS] = {false};
    uint16_t clans = 0u;
    for (int ci = 0; ci < sc->num_castles; ci++) {
        tot_trp += (uint32_t)(sc->castles[ci].troops > 0 ? sc->castles[ci].troops : 0);
        int fid = sc->castles[ci].faction_id;
        if (fid >= 0 && fid < MAX_FACTIONS && !fac_seen[fid]) { fac_seen[fid] = true; clans++; }
    }
    camp->active_clans = clans;
    camp->total_troops = tot_trp;
    if (out_hash) *out_hash = save_state_hash(sc, &ts);
    return true;
}


#define VM38CD_USER_SAVEDATA_PATH "saves/Savedata.gp"

static const char *vm38cd_active_savedata_path(void) {
    FILE *fp = fopen(VM38CD_USER_SAVEDATA_PATH, "rb");
    if (fp) {
        fclose(fp);
        return VM38CD_USER_SAVEDATA_PATH;
    }
    return "games/yphz/Savedata.gp";
}

static bool vm38cd_ensure_user_savedata(const char *dst_path) {
    if (!dst_path || !dst_path[0]) return false;
    FILE *chk = fopen(dst_path, "rb");
    if (chk) {
        fclose(chk);
        return true;
    }
    if (strncmp(dst_path, "saves/", 6) == 0) {
        (void)mkdir("saves", 0755);
    }
    FILE *src = fopen("games/yphz/Savedata.gp", "rb");
    if (!src) return false;
    FILE *dst = fopen(dst_path, "wb");
    if (!dst) {
        fclose(src);
        return false;
    }
    uint8_t buf[8192];
    size_t n;
    bool ok = true;
    while ((n = fread(buf, 1, sizeof(buf), src)) > 0) {
        if (fwrite(buf, 1, n, dst) != n) { ok = false; break; }
    }
    fclose(src);
    fclose(dst);
    return ok;
}

static int vm38cd_scan_savedata_slots_at(const char *path, DosSaveInfo out_slots[DOS_SLOT_COUNT]) {
    if (!path) path = "games/yphz/Savedata.gp";
    int used_cnt = 0;
    for (int i = 0; i < DOS_SLOT_COUNT; i++) {
        memset(&out_slots[i], 0, sizeof(out_slots[i]));
        out_slots[i].slot = i;
        out_slots[i].player_faction = -1;
        if (dos_save_read_info(path, i, "games/yphz/Sndata.gp", &out_slots[i]) &&
            out_slots[i].used) {
            used_cnt++;
        }
    }
    return used_cnt;
}

static int vm38cd_scan_savedata_slots(DosSaveInfo out_slots[DOS_SLOT_COUNT]) {
    return vm38cd_scan_savedata_slots_at("games/yphz/Savedata.gp", out_slots);
}

static bool vm38cd_probe_cfile_switch_savedata(Vm38cd *vm, int slot,
                                               uint8_t out_hdr[18],
                                               uint32_t *out_steps,
                                               uint32_t *out_switches) {
    if (!vm || slot < 0 || slot >= DOS_SLOT_COUNT) return false;
    const char *fname = "C:SAVEDATA.GP";
    const uint16_t fname_off = 0x9200u;
    const uint16_t cfile_off = 0x9240u;
    const uint16_t hdr_off   = 0x9260u;
    for (size_t i = 0; i <= strlen(fname); i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(fname_off + i), (uint8_t)fname[i]);
    }
    for (uint16_t i = 0; i < 16u; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(cfile_off + i), 0u);
    }

    bool prev_sw = vm->enable_switch_w;
    uint32_t prev_steps = vm->steps;
    uint32_t prev_sw_cnt = vm->switch_dispatches;
    vm->enable_switch_w = true;

    /* Run live Main.exe P-Code 544F:082C (CFile::Open) through real 0xDE SWITCH_W -> 1055:094A dos_open */
    uint16_t open_args[3] = { cfile_off, 0x0100u, fname_off };
    uint32_t open_ret = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x54D1Cu, open_args, 3, &open_ret);
    vm->enable_switch_w = prev_sw;

    uint16_t dos_h = vm38cd_rd16(vm, vm->ds, (uint16_t)(cfile_off + 4u));
    uint32_t slot_pos = (uint32_t)slot * (uint32_t)DOS_SLOT_SIZE;
    /* Read 18-byte slot header via live 544F:091C cfile_read_at */
    uint16_t rd_args[6] = {
        cfile_off,
        18u,
        hdr_off,
        vm->ds,
        (uint16_t)((slot_pos >> 16) & 0xFFFFu),
        (uint16_t)(slot_pos & 0xFFFFu)
    };
    uint32_t rd_ret = 0u;
    vm38cd_call_native(vm, 0x544Fu, 0x091Cu, rd_args, 6, &rd_ret);
    if (out_hdr) {
        for (int i = 0; i < 18; i++) {
            out_hdr[i] = vm38cd_rd8(vm, vm->ds, (uint16_t)(hdr_off + (uint16_t)i));
        }
    }
    if (dos_h != 0u && dos_h != 0xFFFFu) {
        uint16_t cl_args[1] = { dos_h };
        uint32_t cl_ret = 0u;
        vm38cd_call_native(vm, 0x1055u, 0x095Eu, cl_args, 1, &cl_ret);
    }

    if (out_steps)    *out_steps    = vm->steps - prev_steps;
    if (out_switches) *out_switches = vm->switch_dispatches - prev_sw_cnt;
    return (st == VM38CD_OK && (open_ret & 0xFFFFu) == 1u && rd_ret == 18u);
}

static bool vm38cd_load_dos_savedata_slot_at(const char *save_path,
                                             Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp,
                                             int slot, DosSaveInfo *out_info,
                                             uint32_t *out_steps, uint32_t *out_switches) {
    if (!save_path) save_path = "games/yphz/Savedata.gp";
    if (!vm || !sc || !camp || slot < 0 || slot >= DOS_SLOT_COUNT) return false;
    char prev_upath[128];
    memcpy(prev_upath, vm->user_savedata_path, sizeof(prev_upath));
    snprintf(vm->user_savedata_path, sizeof(vm->user_savedata_path), "%s", save_path);
    uint8_t hdr[18];
    bool probed = vm38cd_probe_cfile_switch_savedata(vm, slot, hdr, out_steps, out_switches);
    memcpy(vm->user_savedata_path, prev_upath, sizeof(vm->user_savedata_path));
    if (!probed) {
        return false;
    }
    DosSaveInfo info;
    memset(&info, 0, sizeof(info));
    if (!dos_save_read_info(save_path, slot, "games/yphz/Sndata.gp", &info) || !info.used) {
        return false;
    }
    int sc_idx = (info.scenario_idx >= 0 && info.scenario_idx < MAX_SCENARIOS) ? info.scenario_idx : 0;
    if (!scenario_load("games/yphz/Sndata.gp", sc_idx, sc)) return false;
    if (!vm38cd_map_sndata_file(vm, "games/yphz/Sndata.gp", sc_idx)) return false;
    if (!dos_save_apply(save_path, slot, sc, &info)) return false;
    vm38cd_map_scenario(vm, sc);
    vm38cd_wr16(vm, vm->ds, 0x396Au, (uint16_t)sc->year);
    vm38cd_wr16(vm, vm->ds, 0x3968u, (uint16_t)sc->month);
    vm38cd_wr16(vm, vm->ds, 0x1A28u, (uint16_t)sc->year);
    vm38cd_wr16(vm, vm->ds, 0x1A2Au, (uint16_t)sc->month);
    camp->year  = (uint16_t)sc->year;
    camp->month = (uint16_t)sc->month;
    uint32_t tot_trp = 0u;
    bool fac_seen[MAX_FACTIONS] = {false};
    uint16_t clans = 0u;
    for (int ci = 0; ci < sc->num_castles; ci++) {
        tot_trp += (uint32_t)(sc->castles[ci].troops > 0 ? sc->castles[ci].troops : 0);
        int fid = sc->castles[ci].faction_id;
        if (fid >= 0 && fid < MAX_FACTIONS && !fac_seen[fid]) { fac_seen[fid] = true; clans++; }
    }
    camp->active_clans = clans;
    camp->total_troops = tot_trp;
    if (out_info) *out_info = info;
    return true;
}

static bool vm38cd_load_dos_savedata_slot(Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp,
                                          int slot, DosSaveInfo *out_info,
                                          uint32_t *out_steps, uint32_t *out_switches) {
    return vm38cd_load_dos_savedata_slot_at("games/yphz/Savedata.gp", vm, sc, camp,
                                            slot, out_info, out_steps, out_switches);
}

static bool vm38cd_save_dos_savedata_slot(Vm38cd *vm, const Scenario *sc, const Vm38cdCampaign *camp,
                                          int player_fid, int slot, const char *dst_path,
                                          uint32_t *out_steps) {
    if (!vm || !sc || !camp || !dst_path || slot < 0 || slot >= DOS_SLOT_COUNT) return false;
    /* Never overwrite original PC-98 assets under games/yphz/ */
    if (strncmp(dst_path, "games/yphz/", 11) == 0) return false;
    if (!vm38cd_ensure_user_savedata(dst_path)) return false;

    /* Run live Main.exe 18A6:59FC (m2_save_complete_msg) P-Code save confirmation */
    bool prev_sw = vm->enable_switch_w;
    vm->enable_switch_w = false;
    uint32_t prev_steps = vm->steps;
    uint32_t rv = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x1E45Cu, NULL, 0, &rv);
    vm->enable_switch_w = prev_sw;
    if (out_steps) *out_steps = vm->steps - prev_steps;

    TurnState ts;
    memset(&ts, 0, sizeof(ts));
    ts.year = (int)camp->year;
    ts.month = (int)camp->month;
    ts.player_faction = (player_fid >= 0 && player_fid < MAX_FACTIONS) ? player_fid : 0;
    bool exp_ok = dos_save_export(dst_path, slot, "games/yphz/Sndata.gp", sc, &ts);
    return (st == VM38CD_OK && exp_ok && vm->unhandled_count == 0);
}

static void vm38cd_draw_title_modal(int title_sel, int cur_sc_idx, int used_slots, uint32_t sw_hits) {
    const int mx = 96, my = 52, mw = 448, mh = 198;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    vm38cd_draw_ui_text(mx + 22, my + 12, "源平合戦 38CD 標題", "源平合戦 38CD 主選単", 6u);
    char sub[64];
    snprintf(sub, sizeof(sub), "Main.exe 18A6:*  0xDE SW=%u  SAVEDATA=%d/10 [%s]",
             (unsigned)sw_hits, used_slots, encoding_is_zh() ? "ZH" : "JA");
    hal_video_draw_string_8x16(mx + 14, my + 32, sub, 3u);
    hal_video_draw_rect(mx + 12, my + 52, mw - 24, 1, 7u);

    char item0_ja[96], item0_zh[96], item1_ja[96], item1_zh[96];
    snprintf(item0_ja, sizeof(item0_ja), "1. 新規開始 <%s>", vm38cd_scenario_kanji(cur_sc_idx));
    snprintf(item0_zh, sizeof(item0_zh), "1. 新開劇本 <%s>", vm38cd_scenario_kanji(cur_sc_idx));
    snprintf(item1_ja, sizeof(item1_ja), "2. 読込/保存 C:SAVEDATA.GP (%d/10)", used_slots);
    snprintf(item1_zh, sizeof(item1_zh), "2. 存読 C:SAVEDATA.GP (%d/10)", used_slots);
    const char *items_ja[4] = { item0_ja, item1_ja, "3. 戦略地図へ戻る", "4. 終了" };
    const char *items_zh[4] = { item0_zh, item1_zh, "3. 継続戦略地図", "4. 退出遊戲" };
    for (int i = 0; i < 4; i++) {
        int ry = my + 64 + i * 26;
        if (i == title_sel) {
            hal_video_fill_rect(mx + 14, ry - 2, mw - 28, 22, 3u);
        }
        vm38cd_draw_ui_text(mx + 22, ry, items_ja[i], items_zh[i], (i == title_sel) ? 0u : 7u);
    }
    hal_video_draw_string_8x16(mx + 14, my + 174, "CLK/1-4:Select  L/R:Scenario  F11:JA/ZH  ESC:Map", 5u);
}

static void vm38cd_draw_savedata_modal(const DosSaveInfo slots[DOS_SLOT_COUNT], int slot_sel,
                                       const char *active_path) {
    const int mx = 56, my = 38, mw = 528, mh = 228;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 3u);

    bool is_user = (active_path && strncmp(active_path, "saves/", 6) == 0);
    char title[80];
    snprintf(title, sizeof(title), "C:SAVEDATA.GP 存読一覧 [%s]",
             is_user ? "saves/ RW" : "games/yphz RO");
    vm38cd_draw_ui_text(mx + 14, my + 8, title, title, 6u);
    hal_video_fill_rect(mx + 10, my + 28, mw - 20, 174, 0u);
    hal_video_draw_rect(mx + 10, my + 28, mw - 20, 174, 7u);

    for (int i = 0; i < DOS_SLOT_COUNT; i++) {
        int ry = my + 32 + i * 17;
        if (i == slot_sel) {
            hal_video_fill_rect(mx + 13, ry - 1, mw - 26, 16, slots[i].used ? 3u : 2u);
        }
        char row[80];
        if (slots[i].used) {
            int pf = (slots[i].player_faction >= 0) ? slots[i].player_faction : 0;
            snprintf(row, sizeof(row), "S%02d %4d年%02d月 S%d %-8s 棟梁#%03d",
                     i + 1, slots[i].year, slots[i].month,
                     slots[i].scenario_idx + 1, vm38cd_faction_kanji(pf),
                     (slots[i].leader_officer >= 0) ? slots[i].leader_officer : 0);
        } else {
            snprintf(row, sizeof(row), "S%02d --- 空欄 (S保存可) ---", i + 1);
        }
        uint8_t col = (i == slot_sel) ? (slots[i].used ? 0u : 7u) : (slots[i].used ? 6u : 4u);
        vm38cd_draw_ui_text(mx + 18, ry, row, row, col);
    }
    /* Clickable LOAD and SAVE action buttons in footer */
    hal_video_fill_rect(mx + 12, my + 204, 210, 19, 3u);
    hal_video_draw_rect(mx + 12, my + 204, 210, 19, 7u);
    vm38cd_draw_ui_text(mx + 20, my + 206, "[ENT] 読込", "[ENT] 読込", 0u);

    hal_video_fill_rect(mx + 234, my + 204, 282, 19, 6u);
    hal_video_draw_rect(mx + 234, my + 204, 282, 19, 7u);
    vm38cd_draw_ui_text(mx + 242, my + 206, "[S] 保存->saves/", "[S] 保存->saves/", 0u);
}

typedef struct {
    int      fid;
    int      castles;
    uint32_t troops;
    int      home_castle;
    int      leader_oid;
} Vm38cdFactionRow;

static const char *vm38cd_faction_ascii(int fid) {
    static const char *names[15] = {
        "Kamakura Genji",
        "Taira (Heishi)",
        "Kiso Genji",
        "Oshu Fujiwara",
        "Kai Genji",
        "Hitachi Genji",
        "Omi Genji",
        "Mino Genji",
        "Settsu Genji",
        "Shingu Genji",
        "Echigo Jo",
        "Kumano Betto",
        "Iyo Kono",
        "Kofukuji Monks",
        "Mt. Hiei Monks"
    };
    if (fid >= 0 && fid < 15) return names[fid];
    return "Independent";
}

static int vm38cd_collect_factions(const Scenario *sc, Vm38cdFactionRow out[MAX_FACTIONS]) {
    if (!sc || !out) return 0;
    int count = 0;
    for (int fid = 0; fid < MAX_FACTIONS; fid++) {
        int ccnt = 0;
        uint32_t trp = 0u;
        int best_c = -1;
        int best_t = -1;
        for (int ci = 0; ci < sc->num_castles; ci++) {
            if (sc->castles[ci].faction_id != fid) continue;
            ccnt++;
            int ct = sc->castles[ci].troops > 0 ? sc->castles[ci].troops : 0;
            trp += (uint32_t)ct;
            if (ct > best_t) {
                best_t = ct;
                best_c = ci;
            }
        }
        if (ccnt > 0) {
            out[count].fid = fid;
            out[count].castles = ccnt;
            out[count].troops = trp;
            out[count].home_castle = best_c;
            out[count].leader_oid = (best_c >= 0) ? sc->castles[best_c].lord_officer_id : -1;
            count++;
        }
    }
    return count;
}

static bool vm38cd_set_player_faction(Vm38cd *vm, const Scenario *sc, int player_fid, int *out_home_castle) {
    if (!vm || !sc || player_fid < 0 || player_fid >= MAX_FACTIONS) return false;
    /* Update Main.exe Clan[16] control flag at 0x5C5E:0000 (+0x02: 0=Player, 1=AI) */
    for (int cid = 0; cid < VM38CD_MAX_CLANS; cid++) {
        uint16_t off = (uint16_t)((uint32_t)cid * VM38CD_CLAN_STRIDE);
        vm38cd_wr16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u), (cid == player_fid) ? 0u : 1u);
        uint8_t f12 = vm38cd_rd8(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x12u));
        vm38cd_wr8(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x12u),
                   (cid == player_fid) ? (uint8_t)(f12 | 1u) : (uint8_t)(f12 & ~1u));
    }
    int best_c = -1;
    int best_t = -1;
    for (int ci = 0; ci < sc->num_castles; ci++) {
        if (sc->castles[ci].faction_id != player_fid) continue;
        int ct = sc->castles[ci].troops > 0 ? sc->castles[ci].troops : 0;
        if (ct > best_t) {
            best_t = ct;
            best_c = ci;
        }
    }
    if (out_home_castle) *out_home_castle = (best_c >= 0) ? best_c : 0;
    return (best_c >= 0);
}

static bool vm38cd_run_newgame_pcode_flow(Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp,
                                          int sc_idx, int player_fid,
                                          int *out_home_castle, uint32_t *out_steps, int *out_ok_calls) {
    if (!vm || !sc || !camp || sc_idx < 0 || sc_idx >= MAX_SCENARIOS) return false;
    if (!vm38cd_switch_scenario(vm, sc, camp, sc_idx)) return false;

    /* Run authentic 4-stage Main.exe 18A6:* New Game & Leader/User Assignment P-Code pipeline */
    bool prev_sw = vm->enable_switch_w;
    vm->enable_switch_w = false;
    uint32_t prev_steps = vm->steps;
    int ok_calls = 0;
    uint32_t rv = 0u;
    uint16_t a_sc[1] = { (uint16_t)sc_idx };

    if (vm38cd_call(vm, 0x1E070u, NULL, 0, &rv) == VM38CD_OK) ok_calls++; /* m5_game_start_menu */
    if (vm38cd_call(vm, 0x1DE04u, a_sc, 1, &rv) == VM38CD_OK) ok_calls++; /* m4_sndata_load_init */
    if (vm38cd_call(vm, 0x1DB2Eu, a_sc, 1, &rv) == VM38CD_OK) ok_calls++; /* m2_leader_select_ui */
    if (vm38cd_call(vm, 0x1EC8Cu, NULL, 0, &rv) == VM38CD_OK) ok_calls++; /* m2_user_assign_menu */

    vm->enable_switch_w = prev_sw;
    if (out_steps)    *out_steps    = vm->steps - prev_steps;
    if (out_ok_calls) *out_ok_calls = ok_calls;

    /* Re-map clean scenario RAM after probe calls and bind selected player clan in 0x5C5E:0000 */
    if (!vm38cd_switch_scenario(vm, sc, camp, sc_idx)) return false;
    bool has_home = vm38cd_set_player_faction(vm, sc, player_fid, out_home_castle);
    return (ok_calls == 4 && has_home && vm->unhandled_count == 0);
}

static bool vm38cd_step_month_with_ai(Vm38cd *vm, Scenario *sc, Vm38cdCampaign *camp,
                                      int player_fid, int *out_ai_clans,
                                      int *out_ai_actions, AiReport *out_report,
                                      uint32_t *out_steps) {
    if (!vm || !sc || !camp) return false;
    vm38cd_set_player_faction(vm, sc, player_fid, NULL);
    bool prev_sw = vm->enable_switch_w;
    vm->enable_switch_w = false;
    uint32_t prev_steps = vm->steps;
    int ai_clans = 0, ai_acts = 0;

    /* 1. Run live Main.exe P-Code 0x160F8 (m0_army_turn_dispatch) for every active AI clan (43B3:18BA == 1) */
    for (int fid = 0; fid < MAX_FACTIONS; fid++) {
        int ccnt = 0;
        for (int ci = 0; ci < sc->num_castles; ci++) {
            if (sc->castles[ci].faction_id == fid) ccnt++;
        }
        if (ccnt == 0) continue;
        uint16_t a_fid[1] = { (uint16_t)fid };
        uint32_t is_ai = 0u;
        vm38cd_call_native(vm, 0x43B3u, 0x18BAu, a_fid, 1, &is_ai);
        if (is_ai == 0u) continue; /* Human-controlled player clan: skip AI auto-turn */
        ai_clans++;
        uint32_t rv = 0u;
        if (vm38cd_call(vm, 0x160F8u, a_fid, 1, &rv) == VM38CD_OK) {
            ai_acts++;
        }
    }
    vm->enable_switch_w = prev_sw;

    /* 2. Run authentic Main.exe strategic AI pipeline (0x226E0 -> 0x22F60 -> 0x2303C/0x22D82) for non-player clans */
    TurnState ts;
    turn_init(&ts, sc, (player_fid >= 0 && player_fid < MAX_FACTIONS) ? player_fid : 0);
    ts.year  = (int)camp->year;
    ts.month = (int)camp->month;
    AiReport rep;
    memset(&rep, 0, sizeof(rep));
    ai_run_turn_original(&ts, sc, &rep);

    /* 3. Sync AI domestic builds, reinforcements & castle captures back into Vm38cd RAM before monthly 30-phase step */
    vm38cd_map_scenario(vm, sc);
    bool ok_m = vm38cd_campaign_step_month(camp);
    vm38cd_set_player_faction(vm, sc, player_fid, NULL);

    if (out_ai_clans)   *out_ai_clans   = ai_clans;
    if (out_ai_actions) *out_ai_actions = ai_acts;
    if (out_report)     *out_report     = rep;
    if (out_steps)      *out_steps      = vm->steps - prev_steps;
    return (ok_m && vm->unhandled_count == 0);
}

static void vm38cd_draw_faction_modal(int sc_idx, const Vm38cdFactionRow *rows, int nrows,
                                      int fac_sel, int fac_scroll, uint32_t ng_steps) {
    const int mx = 48, my = 32, mw = 544, mh = 236;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    char hdr_ja[96], hdr_zh[96];
    snprintf(hdr_ja, sizeof(hdr_ja), "18A6:* 棟梁選択 <%s> (L/R)", vm38cd_scenario_kanji(sc_idx));
    snprintf(hdr_zh, sizeof(hdr_zh), "18A6:* 勢力選択 <%s> (L/R)", vm38cd_scenario_kanji(sc_idx));
    vm38cd_draw_ui_text(mx + 14, my + 8, hdr_ja, hdr_zh, 6u);

    char sub[80];
    snprintf(sub, sizeof(sub), "18A6:1E070/1DE04/1DB2E/1EC8C (%d Clans, %u st)",
             nrows, (unsigned)ng_steps);
    hal_video_draw_string_8x16(mx + 14, my + 26, sub, 3u);

    hal_video_fill_rect(mx + 10, my + 44, mw - 20, 166, 0u);
    hal_video_draw_rect(mx + 10, my + 44, mw - 20, 166, 7u);

    const int vis = 10;
    for (int i = 0; i < vis; i++) {
        int idx = fac_scroll + i;
        if (idx >= nrows) break;
        int ry = my + 48 + i * 16;
        if (idx == fac_sel) {
            hal_video_fill_rect(mx + 13, ry - 1, mw - 26, 15, 3u);
        }
        char line[96];
        snprintf(line, sizeof(line), "F#%02d %-8s 城:%2d 兵:%6u 本城:C#%02d 棟梁:#%03d",
                 rows[idx].fid, vm38cd_faction_kanji(rows[idx].fid),
                 rows[idx].castles, (unsigned)rows[idx].troops,
                 rows[idx].home_castle,
                 (rows[idx].leader_oid >= 0) ? rows[idx].leader_oid : 0);
        vm38cd_draw_ui_text(mx + 18, ry, line, line, (idx == fac_sel) ? 0u : 7u);
    }
    hal_video_draw_string_8x16(mx + 14, my + 214, "CLK/ENTER:Start  UP/DN:Clan  L/R:Scenario  ESC:Title", 5u);
}

static bool vm38cd_trigger_historical_event(Vm38cd *vm, Scenario *sc, int player_fid,
                                            int evt_idx, int *prestige_io,
                                            EventEffectResult *out_eff, uint32_t *out_steps) {
    static const uint32_t evt_pcode[9] = {
        0x1CED8u, 0x1D04Cu, 0x1D150u, 0x1D366u, 0x1D4EEu,
        0x1D58Cu, 0x1D61Cu, 0x1D752u, 0x1D832u
    };
    const HistoricalEvent *e = event_at(evt_idx);
    if (!vm || !sc || !e) return false;
    bool prev_sw = vm->enable_switch_w;
    vm->enable_switch_w = false;
    uint32_t prev_steps = vm->steps;
    uint32_t rv = 0u;
    Vm38cdStatus st = vm38cd_call(vm, evt_pcode[(unsigned)evt_idx % 9u], NULL, 0, &rv);
    vm->enable_switch_w = prev_sw;
    if (out_steps) *out_steps = vm->steps - prev_steps;

    EventEffectResult eff;
    memset(&eff, 0, sizeof(eff));
    event_apply_effect(evt_idx, sc, (player_fid >= 0 && player_fid < MAX_FACTIONS) ? player_fid : 0,
                       prestige_io, &eff);
    vm38cd_map_scenario(vm, sc);
    /* Decode authentic Message.gp Entry 4 historical event dialogue via 28FD:3CF2 -> 28FD:3C7C */
    {
        uint16_t cid = vm38cd_rd16(vm, vm->ds, 0x91AEu);
        if (cid >= (uint16_t)sc->num_castles) cid = 0u;
        uint16_t oid = (sc->castles[cid].lord_officer_id >= 0) ? (uint16_t)sc->castles[cid].lord_officer_id : 0u;
        vm38cd_hal_set_msg_context(vm, cid, oid, 1u,
                                   (uint32_t)(eff.d_gold > 0 ? eff.d_gold : 100),
                                   (uint32_t)(eff.d_prestige > 0 ? eff.d_prestige : 10),
                                   NULL, NULL);
        bool p_yield = vm->yield_on_event_poll;
        bool p_sw    = vm->enable_switch_w;
        bool p_rq    = vm->enable_ret_quote;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w     = true;
        vm->enable_ret_quote    = true;
        uint16_t ma[1] = { (uint16_t)(4000u + (unsigned)(evt_idx % 9) * 5u) };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
        vm->yield_on_event_poll = p_yield;
        vm->enable_switch_w     = p_sw;
        vm->enable_ret_quote    = p_rq;
    }
    if (out_eff) *out_eff = eff;
    return (st == VM38CD_OK && vm->unhandled_count == 0);
}

static void vm38cd_draw_event_modal(const Vm38cd *vm, int evt_idx, const ImageDecoded *cg,
                                    const EventEffectResult *eff, uint32_t evt_steps) {
    const HistoricalEvent *e = event_at(evt_idx);
    const int mx = 48, my = 28, mw = 544, mh = 244;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    char hdr[96];
    snprintf(hdr, sizeof(hdr), "歴史事件 %d/%d (%d年%02d月) Mainevt.gp #%d",
             evt_idx + 1, event_count(), e ? e->year : 1180, e ? e->month : 9, e ? e->block : 0);
    vm38cd_draw_ui_text(mx + 14, my + 8, hdr, hdr, 6u);

    char name_line[96];
    snprintf(name_line, sizeof(name_line), "%s  [18A6:* P-Code %u st]",
             (e && e->name_ascii) ? e->name_ascii : "EVENT", (unsigned)evt_steps);
    hal_video_draw_string_8x16(mx + 14, my + 26, name_line, 3u);

    /* Centered Mainevt.gp PC-98 CG frame */
    hal_video_fill_rect(mx + 16, my + 46, 176, 140, 0u);
    hal_video_draw_rect(mx + 16, my + 46, 176, 140, 6u);
    if (cg && cg->pixels && cg->width > 0 && cg->height > 0) {
        int dw = cg->width > 168 ? 168 : cg->width;
        int dh = cg->height > 132 ? 132 : cg->height;
        int dx = mx + 16 + (176 - dw) / 2;
        int dy = my + 46 + (140 - dh) / 2;
        hal_video_blit_indexed(dx, dy, dw, dh, cg->pixels, cg->width);
    }

    /* Right-side narration & gameplay effect summary */
    hal_video_fill_rect(mx + 204, my + 46, 326, 140, 0u);
    hal_video_draw_rect(mx + 204, my + 46, 326, 140, 7u);
    if (e && e->name_sjis) {
        hal_video_draw_text_sjis(mx + 214, my + 56, e->name_sjis, 6u);
    }
    char cg_info[64], eff1[64], eff2[64];
    snprintf(cg_info, sizeof(cg_info), "CG: Mainevt.gp blk#%d (%dx%d)",
             e ? e->block : 0, cg ? cg->width : 0, cg ? cg->height : 0);
    snprintf(eff1, sizeof(eff1), "金:%+d 士気:%+d 威信:%+d",
             eff ? eff->d_gold : 0, eff ? eff->d_morale : 0, eff ? eff->d_prestige : 0);
    snprintf(eff2, sizeof(eff2), "影響城数: %d", eff ? eff->affected_castles : 0);
    hal_video_draw_string_8x16(mx + 214, my + 84, cg_info, 7u);
    vm38cd_draw_ui_text(mx + 214, my + 112, eff1, eff1, 3u);
    vm38cd_draw_ui_text(mx + 214, my + 136, eff2, eff2, 5u);

    /* Bottom narration strip: authentic Message.gp Entry 4 dialogue decoded via 28FD:3CF2 */
    hal_video_fill_rect(mx + 16, my + 190, mw - 32, 24, 0u);
    hal_video_draw_rect(mx + 16, my + 190, mw - 32, 24, 3u);
    if (vm && vm->msg_last_text[0] != '\0') {
        vm38cd_draw_ui_text(mx + 22, my + 194, vm->msg_last_text, vm->msg_last_text, 7u);
    }

    hal_video_draw_string_8x16(mx + 14, my + 220, "L/R:Browse Events  ENTER:Trigger P-Code  ESC/H:Close", 5u);
}

static bool vm38cd_exec_court_diplomacy(Vm38cd *vm, Scenario *sc, int player_fid, int cid,
                                        int target_fid, int action_idx,
                                        int *prestige_io, int *rank_io,
                                        uint8_t diplo_rel[MAX_FACTIONS],
                                        uint32_t *out_steps, char *out_log, size_t log_sz) {
    if (!vm || !sc || !prestige_io || !rank_io || !diplo_rel) return false;
    if (cid < 0 || cid >= sc->num_castles) cid = 0;
    if (target_fid < 0 || target_fid >= MAX_FACTIONS) target_fid = (player_fid == 0) ? 1 : 0;

    int lord = sc->castles[cid].lord_officer_id;
    int pol = (lord >= 0 && lord < sc->num_officers) ? sc->officers[lord].politics : 75;
    int chm = (lord >= 0 && lord < sc->num_officers) ? sc->officers[lord].charm : 75;

    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = false;
    vm->enable_ret_quote    = false;
    uint32_t prev_steps = vm->steps;
    uint32_t rv = 0u;
    Vm38cdStatus st = VM38CD_OK;
    int cost = 0;

    if (action_idx == 0) {
        /* 1. Imperial Court Tribute (0x21E34 strat_imperial_court) */
        cost = 200;
        st = vm38cd_call(vm, 0x21E34u, NULL, 0, &rv);
        if (sc->castles[cid].gold >= cost) sc->castles[cid].gold -= cost;
        int new_rank = *rank_io;
        *prestige_io = turn_court_eval(pol, cost, *prestige_io, &new_rank);
        if (new_rank > *rank_io) {
            uint16_t a_rk[2] = { (uint16_t)player_fid, (uint16_t)new_rank };
            vm38cd_call(vm, 0x2ADFEu, a_rk, 2, &rv); /* m11_court_rank_grant */
            *rank_io = new_rank;
        }
        if (out_log) {
            snprintf(out_log, log_sz, "COURT TRIBUTE (-%dG): PREST=%d RANK=%s (0x21E34)",
                     cost, *prestige_io, turn_court_rank_ascii(*rank_io));
        }
    } else if (action_idx == 1) {
        /* 2. Petition Imperial Court Rank Grant (28FD:* 0x2ADFE + 0x21E34) */
        cost = 300;
        int want_rank = (*rank_io + 1 < TURN_COURT_RANK_COUNT) ? (*rank_io + 1) : (TURN_COURT_RANK_COUNT - 1);
        uint16_t a_rk[2] = { (uint16_t)player_fid, (uint16_t)want_rank };
        st = vm38cd_call(vm, 0x2ADFEu, a_rk, 2, &rv);
        if (st == VM38CD_OK) st = vm38cd_call(vm, 0x21E34u, NULL, 0, &rv);
        if (sc->castles[cid].gold >= cost) sc->castles[cid].gold -= cost;
        int new_rank = *rank_io;
        *prestige_io = turn_court_eval(pol, cost, *prestige_io, &new_rank);
        if (new_rank < want_rank && *prestige_io >= 100) new_rank = want_rank;
        *rank_io = new_rank;
        if (out_log) {
            snprintf(out_log, log_sz, "IMPERIAL RANK GRANT (-%dG): %s PREST=%d (0x2ADFE)",
                     cost, turn_court_rank_ascii(*rank_io), *prestige_io);
        }
    } else if (action_idx == 2) {
        /* 3. Diplomatic Goodwill Gift (18A6:* 0x18CDC m2_clan_info_list) */
        cost = 150;
        uint16_t a_ci[3] = { 0x9000u, 0u, 0u };
        st = vm38cd_call(vm, 0x18CDCu, a_ci, 3, &rv);
        if (sc->castles[cid].gold >= cost) sc->castles[cid].gold -= cost;
        int old_rel = (int)diplo_rel[target_fid];
        int new_rel = turn_diplomacy_eval(pol, chm, cost, old_rel);
        diplo_rel[target_fid] = (uint8_t)new_rel;
        if (out_log) {
            snprintf(out_log, log_sz, "DIPLO GIFT -> F#%02d %s: REL %d->%d (0x18CDC)",
                     target_fid, vm38cd_faction_ascii(target_fid), old_rel, new_rel);
        }
    } else {
        /* 4. Formal Alliance Proposal (0x18CDC + 0x21E34) */
        cost = 250;
        uint16_t a_ci[3] = { 0x9000u, 0u, 0u };
        st = vm38cd_call(vm, 0x18CDCu, a_ci, 3, &rv);
        if (st == VM38CD_OK) st = vm38cd_call(vm, 0x21E34u, NULL, 0, &rv);
        if (sc->castles[cid].gold >= cost) sc->castles[cid].gold -= cost;
        int old_rel = (int)diplo_rel[target_fid];
        int new_rel = turn_diplomacy_eval(pol, chm, cost, old_rel);
        if (new_rel < 85 && old_rel >= 55) new_rel = 85;
        diplo_rel[target_fid] = (uint8_t)new_rel;
        if (out_log) {
            snprintf(out_log, log_sz, "ALLIANCE -> F#%02d %s: REL %d->%d [%s]",
                     target_fid, vm38cd_faction_ascii(target_fid), old_rel, new_rel,
                     (new_rel >= 80) ? "ALLIED" : "FRIENDLY");
        }
    }

    uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x2Cu), (uint16_t)sc->castles[cid].gold);
    if (st == VM38CD_OK) {
        uint16_t off1 = (lord >= 0) ? (uint16_t)lord : 0u;
        uint16_t off2 = 1u;
        for (int ci = 0; ci < sc->num_castles; ci++) {
            if (sc->castles[ci].faction_id == target_fid && sc->castles[ci].lord_officer_id >= 0) {
                off2 = (uint16_t)sc->castles[ci].lord_officer_id;
                break;
            }
        }
        uint32_t mval = (action_idx <= 1) ? (uint32_t)(*prestige_io) : (uint32_t)diplo_rel[target_fid];
        vm38cd_hal_set_msg_context(vm, (uint16_t)cid, off1, off2, mval, (uint32_t)cost, NULL, NULL);
        vm->enable_switch_w  = true;
        vm->enable_ret_quote = true;
        uint16_t ma[1] = { 0u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    }
    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;
    if (out_steps) *out_steps = vm->steps - prev_steps;
    return (st == VM38CD_OK && vm->unhandled_count == 0);
}

static void vm38cd_draw_court_modal(int player_fid, int cid, int castle_gold,
                                    int prestige, int court_rank,
                                    int target_fid, uint8_t target_rel,
                                    int court_sel) {
    const int mx = 52, my = 36, mw = 536, mh = 228;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    vm38cd_draw_ui_text(mx + 14, my + 8,
                        "朝廷・外交 (28FD:2ADFE / 21E34)",
                        "朝廷与外交 (28FD:2ADFE / 21E34)", 6u);
    char st1[96], st2[96];
    snprintf(st1, sizeof(st1), "勢:F#%02d %s  官位:%s  威信:%d",
             player_fid, vm38cd_faction_kanji(player_fid),
             vm38cd_court_rank_kanji(court_rank), prestige);
    const char *rel_tag = (target_rel >= 80) ? "同盟" : ((target_rel <= 35) ? "敵対" : "中立");
    snprintf(st2, sizeof(st2), "相手:<F#%02d %s> 友好:%3u [%s] C#%02d 金:%d",
             target_fid, vm38cd_faction_kanji(target_fid),
             (unsigned)target_rel, rel_tag, cid, castle_gold);
    vm38cd_draw_ui_text(mx + 14, my + 28, st1, st1, 3u);
    vm38cd_draw_ui_text(mx + 14, my + 48, st2, st2, 7u);
    hal_video_draw_rect(mx + 12, my + 68, mw - 24, 1, 7u);

    const char *acts[4] = {
        "1. 朝廷献金 (-200G) [威信+]",
        "2. 官位請願 (-300G) [昇進]",
        "3. 親善贈物 (-150G) [友好+]",
        "4. 同盟締結 (-250G) [同盟]"
    };
    for (int i = 0; i < 4; i++) {
        int ry = my + 80 + i * 28;
        if (i == court_sel) {
            hal_video_fill_rect(mx + 14, ry - 2, mw - 28, 22, 3u);
        }
        vm38cd_draw_ui_text(mx + 20, ry, acts[i], acts[i], (i == court_sel) ? 0u : 7u);
    }
    hal_video_draw_string_8x16(mx + 14, my + 202, "CLK/ENT/1-4:Exec  UP/DN:Action  L/R:Target Clan  ESC/I:Close", 5u);
}

typedef struct {
    const char *name;
    const char *label;
    uint32_t    lin;
    uint8_t     nargs;
    uint16_t    args[2];
} Vm38cdResidentEntry;

static const Vm38cdResidentEntry k_vm38cd_res_entries[] = {
    { "m5_game_start_menu",    "18A6:5610 (0x1E070) Title/Start Menu",  0x1E070u, 0, { 0, 0 } },
    { "m4_campaign_main_loop", "18A6:651C (0x1EF7C) Main Map Loop",     0x1EF7Cu, 0, { 0, 0 } },
    { "m1_castle_select_ui",   "1055:763A (0x17B8A) Castle Select",     0x17B8Au, 1, { 0, 0 } },
    { "m0_officer_inspect",    "1055:71FE (0x1774E) Officer Inspect",   0x1774Eu, 0, { 0, 0 } },
    { "kassen_outer_phase_loop","2078:0D68 (0x214E8) Battle Phase Loop",0x214E8u, 0, { 0, 0 } },
};
#define VM38CD_RES_ENTRY_COUNT ((int)(sizeof(k_vm38cd_res_entries) / sizeof(k_vm38cd_res_entries[0])))

static Vm38cdStatus vm38cd_start_resident_entry(Vm38cd *vm, int idx, uint32_t *out_ret) {
    if (!vm) return VM38CD_ERR_BAD_IMAGE;
    if (idx < 0 || idx >= VM38CD_RES_ENTRY_COUNT) idx = 0;
    vm->key_head = 0;
    vm->key_tail = 0;
    vm38cd_ui_clear_ops(vm);
    const Vm38cdResidentEntry *e = &k_vm38cd_res_entries[idx];
    return vm38cd_start_resident(vm, e->lin, e->args, e->nargs, out_ret);
}

static void vm38cd_draw_resident_modal(const Vm38cd *vm,
                                       int entry_idx,
                                       Vm38cdStatus last_st,
                                       uint32_t last_ret) {
    if (!vm) return;
    if (entry_idx < 0 || entry_idx >= VM38CD_RES_ENTRY_COUNT) entry_idx = 0;
    const Vm38cdResidentEntry *e = &k_vm38cd_res_entries[entry_idx];
    const int mx = 42, my = 24, mw = 556, mh = 328;
    hal_video_fill_rect(mx, my, mw, mh, 1u);
    hal_video_draw_rect(mx, my, mw, mh, 7u);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 6u);

    vm38cd_draw_ui_text(mx + 14, my + 6,
                        "Main.exe 常駐主循環 (0xDE 分岐 + 3B1A 描画)",
                        "Main.exe 常驻主循环 (0xDE 分支 + 3B1A 绘制)", 6u);
    char l1[96], l2[96], l3[96];
    snprintf(l1, sizeof(l1), "ENTRY [%d/%d]: %s", entry_idx + 1, VM38CD_RES_ENTRY_COUNT, e->label);
    const char *st_lbl = (last_st == VM38CD_YIELD) ? (vm->yielded_at_kbd_hit ? "YIELD @ 28FD:36AC" : "YIELD @ 3B1A:0EFC") : vm38cd_status_str(last_st);
    snprintf(l2, sizeof(l2), "STATE:%-17s DEPTH:%d 0xDE_SW:%u UNH:%d",
             st_lbl, vm->depth, (unsigned)vm->switch_dispatches, vm->unhandled_count);
    uint16_t ds_key = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    uint16_t ds_mx  = vm38cd_rd16(vm, vm->ds, 0x08ACu);
    uint16_t ds_my  = vm38cd_rd16(vm, vm->ds, 0x08AEu);
    snprintf(l3, sizeof(l3), "Y:%u R:%u ST:%u K:0x%04X M(%u,%u) UI[%u/%u/%u]",
             (unsigned)vm->yield_count, (unsigned)vm->res_resume_count,
             (unsigned)vm->res_total_steps, (unsigned)ds_key,
             (unsigned)ds_mx, (unsigned)ds_my,
             (unsigned)vm->ui_box_draws, (unsigned)vm->ui_text_draws,
             (unsigned)vm->ui_fade_ops);
    hal_video_draw_string_8x16(mx + 14, my + 24, l1, 3u);
    hal_video_draw_string_8x16(mx + 14, my + 42, l2, (last_st == VM38CD_YIELD) ? 6u : 7u);
    hal_video_draw_string_8x16(mx + 14, my + 60, l3, 7u);
    hal_video_draw_rect(mx + 12, my + 78, mw - 24, 1, 7u);

    /* Active P-Code call stack (compact top 3 frames) */
    vm38cd_draw_ui_text(mx + 14, my + 82, "活動調用桟:", "活动调用栈:", 3u);
    if (vm->depth > 0) {
        int show = (vm->depth > 3) ? 3 : vm->depth;
        int start = vm->depth - show;
        for (int i = 0; i < show; i++) {
            const Vm38cdFrame *fr = &vm->frames[start + i];
            char fl[96];
            uint16_t fseg = fr->fn ? fr->fn->seg : 0u;
            uint16_t foff = fr->fn ? fr->fn->off : 0u;
            snprintf(fl, sizeof(fl), "  #%d FN=%04X:%04X IP=0x%05X BP=0x%04X",
                     start + i, (unsigned)fseg, (unsigned)foff,
                     (unsigned)fr->ip_lin, (unsigned)fr->bp);
            hal_video_draw_string_8x16(mx + 14, my + 100 + i * 16, fl,
                                       (i == show - 1) ? 6u : 7u);
        }
    } else {
        char done[96];
        snprintf(done, sizeof(done), "  (Returned: st=%s ret=0x%04X; TAB=Restart)",
                 vm38cd_status_str(last_st), (unsigned)(last_ret & 0xFFFFu));
        hal_video_draw_string_8x16(mx + 14, my + 100, done, 5u);
    }

    /* Live Main.exe 3B1A:* Native Framebuffer Replay Viewport */
    const int vx = mx + 14, vy = my + 152, vw = mw - 28, vh = 124;
    hal_video_fill_rect(vx, vy, vw, vh, 0u);
    hal_video_draw_rect(vx, vy, vw, vh, 6u);
    vm38cd_draw_ui_text(vx + 6, vy + 2,
                        "3B1A:* 原生描画緩衝 (VRAM Replay)",
                        "3B1A:* 原生绘制缓冲 (VRAM 回放)", 6u);
    int replayed = vm38cd_ui_replay_to_hal_video(vm, vx + 4, vy + 20, vw - 8, vh - 24);
    if (replayed == 0) {
        hal_video_draw_string_8x16(vx + 12, vy + 52, "(No 3B1A:* box/text ops recorded yet)", 5u);
    }

    /* Clickable 0xDE SWITCH_W menu-choice (0/1/2/Cancel) + PC-98 control bar */
    const char *btns_ja[7] = { "0:新規", "1:読込", "2:終了", "取消", "決定", "次入口", "退出" };
    const char *btns_zh[7] = { "0:新局", "1:读档", "2:结束", "取消", "确定", "切入口", "退出" };
    for (int b = 0; b < 7; b++) {
        int bx = mx + 14 + b * 76;
        int by = my + 282;
        uint8_t bg = (b == 6) ? 2u : ((b < 3) ? 6u : 3u);
        hal_video_fill_rect(bx, by, 70, 22, bg);
        hal_video_draw_rect(bx, by, 70, 22, 7u);
        vm38cd_draw_ui_text(bx + 6, by + 3, btns_ja[b], btns_zh[b], 0u);
    }
    hal_video_draw_string_8x16(mx + 14, my + 308,
                               "0/1/2:Choice  L/R-Click:Mouse  Arrows/ENT:Key  TAB:Entry  ESC:Exit", 5u);
}

static int vm38cd_hit_test_castle(const Scenario *sc, int map_scroll_x, int map_h, int mx, int my) {
    if (!sc || map_h <= 0 || mx < 0 || mx >= 432 || my < 32 || my >= 268) return -1;
    int best_cid = -1;
    int best_d2  = 12 * 12 + 1;
    for (int cid = 0; cid < sc->num_castles; cid++) {
        int sx = sc->castles[cid].map_x - map_scroll_x;
        int sy = 32 + (sc->castles[cid].map_y * 236) / map_h;
        int dx = mx - sx;
        int dy = my - sy;
        int d2 = dx * dx + dy * dy;
        if (dx >= -12 && dx <= 12 && dy >= -12 && dy <= 12 && d2 < best_d2) {
            best_d2  = d2;
            best_cid = cid;
        }
    }
    return best_cid;
}

static bool vm38cd_exec_strat_submenu_cmd(Vm38cd *vm,
                                          Scenario *sc,
                                          Vm38cdCampaign *camp,
                                          int tab,
                                          int sub_idx,
                                          int cid,
                                          int tgt,
                                          int player_fid,
                                          char *out_log,
                                          size_t log_cap) {
    if (!vm || !sc || !camp || cid < 0 || cid >= sc->num_castles) return false;
    if (tgt < 0 || tgt >= sc->num_castles) tgt = (cid + 1) % sc->num_castles;

    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = false;
    vm->enable_ret_quote    = false;

    uint32_t ret = 0u;
    uint32_t s0  = vm->steps;
    Vm38cdStatus st = VM38CD_OK;
    const char *label = "CMD";

    if (tab == 0) {
        /* 内政 (Domestic) */
        if (sub_idx == 0) {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x1C292u, a, 1, &ret);
            if (st == VM38CD_OK) {
                uint16_t off = (uint16_t)((uint16_t)cid * 0x4Cu);
                uint16_t g = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x38u));
                uint16_t add = (uint16_t)((ret & 0xFFu) + 50u);
                vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x38u), (uint16_t)(g + add));
            }
            label = "内政:開発/徴税(0x1C292)";
        } else if (sub_idx == 1) {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x330FAu, a, 1, &ret);
            label = "内政:流鏑馬(0x330FA)";
        } else if (sub_idx == 2) {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x33BF2u, a, 1, &ret);
            label = "内政:社寺参拝(0x33BF2)";
        } else {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x35230u, a, 1, &ret);
            label = "内政:和歌の宴(0x35230)";
        }
    } else if (tab == 1) {
        /* 軍事 (Military) */
        if (sub_idx == 0) {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x330FAu, a, 1, &ret);
            if (st == VM38CD_OK) {
                uint16_t off = (uint16_t)((uint16_t)cid * 0x4Cu);
                uint16_t g = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x38u));
                uint16_t t = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x3Au));
                if (g >= 100u && t + 200u <= 60000u) {
                    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x38u), (uint16_t)(g - 100u));
                    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x3Au), (uint16_t)(t + 200u));
                }
            }
            label = "軍事:徴兵/訓練(0x330FA)";
        } else if (sub_idx == 1) {
            uint16_t a[2] = { (uint16_t)cid, (uint16_t)tgt };
            st = vm38cd_call(vm, 0x29C32u, a, 2, &ret);
            label = "軍事:城防評価(0x29C32)";
        } else {
            uint16_t a[2] = { (uint16_t)cid, (uint16_t)tgt };
            st = vm38cd_call(vm, 0x26FEEu, a, 2, &ret);
            label = "軍事:出陣合戦(0x26FEE)";
        }
    } else if (tab == 2) {
        /* 人事 (Personnel) */
        if (sub_idx == 0) {
            uint16_t a[1] = { (uint16_t)cid };
            st = vm38cd_call(vm, 0x35230u, a, 1, &ret);
            label = "人事:武将褒美(0x35230)";
        } else {
            st = vm38cd_call(vm, 0x120E4u, NULL, 0, &ret);
            label = "人事:城内巡検(0x120E4)";
        }
    } else {
        /* 外交 (Diplomacy) */
        if (sub_idx == 0) {
            uint16_t a[1] = { (uint16_t)player_fid };
            st = vm38cd_call(vm, 0x208ACu, a, 1, &ret);
            label = "外交:朝廷献金(0x208AC)";
        } else {
            uint16_t tf = (uint16_t)((sc->castles[tgt].faction_id >= 0 && sc->castles[tgt].faction_id < 16)
                                     ? sc->castles[tgt].faction_id : 1);
            uint16_t a[2] = { (uint16_t)player_fid, tf };
            st = vm38cd_call(vm, 0x20AF8u, a, 2, &ret);
            label = "外交:同盟親善(0x20AF8)";
        }
    }

    /* Decode & dynamically format authentic Message.gp dialogue via 28FD:3CF2 -> 28FD:3C7C */
    {
        uint16_t lord = (sc->castles[cid].lord_officer_id >= 0) ? (uint16_t)sc->castles[cid].lord_officer_id : 0u;
        uint16_t tlord = (sc->castles[tgt].lord_officer_id >= 0) ? (uint16_t)sc->castles[tgt].lord_officer_id : 1u;
        uint32_t mval = (ret & 0xFFFFu) ? (uint32_t)(ret & 0xFFFFu) : 50u;
        vm38cd_hal_set_msg_context(vm, (uint16_t)cid, lord, tlord, mval, 100u, NULL, NULL);
        vm->enable_switch_w  = true;
        vm->enable_ret_quote = true;
        uint16_t ma[1] = { (tab == 1 && sub_idx >= 1) ? 3000u : 0u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    }

    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;

    vm38cd_sync_scenario_from_ram(vm, sc);
    uint32_t tot_trp = 0u;
    for (int ci = 0; ci < sc->num_castles; ci++) tot_trp += (uint32_t)(sc->castles[ci].troops > 0 ? sc->castles[ci].troops : 0);
    camp->total_troops = tot_trp;
    uint32_t dsteps = vm->steps - s0;
    if (out_log && log_cap > 0) {
        snprintf(out_log, log_cap, "18A6:616C C#%02d %s -> %s ret=0x%04X (%ust unh=%d)",
                 cid, label, vm38cd_status_str(st), (unsigned)(ret & 0xFFFFu),
                 (unsigned)dsteps, vm->unhandled_count);
    }
    return (st == VM38CD_OK && vm->unhandled_count == 0);
}

static void vm38cd_format_battle_report_msg(Vm38cd *vm, const Scenario *sc, const KassenState *ks) {
    if (!vm || !sc || !ks) return;
    int att_lord = (ks->from_castle >= 0 && ks->from_castle < sc->num_castles)
                       ? sc->castles[ks->from_castle].lord_officer_id : 0;
    int def_lord = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                       ? sc->castles[ks->to_castle].lord_officer_id : 1;
    uint16_t win_oid = ks->victory ? (uint16_t)(att_lord >= 0 ? att_lord : 0)
                                   : (uint16_t)(def_lord >= 0 ? def_lord : 1);
    uint16_t los_oid = ks->victory ? (uint16_t)(def_lord >= 0 ? def_lord : 1)
                                   : (uint16_t)(att_lord >= 0 ? att_lord : 0);
    uint32_t merit_val = (uint32_t)(ks->victory ? (ks->att_troops > 0 ? ks->att_troops : 100)
                                                : (ks->def_troops > 0 ? ks->def_troops : 100));
    uint16_t rep_cid = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                           ? (uint16_t)ks->to_castle : 0u;
    vm38cd_hal_set_msg_context(vm, rep_cid, win_oid, los_oid, merit_val, (uint32_t)ks->turn, NULL, NULL);
    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = true;
    vm->enable_ret_quote    = true;
    uint16_t ma[1] = { 3039u }; /* %B1ﾉ勇名ｶﾞ%D1ﾆﾅﾘﾏｼﾀ */
    uint32_t mret = 0u;
    (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;
}

static bool vm38cd_enter_battle_from_strat(Vm38cd *vm,
                                           Scenario *sc,
                                           KassenState *ks,
                                           KassenGridState *gs,
                                           int src_cid,
                                           int tgt_cid,
                                           int att_officer_override,
                                           bool player_defends,
                                           Vm38cdStatus *out_phase_st,
                                           uint32_t *out_steps,
                                           char *out_log,
                                           size_t log_cap) {
    if (!vm || !sc || !ks || !gs) return false;
    if (src_cid < 0 || src_cid >= sc->num_castles) src_cid = 0;
    if (tgt_cid < 0 || tgt_cid >= sc->num_castles || tgt_cid == src_cid) {
        tgt_cid = (src_cid + 1) % sc->num_castles;
    }

    int att_lord = (att_officer_override >= 0) ? att_officer_override : sc->castles[src_cid].lord_officer_id;
    int def_lord = sc->castles[tgt_cid].lord_officer_id;
    uint16_t att_fac = (uint16_t)((sc->castles[src_cid].faction_id >= 0 && sc->castles[src_cid].faction_id < MAX_FACTIONS)
                                  ? sc->castles[src_cid].faction_id : 0);
    uint16_t def_fac = (uint16_t)((sc->castles[tgt_cid].faction_id >= 0 && sc->castles[tgt_cid].faction_id < MAX_FACTIONS)
                                  ? sc->castles[tgt_cid].faction_id : 1);
    uint16_t att_trp = (uint16_t)(sc->castles[src_cid].troops > 0 ? sc->castles[src_cid].troops : 400);
    uint16_t def_trp = (uint16_t)(sc->castles[tgt_cid].troops > 0 ? sc->castles[tgt_cid].troops : 400);

    /* Park/exit 0x1EF7C cleanly before entering original battle resident loop */
    if (vm38cd_is_resident_active(vm)) {
        vm38cd_abort_resident(vm);
    }

    uint32_t s0 = vm->steps;
    vm38cd_set_unit(vm, 0, (uint16_t)(att_lord >= 0 ? att_lord : 0), att_fac, att_trp, 85u, 1u);
    vm38cd_set_unit(vm, 1, (uint16_t)(def_lord >= 0 ? def_lord : 1), def_fac, def_trp, 80u, 1u);

    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = false;
    vm->enable_ret_quote    = false;

    uint32_t r_tmp = 0u;
    uint16_t a_march[1] = { 0u };
    uint16_t a_siege[2] = { (uint16_t)src_cid, (uint16_t)tgt_cid };
    uint16_t a_agit[2]  = { 0u, 1u };
    (void)vm38cd_call(vm, 0x24B98u, a_march, 1, &r_tmp); /* kassen_unit_march_check */
    (void)vm38cd_call(vm, 0x29C32u, a_siege, 2, &r_tmp); /* kassen_siege_assault_eval */
    (void)vm38cd_call(vm, 0x26FEEu, a_agit,  2, &r_tmp); /* kassen_agitate_prob */

    /* Launch original battle resident main loop (2078:0D68 / 0x214E8) */
    uint32_t phase_ret = 0u;
    Vm38cdStatus phase_st = vm38cd_start_resident(vm, 0x214E8u, NULL, 0, &phase_ret);
    if (phase_st == VM38CD_OK) {
        uint16_t a_cmd[1] = { 0u };
        (void)vm38cd_call(vm, 0x2759Au, a_cmd, 1, &r_tmp); /* kassen_outer_cmd_master */
        (void)vm38cd_call(vm, 0x219C4u, NULL,  0, &r_tmp); /* kassen_outer_end_check */
    }

    /* Decode authentic battle clash dialogue (msg_id=3000: %B2 vs %B1) via 28FD:3CF2 -> 28FD:3C7C */
    {
        vm38cd_hal_set_msg_context(vm, (uint16_t)src_cid,
                                   (uint16_t)(att_lord >= 0 ? att_lord : 0),
                                   (uint16_t)(def_lord >= 0 ? def_lord : 1),
                                   (uint32_t)att_trp, (uint32_t)def_trp, NULL, NULL);
        vm->enable_switch_w  = true;
        vm->enable_ret_quote = true;
        uint16_t ma[1] = { 3000u };
        uint32_t mret = 0u;
        (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    }

    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;

    kassen_begin(ks, sc, src_cid, tgt_cid, att_lord);
    ks->player_defends = player_defends;
    kassen_grid_init(gs, ks);

    uint32_t dsteps = vm->steps - s0;
    if (out_phase_st) *out_phase_st = phase_st;
    if (out_steps) *out_steps = dsteps;
    if (out_log && log_cap > 0) {
        snprintf(out_log, log_cap,
                 "%s->0x214E8 %s C#%02d->C#%02d phase=%s (%u st unh=%d)",
                 player_defends ? "AI_INV" : "0x1EF7C",
                 player_defends ? "DEFEND" : "SIEGE",
                 src_cid, tgt_cid, vm38cd_status_str(phase_st),
                 (unsigned)dsteps, vm->unhandled_count);
    }
    return ((phase_st == VM38CD_OK || phase_st == VM38CD_YIELD) && vm->unhandled_count == 0);
}

static void vm38cd_chronicle_slot_path(const char *save_path, int slot_idx,
                                       char *out_path, size_t cap) {
    if (!out_path || cap == 0) return;
    const char *base = (save_path && save_path[0] != '\0') ? save_path : VM38CD_USER_SAVEDATA_PATH;
    if (slot_idx >= 0) {
        snprintf(out_path, cap, "%s.s%02d.chronicle", base, slot_idx + 1);
    } else {
        snprintf(out_path, cap, "%s.chronicle", base);
    }
}

static bool vm38cd_chronicle_save_slot(const CampaignChronicle *c,
                                       const char *save_path, int slot_idx) {
    if (!c) return false;
    char cpath[256];
    vm38cd_chronicle_slot_path(save_path, slot_idx, cpath, sizeof(cpath));
    return event_chronicle_save(c, cpath);
}

static bool vm38cd_chronicle_load_slot(CampaignChronicle *c,
                                       const char *save_path, int slot_idx,
                                       int fallback_year, int fallback_month) {
    if (!c) return false;
    char cpath[256];
    vm38cd_chronicle_slot_path(save_path, slot_idx, cpath, sizeof(cpath));
    if (event_chronicle_load(c, cpath) && c->count > 0) {
        return true;
    }
    event_chronicle_init(c);
    char msg[64];
    if (slot_idx >= 0) {
        snprintf(msg, sizeof(msg), "Loaded Slot S%02d (%d/%02d)", slot_idx + 1, fallback_year, fallback_month);
    } else {
        snprintf(msg, sizeof(msg), "Loaded QuickSave (%d/%02d)", fallback_year, fallback_month);
    }
    event_chronicle_add(c, fallback_year, fallback_month, 0, msg);
    return false;
}

static const char *vm38cd_pcode_event_label(uint16_t bit) {
    switch (bit) {
        case EVT_BIT_KISEGAWA:        return "Kisegawa: Yoshitsune joins Yoritomo";
        case EVT_BIT_RETURN_KYOTO:    return "Return of Capital to Kyoto";
        case EVT_BIT_KIYOMORI_DEATH:  return "Death of Taira no Kiyomori";
        case EVT_BIT_YOSHINAKA_KYOTO: return "Kiso Yoshinaka Enters Kyoto";
        case EVT_BIT_FUJIKAWA:        return "Battle of Fujikawa Waterfowl";
        case EVT_BIT_KURIKARA:        return "Kurikara Pass Fire Oxen";
        case EVT_BIT_ICHINOTANI:      return "Ichinotani Hiyodorigoe Raid";
        case EVT_BIT_YASHIMA_FAN:     return "Yashima: Nasu Yoichi Shoots Fan";
        case EVT_BIT_ASARI_ARROW:     return "Asari Yoichi Longbow Volley";
        default:                      return "Historical Event";
    }
}

static int vm38cd_pcode_event_idx(uint16_t bit) {
    switch (bit) {
        case EVT_BIT_KISEGAWA:        return 0;
        case EVT_BIT_RETURN_KYOTO:    return 1;
        case EVT_BIT_KIYOMORI_DEATH:  return 2;
        case EVT_BIT_YOSHINAKA_KYOTO: return 3;
        case EVT_BIT_FUJIKAWA:        return 4;
        case EVT_BIT_KURIKARA:        return 5;
        case EVT_BIT_ICHINOTANI:      return 6;
        case EVT_BIT_YASHIMA_FAN:     return 7;
        case EVT_BIT_ASARI_ARROW:     return 8;
        default:                      return 0;
    }
}

static uint16_t vm38cd_eval_battle_pcode_event(Vm38cd *vm,
                                               const Scenario *sc,
                                               KassenState *ks,
                                               uint16_t *fired_mask,
                                               uint32_t *rng,
                                               CampaignChronicle *chron,
                                               int year,
                                               int month,
                                               char *out_log,
                                               size_t log_sz) {
    if (!vm || !sc || !ks || !fired_mask || !rng) return 0u;
    if (ks->from_castle < 0 || ks->from_castle >= sc->num_castles) return 0u;
    if (ks->to_castle < 0 || ks->to_castle >= sc->num_castles) return 0u;
    int atk_fid = sc->castles[ks->from_castle].faction_id;
    int def_fid = sc->castles[ks->to_castle].faction_id;
    int atk_oid = ks->attacker_officer;
    int def_oid = (ks->defender_officer >= 0) ? ks->defender_officer : sc->castles[ks->to_castle].lord_officer_id;
    int def_stat = (def_oid >= 0 && def_oid < sc->num_officers) ? sc->officers[def_oid].war : 65;
    bool has_nasu = false, has_asari = false;
    if (sc->num_officers > 40 && sc->officers[40].is_active &&
        (sc->officers[40].castle_id == ks->from_castle || sc->officers[40].faction_id == atk_fid)) {
        has_nasu = true;
    }
    if (sc->num_officers > 10 && sc->officers[10].is_active &&
        (sc->officers[10].castle_id == ks->from_castle || sc->officers[10].faction_id == atk_fid)) {
        has_asari = true;
    }
    int d_atk = 0, d_def = 0;
    uint16_t bit = event_check_battle_pcode(atk_fid, atk_oid, ks->att_morale,
                                            def_fid, def_stat, ks->def_morale,
                                            has_nasu, has_asari,
                                            fired_mask, &d_atk, &d_def, rng);
    if (bit == 0u) return 0u;
    ks->att_morale += d_atk;
    if (ks->att_morale < 0) ks->att_morale = 0;
    if (ks->att_morale > 100) ks->att_morale = 100;
    ks->def_morale += d_def;
    if (ks->def_morale < 0) ks->def_morale = 0;
    if (ks->def_morale > 100) ks->def_morale = 100;

    /* Decode authentic Message.gp Entry 4 narration via 0x2CCC2 */
    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = true;
    vm->enable_ret_quote    = true;
    uint16_t off1 = (atk_oid >= 0) ? (uint16_t)atk_oid : 0u;
    uint16_t off2 = (def_oid >= 0) ? (uint16_t)def_oid : 1u;
    vm38cd_hal_set_msg_context(vm, (uint16_t)ks->to_castle, off1, off2,
                               (uint32_t)ks->att_morale, (uint32_t)ks->def_morale, NULL, NULL);
    uint16_t ma[1] = { (uint16_t)(4000u + (uint16_t)(vm38cd_pcode_event_idx(bit) % 9) * 5u) };
    uint32_t mret = 0u;
    (void)vm38cd_call(vm, 0x2CCC2u, ma, 1, &mret);
    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;

    const char *lbl = vm38cd_pcode_event_label(bit);
    if (chron) event_chronicle_add(chron, year, month, 0, lbl);
    if (out_log && log_sz > 0) {
        snprintf(out_log, log_sz, "BATTLE EVENT [0x%04X] %s (ATK%+d DEF%+d)",
                 (unsigned)bit, lbl, d_atk, d_def);
    }
    return bit;
}

typedef enum {
    VM38CD_END_NONE    = 0,
    VM38CD_END_UNIFIED = 1,
    VM38CD_END_DEFEAT  = 2
} Vm38cdEndingKind;

static bool vm38cd_check_campaign_ending(const Scenario *sc,
                                         int player_fid,
                                         int start_year,
                                         int start_month,
                                         int cur_year,
                                         int cur_month,
                                         Vm38cdEndingKind *out_kind,
                                         EndingEvaluation *out_eval,
                                         int *out_player_castles,
                                         int *out_enemy_castles) {
    if (out_kind) *out_kind = VM38CD_END_NONE;
    if (out_eval) memset(out_eval, 0, sizeof(*out_eval));
    if (!sc || sc->num_castles <= 0) return false;
    int p_cnt = 0, e_cnt = 0;
    for (int i = 0; i < sc->num_castles; i++) {
        int fid = sc->castles[i].faction_id;
        if (fid == player_fid) p_cnt++;
        else if (fid >= 0) e_cnt++;
    }
    if (out_player_castles) *out_player_castles = p_cnt;
    if (out_enemy_castles)  *out_enemy_castles  = e_cnt;
    if (p_cnt > 0 && e_cnt == 0) {
        if (out_kind) *out_kind = VM38CD_END_UNIFIED;
        if (out_eval) {
            event_eval_ending_variant(sc, player_fid, start_year, start_month,
                                      cur_year, cur_month, out_eval);
        }
        return true;
    }
    if (p_cnt == 0) {
        if (out_kind) *out_kind = VM38CD_END_DEFEAT;
        if (out_eval) {
            int months = (cur_year - start_year) * 12 + (cur_month - start_month);
            if (months < 1) months = 1;
            out_eval->variant        = ENDING_UNIFIED_REALM;
            out_eval->score          = 0;
            out_eval->grade          = 'D';
            out_eval->months_elapsed = months;
            out_eval->castles_held   = 0;
        }
        return true;
    }
    return false;
}

static void vm38cd_draw_ending_modal(const Vm38cd *vm,
                                     Vm38cdEndingKind kind,
                                     const EndingEvaluation *ev,
                                     const ImageDecoded *cg,
                                     int player_fid,
                                     int cur_year,
                                     int cur_month) {
    hal_video_clear(1u);
    hal_video_fill_rect(0, 0, PC98_WIDTH, 28, 0u);
    hal_video_draw_rect(0, 0, PC98_WIDTH, 28, 6u);
    if (kind == VM38CD_END_UNIFIED) {
        vm38cd_draw_ui_text(136, 6,
                            "天下統一・全国制覇  [Edmusic.gp T24]",
                            "天下统一・全国制霸  [Edmusic.gp T24]", 6u);
    } else {
        vm38cd_draw_ui_text(136, 6,
                            "勢力滅亡・無念落城  [Edmusic.gp T25]",
                            "势力灭亡・无念落城  [Edmusic.gp T25]", 2u);
    }

    if (cg && cg->pixels && cg->width > 0 && cg->height > 0) {
        int x = (PC98_WIDTH - cg->width) / 2;
        int y = 46;
        hal_video_fill_rect(x - 8, y - 8, cg->width + 16, cg->height + 16, 0u);
        hal_video_draw_rect(x - 8, y - 8, cg->width + 16, cg->height + 16, 6u);
        hal_video_draw_rect(x - 6, y - 6, cg->width + 12, cg->height + 12, 7u);
        hal_video_blit_indexed(x, y, cg->width, cg->height, cg->pixels, cg->width);
    }

    char line1[128], line2[128];
    if (kind == VM38CD_END_UNIFIED && ev) {
        snprintf(line1, sizeof(line1), "%s  (%s)  %d/%02d",
                 event_ending_sjis(ev->variant), event_ending_name(ev->variant),
                 cur_year, cur_month);
        snprintf(line2, sizeof(line2), "F#%02d %s  SCORE:%d  GRADE:%c  MONTHS:%d  CASTLES:%d",
                 player_fid, vm38cd_faction_ascii(player_fid),
                 ev->score, ev->grade, ev->months_elapsed, ev->castles_held);
    } else {
        snprintf(line1, sizeof(line1), "F#%02d %s FALLEN  (%d/%02d)",
                 player_fid, vm38cd_faction_ascii(player_fid), cur_year, cur_month);
        snprintf(line2, sizeof(line2), "SCORE:0  GRADE:D  MONTHS:%d  CASTLES:0",
                 ev ? ev->months_elapsed : 1);
    }
    hal_video_draw_rect(64, 198, 512, 1, 6u);
    hal_video_draw_text_sjis(96, 210, line1, 6u);
    hal_video_draw_string_8x16(80, 236, line2, 7u);

    hal_video_fill_rect(48, 268, 544, 48, 0u);
    hal_video_draw_rect(48, 268, 544, 48, 3u);
    if (vm && vm->msg_last_text[0] != '\0') {
        vm38cd_draw_ui_text(60, 282, vm->msg_last_text, vm->msg_last_text, 7u);
    } else if (kind == VM38CD_END_UNIFIED) {
        vm38cd_draw_ui_text(60, 282,
                            "源平の乱は終結し、新たな時代が幕を開けた。",
                            "源平之乱终结，新的时代由此拉开帷幕。", 7u);
    } else {
        vm38cd_draw_ui_text(60, 282,
                            "諸行無常の響きあり。わが勢力はここに潰えた。",
                            "诸行无常之响起，我方势力就此覆灭。", 7u);
    }

    vm38cd_draw_ui_text(120, 344,
                        "ENT/SPACE/クリック: タイトル(0x1E070)へ戻る",
                        "ENT/SPACE/点击: 返回标题菜单 (0x1E070)", 6u);
}

static bool vm38cd_bgm_sync_for_resident_state(FmdrvPlayer *pl,
                                               const FmdrvBank *bank,
                                               Vm38cdEndingKind ending_kind,
                                               bool title_modal,
                                               bool resident_modal,
                                               int res_entry_idx,
                                               bool battle_modal,
                                               const KassenState *ks,
                                               bool event_modal,
                                               bool court_modal,
                                               bool officer_modal,
                                               bool savedata_modal,
                                               int month,
                                               int *io_cur_track,
                                               const char **out_label) {
    int target = 0;
    const char *lbl = "SPRING";
    if (ending_kind == VM38CD_END_UNIFIED) {
        target = fmdrv_scene_track(FMDRV_SCENE_ENDING); /* Track 24: Edmusic.gp[0] */
        lbl = "ENDING";
    } else if (ending_kind == VM38CD_END_DEFEAT) {
        target = 25; /* Track 25: Edmusic.gp[1] */
        lbl = "DEFEAT";
    } else if (title_modal || (resident_modal && res_entry_idx == 0)) {
        target = fmdrv_scene_track(FMDRV_SCENE_OPENING);
        lbl = "OPENING";
    } else if (battle_modal) {
        if (ks && ks->finished && ks->victory) {
            target = 12; /* Music.gp[12] battle victory */
            lbl = "BAT_WIN";
        } else if (ks && ks->finished && !ks->victory) {
            target = 13; /* Music.gp[13] battle defeat / retreat */
            lbl = "BAT_LOSE";
        } else if (ks && ks->duel_active) {
            target = fmdrv_scene_track(FMDRV_SCENE_DUEL);
            lbl = "DUEL";
        } else if (ks && ks->bg == 3) {
            Vm38cdHistNavalId hnav = vm38cd_match_hist_naval_battle(ks, NULL);
            if (hnav == VM38CD_HNAV_DAN_NO_URA || hnav == VM38CD_HNAV_YASHIMA || hnav == VM38CD_HNAV_MIZUSHIMA) {
                target = 9; /* Music.gp[9] Decisive Historical Naval Battle */
                lbl = "NAVAL_HIST";
            } else {
                target = 11; /* Music.gp[11] Open-Sea Naval Battle */
                lbl = "NAVAL_SEA";
            }
        } else {
            target = fmdrv_scene_track(FMDRV_SCENE_BATTLE);
            lbl = "BATTLE";
        }
    } else if (event_modal) {
        target = fmdrv_scene_track(FMDRV_SCENE_EVENT);
        lbl = "EVENT";
    } else if (court_modal || officer_modal || savedata_modal) {
        target = fmdrv_scene_track(FMDRV_SCENE_COUNCIL);
        lbl = "COUNCIL";
    } else {
        FmdrvScene sc_m = fmdrv_map_scene_for_month(month);
        target = fmdrv_scene_track(sc_m);
        if (sc_m == FMDRV_SCENE_MAP_SPRING) lbl = "SPRING";
        else if (sc_m == FMDRV_SCENE_MAP_SUMMER) lbl = "SUMMER";
        else if (sc_m == FMDRV_SCENE_MAP_AUTUMN) lbl = "AUTUMN";
        else lbl = "WINTER";
    }
    if (out_label) *out_label = lbl;
    if (!pl || !bank || bank->num_tracks <= 0) return false;
    if (target < 0 || target >= bank->num_tracks) target = 0;
    if (io_cur_track && *io_cur_track == target && pl->playing && pl->current_track == target) {
        return false;
    }
    bool ok = fmdrv_play_track(pl, bank, target, true);
    if (ok && io_cur_track) *io_cur_track = target;
    return ok;
}

static void vm38cd_draw_resident_strat_hud(const Vm38cd *vm,
                                           const Scenario *sc,
                                           int sel_castle,
                                           int cur_tgt,
                                           int tab,
                                           Vm38cdStatus last_st) {
    if (!vm || !sc) return;
    if (sel_castle < 0 || sel_castle >= sc->num_castles) sel_castle = 0;
    uint16_t ds_cid = vm38cd_rd16(vm, vm->ds, 0x91AEu);
    uint16_t ds_mx  = vm38cd_rd16(vm, vm->ds, 0x08ACu);
    uint16_t ds_my  = vm38cd_rd16(vm, vm->ds, 0x08AEu);
    uint16_t off    = (uint16_t)((uint16_t)sel_castle * 0x4Cu);
    uint16_t fac    = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x28u));
    uint16_t trp    = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x3Au));
    uint16_t gld    = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x38u));

    /* Right Panel: 18A6:616C Selected Castle & DS:0x918F Category/Submenu */
    const int px = 432, py = 36, pw = 202, ph = 232;
    hal_video_fill_rect(px, py, pw, ph, 1u);
    hal_video_draw_rect(px, py, pw, ph, 7u);
    hal_video_draw_rect(px + 2, py + 2, pw - 4, ph - 4, 6u);

    char hdr[48];
    snprintf(hdr, sizeof(hdr), "18A6:616C C#%02d(91AE:%02u)", sel_castle, (unsigned)(ds_cid & 0xFFu));
    hal_video_draw_string_8x16(px + 8, py + 6, hdr, 6u);
    char stat[48];
    snprintf(stat, sizeof(stat), "F:%u TRP:%u G:%u", (unsigned)fac, (unsigned)trp, (unsigned)gld);
    hal_video_draw_string_8x16(px + 8, py + 24, stat, 7u);

    /* 5 Authentic DS:0x918F Tabs: 内政 / 軍事 / 人事 / 外交 / 終了 */
    const char *tabs_ja[5] = { "内政", "軍事", "人事", "外交", "終了" };
    const char *tabs_zh[5] = { "内政", "军事", "人事", "外交", "结束" };
    for (int t = 0; t < 5; t++) {
        int tx = px + 6 + t * 38;
        int ty = py + 44;
        uint8_t bg = (t == 4) ? 2u : ((t == tab) ? 6u : 0u);
        uint8_t fg = (t == tab || t == 4) ? 0u : 7u;
        hal_video_fill_rect(tx, ty, 36, 20, bg);
        hal_video_draw_rect(tx, ty, 36, 20, 7u);
        vm38cd_draw_ui_text(tx + 2, ty + 2, tabs_ja[t], tabs_zh[t], fg);
    }

    /* Active Submenu Commands (4 rows, y=70..182) */
    const char *sub_ja[4][4] = {
        { "1:開発/徴税 [1C292]", "2:流鏑馬    [330FA]", "3:社寺参拝  [33BF2]", "4:和歌の宴  [35230]" },
        { "1:徴兵/訓練 [330FA]", "2:城防評価  [29C32]", "3:出陣合戦  [214E8]", "4:目標切替  [TGT]  " },
        { "1:武将褒美  [35230]", "2:城内巡検  [120E4]", "3:武将人事  [OFF]  ", "4:次城選択  [NEXT] " },
        { "1:朝廷献金  [208AC]", "2:同盟親善  [20AF8]", "3:朝廷外交  [CRT]  ", "4:次月進行  [END]  " }
    };
    const char *sub_zh[4][4] = {
        { "1:开发/征税 [1C292]", "2:流镝马    [330FA]", "3:社寺参拜  [33BF2]", "4:和歌之宴  [35230]" },
        { "1:征兵/训练 [330FA]", "2:城防评估  [29C32]", "3:出阵合战  [214E8]", "4:切换目标  [TGT]  " },
        { "1:武将褒奖  [35230]", "2:城内巡检  [120E4]", "3:武将人事  [OFF]  ", "4:切换城池  [NEXT] " },
        { "1:朝廷献金  [208AC]", "2:同盟亲善  [20AF8]", "3:朝廷外交  [CRT]  ", "4:结束回合  [END]  " }
    };
    int cur_t = (tab >= 0 && tab < 4) ? tab : 0;
    for (int r = 0; r < 4; r++) {
        int ry = py + 70 + r * 28;
        hal_video_fill_rect(px + 6, ry, pw - 12, 24, 0u);
        hal_video_draw_rect(px + 6, ry, pw - 12, 24, 3u);
        vm38cd_draw_ui_text(px + 10, ry + 4, sub_ja[cur_t][r], sub_zh[cur_t][r], 7u);
    }

    char tgt_l[48];
    snprintf(tgt_l, sizeof(tgt_l), "TGT:C#%02d M(%u,%u)", cur_tgt, (unsigned)ds_mx, (unsigned)ds_my);
    hal_video_draw_string_8x16(px + 8, py + 186, tgt_l, 3u);
    char unh_l[48];
    snprintf(unh_l, sizeof(unh_l), "ST:%u UI:%d UNH:%d",
             (unsigned)vm->res_total_steps, vm->ui_ops_count, vm->unhandled_count);
    hal_video_draw_string_8x16(px + 8, py + 206, unh_l, 5u);

    /* Bottom Bar: 0x1EF7C Resident Status & Control Buttons */
    const int bx = 12, by = 272, bw = 616, bh = 96;
    hal_video_fill_rect(bx, by, bw, bh, 1u);
    hal_video_draw_rect(bx, by, bw, bh, 7u);
    const char *st_lbl = (last_st == VM38CD_YIELD)
                             ? (vm->yielded_at_kbd_hit ? "YIELD @ 28FD:36AC" : "YIELD @ 3B1A:0EFC")
                             : vm38cd_status_str(last_st);
    char b1[96];
    snprintf(b1, sizeof(b1), "0x1EF7C [18A6:616C->1055:5DF8] %s D:%d Y:%u R:%u",
             st_lbl, vm->depth, (unsigned)vm->yield_count, (unsigned)vm->res_resume_count);
    hal_video_draw_string_8x16(bx + 10, by + 8, b1, 6u);
    if (vm->msg_last_text[0] != '\0') {
        vm38cd_draw_ui_text(bx + 10, by + 30, vm->msg_last_text, vm->msg_last_text, 7u);
    } else {
        vm38cd_draw_ui_text(bx + 10, by + 30,
                            "地図の城を左クリック->18A6:5F9A選択 / 1-4:実行 / A,D:地図スクロール",
                            "左键点击地图城池->18A6:5F9A选中 / 1-4:执行子指令 / A,D:滚动地图", 7u);
    }

    const char *cbtn_ja[4] = { "終了/次月", "存/読(L)", "切入口(TAB)", "退出(ESC)" };
    const char *cbtn_zh[4] = { "结束/次月", "存/读(L)", "切入口(TAB)", "退出(ESC)" };
    for (int i = 0; i < 4; i++) {
        int cx = bx + 10 + i * 112;
        int cy = by + 56;
        uint8_t bg = (i == 3) ? 2u : ((i == 0) ? 6u : ((i == 1) ? 4u : 3u));
        hal_video_fill_rect(cx, cy, 104, 24, bg);
        hal_video_draw_rect(cx, cy, 104, 24, 7u);
        vm38cd_draw_ui_text(cx + 6, cy + 4, cbtn_ja[i], cbtn_zh[i], 0u);
    }
}

static bool vm38cd_sync_resident_campaign_launch(Vm38cd *vm,
                                                 Scenario *sc,
                                                 Vm38cdCampaign *camp,
                                                 int *io_cur_sc_idx,
                                                 int *io_player_fid,
                                                 int *io_sel_castle) {
    if (!vm || !sc || !camp) return false;
    /* 18A6:53A4 writes selected scenario index (0..3) into DS:0x1A2D */
    int sc_idx = (int)vm38cd_rd8(vm, vm->ds, 0x1A2Du);
    if (sc_idx < 0 || sc_idx >= MAX_SCENARIOS) {
        sc_idx = (io_cur_sc_idx && *io_cur_sc_idx >= 0 && *io_cur_sc_idx < MAX_SCENARIOS)
                 ? *io_cur_sc_idx : 0;
    }

    /* Inspect Main.exe player clan selection (DS:0x1A53 or Clan[16] +0x02==0) before switching */
    int pfid = -1;
    int16_t ds_pf = (int16_t)vm38cd_rd16(vm, vm->ds, 0x1A53u);
    if (ds_pf >= 0 && ds_pf < MAX_FACTIONS) {
        pfid = (int)ds_pf;
    } else {
        for (int cid = 0; cid < VM38CD_MAX_CLANS && cid < MAX_FACTIONS; cid++) {
            uint16_t off = (uint16_t)((uint32_t)cid * VM38CD_CLAN_STRIDE);
            if (vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u)) == 0u) {
                pfid = cid;
                break;
            }
        }
    }
    int16_t first_active = (int16_t)vm38cd_rd16(vm, vm->ds, 0x1A30u);

    if (!vm38cd_switch_scenario(vm, sc, camp, sc_idx)) return false;

    /* Validate player faction owns at least one castle in the loaded scenario */
    int home = 0;
    if (pfid < 0 || !vm38cd_set_player_faction(vm, sc, pfid, &home)) {
        pfid = -1;
        if (first_active >= 0 && first_active < MAX_FACTIONS &&
            vm38cd_set_player_faction(vm, sc, (int)first_active, &home)) {
            pfid = (int)first_active;
        } else {
            for (int ci = 0; ci < sc->num_castles; ci++) {
                int f = sc->castles[ci].faction_id;
                if (f >= 0 && f < MAX_FACTIONS && vm38cd_set_player_faction(vm, sc, f, &home)) {
                    pfid = f;
                    break;
                }
            }
        }
    }
    if (pfid < 0) {
        pfid = 0;
        vm38cd_set_player_faction(vm, sc, pfid, &home);
    }

    if (io_cur_sc_idx) *io_cur_sc_idx = sc_idx;
    if (io_player_fid) *io_player_fid = pfid;
    if (io_sel_castle) *io_sel_castle = home;
    return true;
}

/* ── Decompiled Genpei.com Shell Orchestrator & Grpdrv.exe INT 18h Parity ── */
typedef enum {
    SHELL_BOOT_DRIVERS = 0,
    SHELL_OPEN_EXE,
    SHELL_MAIN_EXE,
    SHELL_END_EXE,
    SHELL_UNLOAD_DRIVERS,
    SHELL_EXITED
} Vm38cdShellPhase;

typedef struct {
    Vm38cdShellPhase phase;
    bool int24_hooked;
    bool fmdrv_loaded;
    bool grpdrv_loaded;
    int grpdrv_toggle_count;
    bool open_ran;
    bool main_ran;
    bool end_ran;
    bool oom_error;
} Vm38cdShellState;

static void genpei_shell_init(Vm38cdShellState *sh) {
    memset(sh, 0, sizeof(*sh));
    sh->phase = SHELL_BOOT_DRIVERS;
}

/* Authentic Genpei.com (0x0655..0x0760) child-process state machine */
static void genpei_shell_step(Vm38cdShellState *sh, int child_rc) {
    switch (sh->phase) {
        case SHELL_BOOT_DRIVERS:
            sh->int24_hooked = true;
            sh->fmdrv_loaded = true;        /* 0x0735: EXEC FMDRV.COM (INT 66h) */
            sh->grpdrv_loaded = true;       /* 0x0752: EXEC GRPDRV.EXE (INT 18h) */
            sh->grpdrv_toggle_count++;
            sh->phase = SHELL_OPEN_EXE;
            break;
        case SHELL_OPEN_EXE:
            sh->open_ran = true;            /* 0x06A3: EXEC OPEN.EXE */
            if (child_rc == 2) {
                sh->oom_error = true;       /* 0x05D3: OOM Shift-JIS abort */
                sh->phase = SHELL_UNLOAD_DRIVERS;
            } else if (child_rc == 0) {
                sh->phase = SHELL_MAIN_EXE;
            } else {
                sh->phase = SHELL_UNLOAD_DRIVERS;
            }
            break;
        case SHELL_MAIN_EXE:
            sh->main_ran = true;            /* 0x06C9: EXEC MAIN.EXE */
            if (child_rc == 2) {
                sh->oom_error = true;
                sh->phase = SHELL_UNLOAD_DRIVERS;
            } else if (child_rc == 0) {
                sh->phase = SHELL_END_EXE;  /* 0x06E3: rc==0 -> campaign ending */
            } else {
                sh->phase = SHELL_UNLOAD_DRIVERS;
            }
            break;
        case SHELL_END_EXE:
            sh->end_ran = true;             /* 0x06E3: EXEC END.EXE */
            sh->phase = SHELL_UNLOAD_DRIVERS;
            break;
        case SHELL_UNLOAD_DRIVERS:
            /* 0x06E9: 2nd EXEC GRPDRV.EXE self-uninstalls INT 18h TSR */
            if (sh->grpdrv_loaded) {
                sh->grpdrv_loaded = false;
                sh->grpdrv_toggle_count++;
            }
            sh->fmdrv_loaded = false;       /* 0x0745: INT 66h AH=FFh + free */
            sh->int24_hooked = false;       /* 0x0722: restore INT 24h */
            sh->phase = SHELL_EXITED;
            break;
        case SHELL_EXITED:
        default:
            break;
    }
}

/* Grpdrv.exe CS:0x22FA / AH=0x05/0x06/0x1B/0x25 PC-98 (B,R,G,I) <-> VGA (B,G,R,I) remap */
static uint8_t grpdrv_remap_pc98_color(uint8_t c) {
    static const uint8_t lut[16] = {
        0, 1, 4, 5, 2, 3, 6, 7, 8, 9, 12, 13, 10, 11, 14, 15
    };
    return lut[c & 0x0Fu];
}

/* Grpdrv.exe AH=0x1D (0x2E17) VGA 640x480 clipping rectangle clamp */
static void grpdrv_set_clip_rect(int x1, int y1, int x2, int y2,
                                 int *ox1, int *oy1, int *ox2, int *oy2) {
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= 640) x2 = 639;
    if (y2 >= 480) y2 = 479;
    if (ox1) *ox1 = x1;
    if (oy1) *oy1 = y1;
    if (ox2) *ox2 = x2;
    if (oy2) *oy2 = y2;
}

/* Grpdrv.exe AH=0x25 (0x2F0C) packed fg/bg nibble remap */
static void grpdrv_pack_text_color(uint8_t packed, uint8_t *fg_vga, uint8_t *bg_vga) {
    if (fg_vga) *fg_vga = grpdrv_remap_pc98_color(packed & 0x0Fu);
    if (bg_vga) *bg_vga = grpdrv_remap_pc98_color((packed >> 4) & 0x0Fu);
}

static void run_vm38cd_sdl(bool selftest_mode) {
    if (!hal_video_init("《源平合戦》 - 38CD Native P-Code VM (SDL2/PC-98)", 2)) {
        printf("[VM38CD-SDL] FAIL (hal_video_init)\n");
        return;
    }

    size_t pld_size = 0, jis_size = 0, chr_size = 0;
    uint8_t *pld_data = load_file("Mainpal.pld", &pld_size);
    if (pld_data) hal_video_load_pld_bank(pld_data, 0);
    uint8_t *jis_data = load_file("JIS.FNT", &jis_size);
    uint8_t *chr_data = load_file("FONT.CHR", &chr_size);
    if (jis_data && chr_data) hal_video_load_fonts(jis_data, jis_size, chr_data, chr_size);
    int map_w = 0, map_h = 0;
    uint8_t *japan_map = vm38cd_load_japan_map(&map_w, &map_h);
    size_t kao_size = 0, exe_kao_sz = 0;
    uint8_t *kao_data = load_file("Kaodata.gp", &kao_size);
    NpkFile evt_pack;
    memset(&evt_pack, 0, sizeof(evt_pack));
    npk_load(&evt_pack, "games/yphz", "Mainevt.gp");
    NpkFile item_pack, hkumi_pack, hikback_pack, stl_pack;
    RawSpriteBank hikuchi_bank, obj_bank;
    memset(&item_pack, 0, sizeof(item_pack));
    memset(&hkumi_pack, 0, sizeof(hkumi_pack));
    memset(&hikback_pack, 0, sizeof(hikback_pack));
    memset(&stl_pack, 0, sizeof(stl_pack));
    memset(&hikuchi_bank, 0, sizeof(hikuchi_bank));
    memset(&obj_bank, 0, sizeof(obj_bank));
    npk_load(&item_pack, "games/yphz", "Mainitem.gp");
    npk_load(&hkumi_pack, "games/yphz", "Hkumi.gp");
    npk_load(&hikback_pack, "games/yphz", "Hikback.gp");
    npk_load(&stl_pack, "games/yphz", "Mainstl.gp");
    (void)raw_sprite_load_tile_bank_3plane("games/yphz/Hikuchi.gp", 80, 48, 64, &hikuchi_bank);
    (void)raw_sprite_load_tile_bank("games/yphz/Mainobj.gp", RAW_SPRITE_UNIT_W, RAW_SPRITE_UNIT_H, 64, &obj_bank);
    ImageDecoded cur_evt_cg;
    memset(&cur_evt_cg, 0, sizeof(cur_evt_cg));
    int cur_evt_cg_blk = -1;
    uint8_t *exe_kao = load_file("Main.exe", &exe_kao_sz);
    uint32_t officer_offsets[90] = {0};
    if (exe_kao && exe_kao_sz >= 0x4D3BB + 89 * 4) {
        for (int i = 1; i <= 89; i++) {
            officer_offsets[i] = (uint32_t)exe_kao[0x4D3BB + (i - 1) * 4] |
                                ((uint32_t)exe_kao[0x4D3BB + (i - 1) * 4 + 1] << 8) |
                                ((uint32_t)exe_kao[0x4D3BB + (i - 1) * 4 + 2] << 16) |
                                ((uint32_t)exe_kao[0x4D3BB + (i - 1) * 4 + 3] << 24);
        }
    }
    free(exe_kao);
    ImageDecoded cur_portrait = {0};
    int cur_portrait_oid = -1;
    FmdrvBank fmbank;
    memset(&fmbank, 0, sizeof(fmbank));
    bool fmbank_ok = fmdrv_bank_load(&fmbank, s_asset_dir);
    if (!kassen_terrain_loaded()) {
        if (!kassen_terrain_load("games/yphz/Hchikei.gp")) {
            kassen_terrain_load("Hchikei.gp");
        }
    }

    input_init();
    InputState inp;
    memset(&inp, 0, sizeof(inp));

    Vm38cd vm;
    Scenario sc;
    if (!vm38cd_init(&vm) ||
        vm38cd_load_main_exe(&vm, "games/yphz/Main.exe") != VM38CD_OK ||
        !scenario_load("games/yphz/Sndata.gp", 0, &sc) ||
        !vm38cd_map_sndata_file(&vm, "games/yphz/Sndata.gp", 0)) {
        printf("[VM38CD-SDL] FAIL (vm/sndata load)\n");
        vm38cd_destroy(&vm);
        free_decoded_image(&cur_evt_cg); npk_free(&evt_pack); npk_free(&item_pack); npk_free(&hkumi_pack); npk_free(&hikback_pack); npk_free(&stl_pack); raw_sprite_free_bank(&hikuchi_bank); raw_sprite_free_bank(&obj_bank);
    free_decoded_image(&cur_portrait); free(kao_data); free(japan_map); free(pld_data); free(jis_data); free(chr_data);
        hal_video_shutdown();
        return;
    }

    FmdrvPlayer fmdrv;
    memset(&fmdrv, 0, sizeof(fmdrv));
    fmdrv_player_init(&fmdrv, 44100u, !selftest_mode);
    Vm38cdHal hal = { &sc, &inp, &fmdrv, true, true };
    vm38cd_set_exec_mode(&vm, VM38CD_EXEC_VERIFY_INTERP);
    vm38cd_attach_hal(&vm, &hal);
    vm38cd_register_data_thunks(&vm);
    vm38cd_register_hal_thunks(&vm);
    if (!selftest_mode) {
        (void)pcode_decomp_install_overrides(&vm);
    }
    (void)vm38cd_hal_attach_messages(&vm, "games/yphz/Message.gp");
    vm.probe_mode = true;
    vm.max_steps = 25000u;

    /* Populate live battle regiments in 0x5F81:0000 for battle entries */
    vm38cd_set_unit(&vm, 0, 40u, 0u, 450u, 90u, 1u);
    vm38cd_set_unit(&vm, 1,  1u, 1u, 500u, 75u, 1u);

    static const struct { const char *name; uint32_t lin; uint8_t nargs; uint16_t a[5]; bool is_battle; } entries[] = {
        { "evt_kisegawa_check",      0x1CED8u, 0, { 0 },             false },
        { "evt_return_kyoto_check",  0x1D04Cu, 0, { 0 },             false },
        { "evt_kiyomori_death_check",0x1D150u, 0, { 0 },             false },
        { "evt_yoshinaka_kyoto_chk", 0x1D366u, 0, { 0 },             false },
        { "evt_fujikawa_check",      0x1D4EEu, 0, { 0 },             false },
        { "evt_fire_oxen_check",     0x1D58Cu, 0, { 0 },             false },
        { "evt_ichinotani_check",    0x1D61Cu, 0, { 0 },             false },
        { "evt_yashima_fan_check",   0x1D752u, 0, { 0 },             false },
        { "evt_asari_arrow_check",   0x1D832u, 0, { 0 },             false },
        { "cmd_yabusame_train",      0x330FAu, 1, { 0 },             false },
        { "cmd_shrine_pilgrimage",   0x33BF2u, 1, { 0 },             false },
        { "cmd_waka_banquet",        0x35230u, 1, { 0 },             false },
        { "cmd_develop_kaikon",      0x31E62u, 2, { 0, 0 },          false },
        { "strat_castle_tax_weight", 0x1C292u, 1, { 0 },             false },
        { "strat_monthly_clan_evt",  0x1CC3Eu, 1, { 0 },             false },
        { "strat_imperial_court",    0x21E34u, 0, { 0 },             false },
        { "strat_map_castle_scan",   0x120E4u, 2, { 0x9000, 0 },     false },
        { "strat_disaster_loop",     0x1C098u, 0, { 0 },             false },
        { "ai_officer_loyalty_eval", 0x34DFEu, 2, { 0, 254 },        false },
        { "ai_defection_eval",       0x35950u, 5, { 0, 0, 1, 2, 100 }, false },
        { "kassen_agitate_prob",      0x26FEEu, 2, { 0, 1 },          true  },
        { "kassen_field_recruit",     0x27766u, 2, { 0, 1 },          true  },
        { "kassen_supply_desertion",  0x27A0Au, 2, { 0, 1 },          true  },
        { "kassen_unit_turn_loop",    0x24CF6u, 0, { 0 },             true  },
        { "kassen_unit_march_check",  0x24B98u, 1, { 0 },             true  },
        { "kassen_ai_siege_supply",   0x27E9Cu, 1, { 0 },             true  },
        { "kassen_ai_morale_loss",    0x27F6Cu, 1, { 0 },             true  },
        { "kassen_siege_assault_eval",0x29C32u, 2, { 0, 0 },          true  },
        { "kassen_cmd_entice",        0x27226u, 1, { 0 },             true  },
        { "kassen_cmd_scatter",       0x270F2u, 1, { 0 },             true  },
    };
    const int n_entries = (int)(sizeof(entries) / sizeof(entries[0]));

    if (selftest_mode) {
        hal_video_clear(0u);
        uint32_t ret = 0u;

        /* 1. Direct 3B1A:* CRect / CBox / CWindow / 28FD:6178 live hal_video bridge test */
        uint16_t r_args[5] = { 0x9100u, 40u, 280u, 600u, 368u };
        vm38cd_call_native(&vm, 0x3B1Au, 0x001Au, r_args, 5, &ret);
        uint16_t b_args[3] = { 0x9120u, 0x9100u, 0x0017u };
        vm38cd_call_native(&vm, 0x3B1Au, 0x2782u, b_args, 3, &ret);
        uint16_t p_args[1] = { 0x9120u };
        vm38cd_call_native(&vm, 0x3B1Au, 0x291Eu, p_args, 1, &ret);

        const char *msg = "38CD LIVE SDL2 UI";
        for (size_t i = 0; msg[i] != '\0'; i++) {
            vm38cd_wr8(&vm, vm.ds, (uint16_t)(0x9180u + i), (uint8_t)msg[i]);
        }
        vm38cd_wr8(&vm, vm.ds, (uint16_t)(0x9180u + strlen(msg)), 0u);
        uint16_t m_args[2] = { 0u, 0x9180u };
        vm38cd_call_native(&vm, 0x28FDu, 0x6178u, m_args, 2, &ret);

        uint8_t *fb = hal_video_get_framebuffer();
        uint32_t fb_px = 0u;
        if (fb) {
            for (int i = 0; i < PC98_WIDTH * PC98_HEIGHT; i++) {
                if (fb[i] != 0u) fb_px++;
            }
        }
        bool ui_ok = (vm.ui_box_draws >= 1u && vm.ui_text_draws >= 1u &&
                      fb_px > 1000u && strcmp(vm.last_ui_text, msg) == 0);
        printf("[VM38CD-SDL] ui_3b1a ok=%d boxes=%u texts=%u fb_px=%u\n",
               ui_ok ? 1 : 0, (unsigned)vm.ui_box_draws, (unsigned)vm.ui_text_draws, (unsigned)fb_px);

        /* 2. Live 3B1A:0EFC -> InputState mapping test (synthetic mouse/keys) */
        inp.synthetic = true;
        inp.mouse_x = 320; inp.mouse_y = 200;
        inp.lbutton_pressed = true;
        uint16_t e_args[2] = { 0u, 0u };
        vm38cd_call_native(&vm, 0x3B1Au, 0x0EFCu, e_args, 2, &ret);
        uint16_t k_cr = vm38cd_rd16(&vm, vm.ds, 0x08AAu);

        inp.lbutton_pressed = false; inp.rbutton_pressed = true;
        vm38cd_call_native(&vm, 0x3B1Au, 0x0EFCu, e_args, 2, &ret);
        uint16_t k_esc = vm38cd_rd16(&vm, vm.ds, 0x08AAu);

        inp.rbutton_pressed = false; inp.key = YPHZ_KEY_UP;
        vm38cd_call_native(&vm, 0x3B1Au, 0x0EFCu, e_args, 2, &ret);
        uint16_t k_up = vm38cd_rd16(&vm, vm.ds, 0x08AAu);
        uint16_t mx_ds = vm38cd_rd16(&vm, vm.ds, 0x08ACu);
        uint16_t my_ds = vm38cd_rd16(&vm, vm.ds, 0x08AEu);
        inp.key = YPHZ_KEY_NONE;
        bool inp_ok = (k_cr == 0x000Du && k_esc == 0x001Bu && k_up == 0x000Bu &&
                       mx_ds == 320u && my_ds == 200u);
        printf("[VM38CD-SDL] input_0efc ok=%d cr=0x%02X esc=0x%02X up=0x%02X xy=%u,%u\n",
               inp_ok ? 1 : 0, (unsigned)k_cr, (unsigned)k_esc, (unsigned)k_up,
               (unsigned)mx_ds, (unsigned)my_ds);

        /* 3. Live Main.exe P-Code with video_enabled=true & InputState attached */
        const int live_idx[3] = { 11, 17, 21 }; /* waka_banquet, disaster_loop, field_recruit */
        int live_ok = 0;
        for (int i = 0; i < 3; i++) {
            int idx = live_idx[i];
            Vm38cdStatus st = vm38cd_call(&vm, entries[idx].lin, entries[idx].a, entries[idx].nargs, &ret);
            if (st == VM38CD_OK) live_ok++;
        }
        bool pcode_ok = (live_ok == 3 && vm.unhandled_count == 0 &&
                         vm.hal_video_ops > 0u && vm.hal_input_ops >= 3u);
        printf("[VM38CD-SDL] live_pcode ok=%d/3 vid=%u inp=%u boxes=%u unhandled=%d\n",
               live_ok, (unsigned)vm.hal_video_ops, (unsigned)vm.hal_input_ops,
               (unsigned)vm.ui_box_draws, vm.unhandled_count);
        /* 4. Live Japan Strategic Map (Mainmap.gp 1696x360) + 39 Castles 0x5C72 Overlay */
        hal_video_clear(0u);
        int drawn_c = vm38cd_draw_japan_map_overlay(japan_map, map_w, map_h, &sc, &vm, 520, 0, 32, 236);
        uint32_t map_px = 0u;
        if (fb) {
            for (int i = 32 * PC98_WIDTH; i < 268 * PC98_WIDTH; i++) {
                if (fb[i] != 0u) map_px++;
            }
        }
        bool map_ok = (japan_map != NULL && map_w == 1696 && map_h == 360 &&
                       drawn_c >= 5 && map_px > 50000u);
        printf("[VM38CD-SDL] japan_map ok=%d size=%dx%d castles=%d drawn=%d map_px=%u\n",
               map_ok ? 1 : 0, map_w, map_h, sc.num_castles, drawn_c, (unsigned)map_px);

        /* 5. Live Castle Domestic/March Command Menu Overlay & 6-Command P-Code Execution */
        int tgts[8] = {0};
        int enemy_cnt = 0;
        int tgt_cnt = vm38cd_collect_march_targets(&sc, &vm, 0, tgts, &enemy_cnt);
        int cmd_tgt = (tgt_cnt > 0) ? tgts[0] : 1;
        vm38cd_draw_castle_cmd_menu(&sc, &vm, 0, cmd_tgt, 0, tgt_cnt, 5);
        int cmd_ok_cnt = 0;
        uint32_t cmd_steps_total = 0u;
        for (int ci = 0; ci < 6; ci++) {
            uint32_t cret = 0u, cstp = 0u;
            char clog[128];
            if (vm38cd_exec_castle_cmd(&vm, &sc, 0, cmd_tgt, ci, &cret, &cstp, clog, sizeof(clog)) == VM38CD_OK) {
                cmd_ok_cnt++;
            }
            cmd_steps_total += cstp;
        }
        bool cmd_ok = (cmd_ok_cnt == 6 && cmd_steps_total > 0u && vm.unhandled_count == 0);
        if (vm.unhandled_count > 0) vm38cd_print_unhandled(&vm);
        printf("[VM38CD-SDL] castle_cmd ok=%d/6 cid=0 tgt=%d steps=%u unhandled=%d\n",
               cmd_ok_cnt, cmd_tgt, (unsigned)cmd_steps_total, vm.unhandled_count);

        /* 6. Live Target Selection + Formation Counter + Fire/Agitate + Siege Resolution */
        KassenState test_ks;
        KassenGridState test_gs;
        int bat_lord = sc.castles[0].lord_officer_id;
        kassen_begin(&test_ks, &sc, 0, cmd_tgt, bat_lord);
        kassen_grid_init(&test_gs, &test_ks);
        int test_form = KASSEN_FORM_GYORIN;
        int form_adv = vm38cd_formation_counter(test_form, vm38cd_defender_formation(&test_ks));
        vm38cd_draw_battle_modal(&sc, &vm, &test_ks, &test_gs, NULL, 3, test_form);
        uint32_t bat_steps = 0u;
        int fire_dmg = 0, agit_drop = 0;
        char bdet[96];
        {
            uint32_t s1 = 0u, s2 = 0u;
            int d_before = test_ks.def_troops;
            Vm38cdBattleDelta bd1, bd2;
            vm38cd_battle_step_vm(&vm, &sc, &test_ks, &test_gs, NULL, VM38CD_BAT_FIRE, test_form, &s1, &bd1, bdet, sizeof(bdet));
            fire_dmg = d_before - test_ks.def_troops;
            bat_steps += s1;
            int m_before = test_ks.def_morale;
            if (!test_ks.finished) {
                vm38cd_battle_step_vm(&vm, &sc, &test_ks, &test_gs, NULL, VM38CD_BAT_AGITATE, test_form, &s2, &bd2, bdet, sizeof(bdet));
                agit_drop = m_before - test_ks.def_morale;
                bat_steps += s2;
            }
        }
        int bat_guard = 0;
        int vm_takeovers = 0, vm_loss_tot = 0, vm_mor_tot = 0;
        while (!test_ks.finished && bat_guard < 30) {
            uint32_t s_step = 0u;
            Vm38cdBattleDelta bdi;
            Vm38cdBattleAction bact = (bat_guard % 2 == 0) ? VM38CD_BAT_CHARGE : VM38CD_BAT_VOLLEY;
            vm38cd_battle_step_vm(&vm, &sc, &test_ks, &test_gs, NULL, bact, test_form, &s_step, &bdi, bdet, sizeof(bdet));
            if (bdi.vm_takeover) vm_takeovers++;
            vm_loss_tot += bdi.vm_att_loss + bdi.vm_def_loss;
            vm_mor_tot  += bdi.vm_att_mor_drop + bdi.vm_def_mor_drop;
            bat_steps += s_step;
            bat_guard++;
        }
        vm38cd_draw_battle_modal(&sc, &vm, &test_ks, &test_gs, NULL, 0, test_form);
        const char *res_str = test_ks.victory ? "WIN" : (test_ks.retreated ? "RET" : "LOSE");
        bool bat_modal_ok = (tgt_cnt >= 1 && test_ks.finished && test_ks.turn >= 1 &&
                             bat_steps > 0u && vm.unhandled_count == 0);
        bool tac_ok = (form_adv == 1 && fire_dmg > 0 && agit_drop > 0 &&
                       test_gs.skill_uses >= 2 && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] battle_modal ok=%d tgts=%d turns=%d finished=%d res=%s steps=%u unhandled=%d\n",
               bat_modal_ok ? 1 : 0, tgt_cnt, test_ks.turn, test_ks.finished ? 1 : 0,
               res_str, (unsigned)bat_steps, vm.unhandled_count);
        printf("[VM38CD-SDL] battle_tactics ok=%d form_adv=%d fire_dmg=%d agit_drop=%d skills=%d unhandled=%d\n",
               tac_ok ? 1 : 0, form_adv, fire_dmg, agit_drop, test_gs.skill_uses, vm.unhandled_count);
        bool vm_dmg_ok = (vm_takeovers >= 1 && (vm_loss_tot > 0 || vm_mor_tot > 0) && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] battle_vm_takeover ok=%d takeovers=%d vm_loss=%d vm_mor=%d unhandled=%d\n",
               vm_dmg_ok ? 1 : 0, vm_takeovers, vm_loss_tot, vm_mor_tot, vm.unhandled_count);

        /* 7. Live Officer Personnel / Reward / Draft / Transfer Modal (0x556F RAM + P-Code) */
        int test_oids[32] = {0};
        int test_noff = vm38cd_collect_castle_officers(&sc, &vm, 0, test_oids);
        if (kao_data && test_noff > 0) {
            decode_officer_portrait(test_oids[0], &sc, kao_data, kao_size, officer_offsets, &cur_portrait);
        }
        vm38cd_draw_officer_modal(&sc, &vm, 0, cmd_tgt, test_oids, test_noff, 0, 0, &cur_portrait);
        int off_ok_cnt = 0;
        uint32_t off_steps = 0u;
        if (test_noff > 0) {
            for (int ai = 0; ai < 3; ai++) {
                uint32_t ostp = 0u;
                char olog[128];
                if (vm38cd_exec_officer_action(&vm, &sc, 0, cmd_tgt, test_oids[0], ai,
                                               &ostp, olog, sizeof(olog)) == VM38CD_OK) {
                    off_ok_cnt++;
                }
                off_steps += ostp;
            }
        }
        bool off_ok = (test_noff > 0 && off_ok_cnt == 3 && off_steps > 0u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] officer_panel ok=%d/3 cid=0 noff=%d steps=%u unhandled=%d\n",
               off_ok_cnt, test_noff, (unsigned)off_steps, vm.unhandled_count);

        /* 8. Live 72,076B Native Save/Load Round-Trip <-> Main.exe 0x5C72/0x556F RAM */
        Vm38cdCampaign test_camp;
        vm38cd_campaign_init(&test_camp, &vm, &sc, 0);
        uint32_t h_save = 0u, h_load = 0u;
        size_t sl_bytes = 0u;
        const char *tmp_sav = "/tmp/vm38cd_sdl_selftest.sav";
        bool sv_ok = vm38cd_quicksave(&vm, &sc, &test_camp, tmp_sav, &h_save, &sl_bytes);
        /* Mutate castle #0 in RAM to prove quickload genuinely restores RAM */
        vm38cd_castle_set_gold(&vm, 0, 123);
        bool ld_ok = sv_ok && vm38cd_quickload(&vm, &sc, &test_camp, tmp_sav, &h_load);
        remove(tmp_sav);
        bool sl_ok = (sv_ok && ld_ok && sl_bytes == 72076u && h_save == h_load && h_save != 0u);
        printf("[VM38CD-SDL] vm_saveload ok=%d bytes=%u hash=0x%08X match=%d\n",
               sl_ok ? 1 : 0, (unsigned)sl_bytes, (unsigned)h_save, (h_save == h_load) ? 1 : 0);

        /* 9. Authentic Kaodata.gp 64x80 Portrait Decode & Modal Blit */
        uint32_t kao_px = 0u;
        if (cur_portrait.pixels && cur_portrait.width > 0 && cur_portrait.height > 0) {
            int n = cur_portrait.width * cur_portrait.height;
            for (int i = 0; i < n; i++) {
                if (cur_portrait.pixels[i] != 0u) kao_px++;
            }
        }
        bool kao_ok = (kao_data != NULL && cur_portrait.width == 128 &&
                       cur_portrait.height == 160 && kao_px > 1000u);
        printf("[VM38CD-SDL] kao_portrait ok=%d oid=%d size=%dx%d px=%u\n",
               kao_ok ? 1 : 0, (test_noff > 0) ? test_oids[0] : -1,
               cur_portrait.width, cur_portrait.height, (unsigned)kao_px);

        /* 10. All 4 Historical Scenarios Live Switch + FmdrvBank OPL2 Scene BGM Routing */
        int sc_ok_cnt = 0;
        static const uint16_t exp_yr[4] = { 1180u, 1183u, 1184u, 1185u };
        for (int si = 0; si < MAX_SCENARIOS; si++) {
            if (vm38cd_switch_scenario(&vm, &sc, &test_camp, si) && test_camp.year == exp_yr[si]) {
                sc_ok_cnt++;
            }
        }
        vm38cd_switch_scenario(&vm, &sc, &test_camp, 0);
        int bgm_ok_cnt = 0;
        if (fmbank_ok) {
            if (fmdrv_player_sync_scene(&fmdrv, &fmbank, FMDRV_SCENE_MAP_AUTUMN)) bgm_ok_cnt++;
            if (fmdrv_player_sync_scene(&fmdrv, &fmbank, FMDRV_SCENE_BATTLE))     bgm_ok_cnt++;
            if (fmdrv_player_sync_scene(&fmdrv, &fmbank, FMDRV_SCENE_COUNCIL))    bgm_ok_cnt++;
        }
        bool sc_bgm_ok = (sc_ok_cnt == 4 && fmbank_ok && bgm_ok_cnt == 3);
        printf("[VM38CD-SDL] sc_bgm_switch ok=%d scenarios=%d/4 bgm_tracks=%d scenes=%d/3\n",
               sc_bgm_ok ? 1 : 0, sc_ok_cnt, fmbank.num_tracks, bgm_ok_cnt);

        /* 11. Live 0xDE SWITCH_W + CFile::Open("C:SAVEDATA.GP") + Title/10-Slot Modal Load */
        DosSaveInfo test_slots[DOS_SLOT_COUNT];
        int used_slots = vm38cd_scan_savedata_slots(test_slots);
        vm38cd_draw_title_modal(1, 0, used_slots, vm.switch_dispatches);
        vm38cd_draw_savedata_modal(test_slots, 1, "games/yphz/Savedata.gp");
        DosSaveInfo loaded_info;
        memset(&loaded_info, 0, sizeof(loaded_info));
        uint32_t sw_steps = 0u, sw_hits = 0u;
        bool sv_loaded = vm38cd_load_dos_savedata_slot(&vm, &sc, &test_camp, 1,
                                                       &loaded_info, &sw_steps, &sw_hits);
        uint16_t ds_yr = vm38cd_rd16(&vm, vm.ds, 0x396Au);
        uint16_t ds_mo = vm38cd_rd16(&vm, vm.ds, 0x3968u);
        bool title_sv_ok = (sv_loaded && sw_hits >= 1u && used_slots == 3 &&
                            test_camp.year == 1183u && test_camp.month == 1u &&
                            ds_yr == 1183u && ds_mo == 1u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] title_savedata_switch ok=%d switch_hits=%u used_slots=%d loaded=%u/%02u steps=%u unhandled=%d\n",
               title_sv_ok ? 1 : 0, (unsigned)sw_hits, used_slots,
               (unsigned)test_camp.year, (unsigned)test_camp.month,
               (unsigned)sw_steps, vm.unhandled_count);
        /* 12. Live 18A6:* New Game Scenario & Player Clan Selection Flow */
        Vm38cdFactionRow ng_rows[MAX_FACTIONS];
        vm38cd_switch_scenario(&vm, &sc, &test_camp, 1);
        int ng_nrows = vm38cd_collect_factions(&sc, ng_rows);
        vm38cd_draw_faction_modal(1, ng_rows, ng_nrows, 0, 0, 0u);
        int ng_home = -1, ng_ok_calls = 0;
        uint32_t ng_steps = 0u;
        bool ng_ran = vm38cd_run_newgame_pcode_flow(&vm, &sc, &test_camp, 1, 2,
                                                    &ng_home, &ng_steps, &ng_ok_calls);
        uint16_t a_p2[1] = { 2u }, a_p0[1] = { 0u };
        uint32_t is_p2 = 0u, is_p0 = 1u, any_p = 0u;
        vm38cd_call_native(&vm, 0x43B3u, 0x18A4u, a_p2, 1, &is_p2);
        vm38cd_call_native(&vm, 0x43B3u, 0x18A4u, a_p0, 1, &is_p0);
        vm38cd_call_native(&vm, 0x43B3u, 0x18ECu, NULL, 0, &any_p);
        bool ng_18a6_ok = (ng_ran && ng_ok_calls == 4 && ng_steps > 0u && ng_nrows >= 3 &&
                           test_camp.year == 1183u && ng_home >= 0 && ng_home < sc.num_castles &&
                           sc.castles[ng_home].faction_id == 2 &&
                           is_p2 == 1u && is_p0 == 0u && any_p == 1u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] newgame_18a6_faction ok=%d pcode=%d/4 sc=2 yr=%u fid=2 home=%d plyr=%u steps=%u unhandled=%d\n",
               ng_18a6_ok ? 1 : 0, ng_ok_calls, (unsigned)test_camp.year,
               ng_home, (unsigned)is_p2, (unsigned)ng_steps, vm.unhandled_count);

        /* 13. Independent User C:SAVEDATA.GP Real Disk Write & Round-Trip Reload (games/yphz/ untouched) */
        const char *tmp_usave = "/tmp/yphz_user_savedata_test.gp";
        remove(tmp_usave);
        remove("/tmp/yphz_user_savedata_test.gp.bak");
        uint32_t svw_steps = 0u;
        bool svw_ok = vm38cd_save_dos_savedata_slot(&vm, &sc, &test_camp, 2, 3, tmp_usave, &svw_steps);
        DosSaveInfo usave_slots[DOS_SLOT_COUNT];
        int usave_used = vm38cd_scan_savedata_slots_at(tmp_usave, usave_slots);
        DosSaveInfo rl_info;
        memset(&rl_info, 0, sizeof(rl_info));
        uint32_t rl_stp = 0u, rl_sw = 0u;
        bool rl_ok = vm38cd_load_dos_savedata_slot_at(tmp_usave, &vm, &sc, &test_camp, 3,
                                                      &rl_info, &rl_stp, &rl_sw);
        uint16_t cfile_yr = vm38cd_rd16(&vm, vm.ds, 0x9260u);
        uint8_t  cfile_mo = vm38cd_rd8(&vm, vm.ds, 0x9262u);
        vm38cd_draw_savedata_modal(usave_slots, 3, VM38CD_USER_SAVEDATA_PATH);
        bool usave_ok = (svw_ok && usave_used == 4 && usave_slots[3].used && rl_ok &&
                         test_camp.year == 1183u && cfile_yr == 1183u && cfile_mo == 6u &&
                         rl_sw >= 1u && svw_steps > 0u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] user_savedata_write ok=%d slot=4 used=%d/10 reload=%u/%02u cfile_hdr=%u/%02u steps=%u unhandled=%d\n",
               usave_ok ? 1 : 0, usave_used, (unsigned)test_camp.year, (unsigned)test_camp.month,
               (unsigned)cfile_yr, (unsigned)cfile_mo, (unsigned)svw_steps, vm.unhandled_count);
        remove(tmp_usave);
        remove("/tmp/yphz_user_savedata_test.gp.bak");

        /* 14. Player-Faction-Aware Automatic AI Monthly Turn Advancement (0x160F8 + ai_run_turn_original) */
        vm38cd_switch_scenario(&vm, &sc, &test_camp, 1);
        uint16_t pre_mo = test_camp.month;
        int ai_clans = 0, ai_acts = 0;
        uint32_t ai_steps = 0u;
        AiReport ai_rep;
        memset(&ai_rep, 0, sizeof(ai_rep));
        bool ai_ran = vm38cd_step_month_with_ai(&vm, &sc, &test_camp, 2,
                                                &ai_clans, &ai_acts, &ai_rep, &ai_steps);
        uint32_t post_p2 = 0u;
        vm38cd_call_native(&vm, 0x43B3u, 0x18A4u, a_p2, 1, &post_p2);
        bool ai_turn_ok = (ai_ran && ai_clans >= 2 && ai_acts >= ai_clans && ai_rep.domestic > 0 &&
                           test_camp.month != pre_mo && post_p2 == 1u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] ai_turn_player_skip ok=%d fid=2 ai_clans=%d ai_acts=%d dom=%d atk=%d cap=%d date=%u/%02u steps=%u unhandled=%d\n",
               ai_turn_ok ? 1 : 0, ai_clans, ai_acts,
               ai_rep.domestic, ai_rep.attacks, ai_rep.captures,
               (unsigned)test_camp.year, (unsigned)test_camp.month,
               (unsigned)ai_steps, vm.unhandled_count);

        /* 15. Historical Event Mainevt.gp CG + Live 18A6:* Event P-Code Modal */
        vm38cd_switch_scenario(&vm, &sc, &test_camp, 0);
        const HistoricalEvent *ev0 = event_at(0);
        ImageDecoded ev_cg;
        memset(&ev_cg, 0, sizeof(ev_cg));
        bool cg_ok = (ev0 != NULL && evt_pack.data != NULL && npk_decode(&evt_pack, ev0->block, &ev_cg) &&
                      ev_cg.pixels != NULL && ev_cg.width >= 128 && ev_cg.height >= 128);
        int ev_prest = 50;
        EventEffectResult ev_eff;
        memset(&ev_eff, 0, sizeof(ev_eff));
        uint32_t ev_steps = 0u;
        bool ev_ran = vm38cd_trigger_historical_event(&vm, &sc, 0, 0, &ev_prest, &ev_eff, &ev_steps);
        vm38cd_draw_event_modal(&vm, 0, &ev_cg, &ev_eff, ev_steps);
        bool evt_cg_ok = (cg_ok && ev_ran && ev_steps > 0u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] event_cg_pcode ok=%d ev=0 blk=%d cg=%dx%d eff_p=%d steps=%u unhandled=%d\n",
               evt_cg_ok ? 1 : 0, ev0 ? ev0->block : -1, ev_cg.width, ev_cg.height,
               ev_eff.d_prestige, (unsigned)ev_steps, vm.unhandled_count);
        free_decoded_image(&ev_cg);

        /* 16. Imperial Court & Diplomacy Modal (28FD:2ADFE / 21E34 / 18A6:18CDC) */
        int cd_prest = 50, cd_rank = turn_court_rank_for_prestige(cd_prest);
        uint8_t cd_rel[MAX_FACTIONS];
        for (int i = 0; i < MAX_FACTIONS; i++) cd_rel[i] = 50u;
        int cd_ok_cnt = 0;
        uint32_t cd_steps_tot = 0u;
        char cd_log[96];
        sc.castles[0].gold = 2000;
        for (int act = 0; act < 4; act++) {
            uint32_t stp = 0u;
            if (vm38cd_exec_court_diplomacy(&vm, &sc, 0, 0, 1, act,
                                            &cd_prest, &cd_rank, cd_rel,
                                            &stp, cd_log, sizeof(cd_log))) {
                cd_ok_cnt++;
            }
            cd_steps_tot += stp;
        }
        vm38cd_draw_court_modal(0, 0, sc.castles[0].gold, cd_prest, cd_rank, 1, cd_rel[1], 1);
        bool court_diplo_ok = (cd_ok_cnt == 4 && cd_prest > 50 && cd_rel[1] > 50u &&
                               cd_steps_tot > 0u && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] court_diplo_pcode ok=%d actions=%d/4 prest=%d rank=%d rel=%u steps=%u unhandled=%d\n",
               court_diplo_ok ? 1 : 0, cd_ok_cnt, cd_prest, cd_rank,
               (unsigned)cd_rel[1], (unsigned)cd_steps_tot, vm.unhandled_count);

        vm38cd_switch_scenario(&vm, &sc, &test_camp, 0);

        /* 17. Resident Main.exe Coroutine Loop (3B1A:0EFC yield + 0xDE SWITCH_W, strict probe_mode=false) */
        bool prev_probe = vm.probe_mode;
        vm.probe_mode = false;
        vm.switch_dispatches = 0u;
        vm38cd_clear_unhandled(&vm);
        uint32_t res_ret = 0u;
        Vm38cdStatus res_st = vm38cd_start_resident_entry(&vm, 0, &res_ret);
        int res_depth = vm.depth;
        uint32_t idle_before = vm.res_total_steps;
        Vm38cdStatus res_idle_st = vm38cd_resume_resident(&vm, &res_ret);
        uint32_t idle_delta = vm.res_total_steps - idle_before;
        const uint16_t res_keys[4] = { 0x000Bu, 0x000Au, 0x000Du, 0x001Bu };
        for (int rk = 0; rk < 4 && vm38cd_is_resident_active(&vm); rk++) {
            vm38cd_hal_push_key(&vm, res_keys[rk]);
            res_st = vm38cd_resume_resident(&vm, &res_ret);
        }
        vm38cd_draw_resident_modal(&vm, 0, res_st, res_ret);
        uint32_t res_yields = vm.yield_count;
        uint32_t res_resumes = vm.res_resume_count;
        uint32_t res_sw = vm.switch_dispatches;
        uint32_t res_steps = vm.res_total_steps;
        int res_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool res_loop_ok = (res_st == VM38CD_YIELD && res_idle_st == VM38CD_YIELD &&
                            idle_delta == 0u && res_depth >= 4 &&
                            res_yields >= 5u && res_resumes == 4u &&
                            res_sw >= 5u && res_steps > 450u &&
                            res_unh == 0 && !vm38cd_is_resident_active(&vm) && vm.depth == 0);
        printf("[VM38CD-SDL] resident_0efc_switch ok=%d entry=0x1E070 depth=%d yields=%u resumes=%u idle_d=%u sw=%u steps=%u unhandled=%d\n",
               res_loop_ok ? 1 : 0, res_depth, (unsigned)res_yields, (unsigned)res_resumes,
               (unsigned)idle_delta, (unsigned)res_sw, (unsigned)res_steps, res_unh);

        /* 18. Native JIS.FNT + zh_hans_table Bilingual UI Rendering (JA <-> ZH) */
        EncodingLang prev_lang = encoding_get_lang();
        const char *bi_samples[6] = {
            "源平合戦 38CD 標題",
            "C:SAVEDATA.GP 存読一覧",
            "18A6:* 棟梁選択",
            "歴史事件",
            "朝廷・外交 (28FD:2ADFE / 21E34)",
            "Main.exe 常駐主循環 (3B1A:0EFC + 0xDE)"
        };
        int bi_enc_ok = 0;
        int bi_zh_diff = 0;
        for (int bi = 0; bi < 6; bi++) {
            char sj_ja[128], sj_zh[128];
            encoding_set_lang(ENCODING_LANG_JA);
            size_t lj = encoding_utf8_to_sjis(bi_samples[bi], sj_ja, sizeof(sj_ja));
            encoding_set_lang(ENCODING_LANG_ZH);
            size_t lz = encoding_sjis_to_screen(sj_ja, sj_zh, sizeof(sj_zh));
            if (lj > 0u && lz > 0u) bi_enc_ok++;
            if (lj > 0u && lz > 0u && strcmp(sj_ja, sj_zh) != 0) bi_zh_diff++;
        }
        encoding_set_lang(ENCODING_LANG_JA);
        vm38cd_draw_title_modal(0, 0, 3, 1);
        encoding_set_lang(ENCODING_LANG_ZH);
        vm38cd_draw_title_modal(0, 0, 3, 1);
        vm38cd_draw_court_modal(0, 0, 1200, 154, 2, 1, 85, 0);
        encoding_set_lang(prev_lang);
        bool bi_ok = (jis_data != NULL && bi_enc_ok == 6 && encoding_zh_hans_count() >= 2000);
        printf("[VM38CD-SDL] bilingual_jis_zh ok=%d enc=%d/6 zh_map=%d zh_tbl=%d\n",
               bi_ok ? 1 : 0, bi_enc_ok, bi_zh_diff, encoding_zh_hans_count());

        /* 19. Resident Main.exe Real 0xDE SWITCH_W Branch Dispatch (choices 0/1/2) & 3B1A:* UI Framebuffer Replay */
        vm.probe_mode = false;
        vm38cd_clear_unhandled(&vm);
        int br_ok_cnt = 0;
        uint32_t br_ui_ops = 0u;
        int br_replay_drawn = 0;
        uint32_t br_steps[3] = { 0u, 0u, 0u };
        Vm38cdStatus br_st[3] = { VM38CD_OK, VM38CD_OK, VM38CD_OK };
        for (uint16_t ch = 0u; ch < 3u; ch++) {
            vm38cd_ui_clear_ops(&vm);
            vm.switch_dispatches = 0u;
            uint32_t bret = 0u;
            if (getenv("YPHZ_VM_TRACE")) {
                printf("--- TRACE CHOICE %u ---\n", (unsigned)ch);
                vm.trace = true;
            }
            Vm38cdStatus bst = vm38cd_start_resident_entry(&vm, 0, &bret);
            if (bst == VM38CD_YIELD) {
                vm38cd_hal_push_menu_choice(&vm, ch);
                bst = vm38cd_resume_resident(&vm, &bret);
            }
                br_st[ch] = bst;
            br_steps[ch] = vm.res_total_steps;
            br_ui_ops += (uint32_t)vm.ui_ops_count;
            br_replay_drawn += vm38cd_ui_replay_to_hal_video(&vm, 56, 196, 520, 100);
            if (ch == 1u) vm38cd_draw_resident_modal(&vm, 0, bst, bret);
            if (bst == VM38CD_OK || bst == VM38CD_YIELD) br_ok_cnt++;
            vm38cd_abort_resident(&vm);
        }
        vm.probe_mode = prev_probe;
        bool br_ui_ok = (br_ok_cnt == 3 && br_steps[1] > br_steps[0] && br_ui_ops >= 9u && br_replay_drawn >= 4 && vm.unhandled_count == 0);
        printf("[VM38CD-SDL] resident_real_branch_ui ok=%d choices=%d/3 st=%s/%s/%s steps=%u/%u/%u ui_ops=%u replay=%d unhandled=%d\n",
               br_ui_ok ? 1 : 0, br_ok_cnt,
               vm38cd_status_str(br_st[0]), vm38cd_status_str(br_st[1]), vm38cd_status_str(br_st[2]),
               (unsigned)br_steps[0], (unsigned)br_steps[1], (unsigned)br_steps[2],
               (unsigned)br_ui_ops, br_replay_drawn, vm.unhandled_count);

        /* 20. Full 0x1E070 Submenu Chains to VM38CD_OK + Map Sync:
         *     New Game (0 -> Scenario 2 (1184) -> 1:Leader Confirm -> 1:1055:508A -> 43B3:4196 -> L_565D -> OK)
         *     Load Savedata (1 -> 18A6:5C4E -> 18A6:5A9E -> 18A6:5A68 -> L_565D -> OK) */
        vm.probe_mode = false;
        vm38cd_clear_unhandled(&vm);
        vm38cd_ui_clear_ops(&vm);
        uint32_t ng_ret = 0u;
        if (getenv("YPHZ_SUB_TRACE")) { printf("--- SUBMENU NEW GAME CHAIN ---\n"); vm.trace = true; }
        Vm38cdStatus ng_st = vm38cd_start_resident_entry(&vm, 0, &ng_ret);
        int ng_stages = 0;
        const uint16_t ng_seq[4] = { 0u, 2u, 1u, 1u }; /* 0:New Game -> 2:Scenario 3 (1184) -> 1:Leader OK -> 1:1055:508A OK -> L_565D -> OK */
        for (int si = 0; si < 4 && ng_st == VM38CD_YIELD; si++) {
            vm38cd_hal_push_menu_choice(&vm, ng_seq[si]);
            ng_st = vm38cd_resume_resident(&vm, &ng_ret);
            ng_stages++;
        }
        uint32_t sub_ng_steps = vm.res_total_steps;
        int ng_ui = vm.ui_ops_count;
        int ng_unh = vm.unhandled_count;
        int sync_sc = -1, sync_fid = -1, sync_home = -1;
        bool ng_sync_ok = false;
        Vm38cdCampaign sub_camp;
        memset(&sub_camp, 0, sizeof(sub_camp));
        if (ng_st == VM38CD_OK) {
            ng_sync_ok = vm38cd_sync_resident_campaign_launch(&vm, &sc, &sub_camp, &sync_sc, &sync_fid, &sync_home);
        }
        int sync_yr = sc.year;
        vm38cd_abort_resident(&vm);

        vm38cd_clear_unhandled(&vm);
        vm38cd_ui_clear_ops(&vm);
        uint32_t ld_ret = 0u;
        Vm38cdStatus ld_st = vm38cd_start_resident_entry(&vm, 0, &ld_ret);
        if (ld_st == VM38CD_YIELD) {
            vm38cd_hal_push_menu_choice(&vm, 1u); /* 1:Load Savedata -> 18A6:5C4E -> 18A6:5A9E -> 18A6:5A68 -> L_565D -> OK */
            ld_st = vm38cd_resume_resident(&vm, &ld_ret);
        }
        uint32_t ld_steps = vm.res_total_steps;
        int ld_ui = vm.ui_ops_count;
        int ld_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool sub_chain_ok = (ng_st == VM38CD_OK && ng_stages == 4 &&
                             ng_sync_ok && sync_sc == 2 && sync_yr == 1184 && sync_fid >= 0 && sync_home >= 0 &&
                             ld_st == VM38CD_OK && sub_ng_steps > 10000u && ld_steps >= 800u &&
                             ng_unh == 0 && ld_unh == 0);
        printf("[VM38CD-SDL] resident_submenu_chains ok=%d ng=%s(%d,%ust,ui=%d,unh=%d) sync=sc%d/%d/f%d/c%d ld=%s(%ust,ui=%d,unh=%d)\n",
               sub_chain_ok ? 1 : 0,
               vm38cd_status_str(ng_st), ng_stages, (unsigned)sub_ng_steps, ng_ui, ng_unh,
               sync_sc, sync_yr, sync_fid, sync_home,
               vm38cd_status_str(ld_st), (unsigned)ld_steps, ld_ui, ld_unh);

        /* 21. End-to-End Seamless Handoff: 0x1E070 (0->2->1->1 -> OK) -> Map Sync -> 0x1EF7C Main Map Loop (YIELD @ 28FD:36AC) */
        vm.probe_mode = false;
        vm38cd_clear_unhandled(&vm);
        vm38cd_ui_clear_ops(&vm);
        uint32_t mm_ret = 0u;
        Vm38cdStatus mm_init_st = vm38cd_start_resident_entry(&vm, 0, &mm_ret);
        const uint16_t mm_seq[4] = { 0u, 2u, 1u, 1u };
        for (int si = 0; si < 4 && mm_init_st == VM38CD_YIELD; si++) {
            vm38cd_hal_push_menu_choice(&vm, mm_seq[si]);
            mm_init_st = vm38cd_resume_resident(&vm, &mm_ret);
        }
        Vm38cdCampaign mm_camp;
        memset(&mm_camp, 0, sizeof(mm_camp));
        int mm_sc = -1, mm_fid = -1, mm_home = -1;
        bool mm_sync_ok = (mm_init_st == VM38CD_OK) &&
                          vm38cd_sync_resident_campaign_launch(&vm, &sc, &mm_camp, &mm_sc, &mm_fid, &mm_home);
        Vm38cdStatus mm_st = mm_sync_ok ? vm38cd_start_resident_entry(&vm, 1, &mm_ret) : mm_init_st;
        bool mm_at_0efc = vm.yielded_at_0efc;
        uint32_t mm_idle_before = vm.res_total_steps;
        if (mm_st == VM38CD_YIELD) {
            mm_st = vm38cd_resume_resident(&vm, &mm_ret); /* 60 FPS idle tick: 0 steps */
        }
        uint32_t mm_idle_delta = vm.res_total_steps - mm_idle_before;
        int mm_resumes = 0;
        uint16_t mm_mx1 = 0u, mm_my1 = 0u, mm_mx2 = 0u, mm_my2 = 0u;
        if (mm_st == VM38CD_YIELD) {
            vm38cd_hal_push_mouse_click(&vm, 320u, 200u, 1u);
            mm_st = vm38cd_resume_resident(&vm, &mm_ret);
            mm_mx1 = vm38cd_rd16(&vm, vm.ds, 0x08ACu);
            mm_my1 = vm38cd_rd16(&vm, vm.ds, 0x08AEu);
            mm_resumes++;
        }
        if (mm_st == VM38CD_YIELD) {
            vm38cd_hal_push_mouse_click(&vm, 160u, 120u, 2u);
            mm_st = vm38cd_resume_resident(&vm, &mm_ret);
            mm_mx2 = vm38cd_rd16(&vm, vm.ds, 0x08ACu);
            mm_my2 = vm38cd_rd16(&vm, vm.ds, 0x08AEu);
            mm_resumes++;
        }
        uint32_t mm_steps = vm.res_total_steps;
        int mm_ui = vm.ui_ops_count;
        int mm_unh = vm.unhandled_count;
        int mm_depth = vm.depth;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool mm_mouse_ok = (mm_mx1 == 320u && mm_my1 == 200u && mm_mx2 == 160u && mm_my2 == 120u);
        bool mm_handoff_ok = (mm_init_st == VM38CD_OK && mm_sync_ok && mm_sc == 2 &&
                              mm_st == VM38CD_YIELD && mm_at_0efc && mm_idle_delta == 0u &&
                              mm_resumes == 2 && mm_mouse_ok && mm_steps > 5000u &&
                              mm_ui >= 6 && mm_unh == 0);
        printf("[VM38CD-SDL] resident_mainmap_handoff ok=%d chain=0x1E070->0x1EF7C sc=%d st=%s efc=%d idle_d=%u depth=%d res=%d mouse=%u,%u->%u,%u steps=%u ui=%d unh=%d\n",
               mm_handoff_ok ? 1 : 0, mm_sc, vm38cd_status_str(mm_st), mm_at_0efc ? 1 : 0,
               (unsigned)mm_idle_delta, mm_depth, mm_resumes,
               (unsigned)mm_mx1, (unsigned)mm_my1, (unsigned)mm_mx2, (unsigned)mm_my2,
               (unsigned)mm_steps, mm_ui, mm_unh);

        /* 22. Direct Map-Click -> 18A6:616C (18A6:5F9A) Castle Select + Domestic/Military Submenu */
        vm.unhandled_count = 0;
        vm38cd_ui_clear_ops(&vm);
        vm38cd_map_scenario(&vm, &sc);
        vm38cd_set_player_faction(&vm, &sc, mm_fid >= 0 ? mm_fid : 0, NULL);
        vm.probe_mode = false;
        uint32_t s22_ret = 0u;
        Vm38cdStatus s22_st = vm38cd_start_resident_entry(&vm, 1, &s22_ret);
        int s22_cid = 0;
        int s22_scroll = sc.castles[s22_cid].map_x - 200;
        if (s22_scroll < 0) s22_scroll = 0;
        int s22_px = sc.castles[s22_cid].map_x - s22_scroll;
        int s22_py = 32 + (sc.castles[s22_cid].map_y * 236) / (map_h > 0 ? map_h : 360);
        int s22_hit = vm38cd_hit_test_castle(&sc, s22_scroll, map_h > 0 ? map_h : 360, s22_px, s22_py);
        Vm38cdStatus s22_sel_st = (s22_hit >= 0)
                                      ? vm38cd_hal_strat_select_castle(&vm, (uint16_t)s22_hit,
                                                                       (uint16_t)s22_px, (uint16_t)s22_py)
                                      : VM38CD_ERR_BAD_IMAGE;
        uint16_t s22_ds91ae = vm38cd_rd16(&vm, vm.ds, 0x91AEu);
        uint16_t s22_dsmx   = vm38cd_rd16(&vm, vm.ds, 0x08ACu);
        uint16_t s22_dsmy   = vm38cd_rd16(&vm, vm.ds, 0x08AEu);
        int s22_sub_ok = 0;
        char s22_log[128];
        if (s22_hit >= 0 && s22_sel_st == VM38CD_OK) {
            if (vm38cd_exec_strat_submenu_cmd(&vm, &sc, &mm_camp, 0, 0, s22_hit, 1, mm_fid >= 0 ? mm_fid : 0, s22_log, sizeof(s22_log))) s22_sub_ok++;
            if (vm38cd_exec_strat_submenu_cmd(&vm, &sc, &mm_camp, 0, 1, s22_hit, 1, mm_fid >= 0 ? mm_fid : 0, s22_log, sizeof(s22_log))) s22_sub_ok++;
            if (vm38cd_exec_strat_submenu_cmd(&vm, &sc, &mm_camp, 1, 1, s22_hit, 1, mm_fid >= 0 ? mm_fid : 0, s22_log, sizeof(s22_log))) s22_sub_ok++;
            if (vm38cd_exec_strat_submenu_cmd(&vm, &sc, &mm_camp, 1, 2, s22_hit, 1, mm_fid >= 0 ? mm_fid : 0, s22_log, sizeof(s22_log))) s22_sub_ok++;
        }
        bool s22_still_yield = (vm38cd_is_resident_active(&vm) && vm.yielded_at_0efc);
        if (s22_st == VM38CD_YIELD) {
            vm38cd_hal_push_key(&vm, 0x000Du); /* End Turn inside 18A6:616C */
            s22_st = vm38cd_resume_resident(&vm, &s22_ret);
        }
        int s22_unh = vm.unhandled_count;
        uint32_t s22_steps = vm.res_total_steps;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool strat_sub_ok = (s22_hit == s22_cid && s22_sel_st == VM38CD_OK &&
                             s22_ds91ae == (uint16_t)s22_hit &&
                             s22_dsmx == (uint16_t)s22_px && s22_dsmy == (uint16_t)s22_py &&
                             s22_sub_ok == 4 && s22_still_yield &&
                             s22_st == VM38CD_YIELD && s22_unh == 0);
        printf("[VM38CD-SDL] resident_strat_click_submenu ok=%d hit=c%d@%d,%d ds91ae=%u sub=%d/4 parked=%d end_st=%s steps=%u unh=%d\n",
               strat_sub_ok ? 1 : 0, s22_hit, s22_px, s22_py, (unsigned)s22_ds91ae,
               s22_sub_ok, s22_still_yield ? 1 : 0, vm38cd_status_str(s22_st),
               (unsigned)s22_steps, s22_unh);

        /* 23. Authentic Message.gp LS11 Stream Decode via 28FD:3A80 -> 28FD:3950 -> 28FD:3CF2 -> DS:0x158A */
        vm.unhandled_count = 0;
        vm.probe_mode = false;
        vm.enable_switch_w = true;
        vm.enable_ret_quote = true;
        uint32_t m_bytes_before = vm.msg_bytes_read;
        uint32_t m_ret0 = 0u, m_ret1 = 0u;
        uint16_t m_a0[1] = { 0u };      /* entry 0, index 0 */
        uint16_t m_a1[1] = { 0x041Cu }; /* entry 1, index 52 (1052) */
        Vm38cdStatus m_st0 = vm38cd_call(&vm, 0x2CCC2u, m_a0, 1, &m_ret0);
        char m_s0[128];
        size_t m_len0 = 0u;
        while (m_len0 + 1u < sizeof(m_s0)) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + m_len0));
            if (ch == 0u) break;
            m_s0[m_len0++] = (char)ch;
        }
        m_s0[m_len0] = '\0';
        Vm38cdStatus m_st1 = vm38cd_call(&vm, 0x2CCC2u, m_a1, 1, &m_ret1);
        char m_s1[128];
        size_t m_len1 = 0u;
        while (m_len1 + 1u < sizeof(m_s1)) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + m_len1));
            if (ch == 0u) break;
            m_s1[m_len1++] = (char)ch;
        }
        m_s1[m_len1] = '\0';
        uint32_t m_bytes = vm.msg_bytes_read - m_bytes_before;
        int m_unh = vm.unhandled_count;
        vm.enable_switch_w = false;
        vm.enable_ret_quote = false;
        vm.probe_mode = prev_probe;
        bool msg_stream_ok = (m_st0 == VM38CD_OK && m_st1 == VM38CD_OK &&
                              m_ret0 == 0x158Au && m_ret1 == 0x158Au &&
                              m_len0 >= 4u && m_len1 >= 4u &&
                              m_bytes >= 16u && m_unh == 0);
        printf("[VM38CD-SDL] message_gp_stream_decode ok=%d st=%s/%s ret=0x%04X/0x%04X len=%u/%u bytes=%u total_rd=%u unh=%d\n",
               msg_stream_ok ? 1 : 0, vm38cd_status_str(m_st0), vm38cd_status_str(m_st1),
               (unsigned)(m_ret0 & 0xFFFFu), (unsigned)(m_ret1 & 0xFFFFu),
               (unsigned)m_len0, (unsigned)m_len1, (unsigned)m_bytes,
               (unsigned)vm.msg_bytes_read, m_unh);

        /* 24. 0x1EF7C Military Submenu Sortie/Siege -> 0x214E8 Battle Resident Loop & Seamless Return */
        vm.unhandled_count = 0;
        vm.probe_mode = false;
        vm38cd_map_scenario(&vm, &sc);
        vm38cd_set_player_faction(&vm, &sc, 0, NULL);
        uint32_t s24_ret = 0u;
        Vm38cdStatus s24_start = vm38cd_start_resident_entry(&vm, 1, &s24_ret);
        int s24_src = 0;
        (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)s24_src, 120u, 150u);
        int s24_tgts[8] = {0};
        int s24_ntgt = 0;
        for (int ci = 0; ci < sc.num_castles && s24_ntgt < 8; ci++) {
            if (ci != s24_src && scenario_are_adjacent(&sc, s24_src, ci)) {
                s24_tgts[s24_ntgt++] = ci;
            }
        }
        int s24_tgt = (s24_ntgt > 0) ? s24_tgts[0] : ((s24_src + 1) % sc.num_castles);
        KassenState s24_ks;
        KassenGridState s24_gs;
        Vm38cdStatus s24_phase_st = VM38CD_ERR_BAD_IMAGE;
        uint32_t s24_enter_steps = 0u;
        uint32_t s24_total_steps = 0u;
        char s24_log[128] = {0};
        bool s24_entered = vm38cd_enter_battle_from_strat(&vm, &sc, &s24_ks, &s24_gs,
                                                          s24_src, s24_tgt, -1, false,
                                                          &s24_phase_st, &s24_enter_steps,
                                                          s24_log, sizeof(s24_log));
        s24_total_steps += s24_enter_steps;
        int s24_turns = 0;
        while (!s24_ks.finished && s24_turns < 24) {
            uint32_t bs = 0u;
            Vm38cdBattleAction ba = (s24_turns == 0) ? VM38CD_BAT_FIRE
                                  : ((s24_turns == 1) ? VM38CD_BAT_AGITATE
                                                      : ((s24_turns % 2 == 0) ? VM38CD_BAT_CHARGE : VM38CD_BAT_VOLLEY));
            vm38cd_battle_step_vm(&vm, &sc, &s24_ks, &s24_gs, NULL, ba, KASSEN_FORM_GYORIN, &bs, NULL, s24_log, sizeof(s24_log));
            s24_total_steps += bs;
            s24_turns++;
        }
        /* Seamlessly return from battle back into 0x1EF7C resident main-map loop */
        vm38cd_map_scenario(&vm, &sc);
        Vm38cdStatus s24_ret_st = vm38cd_start_resident_entry(&vm, 1, &s24_ret);
        bool s24_efc = vm.yielded_at_0efc;
        (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)s24_src, 120u, 150u);
        int s24_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        const char *s24_res = s24_ks.victory ? "WIN" : (s24_ks.retreated ? "RET" : "LOSE");
        bool strat_bat_ok = (s24_start == VM38CD_YIELD && s24_entered &&
                             s24_phase_st == VM38CD_OK &&
                             s24_turns >= 1 && s24_ks.finished &&
                             s24_ret_st == VM38CD_YIELD && s24_efc &&
                             s24_total_steps > 500u && s24_unh == 0);
        printf("[VM38CD-SDL] resident_strat_battle_handoff ok=%d src=c%d tgt=c%d phase=0x214E8:%s turns=%d res=%s ret_st=%s efc=%d steps=%u unh=%d\n",
               strat_bat_ok ? 1 : 0, s24_src, s24_tgt, vm38cd_status_str(s24_phase_st),
               s24_turns, s24_res, vm38cd_status_str(s24_ret_st),
               s24_efc ? 1 : 0, (unsigned)s24_total_steps, s24_unh);

        /* 25. 28FD:3C7C Dynamic Control-Code Formatting (Castle/Officer/Number into Message.gp) */
        vm.unhandled_count = 0;
        vm.probe_mode = false;
        vm.enable_switch_w = true;
        vm.enable_ret_quote = true;
        uint32_t f_subs_before = vm.msg_fmt_subs;
        vm38cd_hal_set_msg_context(&vm, 0u, 0u, 1u, 150u, 200u, NULL, NULL);
        uint32_t f_r0 = 0u, f_r1 = 0u, f_r2 = 0u, f_r3 = 0u;
        uint16_t f_id0[1] = { 0u };    /* %sﾉ%sｶﾞ%u上ｶﾞﾘﾏｼﾀ */
        uint16_t f_id1[1] = { 3000u }; /* 守備側 %B2軍 対 攻撃側 %B1軍 */
        uint16_t f_id2[1] = { 3039u }; /* %B1ﾉ勇名ｶﾞ%D1ﾆﾅﾘﾏｼﾀ */
        uint16_t f_id3[1] = { 409u };  /* \x1bK / \x1bH Katakana/Hiragana switch */
        char f_b0[128] = {0}, f_b1[128] = {0}, f_b2[128] = {0}, f_b3[128] = {0};
        Vm38cdStatus f_st0 = vm38cd_call(&vm, 0x2CCC2u, f_id0, 1, &f_r0);
        for (size_t k = 0u; k + 1u < sizeof(f_b0); k++) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + k));
            f_b0[k] = (char)ch;
            if (ch == 0u) break;
        }
        Vm38cdStatus f_st1 = vm38cd_call(&vm, 0x2CCC2u, f_id1, 1, &f_r1);
        for (size_t k = 0u; k + 1u < sizeof(f_b1); k++) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + k));
            f_b1[k] = (char)ch;
            if (ch == 0u) break;
        }
        Vm38cdStatus f_st2 = vm38cd_call(&vm, 0x2CCC2u, f_id2, 1, &f_r2);
        for (size_t k = 0u; k + 1u < sizeof(f_b2); k++) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + k));
            f_b2[k] = (char)ch;
            if (ch == 0u) break;
        }
        Vm38cdStatus f_st3 = vm38cd_call(&vm, 0x2CCC2u, f_id3, 1, &f_r3);
        for (size_t k = 0u; k + 1u < sizeof(f_b3); k++) {
            uint8_t ch = vm38cd_rd8(&vm, vm.ds, (uint16_t)(0x158Au + k));
            f_b3[k] = (char)ch;
            if (ch == 0u) break;
        }
        uint32_t f_subs = vm.msg_fmt_subs - f_subs_before;
        int f_unh = vm.unhandled_count;
        vm.enable_switch_w = false;
        vm.enable_ret_quote = false;
        vm.probe_mode = prev_probe;
        /* Authentic Shift-JIS needles: 肥後国府, 源頼朝, 源義経, "150" */
        const char sj_cas0[] = { (char)0x94, (char)0xEC, (char)0x8C, (char)0xE3, 0 };
        const char sj_off0[] = { (char)0x8C, (char)0xB9, (char)0x97, (char)0x8A, (char)0x92, (char)0xA9, 0 };
        const char sj_off1[] = { (char)0x8C, (char)0xB9, (char)0x8B, (char)0x60, (char)0x8C, (char)0x6F, 0 };
        bool f_has_cas = (strstr(f_b0, sj_cas0) != NULL);
        bool f_has_off = (strstr(f_b1, sj_off0) != NULL && strstr(f_b1, sj_off1) != NULL && strstr(f_b2, sj_off0) != NULL);
        bool f_has_num = (strstr(f_b0, "150") != NULL && strstr(f_b2, "150") != NULL);
        bool f_no_raw  = (strchr(f_b0, '%') == NULL && strchr(f_b1, '%') == NULL && strchr(f_b2, '%') == NULL);
        bool msg_fmt_ok = (f_st0 == VM38CD_OK && f_st1 == VM38CD_OK && f_st2 == VM38CD_OK && f_st3 == VM38CD_OK &&
                           f_r0 == 0x158Au && f_r1 == 0x158Au && f_r2 == 0x158Au && f_r3 == 0x158Au &&
                           f_has_cas && f_has_off && f_has_num && f_no_raw &&
                           strlen(f_b3) >= 16u && f_subs >= 7u && f_unh == 0);
        printf("[VM38CD-SDL] message_gp_dynamic_fmt ok=%d cas=%d off=%d num=%d clean=%d subs=%u lens=%u/%u/%u/%u unh=%d\n",
               msg_fmt_ok ? 1 : 0, f_has_cas ? 1 : 0, f_has_off ? 1 : 0, f_has_num ? 1 : 0,
               f_no_raw ? 1 : 0, (unsigned)f_subs,
               (unsigned)strlen(f_b0), (unsigned)strlen(f_b1), (unsigned)strlen(f_b2), (unsigned)strlen(f_b3),
               f_unh);

        /* 26. AI Monthly Invasion (ai_rep.pending) -> 0x214E8 Battle Resident Loop + Message.gp Clash & Report */
        vm.unhandled_count = 0;
        vm.probe_mode = false;
        vm38cd_map_scenario(&vm, &sc);
        vm38cd_set_player_faction(&vm, &sc, 0, NULL);
        uint32_t s26_ret = 0u;
        Vm38cdStatus s26_start = vm38cd_start_resident_entry(&vm, 1, &s26_ret);
        /* Locate an adjacent enemy->player pair mirroring AiPendingBattle */
        int s26_src = 1, s26_tgt = 0;
        for (int ci = 0; ci < sc.num_castles; ci++) {
            if (sc.castles[ci].faction_id != 0) {
                for (int cj = 0; cj < sc.num_castles; cj++) {
                    if (cj != ci && sc.castles[cj].faction_id == 0 && scenario_are_adjacent(&sc, ci, cj)) {
                        s26_src = ci; s26_tgt = cj;
                        break;
                    }
                }
                if (s26_src == ci) break;
            }
        }
        int s26_off = sc.castles[s26_src].lord_officer_id;
        KassenState s26_ks;
        KassenGridState s26_gs;
        Vm38cdStatus s26_phase_st = VM38CD_ERR_BAD_IMAGE;
        uint32_t s26_steps = 0u, s26_enter_steps = 0u;
        char s26_log[128] = {0};
        bool s26_entered = vm38cd_enter_battle_from_strat(&vm, &sc, &s26_ks, &s26_gs,
                                                          s26_src, s26_tgt, s26_off, true,
                                                          &s26_phase_st, &s26_enter_steps,
                                                          s26_log, sizeof(s26_log));
        s26_steps += s26_enter_steps;
        bool s26_clash_ok = (strlen(vm.msg_last_text) >= 12u && strchr(vm.msg_last_text, '%') == NULL);
        int s26_turns = 0;
        while (!s26_ks.finished && s26_turns < 24) {
            uint32_t bs = 0u;
            Vm38cdBattleAction ba = (s26_turns == 0) ? VM38CD_BAT_FIRE
                                  : ((s26_turns % 2 == 0) ? VM38CD_BAT_CHARGE : VM38CD_BAT_VOLLEY);
            vm38cd_battle_step_vm(&vm, &sc, &s26_ks, &s26_gs, NULL, ba, KASSEN_FORM_GYORIN, &bs, NULL, s26_log, sizeof(s26_log));
            s26_steps += bs;
            s26_turns++;
        }
        vm38cd_format_battle_report_msg(&vm, &sc, &s26_ks);
        bool s26_rep_ok = (strlen(vm.msg_last_text) >= 12u && strchr(vm.msg_last_text, '%') == NULL);
        vm38cd_map_scenario(&vm, &sc);
        Vm38cdStatus s26_ret_st = vm38cd_start_resident_entry(&vm, 1, &s26_ret);
        bool s26_efc = vm.yielded_at_0efc;
        int s26_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        const char *s26_res = s26_ks.victory ? "FALL" : "HELD";
        bool ai_inv_bat_ok = (s26_start == VM38CD_YIELD && s26_entered && s26_ks.player_defends &&
                              s26_phase_st == VM38CD_OK && s26_clash_ok && s26_rep_ok &&
                              s26_turns >= 1 && s26_ks.finished &&
                              s26_ret_st == VM38CD_YIELD && s26_efc && s26_unh == 0);
        printf("[VM38CD-SDL] ai_invasion_battle_handoff ok=%d src=c%d tgt=c%d def=1 phase=0x214E8:%s clash=%d rep=%d turns=%d res=%s ret_st=%s efc=%d steps=%u unh=%d\n",
               ai_inv_bat_ok ? 1 : 0, s26_src, s26_tgt, vm38cd_status_str(s26_phase_st),
               s26_clash_ok ? 1 : 0, s26_rep_ok ? 1 : 0, s26_turns, s26_res,
               vm38cd_status_str(s26_ret_st), s26_efc ? 1 : 0, (unsigned)s26_steps, s26_unh);

        /* 27. 0x1EF7C Resident Historical Event (Mainevt.gp CG + Message.gp) & saves/Savedata.gp Round-Trip */
        vm.unhandled_count = 0;
        vm.probe_mode = false;
        vm38cd_map_scenario(&vm, &sc);
        vm38cd_set_player_faction(&vm, &sc, 0, NULL);
        uint32_t s27_ret = 0u;
        Vm38cdStatus s27_start = vm38cd_start_resident_entry(&vm, 1, &s27_ret);
        int s27_prest = 100;
        EventEffectResult s27_eff;
        memset(&s27_eff, 0, sizeof(s27_eff));
        uint32_t s27_ev_stp = 0u;
        bool s27_ev_ran = vm38cd_trigger_historical_event(&vm, &sc, 0, 0, &s27_prest, &s27_eff, &s27_ev_stp);
        ImageDecoded s27_cg;
        memset(&s27_cg, 0, sizeof(s27_cg));
        const HistoricalEvent *s27_e0 = event_at(0);
        bool s27_cg_ok = (s27_e0 && evt_pack.data && npk_decode(&evt_pack, s27_e0->block, &s27_cg) &&
                          s27_cg.width == 160 && s27_cg.height == 128);
        bool s27_msg_ok = (strlen(vm.msg_last_text) >= 12u);
        vm38cd_draw_event_modal(&vm, 0, &s27_cg, &s27_eff, s27_ev_stp);
        free_decoded_image(&s27_cg);
        /* Save & reload through saves/Savedata.gp slot 5 (idx 4), then resume 0x1EF7C cleanly */
        Vm38cdCampaign s27_camp;
        memset(&s27_camp, 0, sizeof(s27_camp));
        s27_camp.year = (uint16_t)sc.year;
        s27_camp.month = (uint8_t)sc.month;
        uint32_t s27_sv_stp = 0u, s27_ld_stp = 0u, s27_ld_sw = 0u;
        bool s27_sv_ok = vm38cd_save_dos_savedata_slot(&vm, &sc, &s27_camp, 0, 4,
                                                       VM38CD_USER_SAVEDATA_PATH, &s27_sv_stp);
        DosSaveInfo s27_linfo;
        memset(&s27_linfo, 0, sizeof(s27_linfo));
        bool s27_ld_ok = s27_sv_ok &&
                         vm38cd_load_dos_savedata_slot_at(VM38CD_USER_SAVEDATA_PATH,
                                                          &vm, &sc, &s27_camp, 4,
                                                          &s27_linfo, &s27_ld_stp, &s27_ld_sw);
        Vm38cdStatus s27_res_st = vm38cd_start_resident_entry(&vm, 1, &s27_ret);
        bool s27_efc = vm.yielded_at_0efc;
        uint16_t s27_cid = (s27_linfo.leader_castle >= 0 && s27_linfo.leader_castle < sc.num_castles)
                               ? (uint16_t)s27_linfo.leader_castle : 0u;
        (void)vm38cd_hal_strat_select_castle(&vm, s27_cid, 200u, 150u);
        uint16_t s27_ds91ae = vm38cd_rd16(&vm, vm.ds, 0x91AEu);
        int s27_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool res_ev_sv_ok = (s27_start == VM38CD_YIELD && s27_ev_ran && s27_cg_ok && s27_msg_ok &&
                             s27_sv_ok && s27_ld_ok &&
                             s27_res_st == VM38CD_YIELD && s27_efc &&
                             s27_ds91ae == s27_cid && s27_unh == 0);
        printf("[VM38CD-SDL] resident_event_savedata_loop ok=%d ev=%d cg=%d msg=%d sv=%d ld=%d ret_st=%s efc=%d ds91ae=%u unh=%d\n",
               res_ev_sv_ok ? 1 : 0, s27_ev_ran ? 1 : 0, s27_cg_ok ? 1 : 0, s27_msg_ok ? 1 : 0,
               s27_sv_ok ? 1 : 0, s27_ld_ok ? 1 : 0, vm38cd_status_str(s27_res_st),
               s27_efc ? 1 : 0, (unsigned)s27_ds91ae, s27_unh);

        /* 28. 0x1EF7C -> Officer Personnel/Reward & Court/Diplomacy -> seamless 0x1EF7C return */
        prev_probe = vm.probe_mode;
        vm.probe_mode = false;
        vm.unhandled_count = 0;
        vm38cd_map_scenario(&vm, &sc);
        uint32_t s28_ret = 0u;
        Vm38cdStatus s28_start = vm38cd_start_resident_entry(&vm, 1, &s28_ret);
        (void)vm38cd_hal_strat_select_castle(&vm, 0u, 200u, 150u);
        int s28_oids[MAX_OFFICERS];
        int s28_noff = vm38cd_collect_castle_officers(&sc, &vm, 0, s28_oids);
        int s28_oid = (s28_noff > 0) ? s28_oids[0] : 0;
        uint32_t s28_ostp = 0u;
        char s28_olog[96] = {0};
        vm.msg_last_text[0] = '\0';
        Vm38cdStatus s28_ost = vm38cd_exec_officer_action(&vm, &sc, 0, 1, s28_oid, 0, &s28_ostp, s28_olog, sizeof(s28_olog));
        bool s28_off_msg = (strlen(vm.msg_last_text) >= 12u);
        bool s28_off_ok = (s28_ost == VM38CD_OK && s28_ostp > 0u && s28_off_msg);
        /* Return to 0x1EF7C then enter Court/Diplomacy (Tribute + Goodwill Gift) */
        vm38cd_map_scenario(&vm, &sc);
        Vm38cdStatus s28_mid_st = vm38cd_start_resident_entry(&vm, 1, &s28_ret);
        int s28_prest = 50, s28_rank = 0;
        uint8_t s28_rel[MAX_FACTIONS];
        for (int i = 0; i < MAX_FACTIONS; i++) s28_rel[i] = 50u;
        uint32_t s28_cstp1 = 0u, s28_cstp2 = 0u;
        char s28_clog[96] = {0};
        vm.msg_last_text[0] = '\0';
        bool s28_crt_ok = vm38cd_exec_court_diplomacy(&vm, &sc, 0, 0, 1, 0, &s28_prest, &s28_rank, s28_rel, &s28_cstp1, s28_clog, sizeof(s28_clog))
                          && (s28_prest > 50);
        bool s28_dip_ok = vm38cd_exec_court_diplomacy(&vm, &sc, 0, 0, 1, 2, &s28_prest, &s28_rank, s28_rel, &s28_cstp2, s28_clog, sizeof(s28_clog))
                          && (s28_rel[1] > 50u);
        bool s28_crt_msg = (strlen(vm.msg_last_text) >= 12u);
        vm38cd_map_scenario(&vm, &sc);
        Vm38cdStatus s28_res_st = vm38cd_start_resident_entry(&vm, 1, &s28_ret);
        bool s28_efc = vm.yielded_at_0efc;
        (void)vm38cd_hal_strat_select_castle(&vm, 0u, 200u, 150u);
        uint16_t s28_ds91ae = vm38cd_rd16(&vm, vm.ds, 0x91AEu);
        int s28_unh = vm.unhandled_count;
        vm38cd_abort_resident(&vm);
        vm.probe_mode = prev_probe;
        bool res_crt_off_ok = (s28_start == VM38CD_YIELD && s28_mid_st == VM38CD_YIELD &&
                               s28_off_ok && s28_crt_ok && s28_dip_ok && s28_crt_msg &&
                               s28_res_st == VM38CD_YIELD && s28_efc && s28_ds91ae == 0u && s28_unh == 0);
        printf("[VM38CD-SDL] resident_court_officer_loop ok=%d off=%d crt=%d dip=%d msg=%d ret_st=%s efc=%d ds91ae=%u unh=%d\n",
               res_crt_off_ok ? 1 : 0, s28_off_ok ? 1 : 0, s28_crt_ok ? 1 : 0, s28_dip_ok ? 1 : 0,
               (s28_off_msg && s28_crt_msg) ? 1 : 0, vm38cd_status_str(s28_res_st),
               s28_efc ? 1 : 0, (unsigned)s28_ds91ae, s28_unh);

        /* 29. Resident loop OPL2 BGM routing: 0x1E070 / 4-season 0x1EF7C / event_modal / court / 0x214E8 battle+win+lose */
        bool res_bgm_ok = false;
        int s29_seasons = 0, s29_ev = -1, s29_crt = -1, s29_bat = -1, s29_win = -1, s29_lose = -1;
        int s29_dedup = 0, s29_se = 0, s29_peak = 0;
        if (fmbank_ok) {
            int s29_trk = -1;
            const char *s29_lbl = NULL;
            KassenState s29_ks;
            memset(&s29_ks, 0, sizeof(s29_ks));
            bool t_op = vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, true, 0, false, &s29_ks, false, false, false, false, 9, &s29_trk, &s29_lbl) && s29_trk == 23;
            const int smonths[4] = { 4, 7, 10, 1 };
            const int strks[4]   = { 0, 1, 2, 3 };
            for (int si = 0; si < 4; si++) {
                if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, true, 1, false, &s29_ks, false, false, false, false, smonths[si], &s29_trk, &s29_lbl) && s29_trk == strks[si]) {
                    s29_seasons++;
                }
            }
            /* Dedup check on same season (winter, month 1) */
            if (!vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, true, 1, false, &s29_ks, false, false, false, false, 1, &s29_trk, &s29_lbl)) {
                s29_dedup = 1;
            }
            if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 1, false, &s29_ks, true, false, false, false, 9, &s29_trk, &s29_lbl)) s29_ev = s29_trk;
            if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 1, false, &s29_ks, false, true, false, false, 9, &s29_trk, &s29_lbl)) s29_crt = s29_trk;
            if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &s29_ks, false, false, false, false, 9, &s29_trk, &s29_lbl)) s29_bat = s29_trk;
            int16_t s29_pcm[1024];
            fmdrv_render_samples(&fmdrv, s29_pcm, 1024);
            for (int i = 0; i < 1024; i++) {
                int a = s29_pcm[i] < 0 ? -s29_pcm[i] : s29_pcm[i];
                if (a > s29_peak) s29_peak = a;
            }
            s29_ks.finished = true; s29_ks.victory = true;
            if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &s29_ks, false, false, false, false, 9, &s29_trk, &s29_lbl)) s29_win = s29_trk;
            if (fmdrv_play_se(&fmdrv, OPL2_SE_FANFARE, true)) s29_se = 1;
            fmdrv_render_samples(&fmdrv, s29_pcm, 1024);
            for (int i = 0; i < 1024; i++) {
                int a = s29_pcm[i] < 0 ? -s29_pcm[i] : s29_pcm[i];
                if (a > s29_peak) s29_peak = a;
            }
            s29_ks.victory = false;
            if (vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &s29_ks, false, false, false, false, 9, &s29_trk, &s29_lbl)) s29_lose = s29_trk;
            bool t_ret = vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, true, 1, false, &s29_ks, false, false, false, false, 9, &s29_trk, &s29_lbl) && s29_trk == 2;
            res_bgm_ok = (t_op && s29_seasons == 4 && s29_dedup == 1 && s29_ev == 6 && s29_crt == 4 &&
                          s29_bat == 8 && s29_win == 12 && s29_lose == 13 && s29_se == 1 && s29_peak > 0 && t_ret);
        }
        printf("[VM38CD-SDL] resident_bgm_routing ok=%d seasons=%d/4 ev=%d crt=%d bat=%d win=%d lose=%d dedup=%d se=%d peak=%d\n",
               res_bgm_ok ? 1 : 0, s29_seasons, s29_ev, s29_crt, s29_bat, s29_win, s29_lose, s29_dedup, s29_se, s29_peak);

        /* 30. 0x1EF7C Campaign Ending Detection (Unification + Defeat) -> Edmusic.gp T24/T25 -> 0x1E070 Title Return */
        bool res_end_ok = false;
        int s30_unif = 0, s30_def = 0, s30_trk_u = -1, s30_trk_d = -1, s30_peak = 0, s30_unh = 0;
        int s30_cg_w = 0, s30_cg_h = 0;
        const char *s30_var = "NONE";
        Vm38cdStatus s30_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s30_sc = sc;
            for (int ci = 0; ci < s30_sc.num_castles; ci++) s30_sc.castles[ci].faction_id = 0;
            Vm38cdEndingKind s30_k1 = VM38CD_END_NONE;
            EndingEvaluation s30_ev1;
            int s30_pc1 = 0, s30_ec1 = 0;
            bool u_hit = vm38cd_check_campaign_ending(&s30_sc, 0, 1180, 9, 1185, 3,
                                                      &s30_k1, &s30_ev1, &s30_pc1, &s30_ec1);
            if (u_hit && s30_k1 == VM38CD_END_UNIFIED && s30_pc1 == s30_sc.num_castles &&
                s30_ec1 == 0 && s30_ev1.score > 0) {
                s30_unif = 1;
                s30_var = event_ending_name(s30_ev1.variant);
            }
            ImageDecoded s30_cg;
            memset(&s30_cg, 0, sizeof(s30_cg));
            if (evt_pack.data && npk_decode(&evt_pack, 4, &s30_cg)) {
                s30_cg_w = s30_cg.width;
                s30_cg_h = s30_cg.height;
            }
            vm38cd_draw_ending_modal(&vm, s30_k1, &s30_ev1, &s30_cg, 0, 1185, 3);
            free_decoded_image(&s30_cg);

            int s30_trk = -1;
            const char *s30_lbl = NULL;
            if (fmbank_ok) {
                vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_UNIFIED, false, false, 1,
                                                   false, NULL, false, false, false, false, 3, &s30_trk, &s30_lbl);
                s30_trk_u = s30_trk;
                int16_t s30_pcm[1024];
                fmdrv_render_samples(&fmdrv, s30_pcm, 1024);
                for (int i = 0; i < 1024; i++) {
                    int a = s30_pcm[i] < 0 ? -s30_pcm[i] : s30_pcm[i];
                    if (a > s30_peak) s30_peak = a;
                }
            }

            /* Defeat / faction extinction check */
            for (int ci = 0; ci < s30_sc.num_castles; ci++) s30_sc.castles[ci].faction_id = 1;
            Vm38cdEndingKind s30_k2 = VM38CD_END_NONE;
            EndingEvaluation s30_ev2;
            int s30_pc2 = 0, s30_ec2 = 0;
            bool d_hit = vm38cd_check_campaign_ending(&s30_sc, 0, 1180, 9, 1185, 3,
                                                      &s30_k2, &s30_ev2, &s30_pc2, &s30_ec2);
            if (d_hit && s30_k2 == VM38CD_END_DEFEAT && s30_pc2 == 0) s30_def = 1;
            if (fmbank_ok) {
                vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_DEFEAT, false, false, 1,
                                                   false, NULL, false, false, false, false, 3, &s30_trk, &s30_lbl);
                s30_trk_d = s30_trk;
            }

            /* Return seamlessly to 0x1E070 Title/Start Menu */
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s30_ret = 0u;
            s30_ret_st = vm38cd_start_resident_entry(&vm, 0, &s30_ret);
            s30_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;
            res_end_ok = (s30_unif == 1 && s30_def == 1 && s30_trk_u == 24 && s30_trk_d == 25 &&
                          s30_cg_w == 128 && s30_cg_h == 128 && s30_peak > 0 &&
                          s30_ret_st == VM38CD_YIELD && s30_unh == 0);
        }
        printf("[VM38CD-SDL] resident_ending_loop ok=%d unif=%d var=%s trk_u=%d def=%d trk_d=%d cg=%dx%d peak=%d ret_0x1e070=%s unh=%d\n",
               res_end_ok ? 1 : 0, s30_unif, s30_var, s30_trk_u, s30_def, s30_trk_d,
               s30_cg_w, s30_cg_h, s30_peak, vm38cd_status_str(s30_ret_st), s30_unh);

        /* 31. 9-bit Main.exe P-Code Strategic/Battle Events + CampaignChronicle inside 0x1EF7C */
        bool res_pcode_chron_ok = false;
        uint16_t s31_sbit = 0u, s31_bbit = 0u;
        int s31_mor0 = 70, s31_mor1 = 70, s31_entries = 0, s31_unh = 0;
        bool s31_msg = false, s31_efc = false;
        Vm38cdStatus s31_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s31_sc;
            (void)scenario_load("games/yphz/Sndata.gp", 0, &s31_sc); /* Scenario 0 (1180) */
            vm38cd_map_scenario(&vm, &s31_sc);
            CampaignChronicle s31_ch;
            event_chronicle_init(&s31_ch);
            event_chronicle_add(&s31_ch, 1180, 9, 0, "Campaign Begun (0x1EF7C)");
            uint16_t s31_mask = 0u;
            uint32_t s31_rng = 0x11800901u;
            s31_sbit = event_check_strategic_pcode(&s31_sc, 0, 1180, 11, 50, &s31_mask);
            if (s31_sbit != 0u) {
                event_chronicle_add(&s31_ch, 1180, 11, 0, vm38cd_pcode_event_label(s31_sbit));
            }
            /* Trigger Yashima Fan (EVT_BIT_YASHIMA_FAN: #1 Yoshitsune + #40 Nasu Yoichi vs Taira) */
            KassenState s31_ks;
            memset(&s31_ks, 0, sizeof(s31_ks));
            s31_ks.from_castle = 0;
            s31_ks.to_castle = 1;
            s31_sc.castles[0].faction_id = 0;
            s31_sc.castles[1].faction_id = 1;
            s31_sc.officers[40].is_active = true;
            s31_sc.officers[40].castle_id = 0;
            s31_sc.officers[40].faction_id = 0;
            s31_ks.attacker_officer = 1;
            s31_ks.defender_officer = -1;
            s31_ks.att_morale = s31_mor0;
            s31_ks.def_morale = 70;
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            vm.msg_last_text[0] = '\0';
            char s31_log[96] = {0};
            s31_bbit = vm38cd_eval_battle_pcode_event(&vm, &s31_sc, &s31_ks, &s31_mask, &s31_rng,
                                                      &s31_ch, 1185, 2, s31_log, sizeof(s31_log));
            s31_mor1 = s31_ks.att_morale;
            s31_msg = (strlen(vm.msg_last_text) >= 12u);
            s31_entries = s31_ch.count;
            hud_chronicle_render(&s31_ch, 0);
            uint32_t s31_ret = 0u;
            s31_ret_st = vm38cd_start_resident_entry(&vm, 1, &s31_ret);
            s31_efc = vm.yielded_at_0efc;
            s31_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;
            vm38cd_map_scenario(&vm, &sc);
            res_pcode_chron_ok = (s31_sbit == EVT_BIT_KISEGAWA && s31_bbit == EVT_BIT_YASHIMA_FAN &&
                                  s31_mor1 == 100 && s31_msg && s31_entries == 3 &&
                                  s31_ret_st == VM38CD_YIELD && s31_efc && s31_unh == 0);
        }
        printf("[VM38CD-SDL] resident_pcode_events_chronicle ok=%d strat_bit=0x%04X bat_bit=0x%04X mor=%d->%d msg=%d entries=%d ret_st=%s efc=%d unh=%d\n",
               res_pcode_chron_ok ? 1 : 0, (unsigned)s31_sbit, (unsigned)s31_bbit,
               s31_mor0, s31_mor1, s31_msg ? 1 : 0, s31_entries,
               vm38cd_status_str(s31_ret_st), s31_efc ? 1 : 0, s31_unh);

        /* 32. CampaignChronicle sidecar sync with saves/Savedata.gp Save/Load + fallback */
        bool res_chron_sync_ok = false;
        int s32_sv = 0, s32_ld = 0, s32_match = 0, s32_fb = 0, s32_unh = 0;
        bool s32_efc = false;
        Vm38cdStatus s32_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            CampaignChronicle c_src, c_dst, c_fb;
            event_chronicle_init(&c_src);
            event_chronicle_add(&c_src, 1180, 9,  0, "Campaign Begun (0x1EF7C)");
            event_chronicle_add(&c_src, 1180, 11, 0, "Kisegawa: Yoshitsune joins Yoritomo");
            event_chronicle_add(&c_src, 1185, 2,  1, "Yashima: Nasu Yoichi Shoots Fan");

            Vm38cdCampaign s32_camp;
            memset(&s32_camp, 0, sizeof(s32_camp));
            s32_camp.year = (uint16_t)sc.year;
            s32_camp.month = (uint8_t)sc.month;
            uint32_t s32_sstp = 0u, s32_lstp = 0u, s32_lsw = 0u;
            bool sv_bin = vm38cd_save_dos_savedata_slot(&vm, &sc, &s32_camp, 0, 4,
                                                        VM38CD_USER_SAVEDATA_PATH, &s32_sstp);
            bool sv_chr = sv_bin && vm38cd_chronicle_save_slot(&c_src, VM38CD_USER_SAVEDATA_PATH, 4);
            if (sv_chr) s32_sv = 1;

            DosSaveInfo s32_info;
            memset(&s32_info, 0, sizeof(s32_info));
            bool ld_bin = sv_chr && vm38cd_load_dos_savedata_slot_at(VM38CD_USER_SAVEDATA_PATH,
                                                                     &vm, &sc, &s32_camp, 4,
                                                                     &s32_info, &s32_lstp, &s32_lsw);
            event_chronicle_init(&c_dst);
            bool ld_chr = ld_bin && vm38cd_chronicle_load_slot(&c_dst, VM38CD_USER_SAVEDATA_PATH, 4,
                                                               (int)s32_camp.year, (int)s32_camp.month);
            if (ld_chr) s32_ld = 1;
            if (c_dst.count == c_src.count) {
                for (int i = 0; i < c_src.count; i++) {
                    if (c_dst.entries[i].year == c_src.entries[i].year &&
                        c_dst.entries[i].month == c_src.entries[i].month &&
                        c_dst.entries[i].kind == c_src.entries[i].kind &&
                        strcmp(c_dst.entries[i].text, c_src.entries[i].text) == 0) {
                        s32_match++;
                    }
                }
            }
            /* Fallback check when no sidecar exists */
            bool fb_ret = vm38cd_chronicle_load_slot(&c_fb, "/tmp/nonexistent_yphz_save.gp", 9, 1183, 1);
            if (!fb_ret && c_fb.count == 1 && c_fb.entries[0].year == 1183 && c_fb.entries[0].month == 1) {
                s32_fb = 1;
            }

            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s32_ret = 0u;
            s32_ret_st = vm38cd_start_resident_entry(&vm, 1, &s32_ret);
            s32_efc = vm.yielded_at_0efc;
            s32_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;
            res_chron_sync_ok = (s32_sv == 1 && s32_ld == 1 && s32_match == 3 && s32_fb == 1 &&
                                 s32_ret_st == VM38CD_YIELD && s32_efc && s32_unh == 0);
        }
        printf("[VM38CD-SDL] resident_chronicle_savedata_sync ok=%d sv=%d ld=%d match=%d/3 fb=%d ret_st=%s efc=%d unh=%d\n",
               res_chron_sync_ok ? 1 : 0, s32_sv, s32_ld, s32_match, s32_fb,
               vm38cd_status_str(s32_ret_st), s32_efc ? 1 : 0, s32_unh);

        /* 33. 0x1EF7C Officer Personnel Treasure/Heirloom Bestowal & Confiscation */
        bool res_off_tr_ok = false;
        int s33_item = -1, s33_oid = -1, s33_bsum = 0, s33_conf = 0, s33_msg = 0, s33_unh = 0;
        bool s33_efc = false;
        Vm38cdStatus s33_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s33_sc = sc;
            TreasureState s33_tr;
            treasure_init(&s33_tr, &s33_sc);
            vm38cd_map_scenario(&vm, &s33_sc);
            int s33_oids[MAX_OFFICERS];
            int s33_noff = vm38cd_collect_castle_officers(&s33_sc, &vm, 0, s33_oids);
            s33_oid = (s33_noff > 0) ? s33_oids[0] : 0;
            int s33_fid = s33_sc.officers[s33_oid].faction_id;
            if (s33_fid < 0 || s33_fid >= MAX_FACTIONS) s33_fid = 0;
            /* Ensure clan owns at least one ungranted heirloom */
            s33_tr.owner_faction[0] = s33_fid;
            s33_tr.owner_officer[0] = -1;
            CampaignChronicle s33_ch;
            event_chronicle_init(&s33_ch);
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            vm.msg_last_text[0] = '\0';
            uint32_t s33_stp = 0u;
            char s33_log[128] = {0};
            Vm38cdStatus s33_gst = vm38cd_exec_officer_treasure(&vm, &s33_sc, &s33_tr, 0, s33_oid,
                                                                &s33_ch, 1184, 9, &s33_stp, &s33_item,
                                                                s33_log, sizeof(s33_log));
            TreasureBonus s33_tb = treasure_officer_bonus(&s33_tr, s33_oid);
            s33_bsum = s33_tb.lead + s33_tb.war + s33_tb.intel + s33_tb.politics;
            s33_msg = (strlen(vm.msg_last_text) >= 12u) ? 1 : 0;
            vm38cd_draw_officer_treasure_badge(&s33_tr, &item_pack, s33_fid, s33_oid);
            if (s33_item >= 0 && treasure_confiscate(&s33_tr, &s33_sc, s33_item, s33_fid) &&
                s33_tr.owner_officer[s33_item] == -1) {
                s33_conf = 1;
            }
            uint32_t s33_ret = 0u;
            s33_ret_st = vm38cd_start_resident_entry(&vm, 1, &s33_ret);
            s33_efc = vm.yielded_at_0efc;
            s33_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;
            vm38cd_map_scenario(&vm, &sc);
            res_off_tr_ok = (s33_gst == VM38CD_OK && s33_item >= 0 && s33_bsum > 0 &&
                             s33_conf == 1 && s33_msg == 1 && s33_ch.count == 1 &&
                             s33_ret_st == VM38CD_YIELD && s33_efc && s33_unh == 0);
        }
        printf("[VM38CD-SDL] resident_officer_treasure ok=%d item=%d oid=%d bonus=%d conf=%d msg=%d ret_st=%s efc=%d unh=%d\n",
               res_off_tr_ok ? 1 : 0, s33_item, s33_oid, s33_bsum, s33_conf, s33_msg,
               vm38cd_status_str(s33_ret_st), s33_efc ? 1 : 0, s33_unh);

        /* 34. TreasureState sidecar persistence + Clan-Elimination Seizure + Mainitem.gp 64x64 icon */
        bool res_tr_persist_ok = false;
        int s34_seized = 0, s34_sv = 0, s34_ld = 0, s34_match = 0, s34_fb = 0, s34_iw = 0, s34_ih = 0, s34_unh = 0;
        bool s34_efc = false;
        Vm38cdStatus s34_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s34_sc = sc;
            TreasureState s34_tr, s34_tr2, s34_fb_tr;
            treasure_init(&s34_tr, &s34_sc);
            /* Eliminate faction 1 (transfer all faction 1 castles to faction 0) */
            for (int ci = 0; ci < s34_sc.num_castles; ci++) {
                if (s34_sc.castles[ci].faction_id == 1) s34_sc.castles[ci].faction_id = 0;
            }
            s34_tr.owner_faction[1] = 1;
            s34_tr.owner_officer[1] = -1;
            CampaignChronicle s34_ch;
            event_chronicle_init(&s34_ch);
            int s34_first = -1;
            s34_seized = vm38cd_try_seize_eliminated_clan_treasure(&s34_sc, &s34_tr, 1, 0,
                                                                   &s34_ch, 1185, 3, 0x118503u, &s34_first);
            if (vm38cd_treasure_save_slot(&s34_tr, VM38CD_USER_SAVEDATA_PATH, 4)) s34_sv = 1;
            memset(&s34_tr2, 0, sizeof(s34_tr2));
            if (s34_sv && vm38cd_treasure_load_slot(&s34_tr2, &s34_sc, VM38CD_USER_SAVEDATA_PATH, 4)) s34_ld = 1;
            for (int i = 0; i < TREASURE_COUNT; i++) {
                if (s34_tr2.owner_faction[i] == s34_tr.owner_faction[i] &&
                    s34_tr2.owner_officer[i] == s34_tr.owner_officer[i]) {
                    s34_match++;
                }
            }
            bool fb_r = vm38cd_treasure_load_slot(&s34_fb_tr, &s34_sc, "/tmp/nonexistent_yphz_tr.gp", 9);
            if (!fb_r && treasure_faction_item_count(&s34_fb_tr, 0) > 0) s34_fb = 1;

            if (item_pack.data) {
                ImageDecoded s34_ic;
                memset(&s34_ic, 0, sizeof(s34_ic));
                if (npk_decode(&item_pack, (s34_first >= 0) ? s34_first : 0, &s34_ic)) {
                    s34_iw = s34_ic.width;
                    s34_ih = s34_ic.height;
                    free_decoded_image(&s34_ic);
                }
            }
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s34_ret = 0u;
            s34_ret_st = vm38cd_start_resident_entry(&vm, 1, &s34_ret);
            s34_efc = vm.yielded_at_0efc;
            s34_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;
            res_tr_persist_ok = (s34_seized >= 1 && s34_ch.count == 1 && s34_sv == 1 && s34_ld == 1 &&
                                 s34_match == TREASURE_COUNT && s34_fb == 1 &&
                                 s34_iw == 64 && s34_ih == 64 &&
                                 s34_ret_st == VM38CD_YIELD && s34_efc && s34_unh == 0);
        }
        printf("[VM38CD-SDL] resident_treasure_seize_persist ok=%d seized=%d sv=%d ld=%d match=%d/%d fb=%d icon=%dx%d ret_st=%s efc=%d unh=%d\n",
               res_tr_persist_ok ? 1 : 0, s34_seized, s34_sv, s34_ld, s34_match, TREASURE_COUNT,
               s34_fb, s34_iw, s34_ih, vm38cd_status_str(s34_ret_st), s34_efc ? 1 : 0, s34_unh);

        /* 35. 0x214E8 Battle & Duel Treasure/Famous Horse Modifiers (Charge + Duel Blade + Horse Safe Retreat) */
        bool res_tr_bat_ok = false;
        int s35_chg_base = 0, s35_chg_tr = 0, s35_duel_w = 0, s35_duel_d0 = 0, s35_duel_d1 = 0;
        int s35_ret_plain = -1, s35_ret_horse = -1, s35_war_rest = 0, s35_unh = 0;
        bool s35_efc = false;
        Vm38cdStatus s35_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s35_sc_a = sc, s35_sc_b = sc;
            int s35_src = 0, s35_tgt = 1;
            int s35_att = s35_sc_a.castles[s35_src].lord_officer_id;
            int s35_def = s35_sc_a.castles[s35_tgt].lord_officer_id;
            if (s35_att < 0) s35_att = 0;
            if (s35_def < 0 || s35_def == s35_att) s35_def = (s35_att + 1) % s35_sc_a.num_officers;
            int s35_att_fid = s35_sc_a.officers[s35_att].faction_id;
            /* Equalize base war=60 to isolate blade duel bonus cleanly */
            s35_sc_a.officers[s35_att].war = 60u;
            s35_sc_a.officers[s35_def].war = 60u;
            s35_sc_b.officers[s35_att].war = 60u;
            s35_sc_b.officers[s35_def].war = 60u;

            TreasureState s35_tr_empty, s35_tr_full;
            treasure_init(&s35_tr_empty, &s35_sc_a);
            treasure_init(&s35_tr_full, &s35_sc_b);
            /* Equip 草薙剣 (item 2, war+9 lead+5) + 名馬磨墨 (item 18, lead+7 war+4) on attacker */
            s35_tr_full.owner_faction[2] = s35_att_fid;
            s35_tr_full.owner_officer[2] = s35_att;
            s35_tr_full.owner_faction[TREASURE_ITEM_HORSE_SURUSUMI] = s35_att_fid;
            s35_tr_full.owner_officer[TREASURE_ITEM_HORSE_SURUSUMI] = s35_att;
            TreasureBattleMod s35_tm = treasure_officer_battle_mod(&s35_tr_full, s35_att);
            s35_duel_w = s35_tm.duel_war_bonus;

            /* (a) CHARGE comparison with identical seed */
            KassenState ks_c0, ks_c1;
            KassenGridState gs_c0, gs_c1;
            char det35[96] = {0};
            kassen_begin(&ks_c0, &s35_sc_a, s35_src, s35_tgt, s35_att);
            ks_c0.defender_officer = s35_def;
            ks_c0.att_troops = 5000; ks_c0.def_troops = 5000; ks_c0.defense = 300; ks_c0.rng = 0x11851185u;
            ks_c1 = ks_c0;
            kassen_grid_init(&gs_c0, &ks_c0);
            kassen_grid_init(&gs_c1, &ks_c1);
            vm38cd_battle_step_vm(&vm, &s35_sc_a, &ks_c0, &gs_c0, &s35_tr_empty, VM38CD_BAT_CHARGE, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            vm38cd_battle_step_vm(&vm, &s35_sc_b, &ks_c1, &gs_c1, &s35_tr_full,  VM38CD_BAT_CHARGE, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            s35_chg_base = ks_c0.last_def_loss;
            s35_chg_tr   = ks_c1.last_def_loss;

            /* (b) DUEL comparison with identical seed (blade boosts war + restores base war) */
            KassenState ks_d0, ks_d1;
            kassen_begin(&ks_d0, &s35_sc_a, s35_src, s35_tgt, s35_att);
            ks_d0.defender_officer = s35_def;
            ks_d0.att_troops = 1200; ks_d0.def_troops = 1200; ks_d0.defense = 300; ks_d0.rng = 0x00001234u;
            ks_d1 = ks_d0;
            vm38cd_battle_step_vm(&vm, &s35_sc_a, &ks_d0, NULL, &s35_tr_empty, VM38CD_BAT_DUEL, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            vm38cd_battle_step_vm(&vm, &s35_sc_b, &ks_d1, NULL, &s35_tr_full,  VM38CD_BAT_DUEL, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            s35_duel_d0 = ks_d0.last_def_loss;
            s35_duel_d1 = ks_d1.last_def_loss;
            s35_war_rest = (s35_sc_b.officers[s35_att].war == 60u && s35_sc_b.officers[s35_def].war == 60u) ? 1 : 0;

            /* (c) RETREAT comparison: plain pursuit casualties vs 名馬磨墨 zero-loss escape */
            KassenState ks_r0, ks_r1;
            kassen_begin(&ks_r0, &s35_sc_a, s35_src, s35_tgt, s35_att);
            ks_r0.defender_officer = s35_def;
            ks_r0.att_troops = 1000; ks_r0.def_troops = 1000; ks_r0.defense = 300; ks_r0.rng = 0x22223333u;
            ks_r1 = ks_r0;
            vm38cd_battle_step_vm(&vm, &s35_sc_a, &ks_r0, NULL, &s35_tr_empty, VM38CD_BAT_RETREAT, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            vm38cd_battle_step_vm(&vm, &s35_sc_b, &ks_r1, NULL, &s35_tr_full,  VM38CD_BAT_RETREAT, KASSEN_FORM_GYORIN, NULL, NULL, det35, sizeof(det35));
            s35_ret_plain = ks_r0.last_att_loss;
            s35_ret_horse = ks_r1.last_att_loss;

            /* Render battle modal with heirloom badge & verify clean 0x1EF7C return */
            vm38cd_draw_battle_modal(&s35_sc_b, &vm, &ks_c1, &gs_c1, &s35_tr_full, 0, KASSEN_FORM_GYORIN);
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s35_ret = 0u;
            s35_ret_st = vm38cd_start_resident_entry(&vm, 1, &s35_ret);
            s35_efc = vm.yielded_at_0efc;
            s35_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_tr_bat_ok = (s35_chg_tr > s35_chg_base &&
                             s35_duel_w >= 13 &&
                             s35_duel_d1 > s35_duel_d0 &&
                             s35_war_rest == 1 &&
                             s35_ret_plain > 0 && s35_ret_horse == 0 &&
                             s35_ret_st == VM38CD_YIELD && s35_efc && s35_unh == 0);
        }
        printf("[VM38CD-SDL] resident_treasure_battle_duel_mod ok=%d chg=%d>%d duel_w=+%d duel_d=%d>%d ret=%d->%d war_rest=%d ret_st=%s efc=%d unh=%d\n",
               res_tr_bat_ok ? 1 : 0, s35_chg_tr, s35_chg_base, s35_duel_w, s35_duel_d1, s35_duel_d0,
               s35_ret_plain, s35_ret_horse, s35_war_rest,
               vm38cd_status_str(s35_ret_st), s35_efc ? 1 : 0, s35_unh);

        /* 36. 0x214E8 Interactive Duel Close-Up (Hkumi.gp / Hikback.gp / Hikuchi.gp 4-Branch + Track 10 BGM) */
        bool res_duel_ui_ok = false;
        int s36_hkw = 0, s36_hkh = 0, s36_hbw = 0, s36_hbh = 0, s36_hcnt = 0;
        int s36_f0 = -1, s36_f1 = -1, s36_f2 = -1, s36_f3 = -1;
        int s36_ex = 0, s36_win = -1, s36_war_rest = 0, s36_trk_d = -1, s36_trk_b = -1, s36_unh = 0;
        bool s36_efc = false;
        Vm38cdStatus s36_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            if (hkumi_pack.data && hkumi_pack.count > 0) {
                ImageDecoded im;
                memset(&im, 0, sizeof(im));
                if (npk_decode(&hkumi_pack, 0, &im)) {
                    s36_hkw = im.width; s36_hkh = im.height;
                    free_decoded_image(&im);
                }
            }
            if (hikback_pack.data && hikback_pack.count > 0) {
                ImageDecoded im;
                memset(&im, 0, sizeof(im));
                if (npk_decode(&hikback_pack, 0, &im)) {
                    s36_hbw = im.width; s36_hbh = im.height;
                    free_decoded_image(&im);
                }
            }
            s36_hcnt = hikuchi_bank.count;
            if (s36_hcnt > 0) {
                s36_f0 = kassen_duel_anim_frame(KASSEN_DUEL_MELEE,   0u, s36_hcnt);
                s36_f1 = kassen_duel_anim_frame(KASSEN_DUEL_ARCHERY, 0u, s36_hcnt);
                s36_f2 = kassen_duel_anim_frame(KASSEN_DUEL_SPECIAL, 0u, s36_hcnt);
                s36_f3 = kassen_duel_anim_frame(KASSEN_DUEL_GUARD,   0u, s36_hcnt);
            }

            Scenario s36_sc = sc;
            int s36_att = s36_sc.castles[0].lord_officer_id;
            int s36_def = s36_sc.castles[1].lord_officer_id;
            if (s36_att < 0) s36_att = 0;
            if (s36_def < 0 || s36_def == s36_att) s36_def = (s36_att + 1) % s36_sc.num_officers;
            uint8_t s36_orig_aw = s36_sc.officers[s36_att].war;
            uint8_t s36_orig_dw = s36_sc.officers[s36_def].war;
            TreasureState s36_tr;
            treasure_init(&s36_tr, &s36_sc);
            s36_tr.owner_faction[2] = s36_sc.officers[s36_att].faction_id;
            s36_tr.owner_officer[2] = s36_att; /* 草薙剣 */

            KassenState s36_ks;
            KassenDuelState s36_ds;
            kassen_begin(&s36_ks, &s36_sc, 0, 1, s36_att);
            s36_ks.defender_officer = s36_def;
            s36_ks.att_troops = 1000; s36_ks.def_troops = 1000; s36_ks.att_morale = 80; s36_ks.def_morale = 80; s36_ks.defense = 300;
            kassen_duel_init(&s36_ds, KASSEN_DUEL_MELEE);
            s36_ks.duel_active = true;
            s36_ks.duel_bg = 0;

            /* Verify OPL2 BGM routes to Track 10 during active duel close-up */
            if (fmbank_ok) {
                int t_cur = -1; const char *t_lbl = NULL;
                vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 1,
                                                   true, &s36_ks, false, false, false, false, 9,
                                                   &t_cur, &t_lbl);
                s36_trk_d = t_cur;
            }

            /* Run interactive 4-branch exchanges (MELEE -> ARCHERY -> SPECIAL) and render both backdrops */
            const KassenDuelBranch seq[3] = { KASSEN_DUEL_MELEE, KASSEN_DUEL_ARCHERY, KASSEN_DUEL_SPECIAL };
            char d36[96] = {0};
            for (int e = 0; e < 3 && s36_ds.winner < 0; e++) {
                s36_ks.duel_bg = (e & 1);
                vm38cd_duel_exchange_vm(&vm, &s36_sc, &s36_ks, &s36_ds, &s36_tr, seq[e], NULL, d36, sizeof(d36));
                vm38cd_draw_duel_modal(&s36_sc, &s36_ks, &s36_ds, &s36_tr,
                                       &hkumi_pack, &hikback_pack, &hikuchi_bank, (int)seq[e], (uint32_t)(e * 4));
            }
            s36_ex = s36_ds.exchange;
            s36_win = s36_ds.winner;
            s36_war_rest = (s36_sc.officers[s36_att].war == s36_orig_aw &&
                            s36_sc.officers[s36_def].war == s36_orig_dw) ? 1 : 0;

            /* Close duel_modal -> verify BGM returns to Track 8 (BATTLE) and 0x1EF7C resumes cleanly */
            s36_ks.duel_active = false;
            if (fmbank_ok) {
                int t_cur = s36_trk_d; const char *t_lbl = NULL;
                vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 1,
                                                   true, &s36_ks, false, false, false, false, 9,
                                                   &t_cur, &t_lbl);
                s36_trk_b = t_cur;
            }
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s36_ret = 0u;
            s36_ret_st = vm38cd_start_resident_entry(&vm, 1, &s36_ret);
            s36_efc = vm.yielded_at_0efc;
            s36_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            bool f_distinct = (s36_f0 >= 0 && s36_f1 > s36_f0 && s36_f2 > s36_f1 && s36_f3 > s36_f2);
            res_duel_ui_ok = (s36_hkw > 0 && s36_hkh > 0 && s36_hbw > 0 && s36_hbh > 0 &&
                              s36_hcnt >= 36 && f_distinct &&
                              s36_ex >= 2 && s36_win >= 0 && s36_war_rest == 1 &&
                              s36_trk_d == 10 && s36_trk_b == 8 &&
                              s36_ret_st == VM38CD_YIELD && s36_efc && s36_unh == 0);
        }
        printf("[VM38CD-SDL] resident_duel_closeup_branches ok=%d hkumi=%dx%d hikback=%dx%d frames=%d(%d,%d,%d,%d) ex=%d win=%d war_rest=%d bgm=%d->%d ret_st=%s efc=%d unh=%d\n",
               res_duel_ui_ok ? 1 : 0, s36_hkw, s36_hkh, s36_hbw, s36_hbh, s36_hcnt,
               s36_f0, s36_f1, s36_f2, s36_f3, s36_ex, s36_win, s36_war_rest,
               s36_trk_d, s36_trk_b, vm38cd_status_str(s36_ret_st), s36_efc ? 1 : 0, s36_unh);

        /* 37. 0x214E8 Post-Siege Prisoner Disposition (Recruit / Release / Execute + Kaodata Portrait + Chronicle) */
        bool res_pow_ok = false;
        int s37_ref = 0, s37_rec = 0, s37_rel_p = 0, s37_exe_p = 0, s37_chr = 0, s37_msg = 0, s37_unh = 0;
        bool s37_efc = false;
        Vm38cdStatus s37_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s37_sc = sc;
            int s37_cid = 1;
            int s37_oid = s37_sc.castles[s37_cid].lord_officer_id;
            if (s37_oid < 0 || s37_oid >= s37_sc.num_officers) s37_oid = 1;
            int s37_prest = 100, s37_rank = 0;
            CampaignChronicle s37_ch;
            event_chronicle_init(&s37_ch);
            char plog[96] = {0};

            /* (a) High loyalty (>=92) refuses recruit */
            s37_sc.officers[s37_oid].loyalty = 95u;
            bool r_ref = vm38cd_exec_prisoner_action(&vm, &s37_sc, 0, s37_cid, s37_oid,
                                                     KASSEN_POW_RECRUIT, &s37_prest, &s37_rank,
                                                     &s37_ch, 1182, 4, plog, sizeof(plog));
            if (!r_ref) s37_ref = 1;

            /* (b) Lower loyalty (<92) recruits into player faction 0 at captured castle */
            s37_sc.officers[s37_oid].loyalty = 70u;
            bool r_rec = vm38cd_exec_prisoner_action(&vm, &s37_sc, 0, s37_cid, s37_oid,
                                                     KASSEN_POW_RECRUIT, &s37_prest, &s37_rank,
                                                     &s37_ch, 1182, 4, plog, sizeof(plog));
            if (r_rec && s37_sc.officers[s37_oid].faction_id == 0 &&
                s37_sc.officers[s37_oid].castle_id == s37_cid &&
                s37_sc.officers[s37_oid].loyalty == 60u) {
                s37_rec = 1;
            }
            if (vm.msg_last_text[0] != '\0') s37_msg = 1;

            /* (c) Release (+10 prestige) & Execute (-15 prestige, inactive) */
            bool r_rel = vm38cd_exec_prisoner_action(&vm, &s37_sc, 0, s37_cid, s37_oid,
                                                     KASSEN_POW_RELEASE, &s37_prest, &s37_rank,
                                                     &s37_ch, 1182, 4, plog, sizeof(plog));
            if (r_rel) s37_rel_p = s37_prest;
            bool r_exe = vm38cd_exec_prisoner_action(&vm, &s37_sc, 0, s37_cid, s37_oid,
                                                     KASSEN_POW_EXECUTE, &s37_prest, &s37_rank,
                                                     &s37_ch, 1182, 4, plog, sizeof(plog));
            if (r_exe && !s37_sc.officers[s37_oid].is_active && s37_sc.officers[s37_oid].castle_id == -1) {
                s37_exe_p = s37_prest;
            }
            s37_chr = s37_ch.count;

            /* Render prisoner modal with portrait & verify clean 0x1EF7C resume */
            if (kao_data) {
                decode_officer_portrait(s37_oid, &s37_sc, kao_data, kao_size, officer_offsets, &cur_portrait);
            }
            vm38cd_draw_pow_modal(&s37_sc, &vm, s37_cid, s37_oid, 0, true, s37_prest, &cur_portrait, plog);

            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s37_ret = 0u;
            s37_ret_st = vm38cd_start_resident_entry(&vm, 1, &s37_ret);
            s37_efc = vm.yielded_at_0efc;
            s37_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_pow_ok = (s37_ref == 1 && s37_rec == 1 &&
                          s37_rel_p == 110 && s37_exe_p == 95 &&
                          s37_chr == 3 && s37_msg == 1 &&
                          s37_ret_st == VM38CD_YIELD && s37_efc && s37_unh == 0);
        }
        printf("[VM38CD-SDL] resident_prisoner_disposition ok=%d ref=%d rec=%d prest=%d->%d chron=%d msg=%d ret_st=%s efc=%d unh=%d\n",
               res_pow_ok ? 1 : 0, s37_ref, s37_rec, s37_rel_p, s37_exe_p, s37_chr, s37_msg,
               vm38cd_status_str(s37_ret_st), s37_efc ? 1 : 0, s37_unh);

        /* 38. 0x214E8 Three-Stage Siege Progression (Outer Wall -> Gate -> Inner Keep: SE + Message.gp + Gauge) */
        bool res_stg_ok = false;
        int s38_tr = 0, s38_se1 = -1, s38_se2 = -1, s38_mor_d = 0, s38_msg = 0, s38_chr = 0, s38_unh = 0;
        bool s38_efc = false;
        Vm38cdStatus s38_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario s38_sc = sc;
            KassenState s38_ks;
            KassenGridState s38_gs;
            CampaignChronicle s38_ch;
            event_chronicle_init(&s38_ch);
            int s38_att = s38_sc.castles[0].lord_officer_id;
            if (s38_att < 0) s38_att = 0;
            kassen_begin(&s38_ks, &s38_sc, 0, 1, s38_att);
            s38_ks.initial_defense = 300;
            s38_ks.defense = 300;
            s38_ks.siege_stage = KASSEN_STAGE_OUTER_WALL;
            s38_ks.stage_transitions = 0;
            s38_ks.def_morale = 60;
            kassen_grid_init(&s38_gs, &s38_ks);

            char slog[96] = {0};
            /* Stage 0 -> 1 (60% <= 66%: CASTLE-GATE) */
            int ps0 = s38_ks.siege_stage;
            s38_ks.defense = 180;
            kassen_siege_stage_eval(&s38_ks);
            s38_se1 = vm38cd_handle_siege_stage_transition(&vm, &s38_sc, &s38_ks, ps0,
                                                           fmbank_ok ? &fmdrv : NULL, false,
                                                           &s38_ch, 1182, 5, slog, sizeof(slog));
            vm38cd_draw_battle_modal(&s38_sc, &vm, &s38_ks, &s38_gs, NULL, 0, KASSEN_FORM_GYORIN);

            /* Stage 1 -> 2 (26% <= 33%: INNER-KEEP, DEF MOR +10) */
            int ps1 = s38_ks.siege_stage;
            int mor_before = s38_ks.def_morale;
            s38_ks.defense = 80;
            kassen_siege_stage_eval(&s38_ks);
            s38_mor_d = s38_ks.def_morale - mor_before;
            s38_se2 = vm38cd_handle_siege_stage_transition(&vm, &s38_sc, &s38_ks, ps1,
                                                           fmbank_ok ? &fmdrv : NULL, false,
                                                           &s38_ch, 1182, 5, slog, sizeof(slog));
            if (vm.msg_last_text[0] != '\0') s38_msg = 1;
            vm38cd_draw_battle_modal(&s38_sc, &vm, &s38_ks, &s38_gs, NULL, 0, KASSEN_FORM_GYORIN);
            s38_tr = s38_ks.stage_transitions;
            s38_chr = s38_ch.count;

            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s38_ret = 0u;
            s38_ret_st = vm38cd_start_resident_entry(&vm, 1, &s38_ret);
            s38_efc = vm.yielded_at_0efc;
            s38_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_stg_ok = (s38_tr == 2 && s38_se1 == (int)OPL2_SE_HORN && s38_se2 == (int)OPL2_SE_FANFARE &&
                          s38_mor_d == 10 && s38_msg == 1 && s38_chr == 2 &&
                          s38_ret_st == VM38CD_YIELD && s38_efc && s38_unh == 0);
        }
        printf("[VM38CD-SDL] resident_siege_three_stage_hud ok=%d trans=%d se=%d->%d mor=+%d msg=%d chron=%d ret_st=%s efc=%d unh=%d\n",
               res_stg_ok ? 1 : 0, s38_tr, s38_se1, s38_se2, s38_mor_d, s38_msg, s38_chr,
               vm38cd_status_str(s38_ret_st), s38_efc ? 1 : 0, s38_unh);

        /* 39. 0x1EF7C Real-Time Army March & Naval Route Visualization on Mainmap.gp */
        bool res_march_ok = false;
        int s39_land = 0, s39_naval = 0, s39_drawn = 0, s39_moved = 0, s39_unh = 0;
        bool s39_efc = false;
        Vm38cdStatus s39_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            int sample_naval_a = -1, sample_naval_b = -1;
            int sample_land_a = -1, sample_land_b = -1;
            for (int a = 0; a < sc.num_castles; a++) {
                for (int ci = 0; ci < sc.castles[a].num_conns && ci < 8; ci++) {
                    int b = sc.castles[a].conns[ci];
                    if (b <= a || b >= sc.num_castles) continue;
                    bool nv = vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, a, b, NULL);
                    if (nv) {
                        s39_naval++;
                        if (sample_naval_a < 0) { sample_naval_a = a; sample_naval_b = b; }
                    } else {
                        s39_land++;
                        if (sample_land_a < 0) { sample_land_a = a; sample_land_b = b; }
                    }
                }
            }
            if (sample_naval_a >= 0 && sample_land_a >= 0 && japan_map) {
                int s39_scroll = sc.castles[sample_naval_a].map_x - 200;
                if (s39_scroll < 0) s39_scroll = 0;
                if (s39_scroll > map_w - PC98_WIDTH) s39_scroll = map_w - PC98_WIDTH;
                int s39_tgts[2] = { sample_naval_b, sample_land_b };
                Vm38cdMapMarch s39_m[1];
                s39_m[0].from_cid = sample_land_a;
                s39_m[0].to_cid = sample_land_b;
                s39_m[0].faction_id = 1;
                s39_m[0].troops = 800;
                s39_m[0].is_naval = false;
                s39_m[0].is_enemy = true;
                s39_m[0].ttl = 60;
                int tx0 = 0, ty0 = 0, tx1 = 0, ty1 = 0;
                (void)vm38cd_draw_japan_map_overlay(japan_map, map_w, map_h, &sc, &vm, s39_scroll, sample_naval_a, 32, 236);
                s39_drawn = vm38cd_draw_map_routes_and_armies(japan_map, map_w, map_h, &sc, &vm,
                                                              s39_scroll, sample_naval_a,
                                                              s39_tgts, 2, sample_naval_b,
                                                              s39_m, 1, 8u, false, &tx0, &ty0);
                (void)vm38cd_draw_map_routes_and_armies(japan_map, map_w, map_h, &sc, &vm,
                                                        s39_scroll, sample_naval_a,
                                                        s39_tgts, 2, sample_naval_b,
                                                        s39_m, 1, 24u, false, &tx1, &ty1);
                if (tx1 != tx0 || ty1 != ty0) s39_moved = 1;
            }
            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s39_ret = 0u;
            s39_ret_st = vm38cd_start_resident_entry(&vm, 1, &s39_ret);
            s39_efc = vm.yielded_at_0efc;
            s39_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_march_ok = (s39_land > 0 && s39_naval > 0 && s39_drawn >= 3 &&
                            s39_moved == 1 && s39_ret_st == VM38CD_YIELD && s39_efc && s39_unh == 0);
        }
        printf("[VM38CD-SDL] resident_map_march_naval_routes ok=%d land=%d naval=%d drawn=%d moved=%d ret_st=%s efc=%d unh=%d\n",
               res_march_ok ? 1 : 0, s39_land, s39_naval, s39_drawn, s39_moved,
               vm38cd_status_str(s39_ret_st), s39_efc ? 1 : 0, s39_unh);

        /* 40. Verify naval route -> 0x214E8 sea-battle auto-terrain, Taira Suigun +20% bonus & fire-ship HUD */
        bool res_naval_bat_ok = false;
        int s40_bg = 0, s40_units = 0, s40_mor0 = 0, s40_mor1 = 0;
        int s40_land_chg = 0, s40_sea_chg = 0, s40_fship = 0, s40_unh = 0;
        bool s40_efc = false, s40_fship_tag = false;
        Vm38cdStatus s40_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            int nv_a = -1, nv_b = -1;
            for (int a = 0; a < sc.num_castles && nv_a < 0; a++) {
                for (int ci = 0; ci < sc.castles[a].num_conns && ci < 8; ci++) {
                    int b = sc.castles[a].conns[ci];
                    if (b <= a || b >= sc.num_castles) continue;
                    if (vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, a, b, NULL)) {
                        nv_a = a; nv_b = b; break;
                    }
                }
            }
            if (nv_a >= 0 && nv_b >= 0) {
                Scenario sc_land = sc, sc_sea = sc;
                sc_land.castles[nv_a].faction_id = 0; sc_land.castles[nv_b].faction_id = 2;
                sc_land.castles[nv_a].troops = 5000;  sc_land.castles[nv_b].troops = 5000;
                sc_land.castles[nv_b].defense = 100;
                sc_sea.castles[nv_a].faction_id = 1;  sc_sea.castles[nv_b].faction_id = 2;
                sc_sea.castles[nv_a].troops = 5000;   sc_sea.castles[nv_b].troops = 5000;
                sc_sea.castles[nv_b].defense = 100;

                KassenState ks_l, ks_s, ks_f;
                KassenGridState gs_l, gs_s, gs_f;
                kassen_begin(&ks_l, &sc_land, nv_a, nv_b, 0);
                kassen_grid_init(&gs_l, &ks_l);
                ks_l.att_troops = 5000; ks_l.def_troops = 5000; ks_l.att_morale = 70; ks_l.def_morale = 70;

                kassen_begin(&ks_s, &sc_sea, nv_a, nv_b, 0);
                kassen_grid_init(&gs_s, &ks_s);
                ks_s.att_troops = 5000; ks_s.def_troops = 5000; ks_s.att_morale = 70; ks_s.def_morale = 70;
                s40_mor0 = ks_s.att_morale;
                char nv_hint[96] = {0};
                (void)vm38cd_apply_naval_battle_setup(&ks_s, &gs_s, &sc_sea, true, nv_hint, sizeof(nv_hint));
                s40_bg = ks_s.bg;
                s40_mor1 = ks_s.att_morale;
                for (int u = 0; u < KASSEN_GRID_MAX_UNITS; u++) {
                    if (gs_s.units[u].naval) s40_units++;
                }

                ks_f = ks_s;
                gs_f = gs_s;

                char det_l[96] = {0}, det_s[96] = {0}, det_f[96] = {0};
                vm38cd_battle_step_vm(&vm, &sc_land, &ks_l, &gs_l, NULL, VM38CD_BAT_CHARGE, KASSEN_FORM_GYORIN, NULL, NULL, det_l, sizeof(det_l));
                vm38cd_battle_step_vm(&vm, &sc_sea,  &ks_s, &gs_s, NULL, VM38CD_BAT_CHARGE, KASSEN_FORM_GYORIN, NULL, NULL, det_s, sizeof(det_s));
                s40_land_chg = ks_l.last_def_loss;
                s40_sea_chg  = ks_s.last_def_loss;

                vm38cd_battle_step_vm(&vm, &sc_sea, &ks_f, &gs_f, NULL, VM38CD_BAT_FIRE, KASSEN_FORM_GYORIN, NULL, NULL, det_f, sizeof(det_f));
                s40_fship = ks_f.last_def_loss;
                s40_fship_tag = (strstr(det_f, "FSHIP") != NULL);

                vm38cd_draw_battle_modal(&sc_sea, &vm, &ks_s, &gs_s, NULL, 0, KASSEN_FORM_GYORIN);

                prev_probe = vm.probe_mode;
                vm.probe_mode = false;
                vm.unhandled_count = 0;
                uint32_t s40_ret = 0u;
                s40_ret_st = vm38cd_start_resident_entry(&vm, 1, &s40_ret);
                s40_efc = vm.yielded_at_0efc;
                s40_unh = vm.unhandled_count;
                vm38cd_abort_resident(&vm);
                vm.probe_mode = prev_probe;

                res_naval_bat_ok = (s40_bg == 3 && s40_units == KASSEN_GRID_MAX_UNITS &&
                                    s40_mor1 == s40_mor0 + 10 &&
                                    s40_sea_chg > s40_land_chg &&
                                    s40_fship > 0 && s40_fship_tag &&
                                    nv_hint[0] != '\0' &&
                                    s40_ret_st == VM38CD_YIELD && s40_efc && s40_unh == 0);
            }
        }
        printf("[VM38CD-SDL] resident_naval_battle_handoff ok=%d bg=%d units=%d mor=%d->%d chg=%d>%d fship=%d ret_st=%s efc=%d unh=%d\n",
               res_naval_bat_ok ? 1 : 0, s40_bg, s40_units, s40_mor0, s40_mor1,
               s40_sea_chg, s40_land_chg, s40_fship,
               vm38cd_status_str(s40_ret_st), s40_efc ? 1 : 0, s40_unh);

        /* 41. Verify Naval Fleet Composition (Sekibune/Atakebune/Kohaya) & 6-Turn Tidal Current Modifiers */
        bool res_fleet_tide_ok = false;
        int s41_tri = 0, s41_sek_chg = 0, s41_ata_chg = 0;
        int s41_koh_fs = 0, s41_sek_fs = 0;
        int s41_flow_chg = 0, s41_ebb_chg = 0;
        int s41_flow_aloss = 0, s41_ebb_aloss = 0;
        int s41_shifts = 0, s41_unh = 0;
        bool s41_efc = false;
        Vm38cdStatus s41_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            if (vm38cd_naval_fleet_counter(VM38CD_FLEET_SEKIBUNE, VM38CD_FLEET_KOHAYA) == 1) s41_tri++;
            if (vm38cd_naval_fleet_counter(VM38CD_FLEET_ATAKEBUNE, VM38CD_FLEET_SEKIBUNE) == 1) s41_tri++;
            if (vm38cd_naval_fleet_counter(VM38CD_FLEET_KOHAYA, VM38CD_FLEET_ATAKEBUNE) == 1) s41_tri++;

            int nv_a = -1, nv_b = -1;
            for (int a = 0; a < sc.num_castles && nv_a < 0; a++) {
                for (int ci = 0; ci < sc.castles[a].num_conns && ci < 8; ci++) {
                    int b = sc.castles[a].conns[ci];
                    if (b <= a || b >= sc.num_castles) continue;
                    if (vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, a, b, NULL)) {
                        nv_a = a; nv_b = b; break;
                    }
                }
            }
            if (nv_a >= 0 && nv_b >= 0) {
                Scenario sc_nv = sc;
                sc_nv.castles[nv_a].faction_id = 0; sc_nv.castles[nv_b].faction_id = 2;
                sc_nv.castles[nv_a].troops = 5000;  sc_nv.castles[nv_b].troops = 5000;
                sc_nv.castles[nv_b].defense = 100;

                KassenState ks_base;
                KassenGridState gs_base;
                kassen_begin(&ks_base, &sc_nv, nv_a, nv_b, 0);
                kassen_grid_init(&gs_base, &ks_base);
                ks_base.att_troops = 5000; ks_base.def_troops = 5000;
                ks_base.att_morale = 70;   ks_base.def_morale = 70;
                (void)vm38cd_apply_naval_battle_setup(&ks_base, &gs_base, &sc_nv, true, NULL, 0);

                /* Fleet class test: Sekibune vs Atakebune on CHARGE (turn=0 SLACK) */
                KassenState ks_sek = ks_base, ks_ata = ks_base;
                KassenGridState gs_sek = gs_base, gs_ata = gs_base;
                char d41[96] = {0};
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_sek, &gs_sek, NULL, VM38CD_BAT_CHARGE, VM38CD_FLEET_SEKIBUNE, NULL, NULL, d41, sizeof(d41));
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_ata, &gs_ata, NULL, VM38CD_BAT_CHARGE, VM38CD_FLEET_ATAKEBUNE, NULL, NULL, d41, sizeof(d41));
                s41_sek_chg = ks_sek.last_def_loss;
                s41_ata_chg = ks_ata.last_def_loss;

                /* Fleet class test: Kohaya vs Sekibune on FIRE (Fire-Ship, turn=0 SLACK) */
                KassenState ks_koh_f = ks_base, ks_sek_f = ks_base;
                KassenGridState gs_koh_f = gs_base, gs_sek_f = gs_base;
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_koh_f, &gs_koh_f, NULL, VM38CD_BAT_FIRE, VM38CD_FLEET_KOHAYA, NULL, NULL, d41, sizeof(d41));
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_sek_f, &gs_sek_f, NULL, VM38CD_BAT_FIRE, VM38CD_FLEET_SEKIBUNE, NULL, NULL, d41, sizeof(d41));
                s41_koh_fs = ks_koh_f.last_def_loss;
                s41_sek_fs = ks_sek_f.last_def_loss;

                /* Tidal cycle test: FLOW_ATT (turn=1) vs FLOW_DEF (turn=4) on identical Sekibune CHARGE */
                KassenState ks_fl = ks_base, ks_eb = ks_base;
                KassenGridState gs_fl = gs_base, gs_eb = gs_base;
                ks_fl.turn = 1;
                ks_eb.turn = 4;
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_fl, &gs_fl, NULL, VM38CD_BAT_CHARGE, VM38CD_FLEET_SEKIBUNE, NULL, NULL, d41, sizeof(d41));
                vm38cd_battle_step_vm(&vm, &sc_nv, &ks_eb, &gs_eb, NULL, VM38CD_BAT_CHARGE, VM38CD_FLEET_SEKIBUNE, NULL, NULL, d41, sizeof(d41));
                s41_flow_chg   = ks_fl.last_def_loss;
                s41_ebb_chg    = ks_eb.last_def_loss;
                s41_flow_aloss = ks_fl.last_att_loss;
                s41_ebb_aloss  = ks_eb.last_att_loss;

                /* Tide shift notifications across 0->1 (FLOW) and 3->4 (EBB) */
                KassenState ks_ts = ks_base;
                char tmsg[96] = {0};
                ks_ts.turn = 1;
                if (vm38cd_handle_tide_shift(&ks_ts, 0, NULL, false, tmsg, sizeof(tmsg))) s41_shifts++;
                ks_ts.turn = 4;
                if (vm38cd_handle_tide_shift(&ks_ts, 3, NULL, false, tmsg, sizeof(tmsg))) s41_shifts++;

                vm38cd_draw_battle_modal(&sc_nv, &vm, &ks_fl, &gs_fl, NULL, 0, VM38CD_FLEET_SEKIBUNE);
                vm38cd_draw_battle_modal(&sc_nv, &vm, &ks_eb, &gs_eb, NULL, 0, VM38CD_FLEET_KOHAYA);

                prev_probe = vm.probe_mode;
                vm.probe_mode = false;
                vm.unhandled_count = 0;
                uint32_t s41_ret = 0u;
                s41_ret_st = vm38cd_start_resident_entry(&vm, 1, &s41_ret);
                s41_efc = vm.yielded_at_0efc;
                s41_unh = vm.unhandled_count;
                vm38cd_abort_resident(&vm);
                vm.probe_mode = prev_probe;

                res_fleet_tide_ok = (s41_tri == 3 &&
                                     s41_sek_chg > s41_ata_chg &&
                                     s41_koh_fs > s41_sek_fs &&
                                     s41_flow_chg > s41_ebb_chg &&
                                     s41_flow_aloss < s41_ebb_aloss &&
                                     s41_shifts == 2 &&
                                     s41_ret_st == VM38CD_YIELD && s41_efc && s41_unh == 0);
            }
        }
        printf("[VM38CD-SDL] resident_naval_fleet_tide_mod ok=%d tri=%d/3 flt_chg=%d>%d koh_fs=%d>%d tide_chg=%d>%d tide_aloss=%d<%d shifts=%d ret_st=%s efc=%d unh=%d\n",
               res_fleet_tide_ok ? 1 : 0, s41_tri, s41_sek_chg, s41_ata_chg,
               s41_koh_fs, s41_sek_fs, s41_flow_chg, s41_ebb_chg,
               s41_flow_aloss, s41_ebb_aloss, s41_shifts,
               vm38cd_status_str(s41_ret_st), s41_efc ? 1 : 0, s41_unh);

        /* 42. Verify Historical Naval Battles (Dan-no-ura/Yashima/Mizushima/Itsukushima) Events & Dedicated OPL2 BGM */
        bool res_hist_naval_ok = false;
        int s42_dan_trk = -1, s42_sea_trk = -1, s42_land_trk = -1;
        int s42_evts = 0, s42_mor0 = 0, s42_mor1 = 0, s42_cg_w = 0, s42_cg_h = 0;
        int s42_peak = 0, s42_chron = 0, s42_unh = 0;
        bool s42_efc = false, s42_dedup = false;
        Vm38cdStatus s42_ret_st = VM38CD_ERR_UNHANDLED_OP;
        {
            Scenario sc42 = sc;
            KassenState ks_dan, ks_yas, ks_miz, ks_gen, ks_lnd;
            KassenGridState gs_dan, gs_yas, gs_miz;
            /* Dan-no-ura: Shimonoseki (#8) -> Hikoshima (#3) */
            kassen_begin(&ks_dan, &sc42, 8, 3, 0);
            kassen_grid_init(&gs_dan, &ks_dan);
            ks_dan.att_morale = 70; ks_dan.def_morale = 80;
            (void)vm38cd_apply_naval_battle_setup(&ks_dan, &gs_dan, &sc42, true, NULL, 0);
            s42_mor0 = ks_dan.att_morale;

            /* Yashima: Harima (#14) -> Yashima (#6) */
            kassen_begin(&ks_yas, &sc42, 14, 6, 0);
            kassen_grid_init(&gs_yas, &ks_yas);
            (void)vm38cd_apply_naval_battle_setup(&ks_yas, &gs_yas, &sc42, true, NULL, 0);

            /* Mizushima: Bingo (#11) -> Bitchu (#12) */
            kassen_begin(&ks_miz, &sc42, 11, 12, 0);
            kassen_grid_init(&gs_miz, &ks_miz);
            (void)vm38cd_apply_naval_battle_setup(&ks_miz, &gs_miz, &sc42, true, NULL, 0);

            /* General sea battle (non-historical): Higo (#0) -> Bungo (#1) */
            kassen_begin(&ks_gen, &sc42, 0, 1, 0);
            ks_gen.bg = 3;

            /* Land battle baseline */
            kassen_begin(&ks_lnd, &sc42, 30, 31, 0);
            ks_lnd.bg = 0;

            uint8_t hmask42 = 0u;
            CampaignChronicle ch42;
            event_chronicle_init(&ch42);
            char hlog42[96] = {0};
            if (vm38cd_eval_hist_naval_event(&vm, &sc42, &ks_dan, &gs_dan, &hmask42,
                                             fmbank_ok ? &fmdrv : NULL, false, &ch42, 1185, 3,
                                             hlog42, sizeof(hlog42)) == VM38CD_HNAV_DAN_NO_URA) {
                s42_evts++;
            }
            s42_mor1 = ks_dan.att_morale;
            /* Dedup check: second call on Dan-no-ura must not re-fire */
            s42_dedup = (vm38cd_eval_hist_naval_event(&vm, &sc42, &ks_dan, &gs_dan, &hmask42,
                                                      NULL, false, &ch42, 1185, 3,
                                                      hlog42, sizeof(hlog42)) == VM38CD_HNAV_NONE);
            if (vm38cd_eval_hist_naval_event(&vm, &sc42, &ks_yas, &gs_yas, &hmask42,
                                             NULL, false, &ch42, 1185, 2,
                                             hlog42, sizeof(hlog42)) == VM38CD_HNAV_YASHIMA) {
                s42_evts++;
            }
            if (vm38cd_eval_hist_naval_event(&vm, &sc42, &ks_miz, &gs_miz, &hmask42,
                                             NULL, false, &ch42, 1183, 10,
                                             hlog42, sizeof(hlog42)) == VM38CD_HNAV_MIZUSHIMA) {
                s42_evts++;
            }
            s42_chron = ch42.count;

            /* Decode Dan-no-ura Mainevt.gp CG block (block 5) */
            if (evt_pack.data) {
                ImageDecoded dan_cg;
                memset(&dan_cg, 0, sizeof(dan_cg));
                if (npk_decode(&evt_pack, vm38cd_hist_naval_cg_block(VM38CD_HNAV_DAN_NO_URA), &dan_cg)) {
                    s42_cg_w = dan_cg.width;
                    s42_cg_h = dan_cg.height;
                    free_decoded_image(&dan_cg);
                }
            }

            /* Dedicated OPL2 BGM routing: Land (T8) -> General Sea (T11) -> Dan-no-ura (T9) */
            int cur_t42 = -1;
            const char *cur_l42 = "";
            if (fmbank_ok) {
                (void)vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &ks_lnd, false, false, false, false, 3, &cur_t42, &cur_l42);
                s42_land_trk = cur_t42;
                (void)vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &ks_gen, false, false, false, false, 3, &cur_t42, &cur_l42);
                s42_sea_trk = cur_t42;
                (void)vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, false, false, 4, true, &ks_dan, false, false, false, false, 3, &cur_t42, &cur_l42);
                s42_dan_trk = cur_t42;
                int16_t pcm42[1024];
                fmdrv_render_samples(&fmdrv, pcm42, 1024);
                for (int i = 0; i < 1024; i++) {
                    int a = pcm42[i] < 0 ? -pcm42[i] : pcm42[i];
                    if (a > s42_peak) s42_peak = a;
                }
            }

            vm38cd_draw_battle_modal(&sc42, &vm, &ks_dan, &gs_dan, NULL, 0, VM38CD_FLEET_SEKIBUNE);

            prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s42_ret = 0u;
            s42_ret_st = vm38cd_start_resident_entry(&vm, 1, &s42_ret);
            s42_efc = vm.yielded_at_0efc;
            s42_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_hist_naval_ok = (s42_dan_trk == 9 && s42_sea_trk == 11 && s42_land_trk == 8 &&
                                 s42_evts == 3 && s42_dedup &&
                                 s42_mor1 > s42_mor0 && s42_cg_w == 128 && s42_cg_h == 128 &&
                                 s42_peak > 0 && s42_chron == 3 &&
                                 s42_ret_st == VM38CD_YIELD && s42_efc && s42_unh == 0);
        }
        printf("[VM38CD-SDL] resident_hist_naval_events_bgm ok=%d dan=T%d sea=T%d land=T%d evts=%d mor=%d->%d cg=%dx%d peak=%d chron=%d ret_st=%s efc=%d unh=%d\n",
               res_hist_naval_ok ? 1 : 0, s42_dan_trk, s42_sea_trk, s42_land_trk,
               s42_evts, s42_mor0, s42_mor1, s42_cg_w, s42_cg_h, s42_peak, s42_chron,
               vm38cd_status_str(s42_ret_st), s42_efc ? 1 : 0, s42_unh);

        /* 43. Decompiled Open.exe (4-act, 41 pals, 52 blocks) & End.exe (6-act, 14 pals, 84 blocks, 3 variants, Logo.gp) */
        bool res_open_end_ok = false;
        int s43_open_pals = 0, s43_open_acts = 0, s43_open_nz = 0;
        int s43_end_pals = 0, s43_end_acts = 0, s43_end_logo = 0;
        int s43_var_diff = 0, s43_logo_nz = 0;
        Vm38cdStatus s43_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s43_efc = false;
        int s43_unh = -1;
        {
            MovieState mv;
            movie_init(&mv);
            if (movie_start(&mv, MOVIE_KIND_OPEN, false, "games/yphz")) {
                s43_open_pals = movie_palette_count(&mv);
                unsigned act_mask = 0u;
                int min_nz = 640 * 400;
                int sample_frames[4] = { 12, 160, 260, 390 };
                for (int si = 0; si < 4; si++) {
                    while (mv.active && mv.frame < sample_frames[si]) movie_update(&mv);
                    int act = movie_current_act(&mv);
                    if (act >= 1 && act <= 4) act_mask |= (1u << (unsigned)(act - 1));
                    int nz = movie_canvas_nonzero_pixels(&mv);
                    if (nz < min_nz) min_nz = nz;
                    movie_render(&mv);
                }
                s43_open_acts = (int)__builtin_popcount(act_mask);
                s43_open_nz = min_nz;
                movie_free(&mv);
            }

            movie_init(&mv);
            movie_set_ending_variant(&mv, movie_ending_variant_for_faction(0));
            if (movie_start(&mv, MOVIE_KIND_END, false, "games/yphz")) {
                s43_end_pals = movie_palette_count(&mv);
                s43_end_logo = movie_has_logo(&mv) ? 1 : 0;
                unsigned act_mask = 0u;
                int sample_frames[6] = { 24, 120, 250, 380, 520, 620 };
                int var_nz[3] = { 0, 0, 0 };
                int var_pal[3] = { -1, -1, -1 };
                for (int si = 0; si < 6; si++) {
                    while (mv.active && mv.frame < sample_frames[si]) movie_update(&mv);
                    int act = movie_current_act(&mv);
                    if (act >= 1 && act <= 6) act_mask |= (1u << (unsigned)(act - 1));
                    if (si == 4) {
                        for (int v = 0; v < 3; v++) {
                            movie_set_ending_variant(&mv, v);
                            var_nz[v] = movie_canvas_nonzero_pixels(&mv);
                            var_pal[v] = mv.active_pal_idx;
                        }
                    } else if (si == 5) {
                        s43_logo_nz = movie_canvas_nonzero_pixels(&mv);
                    }
                    movie_render(&mv);
                }
                s43_end_acts = (int)__builtin_popcount(act_mask);
                if (var_pal[0] == 11 && var_pal[1] == 13 && var_pal[2] == 12 &&
                    var_nz[0] > 0 && var_nz[1] > 0 && var_nz[2] > 0 &&
                    (var_nz[0] != var_nz[1] || var_nz[1] != var_nz[2])) {
                    s43_var_diff = 1;
                }
                movie_free(&mv);
            }
            if (pld_data) hal_video_load_pld_bank(pld_data, 0);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s43_ret = 0u;
            s43_ret_st = vm38cd_start_resident_entry(&vm, 0, &s43_ret);
            s43_efc = vm.yielded_at_0efc;
            s43_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_open_end_ok = (s43_open_pals == 41 && s43_open_acts == 4 && s43_open_nz > 10000 &&
                               s43_end_pals == 14 && s43_end_acts == 6 && s43_end_logo == 1 &&
                               s43_var_diff == 1 && s43_logo_nz > 2000 &&
                               s43_ret_st == VM38CD_YIELD && s43_efc && s43_unh == 0);
        }
        printf("[VM38CD-SDL] resident_open_end_storyboard ok=%d open=%dp/%da/nz=%d end=%dp/%da/logo=%d/var=%d/lnz=%d ret_st=%s efc=%d unh=%d\n",
               res_open_end_ok ? 1 : 0, s43_open_pals, s43_open_acts, s43_open_nz,
               s43_end_pals, s43_end_acts, s43_end_logo, s43_var_diff, s43_logo_nz,
               vm38cd_status_str(s43_ret_st), s43_efc ? 1 : 0, s43_unh);

        /* 44. Decompiled Fmdrv.com OPL2 Driver: 0xF0 attenuation, 0xF8 5-wave LFO, 0xF7 portamento, master fade-out */
        bool res_fmdrv_drv_ok = false;
        uint32_t s44_lfo = 0u, s44_porta = 0u;
        int s44_peak = 0, s44_fade_done = 0, s44_fade_att = 0;
        Vm38cdStatus s44_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s44_efc = false;
        int s44_unh = -1;
        {
            FmdrvPlayer pl44;
            fmdrv_player_init(&pl44, 11025u, false);
            if (fmbank_ok && fmdrv_play_track(&pl44, &fmbank, 10, true)) {
                int16_t buf44[1024];
                for (int blk = 0; blk < 96; blk++) {
                    fmdrv_render_samples(&pl44, buf44, 1024);
                    for (int k = 0; k < 1024; k++) {
                        int av = buf44[k] < 0 ? -buf44[k] : buf44[k];
                        if (av > s44_peak) s44_peak = av;
                    }
                }
                s44_lfo = pl44.lfo_mod_ticks;
                s44_porta = pl44.porta_ticks;

                fmdrv_start_fade(&pl44, 1);
                for (int blk = 0; blk < 40 && pl44.playing; blk++) {
                    fmdrv_render_samples(&pl44, buf44, 1024);
                }
                s44_fade_att = (int)pl44.fade_atten;
                s44_fade_done = (!pl44.playing && pl44.fade_atten >= 127u) ? 1 : 0;
            }
            fmdrv_player_shutdown(&pl44);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s44_ret = 0u;
            s44_ret_st = vm38cd_start_resident_entry(&vm, 0, &s44_ret);
            s44_efc = vm.yielded_at_0efc;
            s44_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_fmdrv_drv_ok = (s44_lfo > 0u && s44_porta > 0u && s44_peak > 500 &&
                                s44_fade_done == 1 && s44_fade_att == 127 &&
                                s44_ret_st == VM38CD_YIELD && s44_efc && s44_unh == 0);
        }
        printf("[VM38CD-SDL] resident_fmdrv_lfo_porta_fade ok=%d lfo=%u porta=%u peak=%d fade=%d(%d) ret_st=%s efc=%d unh=%d\n",
               res_fmdrv_drv_ok ? 1 : 0, s44_lfo, s44_porta, s44_peak,
               s44_fade_done, s44_fade_att, vm38cd_status_str(s44_ret_st), s44_efc ? 1 : 0, s44_unh);

        /* Test #45: Decompiled Genpei.com Shell Orchestrator & Grpdrv.exe INT 18h Parity */
        bool res_shell_grp_ok = false;
        int s45_paths = 0, s45_toggle = 0, s45_remap = 0;
        int s45_cx1 = -1, s45_cy1 = -1, s45_cx2 = -1, s45_cy2 = -1;
        Vm38cdStatus s45_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s45_efc = false;
        int s45_unh = -1;
        {
            /* Path A: Full unification flow OPEN(0) -> MAIN(0) -> END(0) -> clean unload */
            Vm38cdShellState sh_a;
            genpei_shell_init(&sh_a);
            genpei_shell_step(&sh_a, 0); /* BOOT -> OPEN */
            genpei_shell_step(&sh_a, 0); /* OPEN(0) -> MAIN */
            genpei_shell_step(&sh_a, 0); /* MAIN(0) -> END */
            genpei_shell_step(&sh_a, 0); /* END(0) -> UNLOAD */
            genpei_shell_step(&sh_a, 0); /* UNLOAD -> EXITED */
            if (sh_a.phase == SHELL_EXITED && sh_a.open_ran && sh_a.main_ran && sh_a.end_ran &&
                !sh_a.oom_error && !sh_a.fmdrv_loaded && !sh_a.grpdrv_loaded &&
                !sh_a.int24_hooked && sh_a.grpdrv_toggle_count == 2) {
                s45_paths++;
            }
            s45_toggle = sh_a.grpdrv_toggle_count;

            /* Path B: Normal quit flow OPEN(0) -> MAIN(1) -> skips END -> clean unload */
            Vm38cdShellState sh_b;
            genpei_shell_init(&sh_b);
            genpei_shell_step(&sh_b, 0); /* BOOT -> OPEN */
            genpei_shell_step(&sh_b, 0); /* OPEN(0) -> MAIN */
            genpei_shell_step(&sh_b, 1); /* MAIN(1) -> UNLOAD */
            genpei_shell_step(&sh_b, 0); /* UNLOAD -> EXITED */
            if (sh_b.phase == SHELL_EXITED && sh_b.open_ran && sh_b.main_ran && !sh_b.end_ran &&
                !sh_b.oom_error && !sh_b.fmdrv_loaded && !sh_b.grpdrv_loaded &&
                sh_b.grpdrv_toggle_count == 2) {
                s45_paths++;
            }

            /* Path C: OOM abort OPEN(2) -> skips MAIN & END -> clean unload */
            Vm38cdShellState sh_c;
            genpei_shell_init(&sh_c);
            genpei_shell_step(&sh_c, 0); /* BOOT -> OPEN */
            genpei_shell_step(&sh_c, 2); /* OPEN(2) -> OOM -> UNLOAD */
            genpei_shell_step(&sh_c, 0); /* UNLOAD -> EXITED */
            if (sh_c.phase == SHELL_EXITED && sh_c.open_ran && !sh_c.main_ran && !sh_c.end_ran &&
                sh_c.oom_error && !sh_c.fmdrv_loaded && !sh_c.grpdrv_loaded &&
                sh_c.grpdrv_toggle_count == 2) {
                s45_paths++;
            }

            /* Grpdrv.exe CS:0x22FA involution + AH=0x1D clip + AH=0x25 packed text color */
            for (uint8_t c = 0; c < 16u; c++) {
                uint8_t v = grpdrv_remap_pc98_color(c);
                if (grpdrv_remap_pc98_color(v) == c) s45_remap++;
            }
            uint8_t pfg = 0, pbg = 0;
            grpdrv_pack_text_color(0x2Au, &pfg, &pbg);
            grpdrv_set_clip_rect(-20, -10, 700, 500, &s45_cx1, &s45_cy1, &s45_cx2, &s45_cy2);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s45_ret = 0u;
            s45_ret_st = vm38cd_start_resident_entry(&vm, 0, &s45_ret);
            s45_efc = vm.yielded_at_0efc;
            s45_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_shell_grp_ok = (s45_paths == 3 && s45_toggle == 2 && s45_remap == 16 &&
                                pfg == 12u && pbg == 4u &&
                                s45_cx1 == 0 && s45_cy1 == 0 && s45_cx2 == 639 && s45_cy2 == 479 &&
                                s45_ret_st == VM38CD_YIELD && s45_efc && s45_unh == 0);
        }
        printf("[VM38CD-SDL] resident_genpei_shell_grpdrv ok=%d paths=%d/3 toggle=%d remap=%d/16 clip=%d,%d,%d,%d ret_st=%s efc=%d unh=%d\n",
               res_shell_grp_ok ? 1 : 0, s45_paths, s45_toggle, s45_remap,
               s45_cx1, s45_cy1, s45_cx2, s45_cy2,
               vm38cd_status_str(s45_ret_st), s45_efc ? 1 : 0, s45_unh);

        /* Test #46: Wave 20 — All 29 former legacy noop HAL thunks implemented & verified */
        bool res_hal_thunks_ok = false;
        int s46_sorted = 0, s46_loads = 0, s46_ui_ops = 0;
        int s46_sx = -1, s46_sy = -1;
        Vm38cdStatus s46_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s46_efc = false;
        int s46_unh = -1;
        {
            uint32_t dummy_r = 0u;
            vm38cd_ui_clear_ops(&vm);
            uint32_t loads_before = vm.hal_table_loads;
            uint32_t sorts_before = vm.hal_list_sorts;

            /* 1. Window lifecycle: cwin_attach + cwin_set_vis + crect_show + cwin_dtor */
            uint16_t a_att[2] = { 0x8200u, 0x8240u };
            vm38cd_call_native(&vm, 0x3B1Au, 0x1B20u, a_att, 2, &dummy_r);
            uint16_t a_vis[2] = { 0x8240u, 1u };
            vm38cd_call_native(&vm, 0x3B1Au, 0x167Cu, a_vis, 2, &dummy_r);
            vm38cd_wr16(&vm, vm.ds, 0x8280u, 20u);
            vm38cd_wr16(&vm, vm.ds, 0x8282u, 24u);
            vm38cd_wr16(&vm, vm.ds, 0x8284u, 220u);
            vm38cd_wr16(&vm, vm.ds, 0x8286u, 120u);
            uint16_t a_rc[1] = { 0x8280u };
            vm38cd_call_native(&vm, 0x3B1Au, 0x1566u, a_rc, 1, &dummy_r);
            uint16_t a_dt[1] = { 0x8240u };
            vm38cd_call_native(&vm, 0x3B1Au, 0x19E8u, a_dt, 1, &dummy_r);
            bool vis_cleared = ((vm38cd_rd8(&vm, vm.ds, 0x8250u) & 1u) == 0u);

            /* 2. Map scroll + cursor reset + VRAM/CWin sync + map bg */
            uint16_t a_scr[2] = { 18u, 6u };
            vm38cd_call_native(&vm, 0x1055u, 0x45A2u, a_scr, 2, &dummy_r);
            s46_sx = vm.map_scroll_x;
            s46_sy = vm.map_scroll_y;
            vm38cd_call_native(&vm, 0x3B1Au, 0x088Eu, NULL, 0, &dummy_r);
            vm38cd_call_native(&vm, 0x3B1Au, 0x43FAu, NULL, 0, &dummy_r);
            vm38cd_call_native(&vm, 0x3B1Au, 0x5686u, NULL, 0, &dummy_r);
            vm38cd_call_native(&vm, 0x1055u, 0x37F6u, NULL, 0, &dummy_r);

            /* 3. Battle FX + portrait dialog + map banner + formatted text */
            uint16_t a_fx[2] = { 2u, 0u };
            vm38cd_call_native(&vm, 0x28FDu, 0x5912u, a_fx, 2, &dummy_r);
            uint16_t a_pd[4] = { 0u, 0u, 32u, 260u };
            vm38cd_call_native(&vm, 0x4C33u, 0x7DCAu, a_pd, 4, &dummy_r);
            uint16_t a_bn[3] = { 1u, 0u, 0u };
            vm38cd_call_native(&vm, 0x28FDu, 0x689Au, a_bn, 3, &dummy_r);
            const char *msg46 = "HAL_WAVE20";
            for (size_t k = 0; k <= strlen(msg46); k++) {
                vm38cd_wr8(&vm, vm.ds, (uint16_t)(0x82A0u + k), (uint8_t)msg46[k]);
            }
            uint16_t a_tf[4] = { 32u, 48u, 7u, 0x82A0u };
            vm38cd_call_native(&vm, 0x1055u, 0x0704u, a_tf, 4, &dummy_r);

            /* 4. list_sort_key descending by leadership (key=1) on 4 officers */
            uint16_t lst_off = 0x82C0u;
            uint16_t test_ids[5] = { 0u, 1u, 2u, 3u, 0xFFFFu };
            for (int i = 0; i < 5; i++) {
                vm38cd_wr16(&vm, vm.ds, (uint16_t)(lst_off + (uint16_t)(i * 2)), test_ids[i]);
            }
            uint16_t a_srt[3] = { lst_off, 1u, 1u };
            vm38cd_call_native(&vm, 0x43B3u, 0x15C8u, a_srt, 3, &dummy_r);
            bool mono_desc = true;
            uint8_t prev_lead = 255u;
            for (int i = 0; i < 4; i++) {
                uint16_t oid = vm38cd_rd16(&vm, vm.ds, (uint16_t)(lst_off + (uint16_t)(i * 2)));
                uint8_t lead = vm38cd_rd8(&vm, VM38CD_OFFICER_SEG, (uint16_t)(oid * VM38CD_OFFICER_STRIDE + 0x35u));
                if (lead > prev_lead) mono_desc = false;
                prev_lead = lead;
            }
            s46_sorted = (mono_desc && vm.hal_list_sorts > sorts_before) ? 1 : 0;

            /* 5. tile_clr_mark + ui_wait_rel + ui_wait_ticks + dos_disk_rst */
            vm38cd_wr8(&vm, 0x5E51u, (uint16_t)(5u * 0x13u + 0x0Du), 0x03u);
            uint16_t a_tm[1] = { 5u };
            vm38cd_call_native(&vm, 0x18A6u, 0x1854u, a_tm, 1, &dummy_r);
            bool tile_clr_ok = ((vm38cd_rd8(&vm, 0x5E51u, (uint16_t)(5u * 0x13u + 0x0Du)) & 0x02u) == 0u);
            vm38cd_call_native(&vm, 0x28FDu, 0x3748u, NULL, 0, &dummy_r);
            uint16_t a_wt[1] = { 2u };
            vm38cd_call_native(&vm, 0x28FDu, 0x3794u, a_wt, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x28FDu, 0x3672u, NULL, 0, &dummy_r);

            /* 6. All 7 far-segment table loaders */
            uint16_t a_ld[1] = { 0u };
            vm38cd_call_native(&vm, 0x18A6u, 0x26F0u, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x3B1Au, 0x70C0u, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x43B3u, 0x16D8u, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x43B3u, 0x1F90u, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x43B3u, 0x1FDCu, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x43B3u, 0x3240u, a_ld, 1, &dummy_r);
            vm38cd_call_native(&vm, 0x43B3u, 0x420Au, a_ld, 1, &dummy_r);
            s46_loads = (int)(vm.hal_table_loads - loads_before);
            s46_ui_ops = vm.ui_ops_count;

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s46_ret = 0u;
            s46_ret_st = vm38cd_start_resident_entry(&vm, 0, &s46_ret);
            s46_efc = vm.yielded_at_0efc;
            s46_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_hal_thunks_ok = (vis_cleared && tile_clr_ok && s46_sorted == 1 &&
                                 s46_sx == 18 && s46_sy == 6 && s46_loads == 7 && s46_ui_ops >= 6 &&
                                 s46_ret_st == VM38CD_YIELD && s46_efc && s46_unh == 0);
        }
        printf("[VM38CD-SDL] resident_hal_real_thunks ok=%d sorted=%d scroll=%d,%d loads=%d/7 ui_ops=%d ret_st=%s efc=%d unh=%d\n",
               res_hal_thunks_ok ? 1 : 0, s46_sorted, s46_sx, s46_sy, s46_loads, s46_ui_ops,
               vm38cd_status_str(s46_ret_st), s46_efc ? 1 : 0, s46_unh);

        /* Test #47: V40 Bit-exact Main.exe mod07..mod10 AI & Diplomacy/Raid P-Code formulas */
        bool res_mod07_10_ok = false;
        int s47_comp = 0, s47_ap_hi = 0, s47_ap_lo = 0, s47_war_rel = -1, s47_inh_self = -1;
        int s47_raid_rel = -1, s47_raid_g = 0;
        Vm38cdStatus s47_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s47_efc = false;
        int s47_unh = -1;
        {
            ScenarioOfficer o_ok, o_no;
            memset(&o_ok, 0, sizeof(o_ok));
            memset(&o_no, 0, sizeof(o_no));
            o_ok.loyalty = 50; o_ok.charm = 50; o_ok.lead = 50;
            o_no.loyalty = 49; o_no.charm = 50; o_no.lead = 50;
            s47_comp = (ai_officer_competent_2078_43fa(&o_ok) && !ai_officer_competent_2078_43fa(&o_no)) ? 1 : 0;

            s47_ap_hi = ai_unit_ap_2078_4660(100, false, false, 85); /* 8 - 0 + 1 = 9 */
            s47_ap_lo = ai_unit_ap_2078_4660(10, true, false, 50);   /* 8 - 2 + 0 = 6 */

            TurnState ts47;
            turn_init(&ts47, &sc, 0);
            turn_set_relation(&ts47, 1, 0, 60);
            int host16[MAX_FACTIONS];
            for (int i = 0; i < MAX_FACTIONS; i++) host16[i] = 20;
            int pen_cnt = turn_diplomacy_war_penalty_2078_15f6(&ts47, &sc, 0, host16);
            s47_war_rel = turn_relation(&ts47, 1, 0); /* 60 - ((80/10)+2) = 50 */

            int inh_cnt = turn_clan_inherit_diplomacy_2078_1798(&ts47, 1, 3);
            s47_inh_self = turn_relation(&ts47, 3, 3);
            bool inh_match = (inh_cnt == MAX_FACTIONS - 1 && turn_relation(&ts47, 3, 0) == 50 && s47_inh_self == 100);

            int dg = 1000, dr = 1000, dt = 500, dm = 60, am = 70;
            uint32_t r47 = 0x11850324u;
            turn_army_raid_attrition_2078_656a(&ts47, 0, 1, &dg, &dr, &dt, &dm, &am, &r47);
            s47_raid_g = dg;
            s47_raid_rel = turn_relation(&ts47, 1, 0); /* 50 - 10 = 40 */
            bool raid_ok = (dg >= 700 && dg <= 850 && dr >= 700 && dr <= 850 &&
                            dt == 390 && dm == 48 && am >= 73 && am <= 80 && s47_raid_rel == 40);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s47_ret = 0u;
            s47_ret_st = vm38cd_start_resident_entry(&vm, 0, &s47_ret);
            s47_efc = vm.yielded_at_0efc;
            s47_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_mod07_10_ok = (s47_comp == 1 && s47_ap_hi == 9 && s47_ap_lo == 6 &&
                               pen_cnt >= 1 && s47_war_rel == 50 && inh_match && raid_ok &&
                               s47_ret_st == VM38CD_YIELD && s47_efc && s47_unh == 0);
        }
        printf("[VM38CD-SDL] resident_mod07_10_pcode_formulas ok=%d comp=%d ap=%d/%d war_rel=%d inh=%d raid_g=%d raid_rel=%d ret_st=%s efc=%d unh=%d\n",
               res_mod07_10_ok ? 1 : 0, s47_comp, s47_ap_hi, s47_ap_lo, s47_war_rel,
               s47_inh_self, s47_raid_g, s47_raid_rel,
               vm38cd_status_str(s47_ret_st), s47_efc ? 1 : 0, s47_unh);

        /* 48. V41 Mainobj.gp (24x32 4-plane map sprites) & Mainstl.gp (NPK016 13-block stills)
         * decoded and blitted directly into the resident SDL2 PC-98 framebuffer */
        bool res_obj_stl_ok = false;
        int s48_obj_tiles = obj_bank.count;
        int s48_obj_drawn = 0, s48_obj_px = 0;
        int s48_stl_blks = stl_pack.count;
        int s48_pil_w = 0, s48_pil_h = 0, s48_pil_px = 0;
        int s48_ban_w = 0, s48_ban_h = 0, s48_ban_px = 0;
        Vm38cdStatus s48_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s48_efc = false;
        int s48_unh = -1;
        {
            hal_video_clear(0u);
            Vm38cdMapMarch m48[2];
            memset(m48, 0, sizeof(m48));
            m48[0].from_cid = 0; m48[0].to_cid = (sc.num_castles > 1) ? 1 : 0;
            m48[0].faction_id = 0; m48[0].troops = 500; m48[0].is_naval = false; m48[0].ttl = 10;
            m48[1].from_cid = 0; m48[1].to_cid = (sc.num_castles > 2) ? 2 : 0;
            m48[1].faction_id = 1; m48[1].troops = 600; m48[1].is_naval = true;  m48[1].ttl = 10;
            int scx48 = sc.castles[0].map_x - 200;
            if (scx48 < 0) scx48 = 0;
            if (map_w > PC98_WIDTH && scx48 > map_w - PC98_WIDTH) scx48 = map_w - PC98_WIDTH;
            s48_obj_drawn = vm38cd_draw_mainobj_map_layer(&obj_bank, &sc, &vm, map_h, scx48, 0,
                                                          m48, 2, 12u, &s48_obj_px);
            bool pil_ok = vm38cd_draw_mainstl_panel(&stl_pack, 0, false, 566, 276, 44, 96,
                                                    &s48_pil_w, &s48_pil_h, &s48_pil_px);
            bool ban_ok = vm38cd_draw_mainstl_panel(&stl_pack, 0, true, 60, 120, 520, 168,
                                                    &s48_ban_w, &s48_ban_h, &s48_ban_px);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s48_ret = 0u;
            s48_ret_st = vm38cd_start_resident_entry(&vm, 0, &s48_ret);
            s48_efc = vm.yielded_at_0efc;
            s48_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_obj_stl_ok = (s48_obj_tiles == 63 && obj_bank.tile_w == 24 && obj_bank.tile_h == 32 &&
                              s48_obj_drawn >= 3 && s48_obj_px > 0 &&
                              s48_stl_blks == 13 && pil_ok && ban_ok &&
                              s48_pil_w == 64 && s48_pil_h == 152 && s48_pil_px > 0 &&
                              s48_ban_w == 520 && s48_ban_h == 168 && s48_ban_px > 0 &&
                              s48_ret_st == VM38CD_YIELD && s48_efc && s48_unh == 0);
        }
        printf("[VM38CD-SDL] resident_mainobj_mainstl_render ok=%d obj_tiles=%d obj_drawn=%d obj_px=%d stl_blks=%d pillar=%dx%d banner=%dx%d stl_px=%d ret_st=%s efc=%d unh=%d\n",
               res_obj_stl_ok ? 1 : 0, s48_obj_tiles, s48_obj_drawn, s48_obj_px, s48_stl_blks,
               s48_pil_w, s48_pil_h, s48_ban_w, s48_ban_h, s48_pil_px + s48_ban_px,
               vm38cd_status_str(s48_ret_st), s48_efc ? 1 : 0, s48_unh);

        /* 49. V42 Bit-exact Main.exe mod11..mod15 P-Code battle & domestic formulas
         * (28FD:0494, 28FD:0C22, 28FD:035E, 28FD:0562, 28FD:149E, 28FD:0326) */
        bool res_mod11_15_ok = false;
        int s49_strat = 0, s49_ret_hi = 0, s49_ret_lo = 0, s49_avg = 0, s49_pow = 0, s49_aslt = 0, s49_eleg = 0;
        Vm38cdStatus s49_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s49_efc = false;
        int s49_unh = -1;
        {
            /* mod11 fn_28FD_0494: (80>>2)+(75/5)=35; +10% via 3B1A:5A38 -> 35+3=38 */
            s49_strat = kassen_stratagem_chance_28fd_0494(80, 75, true);
            /* mod12 fn_28FD_0C22: target=1000 -> 75% floor=750; 749->1, 800 calm->0 */
            s49_ret_hi = kassen_supply_retreat_need_28fd_0c22(749, 1000, false);
            s49_ret_lo = kassen_supply_retreat_need_28fd_0c22(800, 1000, false);
            /* mod15 fn_28FD_0326: o1(80+70+10=160), o2(60+40=100) -> avg=130 + 1 = 131 */
            ScenarioOfficer o49a, o49b;
            memset(&o49a, 0, sizeof(o49a));
            memset(&o49b, 0, sizeof(o49b));
            o49a.lead = 80; o49a.war = 70; o49a.skill_bits = SKILL_BIT_KIRYAKU;
            o49b.lead = 60; o49b.war = 40; o49b.skill_bits = 0u;
            const ScenarioOfficer *list49[2] = { &o49a, &o49b };
            s49_avg = kassen_officer_avg_power_28fd_0326(list49, 2);
            /* mod13 fn_28FD_035E: wavg(131,600, 80,400) = (78600+32000)/1000 = 110; + 90/10 + 1 = 120 */
            s49_pow = kassen_army_power_28fd_035e(s49_avg, 600, 80, 400, 90);
            /* mod13 fn_28FD_0562: (92>>2)+(80/5)=23+16=39; +10% -> 39+3=42 */
            s49_aslt = kassen_assault_chance_28fd_0562(92, 80, true);
            /* mod14 fn_28FD_149E: collect elegance==100 at castle 0 (synthetic copy) */
            Scenario sc49 = sc;
            for (int i = 0; i < sc49.num_officers; i++) sc49.officers[i].elegance = 50;
            sc49.castles[0].lord_officer_id = sc49.officers[0].id;
            sc49.officers[0].is_active = true; sc49.officers[0].castle_id = 0; sc49.officers[0].elegance = 100;
            sc49.officers[1].is_active = true; sc49.officers[1].castle_id = 0; sc49.officers[1].elegance = 100;
            sc49.officers[2].is_active = true; sc49.officers[2].castle_id = 0; sc49.officers[2].elegance = 100;
            int eids[8];
            s49_eleg = turn_collect_elegance100_28fd_149e(&sc49, 0, true, eids, 8);
            bool eleg_ok = (s49_eleg == 2 && eids[0] == sc49.officers[1].id &&
                            eids[1] == sc49.officers[2].id && eids[2] == -1);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s49_ret = 0u;
            s49_ret_st = vm38cd_start_resident_entry(&vm, 0, &s49_ret);
            s49_efc = vm.yielded_at_0efc;
            s49_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_mod11_15_ok = (s49_strat == 38 && s49_ret_hi == 1 && s49_ret_lo == 0 &&
                               s49_avg == 131 && s49_pow == 120 && s49_aslt == 42 &&
                               eleg_ok && s49_ret_st == VM38CD_YIELD && s49_efc && s49_unh == 0);
        }
        printf("[VM38CD-SDL] resident_mod11_15_pcode_formulas ok=%d strat=%d ret=%d/%d avg=%d pow=%d aslt=%d eleg=%d ret_st=%s efc=%d unh=%d\n",
               res_mod11_15_ok ? 1 : 0, s49_strat, s49_ret_hi, s49_ret_lo,
               s49_avg, s49_pow, s49_aslt, s49_eleg,
               vm38cd_status_str(s49_ret_st), s49_efc ? 1 : 0, s49_unh);

        /* 50. V43 Bit-exact Main.exe mod16..mod20 P-Code domestic, economy & officer qualification
         * (28FD:180E, 31CA:0068, 31CA:0046, 31CA:0258, 31CA:013E, 31CA:05A8, 31CA:1062) */
        bool res_mod16_20_ok = false;
        int s50_quota = 0, s50_g2r = 0, s50_r2g = 0, s50_dev = 0;
        int s50_qual = 0;
        Vm38cdStatus s50_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s50_efc = false;
        int s50_unh = -1;
        {
            /* mod16 fn_28FD_180E: min(10, 64>>3=8) = 8; inactive -> 0 */
            s50_quota = turn_clan_quota_28fd_180e(true, 10, 64);
            bool q_off = (turn_clan_quota_28fd_180e(false, 10, 64) == 0);

            /* mod17 fn_31CA_0068 & mod18 fn_31CA_0046: 500 gold -> 300 rice; 250 rice -> 150 gold */
            ScenarioCastle c50 = sc.castles[0];
            c50.gold = 2000; c50.rice = 1000; c50.defense = 400;
            s50_g2r = turn_castle_gold_to_rice_31ca_0068(&c50, 500);
            s50_r2g = turn_castle_rice_to_gold_31ca_0046(&c50, 250);
            bool ex_ok = (s50_g2r == 300 && s50_r2g == 150 && c50.gold == 1650 && c50.rice == 1050);

            /* mod20 fn_31CA_05A8: 1000 gold, fame=80 -> ((10*80)/100)+1 = 9, def 400->409 */
            ScenarioOfficer o50;
            memset(&o50, 0, sizeof(o50));
            o50.fame = 80; o50.war = 70; o50.lead = 70; o50.merit = 70; o50.elegance = 70; o50.intel = 75;
            s50_dev = turn_castle_dev_gain_31ca_05a8(&c50, &o50, 1000);
            bool dev_ok = (s50_dev == 9 && c50.defense == 409 && c50.gold == 650);

            /* mod18 fn_31CA_0258, mod19 fn_31CA_013E, mod20 fn_31CA_1062 */
            ScenarioOfficer o50_no = o50;
            o50_no.intel = 55; o50_no.elegance = 85; o50_no.lead = 75; /* sum=140 but lead>=70 && intel<60 -> false */
            bool q1 = ai_officer_court_qual_31ca_0258(&o50);
            bool q2 = ai_officer_civil_spec_31ca_013e(&o50) && !ai_officer_civil_spec_31ca_013e(&o50_no);
            bool q3 = ai_officer_commander_qual_31ca_1062(&o50);
            s50_qual = (q1 ? 1 : 0) + (q2 ? 1 : 0) + (q3 ? 1 : 0);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s50_ret = 0u;
            s50_ret_st = vm38cd_start_resident_entry(&vm, 0, &s50_ret);
            s50_efc = vm.yielded_at_0efc;
            s50_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_mod16_20_ok = (s50_quota == 8 && q_off && ex_ok && dev_ok && s50_qual == 3 &&
                               s50_ret_st == VM38CD_YIELD && s50_efc && s50_unh == 0);
        }
        printf("[VM38CD-SDL] resident_mod16_20_pcode_formulas ok=%d quota=%d g2r=%d r2g=%d dev=%d qual=%d/3 ret_st=%s efc=%d unh=%d\n",
               res_mod16_20_ok ? 1 : 0, s50_quota, s50_g2r, s50_r2g, s50_dev, s50_qual,
               vm38cd_status_str(s50_ret_st), s50_efc ? 1 : 0, s50_unh);

        /* 51. V44 Bit-exact Main.exe mod21..mod26 P-Code formulas
         * (3B1A:2E56, 3B1A:6814, 43B3:5150, 43B3:4BCC, 4C33:20DC, 544F:0D34) */
        bool res_mod21_26_ok = false;
        int s51_tiles = 0, s51_cols = 0, s51_rows = 0, s51_sub = 0;
        int s51_rout = 0, s51_allow = 0, s51_dma = 0;
        char s51_fmt[16] = {0};
        Vm38cdStatus s51_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s51_efc = false;
        int s51_unh = -1;
        {
            /* mod21 fn_3B1A_2E56: (160+94)/32=7, (128+78)/32=6 -> 42 */
            s51_tiles = kassen_grid_tiles_3b1a_2e56(160, 128, &s51_cols, &s51_rows);
            /* mod22 fn_3B1A_6814: 1185 -> "1185", 0 -> "0" */
            char zbuf[8] = {0};
            int flen = turn_fmt_u16_dec_3b1a_6814(1185u, s51_fmt, sizeof(s51_fmt));
            int zlen = turn_fmt_u16_dec_3b1a_6814(0u, zbuf, sizeof(zbuf));
            bool fmt_ok = (flen == 4 && strcmp(s51_fmt, "1185") == 0 &&
                           zlen == 1 && strcmp(zbuf, "0") == 0);
            /* mod23 fn_43B3_5150: unit_count=6 -> slot in 1..5 */
            uint32_t r51 = 0x11850324u;
            s51_sub = kassen_pick_subunit_43b3_5150(6, &r51);
            bool sub_ok = (s51_sub >= 1 && s51_sub <= 5 && kassen_pick_subunit_43b3_5150(1, &r51) == 0);
            /* mod24 fn_43B3_4BCC: my=4, enemy=3, lead=80 -> rhs=120; 2*60=120->true, 2*59=118->false */
            bool r_hi = kassen_battle_rout_check_43b3_4bcc(true, 4, 3, 80, 2, 60);
            bool r_lo = kassen_battle_rout_check_43b3_4bcc(true, 4, 3, 80, 2, 59);
            s51_rout = (r_hi && !r_lo) ? 1 : 0;
            /* mod25 fn_4C33_20DC: phase=3, base=0 -> upgraded to 2 -> returns 4 */
            s51_allow = kassen_prebattle_allowance_4c33_20dc(3, 0);
            bool allow_ok = (s51_allow == 4 && kassen_prebattle_allowance_4c33_20dc(1, 1) == 1);
            /* mod26 fn_544F_0D34: active & 256B -> 16 blocks; inactive -> 0 */
            s51_dma = turn_dma_blocks_544f_0d34(true, 256);
            bool dma_ok = (s51_dma == 16 && turn_dma_blocks_544f_0d34(false, 256) == 0);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s51_ret = 0u;
            s51_ret_st = vm38cd_start_resident_entry(&vm, 0, &s51_ret);
            s51_efc = vm.yielded_at_0efc;
            s51_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_mod21_26_ok = (s51_tiles == 42 && s51_cols == 7 && s51_rows == 6 &&
                               fmt_ok && sub_ok && s51_rout == 1 && allow_ok && dma_ok &&
                               s51_ret_st == VM38CD_YIELD && s51_efc && s51_unh == 0);
        }
        printf("[VM38CD-SDL] resident_mod21_26_pcode_formulas ok=%d tiles=%d(%dx%d) fmt=%s sub=%d rout=%d allow=%d dma=%d ret_st=%s efc=%d unh=%d\n",
               res_mod21_26_ok ? 1 : 0, s51_tiles, s51_cols, s51_rows, s51_fmt,
               s51_sub, s51_rout, s51_allow, s51_dma,
               vm38cd_status_str(s51_ret_st), s51_efc ? 1 : 0, s51_unh);

        /* 52. V45 Live Integration Verification: V40/V42/V43/V44 bit-exact formulas
         * executed inside real ai_run_turn(), turn_run_month_cycle(), kassen_command(),
         * and kassen_grid_ai_step() loops */
        bool res_live_int_ok = false;
        uint32_t s52_dom = 0u, s52_cmdq = 0u, s52_wardip = 0u;
        uint32_t s52_cyc = 0u, s52_kcmd = 0u, s52_gstep = 0u;
        Vm38cdStatus s52_ret_st = VM38CD_ERR_UNHANDLED_OP;
        bool s52_efc = false;
        int s52_unh = -1;
        {
            uint32_t d0=0, c0=0, w0=0, cy0=0, e0=0, q0=0, f0=0, dm0=0, kc0=0, gs0=0, rc0=0;
            ai_live_formula_stats(&d0, &c0, &w0);
            turn_live_formula_stats(&cy0, &e0, &q0, &f0, &dm0);
            kassen_live_formula_stats(&kc0, &gs0, &rc0);

            Scenario sc52 = sc;
            TurnState ts52;
            turn_init(&ts52, &sc52, 0);
            AiReport rep52;
            ai_run_turn(&ts52, &sc52, &rep52);

            GameSettings cfg52;
            memset(&cfg52, 0, sizeof(cfg52));
            cfg52.difficulty = 1;
            TurnResult tres52;
            uint32_t r52 = 0x11850324u;
            (void)turn_run_month_cycle(&ts52, &sc52, 0, &cfg52, NULL, NULL, NULL, &r52, &tres52, NULL, NULL, NULL);

            KassenState ks52;
            kassen_begin(&ks52, &sc52, 0, (sc52.num_castles > 1) ? 1 : 0, sc52.castles[0].lord_officer_id);
            if (ks52.active) {
                KassenGridState g52;
                kassen_grid_init(&g52, &ks52);
                kassen_grid_ai_step(&g52, &ks52);
                (void)kassen_command(&ks52, &sc52, KASSEN_CMD_CHARGE);
            }

            uint32_t d1=0, c1=0, w1=0, cy1=0, e1=0, q1=0, f1=0, dm1=0, kc1=0, gs1=0, rc1=0;
            ai_live_formula_stats(&d1, &c1, &w1);
            turn_live_formula_stats(&cy1, &e1, &q1, &f1, &dm1);
            kassen_live_formula_stats(&kc1, &gs1, &rc1);

            s52_dom    = d1 - d0;
            s52_cmdq   = c1 - c0;
            s52_wardip = w1 - w0;
            s52_cyc    = cy1 - cy0;
            s52_kcmd   = kc1 - kc0;
            s52_gstep  = gs1 - gs0;

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s52_ret = 0u;
            s52_ret_st = vm38cd_start_resident_entry(&vm, 0, &s52_ret);
            s52_efc = vm.yielded_at_0efc;
            s52_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_live_int_ok = (s52_dom > 0u && s52_cyc >= 1u &&
                               (f1 - f0) >= 1u && (dm1 - dm0) >= 16u &&
                               s52_kcmd >= 1u && s52_gstep >= 1u &&
                               s52_ret_st == VM38CD_YIELD && s52_efc && s52_unh == 0);
        }
        printf("[VM38CD-SDL] resident_v40_44_live_integration ok=%d dom75=%u cmdq=%u wardip=%u cyc=%u kcmd=%u gstep=%u ret_st=%s efc=%d unh=%d\n",
               res_live_int_ok ? 1 : 0, s52_dom, s52_cmdq, s52_wardip, s52_cyc, s52_kcmd, s52_gstep,
               vm38cd_status_str(s52_ret_st), s52_efc ? 1 : 0, s52_unh);

        /* Test 53 (V46): 1:1 Pure-C Decompilation Batch 1 — VM38CD Bit-Exact Oracle */
        bool res_decomp_b1_ok = false;
        PcodeDecompOracleReport s53_rep;
        memset(&s53_rep, 0, sizeof(s53_rep));
        int s53_installed = 0;
        Vm38cdStatus s53_ret_st = VM38CD_ERR_BAD_IMAGE;
        bool s53_efc = false;
        int  s53_unh = 0;
        {
            bool oracle_ok = pcode_decomp_verify_oracle(&vm, &s53_rep);
            s53_installed = pcode_decomp_install_overrides(&vm);

            bool prev_probe = vm.probe_mode;
            vm.probe_mode = false;
            vm.unhandled_count = 0;
            uint32_t s53_ret = 0u;
            s53_ret_st = vm38cd_start_resident_entry(&vm, 0, &s53_ret);
            s53_efc = vm.yielded_at_0efc;
            s53_unh = vm.unhandled_count;
            vm38cd_abort_resident(&vm);
            vm.probe_mode = prev_probe;

            res_decomp_b1_ok = (oracle_ok &&
                                s53_rep.total_registered == 2118 &&
                                s53_rep.oracle_passed == 2118 &&
                                s53_rep.oracle_failed == 0 &&
                                s53_installed == 2118 &&
                                s53_ret_st == VM38CD_YIELD && s53_efc && s53_unh == 0);
        }
        printf("[VM38CD-SDL] resident_v46_pcode_1to1_oracle ok=%d pass=%d/%d fail=%d inst=%d first_fail=%s(vm=%u,c=%u) ret_st=%s efc=%d unh=%d\n",
               res_decomp_b1_ok ? 1 : 0, s53_rep.oracle_passed, s53_rep.total_registered,
               s53_rep.oracle_failed, s53_installed,
               (s53_rep.first_fail_idx >= 0) ? s53_rep.first_fail_name : "none",
               s53_rep.first_vm_ret, s53_rep.first_c_ret,
               vm38cd_status_str(s53_ret_st), s53_efc ? 1 : 0, s53_unh);

        printf("[VM38CD-SDL-SELFTEST] %s\n",
               (ui_ok && inp_ok && pcode_ok && map_ok && cmd_ok && bat_modal_ok && tac_ok && vm_dmg_ok && off_ok && sl_ok && kao_ok && sc_bgm_ok && title_sv_ok && ng_18a6_ok && usave_ok && ai_turn_ok && evt_cg_ok && court_diplo_ok && res_loop_ok && bi_ok && br_ui_ok && sub_chain_ok && mm_handoff_ok && strat_sub_ok && msg_stream_ok && strat_bat_ok && msg_fmt_ok && ai_inv_bat_ok && res_ev_sv_ok && res_crt_off_ok && res_bgm_ok && res_end_ok && res_pcode_chron_ok && res_chron_sync_ok && res_off_tr_ok && res_tr_persist_ok && res_tr_bat_ok && res_duel_ui_ok && res_pow_ok && res_stg_ok && res_march_ok && res_naval_bat_ok && res_fleet_tide_ok && res_hist_naval_ok && res_open_end_ok && res_fmdrv_drv_ok && res_shell_grp_ok && res_hal_thunks_ok && res_mod07_10_ok && res_obj_stl_ok && res_mod11_15_ok && res_mod16_20_ok && res_mod21_26_ok && res_live_int_ok && res_decomp_b1_ok)
               ? "ALL PASS" : "FAIL");

        vm38cd_destroy(&vm);
        free_decoded_image(&cur_evt_cg); npk_free(&evt_pack); npk_free(&item_pack); npk_free(&hkumi_pack); npk_free(&hikback_pack); npk_free(&stl_pack); raw_sprite_free_bank(&hikuchi_bank); raw_sprite_free_bank(&obj_bank);
        free_decoded_image(&cur_portrait); free(kao_data); free(japan_map); free(pld_data); free(jis_data); free(chr_data);
        hal_video_shutdown();
        return;
    }

    /* Interactive 60 FPS SDL2 PC-98 VM runtime window */
    int cur_sc_idx = 0;
    bool bgm_muted = false;
    int cur_bgm_track = -1;
    const char *cur_bgm_label = "OPENING";
    Vm38cdCampaign camp;
    vm38cd_campaign_init(&camp, &vm, &sc, cur_sc_idx);
    if (fmbank_ok) {
        vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, VM38CD_END_NONE, true, false, 0, false, NULL,
                                           false, false, false, false, (int)camp.month,
                                           &cur_bgm_track, &cur_bgm_label);
    }
    int sel = 11; /* Default highlight: cmd_waka_banquet */
    int scroll = 0;
    const int vis_rows = 12;
    bool map_view = (japan_map != NULL);
    int map_scroll_x = 520;
    uint32_t map_march_tick = 0u;
    Vm38cdMapMarch map_marches[4];
    int map_march_cnt = 0;
    memset(map_marches, 0, sizeof(map_marches)); /* Centered on Kinai / Kyoto */
    int sel_castle = 0;
    int tgt_idx = 0;
    int cmd_sel = 0;
    bool battle_modal = false;
    bool battle_return_to_res = false;
    bool event_return_to_res = false;
    bool savedata_return_to_res = false;
    bool court_return_to_res = false;
    bool officer_return_to_res = false;
    Vm38cdEndingKind ending_kind = VM38CD_END_NONE;
    EndingEvaluation ending_eval;
    memset(&ending_eval, 0, sizeof(ending_eval));
    MovieState res_movie;
    movie_init(&res_movie);
    ImageDecoded cur_end_cg;
    memset(&cur_end_cg, 0, sizeof(cur_end_cg));
    int cur_end_cg_blk = -1;
    int camp_start_year = sc.year;
    int camp_start_month = sc.month;
    CampaignChronicle res_chronicle;
    event_chronicle_init(&res_chronicle);
    event_chronicle_add(&res_chronicle, sc.year, sc.month, 0, "Campaign Begun (0x1EF7C)");
    bool chronicle_modal = false;
    bool chronicle_return_to_res = false;
    int chronicle_scroll = 0;
    uint16_t pcode_evt_mask = 0u;
    uint8_t hist_naval_evt_mask = 0u;
    uint32_t pcode_evt_rng = 0x11800901u;
    TreasureState res_treasures;
    treasure_init(&res_treasures, &sc);
    int bat_cmd_sel = 0;
    int bat_att_form = KASSEN_FORM_GYORIN;
    bool officer_modal = false;
    bool stl_banner_overlay = false;
    int off_sel = 0;
    int off_act_sel = 0;
    bool title_modal = true;
    int title_sel = 0;
    bool savedata_modal = false;
    int slot_sel = 0;
    int player_fid = 0;
    bool faction_modal = false;
    int fac_sel = 0;
    int fac_scroll = 0;
    Vm38cdFactionRow fac_rows[MAX_FACTIONS];
    int fac_count = vm38cd_collect_factions(&sc, fac_rows);
    uint32_t last_ng_steps = 0u;
    bool event_modal = false;
    int cur_evt_idx = 0;
    uint32_t evt_shown_mask = 0u;
    uint32_t last_evt_steps = 0u;
    EventEffectResult last_evt_eff;
    memset(&last_evt_eff, 0, sizeof(last_evt_eff));
    bool court_modal = false;
    int court_sel = 0;
    bool resident_modal = false;
    int  res_strat_tab = 0;
    int res_entry_idx = 0;
    Vm38cdStatus res_last_st = VM38CD_OK;
    uint32_t res_last_ret = 0u;
    int court_target_fid = 1;
    int court_prestige = 50;
    int court_rank = turn_court_rank_for_prestige(court_prestige);
    uint8_t diplo_rel[MAX_FACTIONS];
    for (int i = 0; i < MAX_FACTIONS; i++) diplo_rel[i] = 50u;
    DosSaveInfo dos_slots[DOS_SLOT_COUNT];
    snprintf(vm.user_savedata_path, sizeof(vm.user_savedata_path), "%s", VM38CD_USER_SAVEDATA_PATH);
    int dos_used_slots = vm38cd_scan_savedata_slots_at(vm38cd_active_savedata_path(), dos_slots);
    {
        /* Prime 0xDE SWITCH_W + CFile::Open on startup so title telemetry shows live hit */
        uint8_t init_hdr[18];
        uint32_t init_st = 0u, init_sw = 0u;
        (void)vm38cd_probe_cfile_switch_savedata(&vm, 0, init_hdr, &init_st, &init_sw);
    }
    KassenState vm_ks;
    KassenGridState vm_gs;
    KassenDuelState vm_ds;
    bool duel_modal = false;
    int duel_branch_sel = 0;
    uint32_t duel_anim_tick = 0u;
    bool pow_modal = false;
    bool pow_done = false;
    int pow_oid = -1;
    int pow_sel = 0;
    char pow_status[96] = {0};
    memset(&vm_ks, 0, sizeof(vm_ks));
    memset(&vm_ds, 0, sizeof(vm_ds));
    memset(&vm_gs, 0, sizeof(vm_gs));
    char last_log[128] = "MAP: Click/TAB castle, T=Target, 1-6 Domestic/March, C=NextMon";
    uint32_t last_ret = 0u, last_steps = 0u;
    Vm38cdStatus last_st = VM38CD_OK;
    bool need_redraw = true;

    while (!inp.quit) {
        input_poll(&inp);
        bool trigger_run = false;
        bool trigger_castle_cmd = false;
        bool trigger_bat_cmd = false;
        bool trigger_off_cmd = false;
        bool trigger_quicksave = false;
        bool trigger_quickload = false;
        bool trigger_turn_all = false;
        bool trigger_bat_all = false;
        bool trigger_camp_step = false;

        int cur_tgts[8] = {0};
        int cur_enemy_cnt = 0;
        int cur_tgt_cnt = vm38cd_collect_march_targets(&sc, &vm, sel_castle, cur_tgts, &cur_enemy_cnt);
        if (cur_tgt_cnt <= 0) { cur_tgts[0] = (sel_castle + 1) % sc.num_castles; cur_tgt_cnt = 1; }
        if (tgt_idx >= cur_tgt_cnt) tgt_idx = 0;
        int cur_tgt = cur_tgts[tgt_idx];

        int cur_oids[32] = {0};
        int cur_noff = vm38cd_collect_castle_officers(&sc, &vm, sel_castle, cur_oids);
        if (off_sel >= cur_noff) off_sel = (cur_noff > 0) ? (cur_noff - 1) : 0;

        if (inp.key == YPHZ_KEY_F5) {
            trigger_quicksave = true;
        } else if (inp.key == YPHZ_KEY_F9) {
            trigger_quickload = true;
        } else if (inp.key == YPHZ_KEY_F1 || inp.key == YPHZ_KEY_F2) {
            int next_sc = (inp.key == YPHZ_KEY_F2)
                          ? ((cur_sc_idx + 1) % MAX_SCENARIOS)
                          : ((cur_sc_idx + MAX_SCENARIOS - 1) % MAX_SCENARIOS);
            if (vm38cd_switch_scenario(&vm, &sc, &camp, next_sc)) {
                cur_sc_idx = next_sc;
                battle_modal = false;
                officer_modal = false;
                sel_castle = 0;
                tgt_idx = 0;
                cur_portrait_oid = -1;
                snprintf(last_log, sizeof(last_log), "SCENARIO %d (%u/%02u): CLANS=%u TRP=%u",
                         cur_sc_idx + 1, (unsigned)camp.year, (unsigned)camp.month,
                         (unsigned)camp.active_clans, (unsigned)camp.total_troops);
                need_redraw = true;
            }
        } else if (inp.key == YPHZ_KEY_F11 || (inp.lbutton_pressed && inp.mouse_y < 28 && inp.mouse_x >= 588)) {
            encoding_set_lang(encoding_is_zh() ? ENCODING_LANG_JA : ENCODING_LANG_ZH);
            snprintf(last_log, sizeof(last_log), "UI LANG: %s (JIS.FNT + zh_hans_table)",
                     encoding_is_zh() ? "ZH (Simplified)" : "JA (Original)");
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_F12) {
            bgm_muted = !bgm_muted;
            fmdrv_set_muted(&fmdrv, bgm_muted);
            snprintf(last_log, sizeof(last_log), "PC-98 OPL2 BGM: %s", bgm_muted ? "MUTED" : "PLAYING");
            need_redraw = true;
        } else if (res_movie.active) {
            if (inp.key != YPHZ_KEY_NONE || inp.lbutton_pressed || inp.rbutton_pressed) {
                movie_stop(&res_movie);
                if (pld_data) hal_video_load_pld_bank(pld_data, 0);
                snprintf(last_log, sizeof(last_log), "MOVIE SKIPPED (%s)", movie_pack_name(res_movie.kind));
                need_redraw = true;
            }
        } else if (ending_kind != VM38CD_END_NONE) {
            if (inp.key == YPHZ_KEY_M) {
                movie_set_ending_variant(&res_movie, movie_ending_variant_for_faction(player_fid));
                if (movie_start(&res_movie, MOVIE_KIND_END, false, "games/yphz")) {
                    if (fmbank_ok) fmdrv_player_sync_scene(&fmdrv, &fmbank, FMDRV_SCENE_ENDING);
                    snprintf(last_log, sizeof(last_log), "END.EXE STORYBOARD (VAR %d)",
                             movie_ending_variant_for_faction(player_fid));
                    need_redraw = true;
                }
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE ||
                inp.key == YPHZ_KEY_ESCAPE || inp.lbutton_pressed) {
                ending_kind = VM38CD_END_NONE;
                (void)vm38cd_switch_scenario(&vm, &sc, &camp, 0);
                cur_sc_idx = 0;
                camp_start_year = sc.year;
                camp_start_month = sc.month;
                event_chronicle_init(&res_chronicle);
                event_chronicle_add(&res_chronicle, sc.year, sc.month, 0, "Campaign Begun (0x1EF7C)");
                chronicle_scroll = 0;
                pcode_evt_mask = 0u;
                treasure_init(&res_treasures, &sc);
                res_entry_idx = 0; /* Return to 0x1E070 Title/Start Menu */
                res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                resident_modal = true;
                title_modal = false;
                snprintf(last_log, sizeof(last_log), "ENDING -> 0x1E070 TITLE MENU (%s)",
                         vm38cd_status_str(res_last_st));
                need_redraw = true;
            }
        } else if (chronicle_modal) {
            if (inp.key == YPHZ_KEY_ESCAPE || inp.key == YPHZ_KEY_C) {
                chronicle_modal = false;
                if (chronicle_return_to_res) {
                    chronicle_return_to_res = false;
                    res_entry_idx = 1;
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                    resident_modal = true;
                }
                need_redraw = true;
            } else if ((inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) && chronicle_scroll > 0) {
                chronicle_scroll--;
                need_redraw = true;
            } else if ((inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) && chronicle_scroll + 1 < res_chronicle.count) {
                chronicle_scroll++;
                need_redraw = true;
            }
        } else if (inp.key == YPHZ_KEY_O && !faction_modal && !savedata_modal && !battle_modal && !event_modal && !court_modal && !officer_modal) {
            if (movie_start(&res_movie, MOVIE_KIND_OPEN, false, "games/yphz")) {
                if (fmbank_ok) fmdrv_player_sync_scene(&fmdrv, &fmbank, FMDRV_SCENE_OPENING);
                snprintf(last_log, sizeof(last_log), "OPEN.EXE 4-ACT STORYBOARD");
                need_redraw = true;
            }
        } else if (inp.key == YPHZ_KEY_H && !title_modal && !faction_modal && !savedata_modal && !battle_modal) {
            event_modal = !event_modal;
            if (event_modal) {
                court_modal = false;
                officer_modal = false;
                const HistoricalEvent *ev = event_at(cur_evt_idx);
                if (ev && evt_pack.data && ev->block != cur_evt_cg_blk) {
                    free_decoded_image(&cur_evt_cg);
                    if (npk_decode(&evt_pack, ev->block, &cur_evt_cg)) cur_evt_cg_blk = ev->block;
                }
            }
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_I && !title_modal && !faction_modal && !savedata_modal && !battle_modal && !resident_modal && !court_modal) {
            court_modal = !court_modal;
            if (court_modal) {
                event_modal = false;
                officer_modal = false;
                if (court_target_fid == player_fid) court_target_fid = (player_fid + 1) % MAX_FACTIONS;
            }
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_F && !title_modal && !faction_modal && !savedata_modal && !battle_modal) {
            resident_modal = !resident_modal;
            if (resident_modal) {
                event_modal = false;
                court_modal = false;
                officer_modal = false;
                res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                snprintf(last_log, sizeof(last_log),
                         "RESIDENT %s: %s (depth=%d sw=%u steps=%u)",
                         k_vm38cd_res_entries[res_entry_idx].name,
                         vm38cd_status_str(res_last_st), vm.depth,
                         (unsigned)vm.switch_dispatches, (unsigned)vm.res_total_steps);
            } else {
                vm38cd_abort_resident(&vm);
                snprintf(last_log, sizeof(last_log), "RESIDENT LOOP EXITED -> MAP");
            }
            need_redraw = true;
        } else if (resident_modal && res_entry_idx == 1 && map_view && japan_map) {
            bool do_end_turn = false;
            bool do_savedata = false;
            bool do_switch   = false;
            bool do_exit     = false;
            int  run_sub     = -1;
            if (inp.key == YPHZ_KEY_ESCAPE) {
                do_exit = true;
            } else if (inp.key == YPHZ_KEY_TAB) {
                do_switch = true;
            } else if (inp.key == YPHZ_KEY_L) {
                do_savedata = true;
            } else if (inp.key == YPHZ_KEY_O) {
                res_strat_tab = 2;
                run_sub = 2;
            } else if (inp.key == YPHZ_KEY_I) {
                res_strat_tab = 3;
                run_sub = 2;
            } else if (inp.key == YPHZ_KEY_C) {
                resident_modal = false;
                chronicle_modal = true;
                chronicle_return_to_res = true;
                chronicle_scroll = (res_chronicle.count > 12) ? (res_chronicle.count - 12) : 0;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                map_scroll_x -= 48;
                if (map_scroll_x < 0) map_scroll_x = 0;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                map_scroll_x += 48;
                if (map_scroll_x > map_w - PC98_WIDTH) map_scroll_x = map_w - PC98_WIDTH;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                do_end_turn = true;
            } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_4) {
                run_sub = (int)(inp.key - YPHZ_KEY_1);
            } else if (inp.lbutton_pressed) {
                if (inp.mouse_x < 432 && inp.mouse_y >= 32 && inp.mouse_y < 268) {
                    int hit = vm38cd_hit_test_castle(&sc, map_scroll_x, map_h, inp.mouse_x, inp.mouse_y);
                    if (hit >= 0) {
                        Vm38cdStatus sst = vm38cd_hal_strat_select_castle(&vm, (uint16_t)hit,
                                                                          (uint16_t)inp.mouse_x,
                                                                          (uint16_t)inp.mouse_y);
                        sel_castle = hit;
                        tgt_idx = 0;
                        snprintf(last_log, sizeof(last_log),
                                 "18A6:5F9A SELECT C#%02d @(%d,%d) DS91AE=%u %s",
                                 hit, inp.mouse_x, inp.mouse_y,
                                 (unsigned)vm38cd_rd16(&vm, vm.ds, 0x91AEu),
                                 vm38cd_status_str(sst));
                        need_redraw = true;
                    }
                } else if (inp.mouse_x >= 438 && inp.mouse_x < 628 && inp.mouse_y >= 80 && inp.mouse_y < 100) {
                    int t = (inp.mouse_x - 438) / 38;
                    if (t >= 0 && t < 4) {
                        res_strat_tab = t;
                        need_redraw = true;
                    } else if (t == 4) {
                        do_end_turn = true;
                    }
                } else if (inp.mouse_x >= 438 && inp.mouse_x < 628 && inp.mouse_y >= 106 && inp.mouse_y < 218) {
                    int r = (inp.mouse_y - 106) / 28;
                    if (r >= 0 && r < 4) run_sub = r;
                } else if (inp.mouse_y >= 328 && inp.mouse_y < 352 && inp.mouse_x >= 22 && inp.mouse_x < 470) {
                    int bi = (inp.mouse_x - 22) / 112;
                    if (bi == 0) do_end_turn = true;
                    else if (bi == 1) do_savedata = true;
                    else if (bi == 2) do_switch = true;
                    else if (bi == 3) do_exit = true;
                }
            } else if (inp.rbutton_pressed) {
                int cx = inp.mouse_x < 0 ? 0 : (inp.mouse_x > 639 ? 639 : inp.mouse_x);
                int cy = inp.mouse_y < 0 ? 0 : (inp.mouse_y > 399 ? 399 : inp.mouse_y);
                vm38cd_wr16(&vm, vm.ds, 0x08ACu, (uint16_t)cx);
                vm38cd_wr16(&vm, vm.ds, 0x08AEu, (uint16_t)cy);
                res_strat_tab = 0;
                need_redraw = true;
            }

            if (run_sub >= 0) {
                if (res_strat_tab == 1 && run_sub == 3) {
                    if (cur_tgt_cnt > 0) tgt_idx = (tgt_idx + 1) % cur_tgt_cnt;
                    need_redraw = true;
                } else if (res_strat_tab == 2 && run_sub == 2) {
                    cur_noff = vm38cd_collect_castle_officers(&sc, &vm, sel_castle, cur_oids);
                    resident_modal = false;
                    officer_modal = true;
                    officer_return_to_res = true;
                    off_sel = 0;
                    snprintf(last_log, sizeof(last_log),
                             "0x1EF7C->OFFICER PANEL C#%02d (%d stationed)", sel_castle, cur_noff);
                    need_redraw = true;
                } else if (res_strat_tab == 2 && run_sub == 3) {
                    int nxt = (sel_castle + 1) % sc.num_castles;
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)nxt, 200u, 150u);
                    sel_castle = nxt; tgt_idx = 0;
                    need_redraw = true;
                } else if (res_strat_tab == 3 && run_sub == 2) {
                    if (court_target_fid == player_fid) court_target_fid = (player_fid + 1) % MAX_FACTIONS;
                    resident_modal = false;
                    court_modal = true;
                    court_return_to_res = true;
                    snprintf(last_log, sizeof(last_log),
                             "0x1EF7C->COURT/DIPLO F#%02d (PREST=%d RANK=%s)",
                             player_fid, court_prestige, turn_court_rank_ascii(court_rank));
                    need_redraw = true;
                } else if (res_strat_tab == 1 && run_sub == 2) {
                    Vm38cdStatus bst = VM38CD_OK;
                    uint32_t b_enter_steps = 0u;
                    (void)vm38cd_enter_battle_from_strat(&vm, &sc, &vm_ks, &vm_gs,
                                                         sel_castle, cur_tgt, -1, false,
                                                         &bst, &b_enter_steps,
                                                         last_log, sizeof(last_log));
                    if (vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, sel_castle, cur_tgt, NULL)) {
                        char nv_hint[96] = {0};
                        if (vm38cd_apply_naval_battle_setup(&vm_ks, &vm_gs, &sc, true, nv_hint, sizeof(nv_hint)) &&
                            nv_hint[0] != '\0') {
                            snprintf(last_log, sizeof(last_log), "%s", nv_hint);
                        }
                    }
                    last_steps = b_enter_steps;
                    bat_cmd_sel = 0;
                    resident_modal = false;
                    battle_modal = true;
                    battle_return_to_res = true;
                    res_entry_idx = 4; /* 0x214E8 Battle Phase Loop */
                    if (fmbank_ok) fmdrv_play_se(&fmdrv, OPL2_SE_HORN, !bgm_muted);
                    need_redraw = true;
                } else if (res_strat_tab == 3 && run_sub == 3) {
                    do_end_turn = true;
                } else {
                    (void)vm38cd_exec_strat_submenu_cmd(&vm, &sc, &camp, res_strat_tab, run_sub,
                                                        sel_castle, cur_tgt, player_fid,
                                                        last_log, sizeof(last_log));
                    need_redraw = true;
                }
            }
            if (do_exit) {
                vm38cd_abort_resident(&vm);
                resident_modal = false;
                snprintf(last_log, sizeof(last_log), "RESIDENT LOOP EXITED -> MAP");
                need_redraw = true;
            } else if (do_savedata) {
                dos_used_slots = vm38cd_scan_savedata_slots_at(vm38cd_active_savedata_path(), dos_slots);
                resident_modal = false;
                savedata_modal = true;
                savedata_return_to_res = true;
                snprintf(last_log, sizeof(last_log),
                         "0x1EF7C SAVEDATA (%s: %d/%d used)",
                         vm38cd_active_savedata_path(), dos_used_slots, DOS_SLOT_COUNT);
                need_redraw = true;
            } else if (do_switch) {
                res_entry_idx = (res_entry_idx + 1) % VM38CD_RES_ENTRY_COUNT;
                res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                need_redraw = true;
            } else if (do_end_turn) {
                if (!vm38cd_is_resident_active(&vm)) {
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                }
                vm38cd_hal_push_key(&vm, 0x000Du);
                res_last_st = vm38cd_resume_resident(&vm, &res_last_ret);
                vm38cd_sync_scenario_from_ram(&vm, &sc);
                int ai_clans = 0, ai_acts = 0;
                uint32_t ai_stp = 0u;
                AiReport ai_rep;
                memset(&ai_rep, 0, sizeof(ai_rep));
                (void)vm38cd_step_month_with_ai(&vm, &sc, &camp, player_fid,
                                                &ai_clans, &ai_acts, &ai_rep, &ai_stp);
                if (ai_rep.pending_count > 0) {
                    map_march_cnt = 0;
                    for (int pi = 0; pi < ai_rep.pending_count && pi < 4; pi++) {
                        const AiPendingBattle *pbi = &ai_rep.pending[pi];
                        map_marches[map_march_cnt].from_cid = pbi->from;
                        map_marches[map_march_cnt].to_cid = pbi->to;
                        map_marches[map_march_cnt].faction_id = sc.castles[pbi->from].faction_id;
                        map_marches[map_march_cnt].troops = sc.castles[pbi->from].troops;
                        map_marches[map_march_cnt].is_naval = vm38cd_is_naval_route(japan_map, map_w, map_h, &sc,
                                                                                    pbi->from, pbi->to, NULL);
                        map_marches[map_march_cnt].is_enemy = true;
                        map_marches[map_march_cnt].ttl = 120;
                        map_march_cnt++;
                    }
                    const AiPendingBattle *pb = &ai_rep.pending[0];
                    Vm38cdStatus bst = VM38CD_OK;
                    uint32_t b_enter_steps = 0u;
                    (void)vm38cd_enter_battle_from_strat(&vm, &sc, &vm_ks, &vm_gs,
                                                         pb->from, pb->to, pb->officer, true,
                                                         &bst, &b_enter_steps,
                                                         last_log, sizeof(last_log));
                    if (vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, pb->from, pb->to, NULL)) {
                        char nv_hint[96] = {0};
                        if (vm38cd_apply_naval_battle_setup(&vm_ks, &vm_gs, &sc, true, nv_hint, sizeof(nv_hint)) &&
                            nv_hint[0] != '\0') {
                            snprintf(last_log, sizeof(last_log), "%s", nv_hint);
                        }
                    }
                    last_steps = b_enter_steps;
                    bat_cmd_sel = 0;
                    sel_castle = pb->to;
                    resident_modal = false;
                    battle_modal = true;
                    battle_return_to_res = true;
                    res_entry_idx = 4; /* 0x214E8 Battle Phase Loop */
                } else if (vm38cd_check_campaign_ending(&sc, player_fid, camp_start_year, camp_start_month,
                                                        (int)camp.year, (int)camp.month,
                                                        &ending_kind, &ending_eval, NULL, NULL)) {
                    int eblk = (ending_kind == VM38CD_END_UNIFIED) ? 4 : 5;
                    if (evt_pack.data && eblk != cur_end_cg_blk) {
                        free_decoded_image(&cur_end_cg);
                        if (npk_decode(&evt_pack, eblk, &cur_end_cg)) cur_end_cg_blk = eblk;
                    }
                    resident_modal = false;
                    if (fmbank_ok) {
                        fmdrv_play_se(&fmdrv, (ending_kind == VM38CD_END_UNIFIED) ? OPL2_SE_FANFARE : OPL2_SE_SWORD, !bgm_muted);
                    }
                    snprintf(last_log, sizeof(last_log), "CAMPAIGN ENDING: %s (SCORE=%d GRADE=%c)",
                             (ending_kind == VM38CD_END_UNIFIED) ? event_ending_name(ending_eval.variant) : "DEFEAT",
                             ending_eval.score, ending_eval.grade);
                } else {
                    snprintf(last_log, sizeof(last_log),
                             "0x1EF7C END %u/%02u AI:%d DOM=%d ATK=%d CAP=%d",
                             (unsigned)camp.year, (unsigned)camp.month,
                             ai_clans, ai_rep.domestic, ai_rep.attacks, ai_rep.captures);
                    uint16_t p_bit = event_check_strategic_pcode(&sc, cur_sc_idx,
                                                                 (int)camp.year, (int)camp.month,
                                                                 (int)diplo_rel[1], &pcode_evt_mask);
                    int ev_hit = (p_bit != 0u) ? vm38cd_pcode_event_idx(p_bit)
                                               : event_match_date((int)camp.year, (int)camp.month);
                    if (ev_hit >= 0 && (p_bit != 0u || !(evt_shown_mask & (1u << (unsigned)(ev_hit & 31))))) {
                        event_chronicle_add(&res_chronicle, (int)camp.year, (int)camp.month, 0,
                                            (p_bit != 0u) ? vm38cd_pcode_event_label(p_bit)
                                                          : (event_at(ev_hit) ? event_at(ev_hit)->name_ascii : "Historical Event"));
                        cur_evt_idx = ev_hit;
                        evt_shown_mask |= (1u << (unsigned)(ev_hit & 31));
                        const HistoricalEvent *ev = event_at(cur_evt_idx);
                        if (ev && evt_pack.data && ev->block != cur_evt_cg_blk) {
                            free_decoded_image(&cur_evt_cg);
                            if (npk_decode(&evt_pack, ev->block, &cur_evt_cg)) cur_evt_cg_blk = ev->block;
                        }
                        vm38cd_trigger_historical_event(&vm, &sc, player_fid, cur_evt_idx,
                                                        &court_prestige, &last_evt_eff, &last_evt_steps);
                        court_rank = turn_court_rank_for_prestige(court_prestige);
                        resident_modal = false;
                        event_modal = true;
                        event_return_to_res = true;
                    }
                }
                need_redraw = true;
            } else if (vm38cd_is_resident_active(&vm)) {
                res_last_st = vm38cd_resume_resident(&vm, &res_last_ret);
            }
        } else if (resident_modal) {
            uint16_t send_key = 0u;
            bool send_choice = false;
            uint16_t choice_val = 0u;
            bool send_mouse = false;
            uint16_t mouse_btn = 0u;
            uint16_t mouse_cx = 0u, mouse_cy = 0u;
            bool switch_entry = false;
            bool exit_res = false;
            if (inp.key == YPHZ_KEY_ESCAPE) {
                exit_res = true;
            } else if (inp.key == YPHZ_KEY_TAB) {
                switch_entry = true;
            } else if (inp.key == YPHZ_KEY_0) {
                send_choice = true; choice_val = 0u;
            } else if (inp.key == YPHZ_KEY_1) {
                send_choice = true; choice_val = 1u;
            } else if (inp.key == YPHZ_KEY_2) {
                send_choice = true; choice_val = 2u;
            } else if (inp.key == YPHZ_KEY_9) {
                send_choice = true; choice_val = 0xFFFFu;
            } else if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                send_key = 0x000Bu;
            } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                send_key = 0x000Au;
            } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                send_key = 0x0008u;
            } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                send_key = 0x000Cu;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                send_key = 0x000Du;
            } else if (inp.key >= YPHZ_KEY_3 && inp.key <= YPHZ_KEY_8) {
                send_key = (uint16_t)('3' + (inp.key - YPHZ_KEY_3));
            } else if (inp.lbutton_pressed && inp.mouse_y >= 306 && inp.mouse_y < 328 &&
                       inp.mouse_x >= 56 && inp.mouse_x < 588) {
                int b = (inp.mouse_x - 56) / 76;
                if (b == 0) { send_choice = true; choice_val = 0u; }
                else if (b == 1) { send_choice = true; choice_val = 1u; }
                else if (b == 2) { send_choice = true; choice_val = 2u; }
                else if (b == 3) { send_choice = true; choice_val = 0xFFFFu; }
                else if (b == 4) send_key = 0x000Du;
                else if (b == 5) switch_entry = true;
                else if (b == 6) exit_res = true;
            } else if (inp.lbutton_pressed || inp.rbutton_pressed) {
                send_mouse = true;
                mouse_btn = inp.rbutton_pressed ? 2u : 1u;
                int cx = inp.mouse_x;
                int cy = inp.mouse_y;
                if (cx < 0) cx = 0; else if (cx > 639) cx = 639;
                if (cy < 0) cy = 0; else if (cy > 399) cy = 399;
                mouse_cx = (uint16_t)cx;
                mouse_cy = (uint16_t)cy;
            }
            if (exit_res) {
                vm38cd_abort_resident(&vm);
                resident_modal = false;
                snprintf(last_log, sizeof(last_log), "RESIDENT LOOP EXITED -> MAP");
                need_redraw = true;
            } else if (switch_entry) {
                res_entry_idx = (res_entry_idx + 1) % VM38CD_RES_ENTRY_COUNT;
                res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                snprintf(last_log, sizeof(last_log),
                         "RESIDENT %s: %s (depth=%d sw=%u ui=%d steps=%u)",
                         k_vm38cd_res_entries[res_entry_idx].name,
                         vm38cd_status_str(res_last_st), vm.depth,
                         (unsigned)vm.switch_dispatches, vm.ui_ops_count,
                         (unsigned)vm.res_total_steps);
                need_redraw = true;
            } else if (send_choice || send_key != 0u || send_mouse) {
                if (!vm38cd_is_resident_active(&vm)) {
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                }
                if (send_choice) {
                    vm38cd_hal_push_menu_choice(&vm, choice_val);
                } else if (send_mouse) {
                    vm38cd_hal_push_mouse_click(&vm, mouse_cx, mouse_cy, mouse_btn);
                } else {
                    vm38cd_hal_push_key(&vm, send_key);
                }
                res_last_st = vm38cd_resume_resident(&vm, &res_last_ret);
                if (res_entry_idx == 0 && res_last_st == VM38CD_OK) {
                    if (vm38cd_sync_resident_campaign_launch(&vm, &sc, &camp, &cur_sc_idx, &player_fid, &sel_castle)) {
                        tgt_idx = 0;
                        fac_count = vm38cd_collect_factions(&sc, fac_rows);
                        int mx_c = sc.castles[sel_castle].map_x - 320;
                        if (mx_c < 0) mx_c = 0;
                        if (mx_c > 1696 - 640) mx_c = 1696 - 640;
                        map_scroll_x = mx_c;
                        if (fmbank_ok) {
                            vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, ending_kind, title_modal, resident_modal, res_entry_idx,
                                                               battle_modal, &vm_ks, event_modal, court_modal, officer_modal,
                                                               savedata_modal, (int)camp.month, &cur_bgm_track, &cur_bgm_label);
                        }
                        title_modal = false;
                        res_entry_idx = 1; /* Seamless handoff: 0x1E070 OK -> 0x1EF7C Main Map Loop */
                        res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                        snprintf(last_log, sizeof(last_log),
                                 "0x1E070->0x1EF7C SC%d(%d/%02d) F%d C%d %s(d=%d st=%u)",
                                 cur_sc_idx + 1, sc.year, sc.month, player_fid, sel_castle,
                                 vm38cd_status_str(res_last_st), vm.depth, (unsigned)vm.res_total_steps);
                    }
                } else if (send_mouse) {
                    snprintf(last_log, sizeof(last_log),
                             "RESIDENT MOUSE (%u,%u) B%u -> %s (y=%u ui=%d st=%u)",
                             (unsigned)mouse_cx, (unsigned)mouse_cy, (unsigned)mouse_btn,
                             vm38cd_status_str(res_last_st),
                             (unsigned)vm.yield_count, vm.ui_ops_count,
                             (unsigned)vm.res_total_steps);
                } else {
                    snprintf(last_log, sizeof(last_log),
                             "RESIDENT %s 0x%04X -> %s (y=%u sw=%u ui=%d st=%u)",
                             send_choice ? "CHOICE" : "KEY",
                             (unsigned)(send_choice ? choice_val : send_key),
                             vm38cd_status_str(res_last_st),
                             (unsigned)vm.yield_count, (unsigned)vm.switch_dispatches,
                             vm.ui_ops_count, (unsigned)vm.res_total_steps);
                }
                need_redraw = true;
            } else if (vm38cd_is_resident_active(&vm)) {
                /* Cooperative 60 FPS idle tick: stays VM38CD_YIELD with 0 steps */
                res_last_st = vm38cd_resume_resident(&vm, &res_last_ret);
            }
        } else if (inp.key == YPHZ_KEY_G && !savedata_modal) {
            title_modal = !title_modal;
            faction_modal = false;
            event_modal = false;
            court_modal = false;
            battle_modal = false;
            officer_modal = false;
            dos_used_slots = vm38cd_scan_savedata_slots_at(vm38cd_active_savedata_path(), dos_slots);
            snprintf(last_log, sizeof(last_log), "TITLE MENU (0xDE SWITCH_W=%u): 1:New 2:Savedata 3:Map",
                     (unsigned)vm.switch_dispatches);
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_L && !battle_modal && !officer_modal) {
            savedata_modal = !savedata_modal;
            if (savedata_modal) {
                title_modal = false;
                faction_modal = false;
                dos_used_slots = vm38cd_scan_savedata_slots_at(vm38cd_active_savedata_path(), dos_slots);
                snprintf(last_log, sizeof(last_log), "C:SAVEDATA.GP (%d/10 Used): Click/Enter S01-S03 to Load",
                         dos_used_slots);
            }
            need_redraw = true;
        } else if (title_modal) {
            bool exec_title = false;
            if (inp.key == YPHZ_KEY_ESCAPE) {
                title_modal = false;
                snprintf(last_log, sizeof(last_log), "MAP: Click/TAB castle, G:Title, L:Savedata, 1-6 Cmd");
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                title_sel = (title_sel + 3) % 4;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                title_sel = (title_sel + 1) % 4;
                need_redraw = true;
            } else if (title_sel == 0 && (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A)) {
                cur_sc_idx = (cur_sc_idx + MAX_SCENARIOS - 1) % MAX_SCENARIOS;
                need_redraw = true;
            } else if (title_sel == 0 && (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D)) {
                cur_sc_idx = (cur_sc_idx + 1) % MAX_SCENARIOS;
                need_redraw = true;
            } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_4) {
                title_sel = (int)(inp.key - YPHZ_KEY_1);
                exec_title = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                exec_title = true;
            } else if (inp.lbutton_pressed && inp.mouse_x >= 110 && inp.mouse_x < 530 &&
                       inp.mouse_y >= 114 && inp.mouse_y < 218) {
                int row = (inp.mouse_y - 114) / 26;
                if (row >= 0 && row < 4) {
                    title_sel = row;
                    exec_title = true;
                }
            }
            if (exec_title) {
                if (title_sel == 0) {
                    if (vm38cd_switch_scenario(&vm, &sc, &camp, cur_sc_idx)) {
                        fac_count = vm38cd_collect_factions(&sc, fac_rows);
                        fac_sel = 0; fac_scroll = 0;
                        title_modal = false;
                        faction_modal = true;
                        snprintf(last_log, sizeof(last_log),
                                 "18A6:* SELECT CLAN (S%d, %d Clans): Click/Enter to Start",
                                 cur_sc_idx + 1, fac_count);
                    }
                } else if (title_sel == 1) {
                    title_modal = false;
                    savedata_modal = true;
                    dos_used_slots = vm38cd_scan_savedata_slots_at(vm38cd_active_savedata_path(), dos_slots);
                    snprintf(last_log, sizeof(last_log), "C:SAVEDATA.GP (%d/10 Used): Click/Enter S01-S03 to Load",
                             dos_used_slots);
                } else if (title_sel == 2) {
                    title_modal = false;
                    snprintf(last_log, sizeof(last_log), "MAP: Click/TAB castle, G:Title, L:Savedata, 1-6 Cmd");
                } else if (title_sel == 3) {
                    inp.quit = true;
                }
                need_redraw = true;
            }
        } else if (faction_modal) {
            bool exec_fac = false;
            const int vis_fac = 10;
            if (inp.key == YPHZ_KEY_ESCAPE) {
                faction_modal = false;
                title_modal = true;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                cur_sc_idx = (cur_sc_idx + MAX_SCENARIOS - 1) % MAX_SCENARIOS;
                if (vm38cd_switch_scenario(&vm, &sc, &camp, cur_sc_idx)) {
                    fac_count = vm38cd_collect_factions(&sc, fac_rows);
                    fac_sel = 0; fac_scroll = 0;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                cur_sc_idx = (cur_sc_idx + 1) % MAX_SCENARIOS;
                if (vm38cd_switch_scenario(&vm, &sc, &camp, cur_sc_idx)) {
                    fac_count = vm38cd_collect_factions(&sc, fac_rows);
                    fac_sel = 0; fac_scroll = 0;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                if (fac_count > 0) {
                    fac_sel = (fac_sel + fac_count - 1) % fac_count;
                    if (fac_sel < fac_scroll) fac_scroll = fac_sel;
                    if (fac_sel >= fac_scroll + vis_fac) fac_scroll = fac_sel - vis_fac + 1;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                if (fac_count > 0) {
                    fac_sel = (fac_sel + 1) % fac_count;
                    if (fac_sel < fac_scroll) fac_scroll = fac_sel;
                    if (fac_sel >= fac_scroll + vis_fac) fac_scroll = fac_sel - vis_fac + 1;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                exec_fac = (fac_count > 0);
            } else if (inp.lbutton_pressed && inp.mouse_x >= 60 && inp.mouse_x < 580 &&
                       inp.mouse_y >= 79 && inp.mouse_y < 79 + vis_fac * 16) {
                int row = (inp.mouse_y - 79) / 16;
                int idx = fac_scroll + row;
                if (idx >= 0 && idx < fac_count) {
                    fac_sel = idx;
                    exec_fac = true;
                }
            }
            if (exec_fac && fac_sel >= 0 && fac_sel < fac_count) {
                int chosen_fid = fac_rows[fac_sel].fid;
                int home_cid = 0, ng_ok = 0;
                uint32_t ng_stp = 0u;
                if (vm38cd_run_newgame_pcode_flow(&vm, &sc, &camp, cur_sc_idx, chosen_fid,
                                                  &home_cid, &ng_stp, &ng_ok)) {
                    player_fid = chosen_fid;
                    last_ng_steps = ng_stp;
                    faction_modal = false;
                    title_modal = false;
                    sel_castle = home_cid;
                    tgt_idx = 0;
                    cur_portrait_oid = -1;
                    snprintf(last_log, sizeof(last_log),
                             "18A6 NEW GAME S%d F#%02d %s (%d/4 %u st) C#%02d %u/%02u",
                             cur_sc_idx + 1, player_fid, vm38cd_faction_ascii(player_fid),
                             ng_ok, (unsigned)ng_stp, sel_castle,
                             (unsigned)camp.year, (unsigned)camp.month);
                } else {
                    snprintf(last_log, sizeof(last_log), "18A6 NEW GAME FAILED (S%d F#%02d)",
                             cur_sc_idx + 1, chosen_fid);
                }
                need_redraw = true;
            }
        } else if (savedata_modal) {
            bool exec_load = false;
            bool exec_save = false;
            if (inp.key == YPHZ_KEY_ESCAPE) {
                savedata_modal = false;
                if (savedata_return_to_res) {
                    savedata_return_to_res = false;
                    resident_modal = true;
                } else {
                    title_modal = true;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                slot_sel = (slot_sel + DOS_SLOT_COUNT - 1) % DOS_SLOT_COUNT;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_DOWN) {
                slot_sel = (slot_sel + 1) % DOS_SLOT_COUNT;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_S) {
                exec_save = true;
            } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_8) {
                slot_sel = (int)(inp.key - YPHZ_KEY_1);
                exec_load = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                exec_load = true;
            } else if (inp.lbutton_pressed && inp.mouse_x >= 68 && inp.mouse_x < 278 &&
                       inp.mouse_y >= 242 && inp.mouse_y < 262) {
                exec_load = true;
            } else if (inp.lbutton_pressed && inp.mouse_x >= 290 && inp.mouse_x < 572 &&
                       inp.mouse_y >= 242 && inp.mouse_y < 262) {
                exec_save = true;
            } else if ((inp.lbutton_pressed || inp.rbutton_pressed) && inp.mouse_x >= 68 && inp.mouse_x < 572 &&
                       inp.mouse_y >= 69 && inp.mouse_y < 69 + DOS_SLOT_COUNT * 17) {
                int row = (inp.mouse_y - 69) / 17;
                if (row >= 0 && row < DOS_SLOT_COUNT) {
                    slot_sel = row;
                    if (inp.rbutton_pressed) exec_save = true;
                    else if (dos_slots[row].used) exec_load = true;
                    else need_redraw = true;
                }
            }
            if (exec_save) {
                uint32_t sstp = 0u;
                if (vm38cd_save_dos_savedata_slot(&vm, &sc, &camp, player_fid, slot_sel,
                                                  VM38CD_USER_SAVEDATA_PATH, &sstp)) {
                    (void)vm38cd_chronicle_save_slot(&res_chronicle, VM38CD_USER_SAVEDATA_PATH, slot_sel);
                    (void)vm38cd_treasure_save_slot(&res_treasures, VM38CD_USER_SAVEDATA_PATH, slot_sel);
                    dos_used_slots = vm38cd_scan_savedata_slots_at(VM38CD_USER_SAVEDATA_PATH, dos_slots);
                    snprintf(last_log, sizeof(last_log),
                             "SAVED S%02d -> %s (%u/%02u F#%02d chron=%d, %u st)",
                             slot_sel + 1, VM38CD_USER_SAVEDATA_PATH,
                             (unsigned)camp.year, (unsigned)camp.month, player_fid,
                             res_chronicle.count, (unsigned)sstp);
                } else {
                    snprintf(last_log, sizeof(last_log), "SAVE S%02d FAILED (%s)",
                             slot_sel + 1, VM38CD_USER_SAVEDATA_PATH);
                }
                need_redraw = true;
            } else if (exec_load) {
                if (!dos_slots[slot_sel].used) {
                    snprintf(last_log, sizeof(last_log), "SLOT S%02d EMPTY: press S/RCLK to save here",
                             slot_sel + 1);
                } else {
                    DosSaveInfo linfo;
                    uint32_t lstp = 0u, lsw = 0u;
                    if (vm38cd_load_dos_savedata_slot_at(vm38cd_active_savedata_path(),
                                                         &vm, &sc, &camp, slot_sel, &linfo, &lstp, &lsw)) {
                        cur_sc_idx = (linfo.scenario_idx >= 0 && linfo.scenario_idx < MAX_SCENARIOS)
                                     ? linfo.scenario_idx : 0;
                        savedata_modal = false;
                        title_modal = false;
                        battle_modal = false;
                        officer_modal = false;
                        if (linfo.player_faction >= 0 && linfo.player_faction < MAX_FACTIONS) {
                            player_fid = linfo.player_faction;
                            vm38cd_set_player_faction(&vm, &sc, player_fid, NULL);
                        }
                        sel_castle = (linfo.leader_castle >= 0 && linfo.leader_castle < sc.num_castles)
                                     ? linfo.leader_castle : 0;
                        tgt_idx = 0; cur_portrait_oid = -1;
                        (void)vm38cd_chronicle_load_slot(&res_chronicle, vm38cd_active_savedata_path(),
                                                         slot_sel, (int)camp.year, (int)camp.month);
                        (void)vm38cd_treasure_load_slot(&res_treasures, &sc, vm38cd_active_savedata_path(), slot_sel);
                        chronicle_scroll = 0;
                        if (savedata_return_to_res) {
                            savedata_return_to_res = false;
                            res_entry_idx = 1;
                            res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                            (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                            resident_modal = true;
                        }
                        snprintf(last_log, sizeof(last_log),
                                 "LOADED S%02d (%u/%02u, 0xDE sw=%u, %u st): CLANS=%u TRP=%u",
                                 slot_sel + 1, (unsigned)camp.year, (unsigned)camp.month,
                                 (unsigned)lsw, (unsigned)lstp,
                                 (unsigned)camp.active_clans, (unsigned)camp.total_troops);
                    } else {
                        snprintf(last_log, sizeof(last_log), "LOAD S%02d FAILED (C:SAVEDATA.GP)", slot_sel + 1);
                    }
                }
                need_redraw = true;
            }
        } else if (event_modal) {
            int n_ev = event_count();
            if (inp.key == YPHZ_KEY_ESCAPE) {
                event_modal = false;
                if (event_return_to_res) {
                    event_return_to_res = false;
                    vm38cd_map_scenario(&vm, &sc);
                    if (!vm38cd_is_resident_active(&vm)) {
                        res_entry_idx = 1;
                        res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                    }
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                    resident_modal = true;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                cur_evt_idx = (cur_evt_idx + n_ev - 1) % n_ev;
                const HistoricalEvent *ev = event_at(cur_evt_idx);
                if (ev && evt_pack.data && ev->block != cur_evt_cg_blk) {
                    free_decoded_image(&cur_evt_cg);
                    if (npk_decode(&evt_pack, ev->block, &cur_evt_cg)) cur_evt_cg_blk = ev->block;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                cur_evt_idx = (cur_evt_idx + 1) % n_ev;
                const HistoricalEvent *ev = event_at(cur_evt_idx);
                if (ev && evt_pack.data && ev->block != cur_evt_cg_blk) {
                    free_decoded_image(&cur_evt_cg);
                    if (npk_decode(&evt_pack, ev->block, &cur_evt_cg)) cur_evt_cg_blk = ev->block;
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                vm38cd_trigger_historical_event(&vm, &sc, player_fid, cur_evt_idx,
                                                &court_prestige, &last_evt_eff, &last_evt_steps);
                court_rank = turn_court_rank_for_prestige(court_prestige);
                evt_shown_mask |= (1u << (unsigned)(cur_evt_idx & 31));
                snprintf(last_log, sizeof(last_log), "EVENT #%d TRIGGERED: P%+d M%+d G%+d (%u st)",
                         cur_evt_idx + 1, last_evt_eff.d_prestige, last_evt_eff.d_morale,
                         last_evt_eff.d_gold, (unsigned)last_evt_steps);
                need_redraw = true;
            }
        } else if (court_modal) {
            bool exec_cd = false;
            if (inp.key == YPHZ_KEY_ESCAPE || inp.key == YPHZ_KEY_I) {
                court_modal = false;
                if (court_return_to_res) {
                    court_return_to_res = false;
                    vm38cd_map_scenario(&vm, &sc);
                    res_entry_idx = 1;
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                    res_strat_tab = 3;
                    resident_modal = true;
                    snprintf(last_log, sizeof(last_log),
                             "COURT->0x1EF7C RETURN C#%02d %s (PREST=%d unh=%d)",
                             sel_castle, vm38cd_status_str(res_last_st),
                             court_prestige, vm.unhandled_count);
                }
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                court_sel = (court_sel + 3) % 4;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                court_sel = (court_sel + 1) % 4;
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                do { court_target_fid = (court_target_fid + MAX_FACTIONS - 1) % MAX_FACTIONS; }
                while (court_target_fid == player_fid);
                need_redraw = true;
            } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                do { court_target_fid = (court_target_fid + 1) % MAX_FACTIONS; }
                while (court_target_fid == player_fid);
                need_redraw = true;
            } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_4) {
                court_sel = (int)(inp.key - YPHZ_KEY_1);
                exec_cd = true;
            } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                exec_cd = true;
            } else if (inp.lbutton_pressed && inp.mouse_x >= 66 && inp.mouse_x < 574 &&
                       inp.mouse_y >= 114 && inp.mouse_y < 114 + 4 * 28) {
                int row = (inp.mouse_y - 114) / 28;
                if (row >= 0 && row < 4) {
                    court_sel = row;
                    exec_cd = true;
                }
            }
            if (exec_cd) {
                uint32_t cstp = 0u;
                vm38cd_exec_court_diplomacy(&vm, &sc, player_fid, sel_castle, court_target_fid,
                                            court_sel, &court_prestige, &court_rank, diplo_rel,
                                            &cstp, last_log, sizeof(last_log));
                last_steps = cstp;
                need_redraw = true;
            }
        } else if (officer_modal) {
            if (inp.key == YPHZ_KEY_ESCAPE || inp.key == YPHZ_KEY_O) {
                officer_modal = false;
                if (officer_return_to_res) {
                    officer_return_to_res = false;
                    vm38cd_map_scenario(&vm, &sc);
                    res_entry_idx = 1;
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                    res_strat_tab = 2;
                    resident_modal = true;
                    snprintf(last_log, sizeof(last_log),
                             "OFFICER->0x1EF7C RETURN C#%02d %s (unh=%d)",
                             sel_castle, vm38cd_status_str(res_last_st), vm.unhandled_count);
                }
                need_redraw = true;
            } else if (cur_noff > 0) {
                if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                    off_sel = (off_sel > 0) ? (off_sel - 1) : (cur_noff - 1);
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                    off_sel = (off_sel + 1) % cur_noff;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A) {
                    off_act_sel = (off_act_sel > 0) ? (off_act_sel - 1) : 3;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D) {
                    off_act_sel = (off_act_sel + 1) % 4;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                    trigger_off_cmd = true;
                } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_4) {
                    off_act_sel = (int)(inp.key - YPHZ_KEY_1);
                    trigger_off_cmd = true;
                } else if (inp.key == YPHZ_KEY_5) {
                    int oid = cur_oids[off_sel];
                    int fid = sc.officers[oid].faction_id;
                    if (fid < 0 || fid >= MAX_FACTIONS) fid = sc.castles[sel_castle].faction_id;
                    int c_item = -1;
                    for (int ti = 0; ti < TREASURE_COUNT; ti++) {
                        if (res_treasures.owner_officer[ti] == oid) { c_item = ti; break; }
                    }
                    if (c_item >= 0 && treasure_confiscate(&res_treasures, &sc, c_item, fid)) {
                        uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
                        vm38cd_wr8(&vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 56u), (uint8_t)sc.officers[oid].loyalty);
                        snprintf(last_log, sizeof(last_log), "CONFISCATED HEIRLOOM #%d from OFF#%03d", c_item, oid);
                    } else {
                        snprintf(last_log, sizeof(last_log), "OFF#%03d holds no heirloom to confiscate", oid);
                    }
                    need_redraw = true;
                } else if (inp.lbutton_pressed) {
                    if (inp.mouse_x >= 434 && inp.mouse_x < 610 &&
                        inp.mouse_y >= 94 && inp.mouse_y < 94 + 4 * 26) {
                        off_act_sel = (inp.mouse_y - 94) / 26;
                        if (off_act_sel < 0) off_act_sel = 0;
                        if (off_act_sel > 3) off_act_sel = 3;
                        trigger_off_cmd = true;
                    } else if (inp.mouse_x >= 26 && inp.mouse_x < 418 &&
                               inp.mouse_y >= 72 && inp.mouse_y < 72 + 9 * 18) {
                        int r = (inp.mouse_y - 72) / 18;
                        int sc_off = (off_sel >= 9) ? (off_sel - 8) : 0;
                        if (sc_off + r < cur_noff) {
                            off_sel = sc_off + r;
                            need_redraw = true;
                        }
                    }
                }
            }
        } else if (battle_modal && duel_modal) {
            bool exec_duel = false;
            if (inp.key == YPHZ_KEY_ESCAPE ||
                (vm_ds.winner >= 0 && (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE || inp.lbutton_pressed))) {
                duel_modal = false;
                vm_ks.duel_active = false;
                if (vm_ks.finished) {
                    char bchron[64];
                    snprintf(bchron, sizeof(bchron), "Battle C#%02d->C#%02d: %s (Duel)",
                             vm_ks.from_castle, vm_ks.to_castle,
                             vm_ks.victory ? "Captured" : "Held");
                    event_chronicle_add(&res_chronicle, (int)camp.year, (int)camp.month, 1, bchron);
                    vm38cd_format_battle_report_msg(&vm, &sc, &vm_ks);
                    if (vm_ks.victory && !vm_ks.player_defends &&
                        vm_ks.defender_officer >= 0 && vm_ks.defender_officer < sc.num_officers) {
                        pow_oid = vm_ks.defender_officer;
                        pow_sel = 0;
                        pow_done = false;
                        pow_status[0] = '\0';
                        pow_modal = true;
                        if (kao_data && cur_portrait_oid != pow_oid) {
                            decode_officer_portrait(pow_oid, &sc, kao_data, kao_size,
                                                    officer_offsets, &cur_portrait);
                            cur_portrait_oid = pow_oid;
                        }
                    }
                }
                need_redraw = true;
            } else if (vm_ds.winner < 0) {
                if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                    duel_branch_sel = (duel_branch_sel > 0) ? (duel_branch_sel - 1) : 3;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                    duel_branch_sel = (duel_branch_sel + 1) % 4;
                    need_redraw = true;
                } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_4) {
                    duel_branch_sel = (int)(inp.key - YPHZ_KEY_1);
                    exec_duel = true;
                } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                    exec_duel = true;
                } else if (inp.lbutton_pressed && inp.mouse_x >= 338 && inp.mouse_x < 604 &&
                           inp.mouse_y >= 88 && inp.mouse_y < 88 + 4 * 28) {
                    duel_branch_sel = (inp.mouse_y - 88) / 28;
                    if (duel_branch_sel < 0) duel_branch_sel = 0;
                    if (duel_branch_sel > 3) duel_branch_sel = 3;
                    exec_duel = true;
                }
            }
            if (exec_duel && vm_ds.winner < 0) {
                uint32_t dstp = 0u;
                char ddet[96] = {0};
                int pre_dstage = vm_ks.siege_stage;
                vm38cd_duel_exchange_vm(&vm, &sc, &vm_ks, &vm_ds, &res_treasures,
                                        (KassenDuelBranch)duel_branch_sel, &dstp, ddet, sizeof(ddet));
                if (vm_ks.siege_stage > pre_dstage) {
                    (void)vm38cd_handle_siege_stage_transition(&vm, &sc, &vm_ks, pre_dstage,
                                                               fmbank_ok ? &fmdrv : NULL, !bgm_muted,
                                                               &res_chronicle, (int)camp.year, (int)camp.month,
                                                               NULL, 0);
                }
                duel_anim_tick += 4u;
                last_steps = dstp;
                if (ddet[0] != '\0') snprintf(last_log, sizeof(last_log), "%s", ddet);
                if (fmbank_ok) {
                    Opl2SeId dse = (vm_ds.winner == 0) ? OPL2_SE_FANFARE
                                 : ((duel_branch_sel == KASSEN_DUEL_ARCHERY) ? OPL2_SE_ARROW : OPL2_SE_SWORD);
                    fmdrv_play_se(&fmdrv, dse, !bgm_muted);
                }
                need_redraw = true;
            }
        } else if (battle_modal && pow_modal) {
            bool exec_pow = false;
            if (inp.key == YPHZ_KEY_ESCAPE ||
                (pow_done && (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE || inp.lbutton_pressed))) {
                pow_modal = false;
                need_redraw = true;
            } else if (!pow_done) {
                if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                    pow_sel = (pow_sel > 0) ? (pow_sel - 1) : 2;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                    pow_sel = (pow_sel + 1) % 3;
                    need_redraw = true;
                } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_3) {
                    pow_sel = (int)(inp.key - YPHZ_KEY_1);
                    exec_pow = true;
                } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                    exec_pow = true;
                } else if (inp.lbutton_pressed && inp.mouse_x >= 344 && inp.mouse_x < 578 &&
                           inp.mouse_y >= 84 && inp.mouse_y < 84 + 3 * 34) {
                    pow_sel = (inp.mouse_y - 84) / 34;
                    if (pow_sel < 0) pow_sel = 0;
                    if (pow_sel > 2) pow_sel = 2;
                    exec_pow = true;
                }
            }
            if (exec_pow && !pow_done && pow_oid >= 0) {
                bool pok = vm38cd_exec_prisoner_action(&vm, &sc, player_fid, vm_ks.to_castle, pow_oid,
                                                       (KassenPrisonerAction)pow_sel,
                                                       &court_prestige, &court_rank,
                                                       &res_chronicle, (int)camp.year, (int)camp.month,
                                                       pow_status, sizeof(pow_status));
                snprintf(last_log, sizeof(last_log), "%s", pow_status);
                if (pok) pow_done = true;
                if (fmbank_ok) {
                    Opl2SeId pse = (pow_sel == KASSEN_POW_RECRUIT && pok) ? OPL2_SE_FANFARE
                                 : ((pow_sel == KASSEN_POW_EXECUTE) ? OPL2_SE_SWORD : OPL2_SE_CLICK);
                    fmdrv_play_se(&fmdrv, pse, !bgm_muted);
                }
                need_redraw = true;
            }
        } else if (battle_modal) {
            if (inp.key == YPHZ_KEY_ESCAPE ||
                (vm_ks.finished && (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE || inp.lbutton_pressed))) {
                duel_modal = false;
                pow_modal = false;
                vm_ks.duel_active = false;
                battle_modal = false;
                if (battle_return_to_res) {
                    battle_return_to_res = false;
                    vm38cd_map_scenario(&vm, &sc);
                    if (vm_ks.finished &&
                        vm38cd_check_campaign_ending(&sc, player_fid, camp_start_year, camp_start_month,
                                                     (int)camp.year, (int)camp.month,
                                                     &ending_kind, &ending_eval, NULL, NULL)) {
                        int eblk = (ending_kind == VM38CD_END_UNIFIED) ? 4 : 5;
                        if (evt_pack.data && eblk != cur_end_cg_blk) {
                            free_decoded_image(&cur_end_cg);
                            if (npk_decode(&evt_pack, eblk, &cur_end_cg)) cur_end_cg_blk = eblk;
                        }
                        resident_modal = false;
                        if (fmbank_ok) {
                            fmdrv_play_se(&fmdrv, (ending_kind == VM38CD_END_UNIFIED) ? OPL2_SE_FANFARE : OPL2_SE_SWORD, !bgm_muted);
                        }
                        snprintf(last_log, sizeof(last_log), "CAMPAIGN ENDING: %s (SCORE=%d GRADE=%c)",
                                 (ending_kind == VM38CD_END_UNIFIED) ? event_ending_name(ending_eval.variant) : "DEFEAT",
                                 ending_eval.score, ending_eval.grade);
                        need_redraw = true;
                    } else {
                    res_entry_idx = 1; /* Return to 0x1EF7C Main Map Loop */
                    res_last_st = vm38cd_start_resident_entry(&vm, res_entry_idx, &res_last_ret);
                    if (vm_ks.victory && vm_ks.to_castle >= 0 && vm_ks.to_castle < sc.num_castles) {
                        sel_castle = vm_ks.to_castle;
                        tgt_idx = 0;
                    }
                    (void)vm38cd_hal_strat_select_castle(&vm, (uint16_t)sel_castle, 200u, 150u);
                    resident_modal = true;
                    snprintf(last_log, sizeof(last_log),
                             "0x214E8->0x1EF7C RETURN C#%02d %s (st=%u unh=%d)",
                             sel_castle, vm38cd_status_str(res_last_st),
                             (unsigned)vm.res_total_steps, vm.unhandled_count);
                    }
                }
                need_redraw = true;
            } else if (!vm_ks.finished) {
                if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
                    bat_cmd_sel = (bat_cmd_sel > 0) ? bat_cmd_sel - 1 : 6;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
                    bat_cmd_sel = (bat_cmd_sel + 1) % 7;
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_F) {
                    bat_att_form = (bat_att_form + 1) % KASSEN_FORM_COUNT;
                    int df = vm38cd_defender_formation(&vm_ks);
                    if (vm38cd_is_naval_battle_active(&vm_ks, &vm_gs)) {
                        int fadv = vm38cd_naval_fleet_counter(bat_att_form, df);
                        snprintf(last_log, sizeof(last_log), "FLEET: %s vs %s (%s)",
                                 vm38cd_naval_fleet_ascii(bat_att_form), vm38cd_naval_fleet_ascii(df),
                                 (fadv > 0) ? "ADV +15%" : ((fadv < 0) ? "DIS -12%" : "EVEN"));
                    } else {
                        int adv = vm38cd_formation_counter(bat_att_form, df);
                        snprintf(last_log, sizeof(last_log), "FORMATION: %s vs %s (%s)",
                                 kassen_formation_ascii(bat_att_form), kassen_formation_ascii(df),
                                 (adv > 0) ? "ADV +25%" : ((adv < 0) ? "DIS -16%" : "EVEN"));
                    }
                    need_redraw = true;
                } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
                    trigger_bat_cmd = true;
                } else if (inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_7) {
                    bat_cmd_sel = (int)(inp.key - YPHZ_KEY_1);
                    trigger_bat_cmd = true;
                } else if (inp.key == YPHZ_KEY_A) {
                    bat_cmd_sel = 6;
                    trigger_bat_cmd = true;
                } else if (inp.lbutton_pressed && inp.mouse_x >= 474 && inp.mouse_x < 614 &&
                           inp.mouse_y >= 68 && inp.mouse_y < 68 + 7 * 23) {
                    bat_cmd_sel = (inp.mouse_y - 68) / 23;
                    if (bat_cmd_sel < 0) bat_cmd_sel = 0;
                    if (bat_cmd_sel > 6) bat_cmd_sel = 6;
                    trigger_bat_cmd = true;
                }
            }
        } else {
        if (inp.key == YPHZ_KEY_ESCAPE) break;
        if (inp.key == YPHZ_KEY_UP || inp.key == YPHZ_KEY_W) {
            if (map_view) {
                cmd_sel = (cmd_sel > 0) ? cmd_sel - 1 : 5;
            } else {
                sel = (sel > 0) ? sel - 1 : n_entries - 1;
            }
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_DOWN || inp.key == YPHZ_KEY_S) {
            if (map_view) {
                cmd_sel = (cmd_sel + 1) % 6;
            } else {
                sel = (sel + 1) % n_entries;
            }
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_ENTER || inp.key == YPHZ_KEY_SPACE) {
            if (map_view) trigger_castle_cmd = true;
            else trigger_run = true;
        } else if (map_view && inp.key >= YPHZ_KEY_1 && inp.key <= YPHZ_KEY_6) {
            cmd_sel = (int)(inp.key - YPHZ_KEY_1);
            trigger_castle_cmd = true;
        } else if (map_view && (inp.key == YPHZ_KEY_T || inp.key == YPHZ_KEY_RIGHTBRACKET)) {
            tgt_idx = (tgt_idx + 1) % cur_tgt_cnt;
            cur_tgt = cur_tgts[tgt_idx];
            snprintf(last_log, sizeof(last_log), "TARGET %d/%d: C#%02d->C#%02d FAC=%d TRP=%d DEF=%d",
                     tgt_idx + 1, cur_tgt_cnt, sel_castle, cur_tgt,
                     sc.castles[cur_tgt].faction_id, sc.castles[cur_tgt].troops,
                     sc.castles[cur_tgt].defense);
            need_redraw = true;
        } else if (map_view && inp.key == YPHZ_KEY_LEFTBRACKET) {
            tgt_idx = (tgt_idx > 0) ? tgt_idx - 1 : (cur_tgt_cnt - 1);
            cur_tgt = cur_tgts[tgt_idx];
            snprintf(last_log, sizeof(last_log), "TARGET %d/%d: C#%02d->C#%02d FAC=%d TRP=%d DEF=%d",
                     tgt_idx + 1, cur_tgt_cnt, sel_castle, cur_tgt,
                     sc.castles[cur_tgt].faction_id, sc.castles[cur_tgt].troops,
                     sc.castles[cur_tgt].defense);
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_R) {
            trigger_turn_all = true;
        } else if (inp.key == YPHZ_KEY_B) {
            trigger_bat_all = true;
        } else if (inp.key == YPHZ_KEY_C) {
            trigger_camp_step = true;
        } else if (map_view && inp.key == YPHZ_KEY_O) {
            officer_modal = true;
            off_sel = 0;
            off_act_sel = 0;
            need_redraw = true;
        } else if (inp.key == YPHZ_KEY_M && japan_map) {
            map_view = !map_view;
            need_redraw = true;
        } else if (map_view && (inp.key == YPHZ_KEY_LEFT || inp.key == YPHZ_KEY_A)) {
            map_scroll_x -= 64;
            if (map_scroll_x < 0) map_scroll_x = 0;
            need_redraw = true;
        } else if (map_view && (inp.key == YPHZ_KEY_RIGHT || inp.key == YPHZ_KEY_D)) {
            map_scroll_x += 64;
            if (map_scroll_x > map_w - PC98_WIDTH) map_scroll_x = map_w - PC98_WIDTH;
            need_redraw = true;
        } else if (map_view && inp.key == YPHZ_KEY_TAB) {
            sel_castle = (sel_castle + 1) % sc.num_castles;
            tgt_idx = 0;
            map_scroll_x = sc.castles[sel_castle].map_x - PC98_WIDTH / 2;
            if (map_scroll_x < 0) map_scroll_x = 0;
            if (map_scroll_x > map_w - PC98_WIDTH) map_scroll_x = map_w - PC98_WIDTH;
            need_redraw = true;
        } else if (map_view && inp.key == YPHZ_KEY_F2) {
            stl_banner_overlay = !stl_banner_overlay;
            need_redraw = true;
        }

        if (inp.lbutton_pressed) {
            if (map_view && inp.mouse_x >= 438 && inp.mouse_x < 628 &&
                inp.mouse_y >= 104 && inp.mouse_y < 104 + 6 * 22) {
                cmd_sel = (inp.mouse_y - 104) / 22;
                if (cmd_sel < 0) cmd_sel = 0;
                if (cmd_sel > 5) cmd_sel = 5;
                trigger_castle_cmd = true;
            } else if (map_view && inp.mouse_x >= 566 && inp.mouse_x < 610 &&
                       inp.mouse_y >= 276 && inp.mouse_y < 372) {
                stl_banner_overlay = !stl_banner_overlay;
                need_redraw = true;
            } else if (map_view && inp.mouse_x >= 438 && inp.mouse_x < 628 &&
                       inp.mouse_y >= 240 && inp.mouse_y < 260) {
                trigger_camp_step = true;
            } else if (map_view && inp.mouse_x < 432 && inp.mouse_y >= 32 && inp.mouse_y < 268) {
                for (int cid = 0; cid < sc.num_castles; cid++) {
                    int sx = sc.castles[cid].map_x - map_scroll_x;
                    int sy = 32 + (sc.castles[cid].map_y * 236) / map_h;
                    int dx = inp.mouse_x - sx, dy = inp.mouse_y - sy;
                    if (dx >= -10 && dx <= 10 && dy >= -10 && dy <= 10) {
                        sel_castle = cid;
                        tgt_idx = 0;
                        snprintf(last_log, sizeof(last_log), "CASTLE #%02d  FAC=%d  TRP=%d  GOLD=%d  DEF=%d",
                                 cid, sc.castles[cid].faction_id, sc.castles[cid].troops,
                                 sc.castles[cid].gold, sc.castles[cid].defense);
                        need_redraw = true;
                        break;
                    }
                }
            } else if (!map_view && inp.mouse_x >= 16 && inp.mouse_x < 310 &&
                       inp.mouse_y >= 46 && inp.mouse_y < 46 + vis_rows * 17) {
                int row = (inp.mouse_y - 46) / 17;
                int idx = scroll + row;
                if (idx >= 0 && idx < n_entries) {
                    sel = idx;
                    trigger_run = true;
                }
            }
        }
        }

        if (sel < scroll) scroll = sel;
        if (sel >= scroll + vis_rows) scroll = sel - vis_rows + 1;

        if (need_redraw || trigger_run || trigger_castle_cmd || trigger_bat_cmd || trigger_off_cmd || trigger_quicksave || trigger_quickload || trigger_turn_all || trigger_bat_all || trigger_camp_step) {
            hal_video_clear(0u);

            /* Header bar */
            hal_video_fill_rect(0, 0, PC98_WIDTH, 32, 1u);
            hal_video_draw_rect(0, 0, PC98_WIDTH, 32, 7u);
            char hdr[96];
            snprintf(hdr, sizeof(hdr), "S%d %u年%02u月 勢:%02d 兵:%u G:題 L:存 H:史 I:朝 F:常 %s",
                     cur_sc_idx + 1, (unsigned)camp.year, (unsigned)camp.month, player_fid,
                     (unsigned)camp.total_troops, bgm_muted ? "MUTE" : "BGM");
            vm38cd_draw_ui_text(10, 8, hdr, hdr, 7u);
            hal_video_fill_rect(588, 6, 46, 20, encoding_is_zh() ? 3u : 4u);
            hal_video_draw_rect(588, 6, 46, 20, 7u);
            vm38cd_draw_ui_text(595, 8, "[日]", "[中]", 0u);

            if (map_view && japan_map) {
                (void)vm38cd_draw_japan_map_overlay(japan_map, map_w, map_h, &sc, &vm,
                                                    map_scroll_x, sel_castle, 32, 236);
                (void)vm38cd_draw_map_routes_and_armies(japan_map, map_w, map_h, &sc, &vm,
                                                        map_scroll_x, sel_castle,
                                                        cur_tgts, cur_tgt_cnt, cur_tgt,
                                                        map_marches, map_march_cnt,
                                                        map_march_tick, (cmd_sel == 5),
                                                        NULL, NULL);
                (void)vm38cd_draw_mainobj_map_layer(&obj_bank, &sc, &vm, map_h, map_scroll_x,
                                                    sel_castle, map_marches, map_march_cnt,
                                                    map_march_tick, NULL);
                vm38cd_draw_castle_cmd_menu(&sc, &vm, sel_castle, cur_tgt, tgt_idx, cur_tgt_cnt, cmd_sel);
            } else {
            /* Left panel: P-Code entry list */
            hal_video_fill_rect(12, 38, 304, 224, 0u);
            hal_video_draw_rect(12, 38, 304, 224, 7u);
            for (int r = 0; r < vis_rows && (scroll + r) < n_entries; r++) {
                int idx = scroll + r;
                int ry = 46 + r * 17;
                if (idx == sel) {
                    hal_video_fill_rect(15, ry - 1, 298, 17, 3u);
                }
                char row_txt[48];
                snprintf(row_txt, sizeof(row_txt), "%c %02d %-22s %05X",
                         entries[idx].is_battle ? 'B' : 'T', idx + 1,
                         entries[idx].name, (unsigned)entries[idx].lin);
                hal_video_draw_string_8x16(18, ry, row_txt, (idx == sel) ? 0u : 7u);
            }

            /* Right panel: live VM telemetry */
            hal_video_fill_rect(324, 38, 304, 224, 0u);
            hal_video_draw_rect(324, 38, 304, 224, 7u);
            char st1[64], st2[64], st3[64], st4[64], st5[64];
            snprintf(st1, sizeof(st1), "STEPS: %-8u NAT: %u", (unsigned)vm.steps, (unsigned)vm.native_calls);
            snprintf(st2, sizeof(st2), "VIDEO: %-8u BOX: %u", (unsigned)vm.hal_video_ops, (unsigned)vm.ui_box_draws);
            snprintf(st3, sizeof(st3), "INPUT: %-8u KEY: 0x%02X", (unsigned)vm.hal_input_ops, (unsigned)vm.last_key_code);
            snprintf(st4, sizeof(st4), "AUDIO: %-8u SE : %u", (unsigned)vm.hal_audio_ops, (unsigned)vm.last_se_id);
            snprintf(st5, sizeof(st5), "LAST : %-6s RET=0x%04X (%u)",
                     vm38cd_status_str(last_st), (unsigned)(last_ret & 0xFFFFu), (unsigned)last_steps);
            hal_video_draw_string_8x16(334, 48,  "LIVE 38CD TELEMETRY", 6u);
            hal_video_draw_string_8x16(334, 72,  st1, 7u);
            hal_video_draw_string_8x16(334, 92,  st2, 7u);
            hal_video_draw_string_8x16(334, 112, st3, 7u);
            hal_video_draw_string_8x16(334, 132, st4, 7u);
            hal_video_draw_string_8x16(334, 156, st5, 5u);
            hal_video_draw_string_8x16(334, 184, "ENTER/CLK: Run Selected", 3u);
            hal_video_draw_string_8x16(334, 204, "R:Turn20 B:Bat10 C:NextMon", 3u);
            hal_video_draw_string_8x16(334, 224, "M:Map  ESC:Quit", 3u);
            }

            /* Bottom PC-98 3B1A:* live viewport frame */
            hal_video_fill_rect(24, 272, 592, 104, 1u);
            hal_video_draw_rect(24, 272, 592, 104, 7u);
            hal_video_draw_rect(26, 274, 588, 100, 3u);
            hal_video_draw_string_8x16(34, 278, last_log, 6u);
            if (map_view && stl_pack.count > 0) {
                int stl_fac = (sel_castle >= 0 && sel_castle < sc.num_castles)
                                  ? sc.castles[sel_castle].faction_id : player_fid;
                (void)vm38cd_draw_mainstl_panel(&stl_pack, stl_fac, false, 566, 276, 44, 96,
                                                NULL, NULL, NULL);
                if (stl_banner_overlay) {
                    (void)vm38cd_draw_mainstl_panel(&stl_pack, stl_fac, true, 60, 80, 520, 168,
                                                    NULL, NULL, NULL);
                }
            }

            if (trigger_quicksave) {
                uint32_t sh = 0u;
                size_t sb = 0u;
                if (vm38cd_quicksave(&vm, &sc, &camp, "vm38cd_quicksave.sav", &sh, &sb)) {
                    (void)vm38cd_chronicle_save_slot(&res_chronicle, "vm38cd_quicksave.sav", -1);
                    (void)vm38cd_treasure_save_slot(&res_treasures, "vm38cd_quicksave.sav", -1);
                    snprintf(last_log, sizeof(last_log), "SAVED vm38cd_quicksave.sav (%uB, hash=0x%08X)",
                             (unsigned)sb, (unsigned)sh);
                } else {
                    snprintf(last_log, sizeof(last_log), "SAVE FAILED: vm38cd_quicksave.sav");
                }
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_quickload) {
                uint32_t lh = 0u;
                if (vm38cd_quickload(&vm, &sc, &camp, "vm38cd_quicksave.sav", &lh)) {
                    (void)vm38cd_chronicle_load_slot(&res_chronicle, "vm38cd_quicksave.sav", -1,
                                                     (int)camp.year, (int)camp.month);
                    (void)vm38cd_treasure_load_slot(&res_treasures, &sc, "vm38cd_quicksave.sav", -1);
                    chronicle_scroll = 0;
                    battle_modal = false;
                    officer_modal = false;
                    snprintf(last_log, sizeof(last_log), "LOADED vm38cd_quicksave.sav (%u/%02u, hash=0x%08X)",
                             (unsigned)camp.year, (unsigned)camp.month, (unsigned)lh);
                } else {
                    snprintf(last_log, sizeof(last_log), "LOAD FAILED: press F5 first to save");
                }
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_off_cmd && officer_modal && cur_noff > 0) {
                uint32_t ostp = 0u;
                if (off_act_sel == 3) {
                    int g_item = -1;
                    last_st = vm38cd_exec_officer_treasure(&vm, &sc, &res_treasures, sel_castle,
                                                           cur_oids[off_sel], &res_chronicle,
                                                           (int)camp.year, (int)camp.month,
                                                           &ostp, &g_item, last_log, sizeof(last_log));
                    if (fmbank_ok && g_item >= 0) fmdrv_play_se(&fmdrv, OPL2_SE_CLICK, !bgm_muted);
                } else {
                    last_st = vm38cd_exec_officer_action(&vm, &sc, sel_castle, cur_tgt,
                                                         cur_oids[off_sel], off_act_sel,
                                                         &ostp, last_log, sizeof(last_log));
                }
                last_steps = ostp;
                cur_noff = vm38cd_collect_castle_officers(&sc, &vm, sel_castle, cur_oids);
                if (off_sel >= cur_noff) off_sel = (cur_noff > 0) ? (cur_noff - 1) : 0;
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_bat_cmd && battle_modal) {
                uint32_t b_stp = 0u;
                char bdet[96] = {0};
                int pre_att_fid = (vm_ks.from_castle >= 0 && vm_ks.from_castle < sc.num_castles) ? sc.castles[vm_ks.from_castle].faction_id : -1;
                int pre_def_fid = (vm_ks.to_castle >= 0 && vm_ks.to_castle < sc.num_castles) ? sc.castles[vm_ks.to_castle].faction_id : -1;
                int pre_stage = vm_ks.siege_stage;
                int pre_turn = vm_ks.turn;
                if (bat_cmd_sel == 6) {
                    int g = 0;
                    while (!vm_ks.finished && g < 30) {
                        uint32_t ss = 0u;
                        Vm38cdBattleAction ba = (g == 0) ? VM38CD_BAT_FIRE
                                              : ((g == 1) ? VM38CD_BAT_AGITATE
                                                          : ((g % 2 == 0) ? VM38CD_BAT_CHARGE : VM38CD_BAT_VOLLEY));
                        vm38cd_battle_step_vm(&vm, &sc, &vm_ks, &vm_gs, &res_treasures, ba, bat_att_form, &ss, NULL, bdet, sizeof(bdet));
                        b_stp += ss;
                        g++;
                    }
                } else if (bat_cmd_sel == 2 && !vm_ks.finished) {
                    kassen_duel_init(&vm_ds, KASSEN_DUEL_MELEE);
                    vm_ks.duel_active = true;
                    vm_ks.duel_bg = (vm_ks.turn & 1);
                    duel_branch_sel = 0;
                    duel_anim_tick = 0u;
                    duel_modal = true;
                    if (fmbank_ok) fmdrv_play_se(&fmdrv, OPL2_SE_HORN, !bgm_muted);
                    snprintf(bdet, sizeof(bdet), "DUEL OPEN (%s)", vm_ks.duel_bg == 0 ? "Hkumi" : "Hikback");
                } else {
                    vm38cd_battle_step_vm(&vm, &sc, &vm_ks, &vm_gs, &res_treasures, (Vm38cdBattleAction)bat_cmd_sel,
                                          bat_att_form, &b_stp, NULL, bdet, sizeof(bdet));
                }
                last_steps = b_stp;
                if (vm_ks.siege_stage > pre_stage) {
                    char stg_log[96] = {0};
                    (void)vm38cd_handle_siege_stage_transition(&vm, &sc, &vm_ks, pre_stage,
                                                               fmbank_ok ? &fmdrv : NULL, !bgm_muted,
                                                               &res_chronicle, (int)camp.year, (int)camp.month,
                                                               stg_log, sizeof(stg_log));
                    if (stg_log[0] != '\0') snprintf(bdet, sizeof(bdet), "%s", stg_log);
                }
                if (!vm_ks.finished && vm38cd_is_naval_battle_active(&vm_ks, &vm_gs) && vm_ks.turn > pre_turn) {
                    char tide_log[96] = {0};
                    if (vm38cd_handle_tide_shift(&vm_ks, pre_turn, fmbank_ok ? &fmdrv : NULL, !bgm_muted,
                                                 tide_log, sizeof(tide_log)) && tide_log[0] != '\0') {
                        snprintf(bdet, sizeof(bdet), "%s", tide_log);
                    }
                }
                if (!vm_ks.finished) {
                    char bevt_log[96] = {0};
                    if (vm38cd_eval_battle_pcode_event(&vm, &sc, &vm_ks, &pcode_evt_mask, &pcode_evt_rng,
                                                       &res_chronicle, (int)camp.year, (int)camp.month,
                                                       bevt_log, sizeof(bevt_log)) != 0u) {
                        if (fmbank_ok) fmdrv_play_se(&fmdrv, OPL2_SE_FANFARE, !bgm_muted);
                        snprintf(last_log, sizeof(last_log), "%s", bevt_log);
                    }
                    if (vm38cd_is_naval_battle_active(&vm_ks, &vm_gs)) {
                        char hnv_log[96] = {0};
                        Vm38cdHistNavalId hfired = vm38cd_eval_hist_naval_event(&vm, &sc, &vm_ks, &vm_gs,
                                                                                &hist_naval_evt_mask,
                                                                                fmbank_ok ? &fmdrv : NULL, !bgm_muted,
                                                                                &res_chronicle, (int)camp.year, (int)camp.month,
                                                                                hnv_log, sizeof(hnv_log));
                        if (hfired != VM38CD_HNAV_NONE) {
                            int cg_blk = vm38cd_hist_naval_cg_block(hfired);
                            if (evt_pack.data && cg_blk >= 0 && cg_blk != cur_evt_cg_blk) {
                                free_decoded_image(&cur_evt_cg);
                                if (npk_decode(&evt_pack, cg_blk, &cur_evt_cg)) cur_evt_cg_blk = cg_blk;
                            }
                            if (hnv_log[0] != '\0') snprintf(bdet, sizeof(bdet), "%s", hnv_log);
                        }
                    }
                }
                if (vm_ks.finished) {
                    char bchron[64];
                    snprintf(bchron, sizeof(bchron), "%s C#%02d->C#%02d: %s",
                             vm38cd_is_naval_battle_active(&vm_ks, &vm_gs) ? "Naval Battle" : "Battle",
                             vm_ks.from_castle, vm_ks.to_castle,
                             vm_ks.victory ? "Captured" : (vm_ks.retreated ? "Retreated" : "Held"));
                    event_chronicle_add(&res_chronicle, (int)camp.year, (int)camp.month, 1, bchron);
                    uint32_t tot_trp = 0u;
                    bool fac_seen[MAX_FACTIONS] = {false};
                    uint16_t clans = 0u;
                    for (int ci = 0; ci < sc.num_castles; ci++) {
                        tot_trp += (uint32_t)(sc.castles[ci].troops > 0 ? sc.castles[ci].troops : 0);
                        int fid = sc.castles[ci].faction_id;
                        if (fid >= 0 && fid < MAX_FACTIONS && !fac_seen[fid]) { fac_seen[fid] = true; clans++; }
                    }
                    camp.active_clans = clans;
                    camp.total_troops = tot_trp;
                    vm38cd_format_battle_report_msg(&vm, &sc, &vm_ks);
                    if (vm_ks.victory) {
                        int seized_item = -1;
                        (void)vm38cd_try_seize_eliminated_clan_treasure(&sc, &res_treasures,
                                                                        pre_def_fid, pre_att_fid,
                                                                        &res_chronicle,
                                                                        (int)camp.year, (int)camp.month,
                                                                        (uint32_t)(camp.year * 16 + camp.month + vm_ks.to_castle),
                                                                        &seized_item);
                        if (!vm_ks.player_defends && vm_ks.defender_officer >= 0 &&
                            vm_ks.defender_officer < sc.num_officers) {
                            pow_oid = vm_ks.defender_officer;
                            pow_sel = 0;
                            pow_done = false;
                            pow_status[0] = '\0';
                            pow_modal = true;
                            if (kao_data && cur_portrait_oid != pow_oid) {
                                decode_officer_portrait(pow_oid, &sc, kao_data, kao_size,
                                                        officer_offsets, &cur_portrait);
                                cur_portrait_oid = pow_oid;
                            }
                        }
                    }
                    if (fmbank_ok) {
                        fmdrv_play_se(&fmdrv, vm_ks.victory ? OPL2_SE_FANFARE : OPL2_SE_SWORD, !bgm_muted);
                    }
                    snprintf(last_log, sizeof(last_log), "SIEGE END C#%02d->C#%02d: %s (T%d, %u st)",
                             vm_ks.from_castle, vm_ks.to_castle,
                             vm_ks.victory ? "CAPTURED" : (vm_ks.retreated ? "RETREATED" : "REPELLED"),
                             vm_ks.turn, (unsigned)b_stp);
                } else {
                    snprintf(last_log, sizeof(last_log), "T%d %s (W=%d, %u st)",
                             vm_ks.turn, (bdet[0] != '\0') ? bdet : "OK", vm_ks.defense, (unsigned)b_stp);
                }
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_castle_cmd) {
                last_st = vm38cd_exec_castle_cmd(&vm, &sc, sel_castle, cur_tgt, cmd_sel,
                                                 &last_ret, &last_steps,
                                                 last_log, sizeof(last_log));
                if (cmd_sel == 5) {
                    int lord_id = sc.castles[sel_castle].lord_officer_id;
                    kassen_begin(&vm_ks, &sc, sel_castle, cur_tgt, lord_id);
                    kassen_grid_init(&vm_gs, &vm_ks);
                    bool is_nv3 = vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, sel_castle, cur_tgt, NULL);
                    char nv_hint3[96] = {0};
                    (void)vm38cd_apply_naval_battle_setup(&vm_ks, &vm_gs, &sc, is_nv3, nv_hint3, sizeof(nv_hint3));
                    bat_cmd_sel = 0;
                    battle_modal = true;
                    if (is_nv3 && nv_hint3[0] != '\0') {
                        snprintf(last_log, sizeof(last_log), "%s", nv_hint3);
                    } else {
                        snprintf(last_log, sizeof(last_log), "SIEGE START C#%02d->C#%02d: 1-4 Cmd, 5/A AutoSiege",
                                 sel_castle, cur_tgt);
                    }
                } else if (map_view && japan_map) {
                    vm38cd_draw_castle_cmd_menu(&sc, &vm, sel_castle, cur_tgt, tgt_idx, cur_tgt_cnt, cmd_sel);
                }
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_run) {
                uint32_t prev = vm.steps;
                last_st = vm38cd_call(&vm, entries[sel].lin, entries[sel].a, entries[sel].nargs, &last_ret);
                last_steps = vm.steps - prev;
                snprintf(last_log, sizeof(last_log), "RUN %s @0x%05X -> %s ret=0x%04X (%u st)",
                         entries[sel].name, (unsigned)entries[sel].lin,
                         vm38cd_status_str(last_st), (unsigned)(last_ret & 0xFFFFu), (unsigned)last_steps);
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_turn_all) {
                int ok_c = 0;
                uint32_t prev = vm.steps;
                for (int i = 0; i < 20; i++) {
                    if (vm38cd_call(&vm, entries[i].lin, entries[i].a, entries[i].nargs, &last_ret) == VM38CD_OK) ok_c++;
                }
                last_steps = vm.steps - prev;
                last_st = (ok_c == 20) ? VM38CD_OK : VM38CD_ERR_UNHANDLED_OP;
                snprintf(last_log, sizeof(last_log), "TURN20: %d/20 OK  steps=%u  unhandled=%d",
                         ok_c, (unsigned)last_steps, vm.unhandled_count);
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_camp_step) {
                int ai_clans = 0, ai_acts = 0;
                uint32_t ai_stp = 0u;
                AiReport ai_rep;
                memset(&ai_rep, 0, sizeof(ai_rep));
                bool ok_m = vm38cd_step_month_with_ai(&vm, &sc, &camp, player_fid,
                                                      &ai_clans, &ai_acts, &ai_rep, &ai_stp);
                last_steps = ai_stp;
                last_st = ok_m ? VM38CD_OK : VM38CD_ERR_UNHANDLED_OP;
                if (ai_rep.pending_count > 0) {
                    const AiPendingBattle *pb = &ai_rep.pending[0];
                    Vm38cdStatus bst = VM38CD_OK;
                    uint32_t b_enter_steps = 0u;
                    (void)vm38cd_enter_battle_from_strat(&vm, &sc, &vm_ks, &vm_gs,
                                                         pb->from, pb->to, pb->officer, true,
                                                         &bst, &b_enter_steps,
                                                         last_log, sizeof(last_log));
                    if (vm38cd_is_naval_route(japan_map, map_w, map_h, &sc, pb->from, pb->to, NULL)) {
                        char nv_hint4[96] = {0};
                        if (vm38cd_apply_naval_battle_setup(&vm_ks, &vm_gs, &sc, true, nv_hint4, sizeof(nv_hint4)) &&
                            nv_hint4[0] != '\0') {
                            snprintf(last_log, sizeof(last_log), "%s", nv_hint4);
                        }
                    }
                    last_steps = ai_stp + b_enter_steps;
                    bat_cmd_sel = 0;
                    battle_modal = true;
                    sel_castle = pb->to;
                } else {
                    snprintf(last_log, sizeof(last_log),
                             "%u/%02u AI:%d cln DOM=%d ATK=%d CAP=%d (P:F%02d %u st)",
                             (unsigned)camp.year, (unsigned)camp.month,
                             ai_clans, ai_rep.domestic, ai_rep.attacks, ai_rep.captures,
                             player_fid, (unsigned)ai_stp);
                    int ev_hit = event_match_date((int)camp.year, (int)camp.month);
                    if (ev_hit >= 0 && !(evt_shown_mask & (1u << (unsigned)(ev_hit & 31)))) {
                        cur_evt_idx = ev_hit;
                        evt_shown_mask |= (1u << (unsigned)(ev_hit & 31));
                        const HistoricalEvent *ev = event_at(cur_evt_idx);
                        if (ev && evt_pack.data && ev->block != cur_evt_cg_blk) {
                            free_decoded_image(&cur_evt_cg);
                            if (npk_decode(&evt_pack, ev->block, &cur_evt_cg)) cur_evt_cg_blk = ev->block;
                        }
                        vm38cd_trigger_historical_event(&vm, &sc, player_fid, cur_evt_idx,
                                                        &court_prestige, &last_evt_eff, &last_evt_steps);
                        court_rank = turn_court_rank_for_prestige(court_prestige);
                        event_modal = true;
                    }
                }
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            } else if (trigger_bat_all) {
                int ok_c = 0;
                uint32_t prev = vm.steps;
                for (int i = 20; i < n_entries; i++) {
                    if (vm38cd_call(&vm, entries[i].lin, entries[i].a, entries[i].nargs, &last_ret) == VM38CD_OK) ok_c++;
                }
                last_steps = vm.steps - prev;
                last_st = (ok_c == (n_entries - 20)) ? VM38CD_OK : VM38CD_ERR_UNHANDLED_OP;
                snprintf(last_log, sizeof(last_log), "BATTLE10: %d/10 OK  steps=%u  unhandled=%d",
                         ok_c, (unsigned)last_steps, vm.unhandled_count);
                hal_video_draw_string_8x16(34, 278, last_log, 6u);
            }

            if (title_modal) {
                vm38cd_draw_title_modal(title_sel, cur_sc_idx, dos_used_slots, vm.switch_dispatches);
            } else if (faction_modal) {
                vm38cd_draw_faction_modal(cur_sc_idx, fac_rows, fac_count, fac_sel, fac_scroll, last_ng_steps);
            } else if (savedata_modal) {
                vm38cd_draw_savedata_modal(dos_slots, slot_sel, vm38cd_active_savedata_path());
            } else if (event_modal) {
                vm38cd_draw_event_modal(&vm, cur_evt_idx, &cur_evt_cg, &last_evt_eff, last_evt_steps);
            } else if (resident_modal) {
                if (res_entry_idx == 1 && map_view && japan_map) {
                    vm38cd_draw_resident_strat_hud(&vm, &sc, sel_castle, cur_tgt, res_strat_tab, res_last_st);
                } else {
                    vm38cd_draw_resident_modal(&vm, res_entry_idx, res_last_st, res_last_ret);
                }
            } else if (ending_kind != VM38CD_END_NONE) {
                vm38cd_draw_ending_modal(&vm, ending_kind, &ending_eval, &cur_end_cg,
                                         player_fid, (int)camp.year, (int)camp.month);
            } else if (chronicle_modal) {
                hud_chronicle_render(&res_chronicle, chronicle_scroll);
            } else if (court_modal) {
                vm38cd_draw_court_modal(player_fid, sel_castle, sc.castles[sel_castle].gold,
                                        court_prestige, court_rank,
                                        court_target_fid, diplo_rel[court_target_fid], court_sel);
            } else if (battle_modal) {
                if (duel_modal) {
                    vm38cd_draw_duel_modal(&sc, &vm_ks, &vm_ds, &res_treasures,
                                           &hkumi_pack, &hikback_pack, &hikuchi_bank,
                                           duel_branch_sel, duel_anim_tick);
                } else if (pow_modal) {
                    vm38cd_draw_pow_modal(&sc, &vm, vm_ks.to_castle, pow_oid, pow_sel, pow_done,
                                          court_prestige, &cur_portrait, pow_status);
                } else {
                    vm38cd_draw_battle_modal(&sc, &vm, &vm_ks, &vm_gs, &res_treasures, bat_cmd_sel, bat_att_form);
                }
            } else if (officer_modal) {
                if (kao_data && cur_noff > 0 && cur_oids[off_sel] != cur_portrait_oid) {
                    decode_officer_portrait(cur_oids[off_sel], &sc, kao_data, kao_size,
                                            officer_offsets, &cur_portrait);
                    cur_portrait_oid = cur_oids[off_sel];
                }
                vm38cd_draw_officer_modal(&sc, &vm, sel_castle, cur_tgt,
                                          cur_oids, cur_noff, off_sel, off_act_sel,
                                          &cur_portrait);
                vm38cd_draw_officer_treasure_badge(&res_treasures, &item_pack, player_fid,
                                                   (cur_noff > 0) ? cur_oids[off_sel] : -1);
            }
            if (fmbank_ok) {
                vm38cd_bgm_sync_for_resident_state(&fmdrv, &fmbank, ending_kind, title_modal, resident_modal, res_entry_idx,
                                                   battle_modal, &vm_ks, event_modal, court_modal, officer_modal,
                                                   savedata_modal, (int)camp.month, &cur_bgm_track, &cur_bgm_label);
                if (resident_modal && res_entry_idx == 1 && map_view && japan_map) {
                    char bgm_tag[32];
                    snprintf(bgm_tag, sizeof(bgm_tag), "BGM:%sT%02d %s",
                             bgm_muted ? "M/" : "", cur_bgm_track >= 0 ? cur_bgm_track : 0,
                             cur_bgm_label ? cur_bgm_label : "");
                    hal_video_draw_string_8x16(474, 332, bgm_tag, bgm_muted ? 5u : 6u);
                }
            }
            if (vm.last_ui_text[0] != '\0') {
                hal_video_draw_text_sjis(34, 304, vm.last_ui_text, 7u);
            }
            hal_video_present();
            need_redraw = false;
        }
        if (res_movie.active) {
            if (!movie_update(&res_movie)) {
                if (pld_data) hal_video_load_pld_bank(pld_data, 0);
                need_redraw = true;
            } else {
                movie_render(&res_movie);
                hal_video_fill_rect(0, 384, PC98_WIDTH, 16, 0);
                hal_video_draw_string_8x16(8, 384, movie_act_label(res_movie.kind, movie_current_act(&res_movie)), 7u);
                hal_video_draw_string_8x16(456, 384, "ANY KEY: SKIP", 6u);
                hal_video_present();
                SDL_Delay(33);
                continue;
            }
        }
        if (map_view && japan_map && !battle_modal && !title_modal && !event_modal &&
            !court_modal && !officer_modal && !savedata_modal && !chronicle_modal &&
            ending_kind == VM38CD_END_NONE) {
            map_march_tick++;
            if ((map_march_tick & 3u) == 0u) need_redraw = true;
        }
        SDL_Delay(16);
    }

    movie_free(&res_movie);
    vm38cd_abort_resident(&vm);
    vm38cd_destroy(&vm);
    fmdrv_player_shutdown(&fmdrv);
    free_decoded_image(&cur_end_cg); free_decoded_image(&cur_evt_cg); npk_free(&evt_pack); npk_free(&item_pack); npk_free(&hkumi_pack); npk_free(&hikback_pack); npk_free(&stl_pack); raw_sprite_free_bank(&hikuchi_bank); raw_sprite_free_bank(&obj_bank);
    free_decoded_image(&cur_portrait); free(kao_data); free(japan_map); free(pld_data); free(jis_data); free(chr_data);
    hal_video_shutdown();
}

static void v40_selftest_run(void) {
    MessageFile msgs;
    if (!message_load("games/yphz/Message.gp", &msgs)) {
        printf("[V40-SELFTEST] FAIL (message_load)\n");
        return;
    }

    // 1. V40A: Clean text (no literal [WAIT]) + safe KOEI token formatter
    char clean0[256], fmt0[256], fmt3[256];
    size_t n0 = message_get_clean_text(&msgs, 4, 76, clean0, sizeof(clean0));
    bool no_wait = (n0 > 0 && strstr(clean0, "[WAIT]") == NULL);
    message_format_tokens(clean0, "", "", 4u, fmt0, sizeof(fmt0));
    char raw3[256];
    message_get_clean_text(&msgs, 3, 0, raw3, sizeof(raw3));
    message_format_tokens(raw3, "MINAMOTO", "TAIRA", 0u, fmt3, sizeof(fmt3));
    bool tok_ok = (strstr(fmt0, "4") != NULL &&
                   strstr(fmt3, "MINAMOTO") != NULL &&
                   strstr(fmt3, "TAIRA") != NULL);
    printf("[V40] msg_clean entries=%d e4=%d no_wait=%d tok_ok=%d\n",
           msgs.num_entries, message_string_count(&msgs, 4),
           no_wait ? 1 : 0, tok_ok ? 1 : 0);

    // 2. V40B: All 23 Entry-4 scenes (14 openings + 9 historical events) load cleanly
    int valid_scenes = 0;
    for (int i = 0; i < STORY_SCENE_COUNT; i++) {
        StoryPlayer sp;
        if (story_player_start(&sp, (StorySceneId)i, &msgs) && sp.total_chars > 0) {
            valid_scenes++;
        }
    }
    // Verify typewriter speed pacing (Fast > Normal > Slow)
    StoryPlayer sf, sn, ss;
    story_player_start(&sf, STORY_EVT_KIYOMORI_DEATH, &msgs);
    story_player_start(&sn, STORY_EVT_KIYOMORI_DEATH, &msgs);
    story_player_start(&ss, STORY_EVT_KIYOMORI_DEATH, &msgs);
    story_player_tick(&sf, 0); // Fast
    story_player_tick(&sn, 1); // Normal
    story_player_tick(&ss, 2); // Slow
    bool pace_ok = (sf.reveal_chars >= sn.reveal_chars && sn.reveal_chars >= ss.reveal_chars && ss.reveal_chars > 0);
    printf("[V40] story_scenes total=%d valid=%d pace=%d/%d/%d\n",
           STORY_SCENE_COUNT, valid_scenes, sf.reveal_chars, sn.reveal_chars, ss.reveal_chars);

    // 3. V40B: Interactive Yes/No branch divergence on Yoshinaka Enters Kyoto (4:0130)
    StoryPlayer by, bn;
    story_player_start_for_event_bit(&by, EVT_BIT_YOSHINAKA_KYOTO, &msgs);
    story_player_start_for_event_bit(&bn, EVT_BIT_YOSHINAKA_KYOTO, &msgs);
    for (int step = 0; step < 30 && !story_player_is_waiting_choice(&by); step++) {
        story_player_advance(&by, &msgs, true);
        story_player_advance(&bn, &msgs, false);
    }
    bool at_choice = story_player_is_waiting_choice(&by) && (by.cur_idx == 130);
    story_player_advance(&by, &msgs, true);  // Yes -> 4:0131..0134
    story_player_advance(&bn, &msgs, false); // No  -> 4:0135..0137
    printf("[V40] story_branch choice=%d yes_idx=%d no_idx=%d\n",
           at_choice ? 1 : 0, by.cur_idx, bn.cur_idx);

    // 4. V40C: PC-98 640x400 UI layout invariants + Scenario ABI
    bool ui_ok = (PC98_UI_TOPBAR_H == 20 &&
                  PC98_UI_BOTBAR_Y == 380 &&
                  PC98_UI_STORY_X + PC98_UI_STORY_W <= PC98_WIDTH &&
                  PC98_UI_STORY_Y + PC98_UI_STORY_H <= PC98_UI_BOTBAR_Y);
    printf("[V40] pc98_ui ok=%d story=%d,%d,%dx%d sc_size=%zu\n",
           ui_ok ? 1 : 0, PC98_UI_STORY_X, PC98_UI_STORY_Y,
           PC98_UI_STORY_W, PC98_UI_STORY_H, sizeof(Scenario));

    bool ok = (msgs.num_entries == 5 && no_wait && tok_ok &&
               valid_scenes == STORY_SCENE_COUNT && pace_ok &&
               at_choice && by.cur_idx == 131 && bn.cur_idx == 135 &&
               ui_ok && sizeof(Scenario) == 71274u);
    message_free(&msgs);
    printf("[V40-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v39_selftest_run(void) {
    Scenario sc;
    memset(&sc, 0, sizeof(sc));
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        printf("[V39-SELFTEST] FAIL (scenario_load)\n");
        return;
    }

    // 1. V39A: Battle command -> OPL2 SE mapping
    int se_chg = kassen_se_for_command(KASSEN_CMD_CHARGE);
    int se_vol = kassen_se_for_command(KASSEN_CMD_VOLLEY);
    int se_due = kassen_se_for_command(KASSEN_CMD_DUEL);
    int se_ret = kassen_se_for_command(KASSEN_CMD_RETREAT);
    int se_hld = kassen_se_for_command(KASSEN_CMD_HOLD);
    printf("[V39] battle_se chg=%d vol=%d duel=%d ret=%d hold=%d\n",
           se_chg, se_vol, se_due, se_ret, se_hld);

    // 2. V39B/C: Full 12-month headless campaign simulation (1180/09 -> 1181/09)
    TurnState ts;
    turn_init(&ts, &sc, 0);
    GameSettings cfg;
    turn_settings_default(&cfg);
    CampaignChronicle chron;
    event_chronicle_init(&chron);
    event_chronicle_add(&chron, ts.year, ts.month, 0, "Campaign Start");

    // Deploy an active MarchCorps so monthly upkeep runs across the campaign
    sc.castles[30].gold = 2000; sc.castles[30].rice = 5000; sc.castles[30].troops = 1500;
    MarchCorps mc;
    int offs[2] = {0, 1};
    turn_march_deploy(&sc, 30, offs, 2, 500, 2000, 1000, &mc);

    uint16_t fired_evts = 0;
    uint32_t rng = 0x11800901u;
    int total_aged = 0;
    int total_eaten = 0;
    int total_ai_dom = 0;
    int total_ai_atk = 0;
    for (int m = 0; m < 12; m++) {
        TurnResult tr;
        int aged = 0, eaten = 0;
        uint16_t ev = 0;
        turn_run_month_cycle(&ts, &sc, 0, &cfg, &mc, &chron, &fired_evts, &rng,
                             &tr, &aged, &eaten, &ev);
        total_aged  += aged;
        total_eaten += eaten;
        AiReport air;
        ai_run_turn_original(&ts, &sc, &air);
        total_ai_dom += air.domestic;
        total_ai_atk += air.attacks;
    }
    printf("[V39] sim12m end=%d/%02d aged=%d eaten=%d evts=0x%04X ai_dom=%d ai_atk=%d chron=%d\n",
           ts.year, ts.month, total_aged, total_eaten, (unsigned)fired_evts,
           total_ai_dom, total_ai_atk, chron.count);

    // 3. V39B: Chronicle save/load round-trip
    const char *cpath = "/tmp/yphz_v39_chronicle.txt";
    bool c_sv = event_chronicle_save(&chron, cpath);
    CampaignChronicle chron2;
    bool c_ld = event_chronicle_load(&chron2, cpath);
    bool c_eq = (c_sv && c_ld && chron2.count == chron.count &&
                 chron2.count >= 3 &&
                 strcmp(chron2.entries[0].text, "Campaign Start") == 0);
    printf("[V39] chronicle_io save=%d load=%d count=%d match=%d\n",
           c_sv ? 1 : 0, c_ld ? 1 : 0, chron2.count, c_eq ? 1 : 0);

    // 4. V39C: Post-campaign EndingEvaluation + Scenario ABI invariant
    EndingEvaluation ev;
    event_eval_ending_variant(&sc, 0, 1180, 9, ts.year, ts.month, &ev);
    printf("[V39] ending var=%s score=%d grade=%c months=%d sc_size=%zu\n",
           event_ending_name(ev.variant), ev.score, ev.grade, ev.months_elapsed, sizeof(Scenario));

    bool ok = (se_chg == OPL2_SE_SWORD && se_vol == OPL2_SE_ARROW &&
               se_due == OPL2_SE_SWORD && se_ret == OPL2_SE_HORN && se_hld == OPL2_SE_CLICK &&
               ts.year == 1181 && ts.month == 9 &&
               total_aged > 300 && total_eaten == 1200 &&
               (fired_evts & EVT_BIT_KISEGAWA) != 0 &&
               c_eq && ev.months_elapsed == 12 && sizeof(Scenario) == 71274u);
    printf("[V39-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v38_selftest_run(void) {
    Scenario sc;
    memset(&sc, 0, sizeof(sc));
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        printf("[V38-SELFTEST] FAIL (scenario_load)\n");
        return;
    }

    // 1. V38A: End-to-end interactive March action dispatcher (all 7 buttons)
    TurnState ts;
    turn_init(&ts, &sc, 0);
    sc.castles[30].gold = 2000; sc.castles[30].rice = 3000; sc.castles[30].troops = 1500;
    sc.officers[0].stamina = 70;
    MarchCorps mc;
    memset(&mc, 0, sizeof(mc));
    uint32_t rng = 0x11800901u;
    char msg[64];
    bool b0 = turn_march_exec_action(0, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b1 = turn_march_exec_action(1, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b2 = turn_march_exec_action(2, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b3 = turn_march_exec_action(3, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b4 = turn_march_exec_action(4, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b5 = turn_march_exec_action(5, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    bool b6 = turn_march_exec_action(6, &sc, &ts, &mc, 30, &rng, msg, sizeof(msg));
    printf("[V38] march_exec deploy=%d scout=%d kangen=%d heishi=%d proc=%d rest=%d ret=%d\n",
           b0?1:0, b1?1:0, b2?1:0, b3?1:0, b4?1:0, b5?1:0, b6?1:0);

    // 2. V38B: Difficulty-scaled turn_end_with_settings + automatic March monthly upkeep
    Scenario sc_e = sc, sc_h = sc;
    TurnState ts_e, ts_h;
    turn_init(&ts_e, &sc_e, 0);
    turn_init(&ts_h, &sc_h, 0);
    GameSettings cfg_e, cfg_h;
    turn_settings_default(&cfg_e);
    turn_settings_default(&cfg_h);
    cfg_h.difficulty = 1; // Hard
    int offs[2] = {0, 1};
    sc_e.castles[30].gold = 2000; sc_e.castles[30].rice = 3000; sc_e.castles[30].troops = 1500;
    turn_march_deploy(&sc_e, 30, offs, 2, 400, 800, 1000, &mc);
    TurnResult re, rh;
    int eaten = 0;
    turn_end_with_settings(&ts_e, &sc_e, &cfg_e, &mc, &eaten, &re);
    turn_end_with_settings(&ts_h, &sc_h, &cfg_h, NULL, NULL, &rh);
    printf("[V38] turn_diff easy_g=%d hard_g=%d march_eaten=%d\n",
           re.d_gold, rh.d_gold, eaten);

    // 3. V38B: Live FmdrvPlayer OPL2 SE mixer (playing & muted)
    FmdrvPlayer pl;
    fmdrv_player_init(&pl, FMDRV_SAMPLE_RATE, false);
    bool se_ok = fmdrv_play_se(&pl, OPL2_SE_HORN, true);
    int16_t mixbuf[2048];
    fmdrv_render_samples(&pl, mixbuf, 2048);
    int peak = 0;
    for (int i = 0; i < 2048; i++) {
        int av = (mixbuf[i] < 0) ? -mixbuf[i] : mixbuf[i];
        if (av > peak) peak = av;
    }
    bool muted_se = fmdrv_play_se(&pl, OPL2_SE_CLICK, false);
    fmdrv_player_shutdown(&pl);
    printf("[V38] fmdrv_se played=%d mix_peak=%d muted_se=%d\n",
           se_ok?1:0, peak, muted_se?1:0);

    // 4. V38C: Settings GUI toggles + INI save/load round-trip
    GameSettings s_out, s_in;
    turn_settings_default(&s_out);
    bool t0 = hud_settings_toggle(&s_out, 0); // Easy -> Hard
    bool t1 = hud_settings_toggle(&s_out, 1); // Normal -> Slow
    bool t2 = hud_settings_toggle(&s_out, 2); // anim -> false
    bool t3 = hud_settings_toggle(&s_out, 3); // se -> false
    bool t4 = hud_settings_toggle(&s_out, 4); // spectate -> true
    const char *ini_path = "/tmp/yphz_v38_settings.ini";
    bool sv = turn_settings_save(&s_out, ini_path);
    turn_settings_default(&s_in);
    bool ld = turn_settings_load(&s_in, ini_path);
    printf("[V38] settings_ini save=%d load=%d diff=%s speed=%s anim=%d se=%d spec=%d toggle_ok=%d\n",
           sv?1:0, ld?1:0, turn_difficulty_name(s_in.difficulty),
           turn_msg_speed_name(s_in.msg_speed),
           s_in.anim_enabled?1:0, s_in.se_enabled?1:0, s_in.spectate_mode?1:0,
           (t0 && t1 && t2 && t3 && t4) ? 1 : 0);

    bool ok = (b0 && b1 && b2 && b3 && b4 && b5 && b6 &&
               re.d_gold > rh.d_gold && eaten == 100 &&
               se_ok && peak > 100 && !muted_se &&
               sv && ld && s_in.difficulty == 1 && s_in.msg_speed == 2 &&
               !s_in.anim_enabled && !s_in.se_enabled && s_in.spectate_mode &&
               sizeof(Scenario) == 71274u);
    printf("[V38-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v37_selftest_run(void) {
    Scenario sc;
    memset(&sc, 0, sizeof(sc));
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        printf("[V37-SELFTEST] FAIL (scenario_load)\n");
        return;
    }

    // 1. V37A: 8-skill badge formatter + March GUI hit-testing & monthly upkeep
    char yoichi_sk[32];
    hud_format_officer_skills_ascii(sc.officers[40].skill_bits, yoichi_sk, sizeof(yoichi_sk));
    int hit0 = hud_march_hit_btn(120, 220); // button 0 (出陣)
    int hit6 = hud_march_hit_btn(330, 255); // button 6 (帰還)
    MarchCorps mc;
    int offs[2] = {0, 1};
    sc.castles[30].gold = 2000; sc.castles[30].rice = 3000; sc.castles[30].troops = 1500;
    turn_march_deploy(&sc, 30, offs, 2, 400, 800, 1000, &mc);
    int upkeep = (mc.troops + 9) / 10;
    printf("[V37] skills_march yoichi=%s hit0=%d hit6=%d upkeep=%d\n",
           yoichi_sk, hit0, hit6, upkeep);

    // 2. V37B: GameSettings & difficulty income scaling
    GameSettings cfg;
    turn_settings_default(&cfg);
    int ep = turn_difficulty_income_scale(&cfg, true);
    int ea = turn_difficulty_income_scale(&cfg, false);
    cfg.difficulty = 1;
    int hp = turn_difficulty_income_scale(&cfg, true);
    int ha = turn_difficulty_income_scale(&cfg, false);
    printf("[V37] settings easy=%d/%d hard=%d/%d speed=%s\n",
           ep, ea, hp, ha, turn_msg_speed_name(cfg.msg_speed));

    // 3. V37B: Hardware OPL2 SE synthesizer (all 5 SEs produce non-zero PCM)
    int16_t pcm[16384];
    size_t fcnt[OPL2_SE_COUNT];
    int nz = 0;
    for (int s = 0; s < OPL2_SE_COUNT; s++) {
        fcnt[s] = opl2_render_se_pcm((Opl2SeId)s, 44100u, pcm, 16384);
        int32_t peak = 0;
        for (size_t k = 0; k < fcnt[s]; k++) {
            int32_t v = (pcm[k] < 0) ? -(int32_t)pcm[k] : (int32_t)pcm[k];
            if (v > peak) peak = v;
        }
        if (fcnt[s] > 0 && peak > 0) nz++;
    }
    printf("[V37] opl2_se count=%d frames=%zu/%zu/%zu/%zu/%zu nz=%d\n",
           OPL2_SE_COUNT, fcnt[0], fcnt[1], fcnt[2], fcnt[3], fcnt[4], nz);

    // 4. V37C: 5 Multi-faction ending variants + grade + CampaignChronicle
    for (int i = 0; i < sc.num_castles; i++) sc.castles[i].faction_id = 0;
    EndingEvaluation ev0, ev1, ev2, ev3;
    event_eval_ending_variant(&sc, 0, 1180, 9, 1182, 3, &ev0);
    event_eval_ending_variant(&sc, 1, 1180, 9, 1184, 9, &ev1);
    event_eval_ending_variant(&sc, 2, 1180, 9, 1184, 9, &ev2);
    event_eval_ending_variant(&sc, 3, 1180, 9, 1184, 9, &ev3);
    CampaignChronicle ch;
    event_chronicle_init(&ch);
    event_chronicle_add(&ch, 1180, 9, 0, "Minamoto Yoritomo raises banner at Izu");
    event_chronicle_add(&ch, 1182, 3, 1, "Kamakura Shogunate unified Japan");
    printf("[V37] endings v0=%s v1=%s v2=%s v3=%s grade=%c chron=%d\n",
           event_ending_name(ev0.variant), event_ending_name(ev1.variant),
           event_ending_name(ev2.variant), event_ending_name(ev3.variant),
           ev0.grade, ch.count);

    // 5. V37C: Hidden Debug menu actions + Scenario ABI invariant (72076 bytes)
    TurnState ts;
    turn_init(&ts, &sc, 0);
    turn_settings_default(&cfg);
    uint32_t rng = 0x11850324u;
    char dmsg[64];
    hud_debug_exec(0, &sc, &ts, &cfg, 30, &rng, dmsg, sizeof(dmsg)); // max res
    hud_debug_exec(4, &sc, &ts, &cfg, 30, &rng, dmsg, sizeof(dmsg)); // toggle diff -> Hard
    hud_debug_exec(3, &sc, &ts, &cfg, 30, &rng, dmsg, sizeof(dmsg)); // toggle spectate -> 1
    int y_before = ts.year;
    hud_debug_exec(2, &sc, &ts, &cfg, 30, &rng, dmsg, sizeof(dmsg)); // year+1 + aging
    int aged_ok = (ts.year == y_before + 1) ? 1 : 0;
    printf("[V37] debug_menu max_g=%d diff=%s spec=%d year_inc=%d sc_size=%zu\n",
           sc.castles[30].gold, turn_difficulty_name(cfg.difficulty),
           cfg.spectate_mode ? 1 : 0, aged_ok, sizeof(Scenario));

    bool ok = (strcmp(yoichi_sk, "Ky") == 0 && hit0 == 0 && hit6 == 6 && upkeep == 100 &&
               ep == 115 && ea == 85 && hp == 90 && ha == 120 &&
               nz == OPL2_SE_COUNT &&
               ev0.variant == ENDING_KAMAKURA_SHOGUNATE &&
               ev1.variant == ENDING_HEIKE_DYNASTY &&
               ev2.variant == ENDING_ASAHI_SHOGUN &&
               ev3.variant == ENDING_OSHU_GOLDEN &&
               ev0.grade == 'S' && ch.count == 2 &&
               sc.castles[30].gold == 9999 && cfg.difficulty == 1 &&
               cfg.spectate_mode && aged_ok == 1 && sizeof(Scenario) == 71274u);
    printf("[V37-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v36_selftest_run(void) {
    Scenario sc;
    memset(&sc, 0, sizeof(sc));
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        printf("[V36-SELFTEST] FAIL (scenario_load)\n");
        return;
    }
    // 1. Verify Sndata.gp 8-skill bitmask & extended fields (Yoichi #40 = 0x10 Kyujutsu, Free)
    bool yoichi_bow = scenario_officer_has_skill(&sc.officers[40], SKILL_BIT_KYUJUTSU);
    int  yoichi_st  = sc.officers[40].status;
    int  yoritomo_el = sc.officers[0].elegance;
    printf("[V36] skills yoichi_bow=%d yoichi_status=%s yoritomo_eleg=%d\n",
           yoichi_bow ? 1 : 0, scenario_status_name(yoichi_st), yoritomo_el);

    // 2. March Phase field commands (deploy, upkeep, scout, kangen, heishi, procure, rest, return)
    uint32_t rng = 0x11800901u;
    int offs[2] = {0, 1};
    sc.officers[0].stamina = 70;
    sc.castles[30].gold = 2000; sc.castles[30].rice = 3000; sc.castles[30].troops = 1500;
    MarchCorps mc;
    bool dep = turn_march_deploy(&sc, 30, offs, 2, 500, 1000, 1000, &mc);
    int des = 0;
    int eaten = turn_march_monthly_upkeep(&mc, &des);
    MarchScoutReport srep;
    bool scout_ok = turn_march_scout(&sc, &mc, 16, &srep);
    int lhits = 0;
    int km = turn_march_kangen(&sc, &mc, &rng, &lhits);
    int hm = 0;
    int hfood = turn_march_heishi(&sc, &mc, false, &rng, &hm);
    bool proc_ok = turn_march_procure(&sc, &mc, 30, 100, 100, 200);
    int rm = 0;
    int healed = turn_march_rest(&sc, &mc, &rng, &rm);
    bool ret_ok = turn_march_return(&sc, &mc, 30);
    printf("[V36] march dep=%d eaten=%d scout=%d kangen_m=%d heishi_f=%d proc=%d healed=%d ret=%d\n",
           dep ? 1 : 0, eaten, scout_ok ? 1 : 0, km, hfood, proc_ok ? 1 : 0, healed, ret_ok ? 1 : 0);

    // 3. Officer lifecycle: recruit free (#40), promote, annual aging
    uint32_t rng2 = 0x00000001u;
    bool rec_ok = false;
    for (int tries = 0; tries < 5 && !rec_ok; tries++) {
        rec_ok = turn_officer_recruit_free(&sc, 0, 30, 0, 40, &rng2);
    }
    sc.officers[40].merit = 45;
    sc.officers[40].fame  = 50;
    int promo = turn_officer_eval_promotion(&sc.officers[40]);
    int deaths = 0, retires = 0;
    int aged = turn_officer_annual_aging(&sc, &rng, &deaths, &retires);
    printf("[V36] lifecycle recruit=%d promo=%s aged=%d deaths=%d retires=%d\n",
           rec_ok ? 1 : 0, scenario_status_name(promo), aged, deaths, retires);

    bool ok = (yoichi_bow && yoichi_st == OFFICER_STATUS_FREE && yoritomo_el == 95 &&
               dep && eaten == 100 && scout_ok && km > 0 && hfood > 0 &&
               proc_ok && healed == 1 && ret_ok && !mc.active &&
               rec_ok && promo == OFFICER_STATUS_GENERAL && aged > 300);
    printf("[V36-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v35_selftest_run(void) {
    uint16_t md = kassen_muldiv_u16(1200, 75, 500);
    uint16_t wa = kassen_weighted_avg_u16(80, 1000, 40, 1000);
    int dmg = kassen_duel_hit_and_damage_native(95, 70, 60, 1, 0, 100, 30, 10, 50);
    int miss = kassen_duel_hit_and_damage_native(50, 70, 30, 1, 0, 100, 0, 99, 50);
    int act_smart = kassen_duel_ai_action_native(60, 90, 80, 100, 10, 10, 10, 10);
    printf("[V35] duel muldiv=%u wavg=%u dmg=%d miss=%d ai_act=%d\n",
           (unsigned)md, (unsigned)wa, dmg, miss, act_smart);

    int dg = 0, df = 0, dt = 0, dm = 0, ft = 0, fm = 0, new_disc = 0;
    kassen_fire_damage_native(1000, 2000, 1000, 80, 60, 5, &dg, &df, &dt, &dm);
    kassen_feint_damage_native(1000, 80, 60, &ft, &fm);
    int scat = kassen_scatter_damage_native(400, 80, 25);
    int lure = kassen_lure_transfer_native(200, 80, 40, 1000, 80, 50, &new_disc);
    printf("[V35] skills fire=%d/%d/%d/%d feint=%d/%d scat=%d lure=%d disc=%d\n",
           dg, df, dt, dm, ft, fm, scat, lure, new_disc);

    Scenario sc;
    memset(&sc, 0, sizeof(sc));
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        printf("[V35-SELFTEST] FAIL (scenario_load)\n");
        return;
    }
    uint16_t def16 = ai_castle_defense_strength_native(&sc, 16);
    int r_eq = ai_strength_ratio_pct_native(0, 0);
    int r_hi = ai_strength_ratio_pct_native(9000, 1000);
    int best_r = 0;
    int atk_hi = ai_eval_neighbor_attack_native(&sc, 30, 30000, 50, &best_r);
    int atk_lo = ai_eval_neighbor_attack_native(&sc, 30, 10, 0, NULL);
    int hop_d = 99;
    int hop = ai_pick_reinforce_hop_native(&sc, 16, 30, &hop_d);
    printf("[V35] ai def16=%u r_eq=%d r_hi=%d atk=%d/%d hop=%d dist=%d\n",
           (unsigned)def16, r_eq, r_hi, atk_hi, atk_lo, hop, hop_d);

    bool ok = (md == 180 && wa == 60 && dmg >= 1 && dmg <= 48 && miss == 0 && act_smart == 4 &&
               dg == 750 && df == 1500 && dt == 220 && dm == 9 &&
               ft == 320 && fm == 12 && scat == 465 && lure == 300 && new_disc == 73 &&
               def16 > 0 && r_eq == 50 && r_hi == 90 && atk_hi == 1 && atk_lo == 0 &&
               hop >= 0 && hop_d < 99);
    printf("[V35-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
}

static void v33_selftest_run(void) {
    Scenario sc;
    if (!scenario_load("games/yphz/Sndata.gp", 0, &sc)) {
        fprintf(stderr, "[V33-SELFTEST] FAIL: scenario_load\n");
        exit(1);
    }

    // 1. Strategic + Battle 9-bit P-Code event triggers (18A6:4478..4E49)
    uint16_t mask = 0;
    uint16_t b1 = event_check_strategic_pcode(&sc, 0, 1180, 11, 50, &mask);
    sc.castles[17].defense = 40;
    uint16_t b2 = event_check_strategic_pcode(&sc, 0, 1180, 12, 50, &mask);
    uint16_t b4 = event_check_strategic_pcode(&sc, 0, 1181, 3, 50, &mask);
    uint16_t b8 = event_check_strategic_pcode(&sc, 1, 1183, 9, 50, &mask);

    uint32_t rng = 0x12345u;
    int da1 = 0, dd1 = 0, da2 = 0, dd2 = 0;
    uint16_t b80 = event_check_battle_pcode(0, 1, 70, 1, 65, 50, false, false,
                                            &mask, &da1, &dd1, &rng);
    uint16_t b100 = event_check_battle_pcode(0, 1, 70, 1, 65, 80, true, false,
                                             &mask, &da2, &dd2, &rng);
    printf("[V33] events strat=0x%02X battle=0x%03X ichi_drop=%d yashima_atk=+%d\n",
           (unsigned)(b1 | b2 | b4 | b8), (unsigned)(b80 | b100), dd1, da2);

    // 2. Domestic / court P-Code formulas (31CA:145A, 31CA:35AE, 31CA:1F68)
    int waka_p = turn_waka_success_prob_pcode(80);     // (80>>1)+50 = 90
    int pilg_p = turn_pilgrimage_success_prob_pcode(90); // 90*2/3 = 60
    TurnState ts;
    turn_init(&ts, &sc, 0);
    sc.castles[30].gold = 500;
    TurnResult tr_y, tr_p;
    bool ok_y = turn_train_troops(&ts, &sc, 30, -1, true, &tr_y);
    memset(ts.acted, 0, sizeof(ts.acted));
    bool ok_p = turn_shrine_pilgrimage(&ts, &sc, 30, -1, &tr_p);
    printf("[V33] domestic waka_p=%d pilg_p=%d yabu_cost=%d pilg_cost=%d\n",
           waka_p, pilg_p, -tr_y.d_gold, -tr_p.d_gold);

    // 3. Battle P-Code formulas (2078:686E, 2078:6FE6, 2078:728A)
    int ag_p = kassen_agitate_prob_pcode(80, 60, 72, true); // ((140>>2)+12)*1.15 = 47+7 = 54
    int dm = 0;
    int rec_m = kassen_field_recruit_pcode(0, 1000, 80, &rng, &dm);
    int rec_t = kassen_field_recruit_pcode(1, 1000, 80, &rng, &dm);
    int pri_m = 5000, sec_m = 2000;
    int pri_t = 5000, sec_t = 2000;
    uint32_t rng_m = 777u, rng_t = 777u;
    int des_m = kassen_supply_desertion_pcode(0, 60, &pri_m, &sec_m, &rng_m);
    int des_t = kassen_supply_desertion_pcode(1, 60, &pri_t, &sec_t, &rng_t);
    printf("[V33] battle agitate_p=%d recruit_m=%d recruit_t=%d desert_m=%d desert_t=%d\n",
           ag_p, rec_m, rec_t, des_m, des_t);

    bool ok = (b1 == EVT_BIT_KISEGAWA && b2 == EVT_BIT_RETURN_KYOTO &&
               b4 == EVT_BIT_KIYOMORI_DEATH && b8 == EVT_BIT_YOSHINAKA_KYOTO &&
               b80 == EVT_BIT_ICHINOTANI && dd1 <= -40 && dd1 >= -50 &&
               b100 == EVT_BIT_YASHIMA_FAN && da2 == 30 &&
               waka_p == 90 && pilg_p == 60 && ok_y && tr_y.d_gold == -50 &&
               ok_p && tr_p.d_gold == -100 &&
               ag_p == 54 && rec_m > rec_t && des_t > des_m * 2);
    printf("[V33-SELFTEST] %s\n", ok ? "ALL PASS" : "FAIL");
    exit(ok ? 0 : 1);
}

static void v31_selftest_run(void) {
    char sn_path[512];
    snprintf(sn_path, sizeof(sn_path), "%s/Sndata.gp", s_asset_dir);

    Scenario *sc = (Scenario *)calloc(1, sizeof(Scenario));
    bool sc_ok = (sc && scenario_load(sn_path, 0, sc));

    bool tabs_ok = false, hit_ok = false, exec_ok = false;

    int total_btns = 0;
    for (int t = 0; t < HUD_COUNCIL_TAB_COUNT; t++) {
        total_btns += hud_council_item_count(t);
    }
    tabs_ok = (total_btns == 29 &&
               hud_council_ext_action(0, 4) == HUD_CO_EXT_RICE_TRADE &&
               hud_council_ext_action(1, 3) == HUD_CO_EXT_WAKA_BANQUET &&
               hud_council_ext_action(2, 3) == HUD_CO_EXT_PILGRIMAGE &&
               hud_council_ext_action(3, 2) == HUD_CO_EXT_SPY &&
               hud_council_ext_action(4, 3) == HUD_CO_EXT_TRAIN);

    HudCouncil co;
    hud_council_open(&co);
    co.tab = 3; // 計略 (6 items)
    int hit5 = hud_council_hit_item(&co, 200, 72 + 5 * 24 + 4);
    hit_ok = (hit5 == 5 && hud_council_ext_action(3, hit5) == HUD_CO_EXT_KAMURO);

    if (sc_ok) {
        TurnState ts;
        turn_init(&ts, sc, 0);
        int cid = 30;
        sc->castles[cid].gold = 5000;
        sc->castles[cid].rice = 2000;
        sc->castles[cid].training = 50;

        TurnResult r1, r2, r3, r4, r5, r6;
        turn_cheat_reset_actions(&ts);
        bool e1 = council_dispatch_ext(HUD_CO_EXT_RICE_TRADE,   &ts, sc, cid, &r1);
        turn_cheat_reset_actions(&ts);
        bool e2 = council_dispatch_ext(HUD_CO_EXT_WAKA_BANQUET, &ts, sc, cid, &r2);
        turn_cheat_reset_actions(&ts);
        bool e3 = council_dispatch_ext(HUD_CO_EXT_PILGRIMAGE,   &ts, sc, cid, &r3);
        turn_cheat_reset_actions(&ts);
        bool e4 = council_dispatch_ext(HUD_CO_EXT_KAMURO,       &ts, sc, cid, &r4);
        turn_cheat_reset_actions(&ts);
        bool e5 = council_dispatch_ext(HUD_CO_EXT_TRAIN,        &ts, sc, cid, &r5);
        bool e6 = council_dispatch_ext(HUD_CO_EXT_DELEGATE,     &ts, sc, cid, &r6);
        exec_ok = (e1 && e2 && e3 && e4 && e5 && e6 &&
                   ts.blessing_turns == 3 && ts.kamuro_level == 1 &&
                   turn_is_castle_delegated(&ts, cid));
        printf("[V31] council_gui btns=%d hit5=%d exec=%d,%d,%d,%d,%d,%d\n",
               total_btns, hit5, e1?1:0, e2?1:0, e3?1:0, e4?1:0, e5?1:0, e6?1:0);
    }

    if (sc_ok && tabs_ok && hit_ok && exec_ok) {
        printf("[V31-SELFTEST] ALL PASS\n");
    } else {
        printf("[V31-SELFTEST] FAIL\n");
    }

    free(sc);
}

int main(int argc, char *argv[]) {
    const char *screenshot_path = NULL;
    int max_frames = 0;
    bool start_map_mode = false;
    int cur_scenario = 0; // Scenario 0..3 (1180, 1183, 1184, 1185)
    int cur_castle = 30;  // Default to Kamakura (Castle 30)
    bool show_castle_card = true;
    bool select_castle_mode = false;  // --select-castle: headless-friendly selection

    // Message.gp dialogue (LS11) state.
    int cur_msg = 0;             // current string index within msg_entry
    int msg_entry = 0;           // --msg-entry: which LS11 entry to browse
    int test_msg = -1;           // --test-msg: force the dialogue box open
    bool show_dialog = false;    // dialogue box visibility (T toggles)

    // Turn / domestic-affairs state.
    int faction_override = -1;             // --faction
    bool unified_debug = false;            // --unified: force 天下統一 ending
    // Sub-task 8: remember explicit start-point overrides so the opening flow
    // can be skipped for every existing direct-to-map CLI path.
    bool scenario_given = false;           // -s / --scenario
    bool castle_given = false;             // -c / --castle
    bool officer_given = false;            // -o / --officer
    int move_to_castle = -1;               // --move-to (with --do-cmd move)
    TurnCommand do_cmd = TURN_CMD_NONE;    // --do-cmd
    int end_turns = 0;                     // --end-turn
    bool show_cmd_menu = false;            // player-castle command menu
    bool show_officer_list = false;        // officer roster (modal)
    bool dlg_custom = false;               // dialogue shows dlg_custom_text
    char dlg_custom_text[TURN_TEXT_MAX];   // domestic result / roster text
    int  dlg_officer = -1;                 // portrait to show in the dialogue
    int  roster_ids[MAX_OFFICERS];
    int  roster_count = 0;
    int  roster_scroll = 0;
    bool roster_select_mode = false;              // roster is choosing an actor
    TurnCommand roster_cmd = TURN_CMD_NONE;       // command awaiting an officer

    // 子任务 6: 移動 destination list / 出陣 target list (modal castle picker).
    int  list_mode = 0;            // 0 none, 1 移動 own neighbours, 2 出陣 enemies
    int  list_items[MAX_CASTLE_CONNS];
    int  list_count = 0;
    int  list_actor = -1;

    // 子任务 6: --attack <from,to> and --battle-plan <cmds> headless battle.
    int  attack_from = -1;
    int  attack_to = -1;
    char attack_spec[64] = {0};
    int  battle_plan[MAX_BATTLE_PLAN];
    int  battle_plan_count = 0;
    int  shot_frame = 2;           // --shot-frame: which frame --screenshot grabs

    // 子任务 7: non-player AI + historical events + defensive battles.
    bool ai_step = false;          // --ai-step  : run one AI month and log it
    bool ai_original = false;      // --ai-original : use original V10/V13 decision tree
    int  trigger_event = -1;       // --trigger-event <0..12>
    int  defend_from = -1;         // --defend <from,to> (AI attacks player)
    int  defend_to = -1;
    char defend_spec[64] = {0};
    AiReport ai_report;
    memset(&ai_report, 0, sizeof(ai_report));
    int  pending_idx = 0;          // next queued AI attack on the player to play

    // 子任务 8: native save slots (F5 / F9, --save / --load).
    const char *save_path = NULL;              // --save <path> (written at exit)
    const char *load_path = NULL;              // --load <path> (read at startup)
    const char *save_slot = "Savedata.sav";    // F5/F9 slot path (--save-slot)
    bool        dump_state = false;            // --dump-state : print state hash

    // 子任务 9: 39-castle road graph + 家宝 viewer.
    bool show_roads = false;                   // --show-roads
    int  item_show = -1;                       // --show-item <0..18>
    int  grant_item = -1;                      // --grant-item <0..18>
    bool show_treasure = false;                // in-game 家宝 panel (B)
    int  treasure_sel = 0;
    char treasure_msg[128] = {0};

    // 子任务 10: original DOS Savedata.gp slots.
    int  dos_import_slot = -1;                 // --import-dos-save <0..9>
    int  dos_export_slot = -1;                 // --export-dos-save <0..9>
    const char *dos_save_path = NULL;          // --dos-save-path <file>
    DosSaveInfo dos_info;
    memset(&dos_info, 0, sizeof(dos_info));
    dos_info.scenario_idx = -1;
    bool dos_imported = false;

    // Headless mouse-click injection: --click x,y[@frame], repeatable / ';'-list.
    ClickEvent clicks[MAX_CLICKS];
    int click_count = 0;
    int next_click_frame = 1;

    // --preview-npk <file> <block> standalone viewer.
    const char *preview_npk_name = NULL;
    int  preview_npk_index = 0;
    const char *preview_raw_name = NULL;   // 子任务 10 part 2
    int  preview_raw_index = 0;
    int  raw_width = 0;                    // 子任务 13: --raw-width <px>
    int  raw_height = 0;                   // 子任务 13: --raw-height <px>
    bool preview_mode = false;
    NpkFile preview_pack = {0};
    ImageDecoded preview_img = {0};

    // 子任务 13: palette bank selection + remaining-asset dumps.
    const char *palette_name = "main";     // --palette <main|lose>
    int  palette_bank = 0;                 // --palette-bank <0..3>
    const char *dump_packs_file = NULL;    // --dump-packs <file|all>
    bool dump_disk_labels_flag = false;    // --dump-disk-labels
    bool dump_chikei_flag = false;         // --dump-chikei

    // In-game NPK gallery (L) / item viewer (I).
    bool gallery_mode = false;
    int  gallery_pack = 0;
    int  gallery_block = 0;
    int  gallery_loaded_pack = -1;
    int  gallery_loaded_block = -1;
    NpkFile gallery_npk = {0};
    ImageDecoded gallery_img = {0};

    // 子任务 8: opening flow (title -> scenario -> daimyo -> map).
    OpeningState g_opening;
    memset(&g_opening, 0, sizeof(g_opening));

    // 子任务 14/15: HUD, onboarding, testbench, council, animation.
    HudGuide     g_guide;
    HudTestbench g_testbench;
    HudCouncil   g_council;
    memset(&g_guide, 0, sizeof(g_guide));
    memset(&g_testbench, 0, sizeof(g_testbench));
    memset(&g_council, 0, sizeof(g_council));
    bool guide_flag = false;                 // --guide
    bool testbench_flag = false;             // --testbench
    const char *testbench_action = NULL;     // --testbench-action <name>
    const char *movie_arg = NULL;            // --movie <open|end>
    bool intro_pending = false;              // Opendat intro before title
    movie_init(&g_movie);

    // 子任务 12: encoding / localization CLI.
    bool        v9_selftest = false;           // --v9-selftest
    bool        v10_selftest = false;          // --v10-selftest
    bool        v17_selftest = false;          // --v17-selftest
    bool        v18_selftest = false;          // --v18-selftest
    bool        v19_selftest = false;          // --v19-selftest
    bool        v20_selftest = false;          // --v20-selftest
    bool        v21_selftest = false;          // --v21-selftest
    bool        v22_selftest = false;          // --v22-selftest
    bool        v23_selftest = false;          // --v23-selftest
    bool        v24_selftest = false;          // --v24-selftest
    bool        v25_selftest = false;          // --v25-selftest
    bool        v26_selftest = false;          // --v26-selftest
    bool        v27_selftest = false;          // --v27-selftest
    bool        v29_selftest = false;          // --v29-selftest
    bool        v30_selftest = false;          // --v30-selftest
    bool        v31_selftest = false;          // --v31-selftest
    bool        v33_selftest = false;          // --v33-selftest
    bool        v35_selftest = false;          // --v35-selftest
    bool        v36_selftest = false;          // --v36-selftest
    bool        v37_selftest = false;          // --v37-selftest
    bool        v38_selftest = false;          // --v38-selftest
    bool        v39_selftest = false;          // --v39-selftest
    bool        v40_selftest = false;          // --v40-selftest
    bool        vm38cd_selftest = false;       // --vm38cd-selftest
    bool        vm38cd_hal_selftest = false;   // --vm38cd-hal-selftest
    bool        do_run_vm38cd_turn = false;    // --run-vm38cd-turn
    bool        do_run_vm38cd_battle = false;  // --run-vm38cd-battle
    bool        do_vm38cd_sdl = false;         // --vm38cd-sdl
    bool        do_vm38cd_sdl_selftest = false;// --vm38cd-sdl-selftest
    bool        do_vm38cd_verify       = false;// --vm38cd-verify (standalone interpreter verification mode)
    bool        do_vm38cd_native_smoke = false;// --vm38cd-native-smoke (pure native C smoke check)
    int         vm38cd_campaign_months = 0;    // --run-vm38cd-campaign [N]
    bool        dump_kisetsu = false;          // --dump-kisetsu
    bool        dump_music = false;            // --dump-music
    int         play_music_track = -1;       // --play-music <0..25>
    int         render_wav_track = -1;       // --render-wav <0..25> <path>
    const char *render_wav_path = NULL;
    bool        dump_officers = false;         // --dump-officers
    bool        dump_messages = false;         // --dump-messages
    const char *dump_table = NULL;             // --dump-code-table <koei|gbk|big5|all>
    const char *plugin_dir = NULL;             // --plugin-dir <dir>

    const char *env_dir = getenv("YPHZ_DATA_DIR");
    if (env_dir) {
        snprintf(s_asset_dir, sizeof(s_asset_dir), "%s", env_dir);
    }

    int cur_officer = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--screenshot") == 0 && i + 1 < argc) {
            screenshot_path = argv[++i];
            max_frames = 10;
        } else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) {
            max_frames = atoi(argv[++i]);
        } else if ((strcmp(argv[i], "--data") == 0 || strcmp(argv[i], "-d") == 0) && i + 1 < argc) {
            snprintf(s_asset_dir, sizeof(s_asset_dir), "%s", argv[++i]);
        } else if ((strcmp(argv[i], "--officer") == 0 || strcmp(argv[i], "-o") == 0) && i + 1 < argc) {
            cur_officer = atoi(argv[++i]);
            officer_given = true;
            if (cur_officer < 0) cur_officer = 0;
            if (cur_officer >= MAX_OFFICERS) cur_officer = MAX_OFFICERS - 1;
        } else if (strcmp(argv[i], "--map") == 0 || strcmp(argv[i], "-m") == 0) {
            start_map_mode = true;
        } else if ((strcmp(argv[i], "--scenario") == 0 || strcmp(argv[i], "-s") == 0) && i + 1 < argc) {
            cur_scenario = atoi(argv[++i]);
            scenario_given = true;
            if (cur_scenario >= 1 && cur_scenario <= 4) cur_scenario--;
            if (cur_scenario < 0) cur_scenario = 0;
            if (cur_scenario > 3) cur_scenario = 3;
        } else if ((strcmp(argv[i], "--castle") == 0 || strcmp(argv[i], "-c") == 0) && i + 1 < argc) {
            cur_castle = atoi(argv[++i]);
            castle_given = true;
            if (cur_castle < 0) cur_castle = 0;
            if (cur_castle >= MAX_CASTLES) cur_castle = MAX_CASTLES - 1;
        } else if (strcmp(argv[i], "--select-castle") == 0 && i + 1 < argc) {
            cur_castle = atoi(argv[++i]);
            if (cur_castle < 0) cur_castle = 0;
            if (cur_castle >= MAX_CASTLES) cur_castle = MAX_CASTLES - 1;
            select_castle_mode = true;
        } else if (strcmp(argv[i], "--test-msg") == 0 && i + 1 < argc) {
            test_msg = atoi(argv[++i]);
            if (test_msg < 0) test_msg = 0;
        } else if (strcmp(argv[i], "--msg-entry") == 0 && i + 1 < argc) {
            msg_entry = atoi(argv[++i]);
            if (msg_entry < 0) msg_entry = 0;
        } else if (strcmp(argv[i], "--faction") == 0 && i + 1 < argc) {
            faction_override = atoi(argv[++i]);
            if (faction_override < 0) faction_override = 0;
            if (faction_override > 14) faction_override = 14;
        } else if (strcmp(argv[i], "--unified") == 0) {
            unified_debug = true;
        } else if (strcmp(argv[i], "--testbench") == 0) {
            testbench_flag = true;
            if (max_frames == 0) max_frames = 2;
        } else if (strcmp(argv[i], "--testbench-action") == 0 && i + 1 < argc) {
            testbench_action = argv[++i];
            testbench_flag = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--guide") == 0) {
            guide_flag = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--movie") == 0 && i + 1 < argc) {
            movie_arg = argv[++i];
            if (max_frames == 0) max_frames = 24;
        } else if (strcmp(argv[i], "--do-cmd") == 0 && i + 1 < argc) {
            const char *c = argv[++i];
            if (strcmp(c, "develop") == 0)      do_cmd = TURN_CMD_DEVELOP;
            else if (strcmp(c, "recruit") == 0) do_cmd = TURN_CMD_RECRUIT;
            else if (strcmp(c, "tax") == 0)     do_cmd = TURN_CMD_TAX;
            else if (strcmp(c, "move") == 0)    do_cmd = TURN_CMD_MOVE;
            else if (strcmp(c, "officers") == 0) do_cmd = TURN_CMD_OFFICERS;
            else if (strcmp(c, "end") == 0)     do_cmd = TURN_CMD_END;
            else if (strcmp(c, "charity") == 0) do_cmd = TURN_CMD_CHARITY;
            else if (strcmp(c, "appoint") == 0 ||
                     strcmp(c, "recruit-officer") == 0)
                                                do_cmd = TURN_CMD_RECRUIT_OFFICER;
            else if (strcmp(c, "reward") == 0)  do_cmd = TURN_CMD_REWARD;
            else if (strcmp(c, "diplomacy") == 0) do_cmd = TURN_CMD_DIPLOMACY;
            else if (strcmp(c, "court") == 0)   do_cmd = TURN_CMD_COURT;
            else if (strcmp(c, "entice") == 0)  do_cmd = TURN_CMD_ENTICE;
            else if (strcmp(c, "rumor") == 0)   do_cmd = TURN_CMD_RUMOR;
            else fprintf(stderr, "[WARN] unknown --do-cmd '%s' "
                         "(develop|recruit|tax|move|officers|end|charity|"
                         "appoint|reward|diplomacy|court|entice|rumor)\n", c);
        } else if (strcmp(argv[i], "--move-to") == 0 && i + 1 < argc) {
            move_to_castle = atoi(argv[++i]);
            if (move_to_castle < 0) move_to_castle = 0;
            if (move_to_castle >= MAX_CASTLES) move_to_castle = MAX_CASTLES - 1;
        } else if (strcmp(argv[i], "--attack") == 0 && i + 1 < argc) {
            snprintf(attack_spec, sizeof(attack_spec), "%s", argv[++i]);
            int a = -1, b = -1;
            if (sscanf(attack_spec, "%d,%d", &a, &b) == 2) {
                attack_from = a;
                attack_to = b;
            } else {
                fprintf(stderr, "[WARN] bad --attack '%s' (want from,to)\n", attack_spec);
            }
        } else if (strcmp(argv[i], "--battle-plan") == 0 && i + 1 < argc) {
            char *spec = argv[++i];
            char *p = spec;
            while (*p && battle_plan_count < MAX_BATTLE_PLAN) {
                char *tok = p;
                char *comma = strchr(p, ',');
                if (comma) { *comma = '\0'; p = comma + 1; }
                else { p += strlen(p); }

                KassenCommand cmd = KASSEN_CMD_NONE;
                if (strcmp(tok, "charge") == 0)       cmd = KASSEN_CMD_CHARGE;
                else if (strcmp(tok, "volley") == 0)  cmd = KASSEN_CMD_VOLLEY;
                else if (strcmp(tok, "duel") == 0)    cmd = KASSEN_CMD_DUEL;
                else if (strcmp(tok, "retreat") == 0) cmd = KASSEN_CMD_RETREAT;
                else if (strcmp(tok, "hold") == 0)    cmd = KASSEN_CMD_HOLD;
                else if (*tok) {
                    fprintf(stderr, "[WARN] bad --battle-plan token '%s'\n", tok);
                }
                if (cmd != KASSEN_CMD_NONE) {
                    battle_plan[battle_plan_count++] = (int)cmd;
                }
            }
        } else if (strcmp(argv[i], "--ai-step") == 0) {
            ai_step = true;
        } else if (strcmp(argv[i], "--ai-original") == 0) {
            ai_step = true;
            ai_original = true;
        } else if (strcmp(argv[i], "--trigger-event") == 0 && i + 1 < argc) {
            trigger_event = atoi(argv[++i]);
            if (trigger_event < 0) trigger_event = 0;
            if (trigger_event >= event_count()) trigger_event = event_count() - 1;
        } else if (strcmp(argv[i], "--defend") == 0 && i + 1 < argc) {
            snprintf(defend_spec, sizeof(defend_spec), "%s", argv[++i]);
            int a = -1, b = -1;
            if (sscanf(defend_spec, "%d,%d", &a, &b) == 2) {
                defend_from = a;
                defend_to = b;
            } else {
                fprintf(stderr, "[WARN] bad --defend '%s' (want from,to)\n", defend_spec);
            }
        } else if (strcmp(argv[i], "--save") == 0 && i + 1 < argc) {
            save_path = argv[++i];
        } else if (strcmp(argv[i], "--load") == 0 && i + 1 < argc) {
            load_path = argv[++i];
        } else if (strcmp(argv[i], "--save-slot") == 0 && i + 1 < argc) {
            save_slot = argv[++i];
        } else if (strcmp(argv[i], "--dump-state") == 0) {
            dump_state = true;
        } else if (strcmp(argv[i], "--shot-frame") == 0 && i + 1 < argc) {
            shot_frame = atoi(argv[++i]);
            if (shot_frame < 0) shot_frame = 0;
        } else if (strcmp(argv[i], "--end-turn") == 0 && i + 1 < argc) {
            end_turns = atoi(argv[++i]);
            if (end_turns < 0) end_turns = 0;
        } else if (strcmp(argv[i], "--click") == 0 && i + 1 < argc) {
            char *spec = argv[++i];
            char *p = spec;
            while (*p && click_count < MAX_CLICKS) {
                char *tok = p;
                char *semi = strchr(p, ';');
                if (semi) {
                    *semi = '\0';
                    p = semi + 1;
                } else {
                    p += strlen(p);
                }

                int x = 0, y = 0, fr = -1;
                bool right = false;
                if (*tok == 'r' || *tok == 'R') {
                    right = true;
                    tok++;
                }
                if (sscanf(tok, "%d,%d@%d", &x, &y, &fr) < 2) {
                    fprintf(stderr, "[WARN] bad --click token '%s' (want [r]x,y[@frame])\n", tok);
                    continue;
                }
                if (x < 0) x = 0;
                if (x >= PC98_WIDTH) x = PC98_WIDTH - 1;
                if (y < 0) y = 0;
                if (y >= PC98_HEIGHT) y = PC98_HEIGHT - 1;
                if (fr < 0) {
                    fr = next_click_frame++;
                } else if (fr >= next_click_frame) {
                    next_click_frame = fr + 1;
                }
                clicks[click_count].x = x;
                clicks[click_count].y = y;
                clicks[click_count].frame = fr;
                clicks[click_count].right = right;
                click_count++;
            }
        } else if (strcmp(argv[i], "--show-roads") == 0) {
            show_roads = true;
        } else if (strcmp(argv[i], "--show-item") == 0 && i + 1 < argc) {
            item_show = atoi(argv[++i]);
            if (item_show < 0) item_show = 0;
            if (item_show >= TREASURE_COUNT) item_show = TREASURE_COUNT - 1;
        } else if (strcmp(argv[i], "--grant-item") == 0 && i + 1 < argc) {
            grant_item = atoi(argv[++i]);
            if (grant_item < 0) grant_item = 0;
            if (grant_item >= TREASURE_COUNT) grant_item = TREASURE_COUNT - 1;
        } else if (strcmp(argv[i], "--import-dos-save") == 0 && i + 1 < argc) {
            dos_import_slot = atoi(argv[++i]);
            if (dos_import_slot < 0) dos_import_slot = 0;
            if (dos_import_slot >= DOS_SLOT_COUNT) dos_import_slot = DOS_SLOT_COUNT - 1;
        } else if (strcmp(argv[i], "--export-dos-save") == 0 && i + 1 < argc) {
            dos_export_slot = atoi(argv[++i]);
            if (dos_export_slot < 0) dos_export_slot = 0;
            if (dos_export_slot >= DOS_SLOT_COUNT) dos_export_slot = DOS_SLOT_COUNT - 1;
        } else if (strcmp(argv[i], "--dos-save-path") == 0 && i + 1 < argc) {
            dos_save_path = argv[++i];
        } else if (strcmp(argv[i], "--preview-npk") == 0 && i + 2 < argc) {
            preview_npk_name = argv[++i];
            preview_npk_index = atoi(argv[++i]);
            if (preview_npk_index < 0) preview_npk_index = 0;
        } else if (strcmp(argv[i], "--preview-raw") == 0 && i + 1 < argc) {
            preview_raw_name = argv[++i];
            preview_raw_index = 0;
            if (i + 1 < argc && argv[i + 1][0] >= '0' && argv[i + 1][0] <= '9') {
                preview_raw_index = atoi(argv[++i]);
                if (preview_raw_index < 0) preview_raw_index = 0;
            }
        } else if (strcmp(argv[i], "--raw-width") == 0 && i + 1 < argc) {
            raw_width = atoi(argv[++i]);
            if (raw_width < 8) raw_width = 8;
            if (raw_width > 4096) raw_width = 4096;
        } else if (strcmp(argv[i], "--raw-height") == 0 && i + 1 < argc) {
            raw_height = atoi(argv[++i]);
            if (raw_height < 1) raw_height = 1;
            if (raw_height > 65535) raw_height = 65535;
        } else if (strcmp(argv[i], "--palette") == 0 && i + 1 < argc) {
            const char *name = argv[++i];
            if (strcmp(name, "main") == 0 || strcmp(name, "lose") == 0) {
                palette_name = name;
            } else {
                fprintf(stderr, "[WARN] unknown --palette '%s' (main|lose)\n", name);
            }
        } else if (strcmp(argv[i], "--palette-bank") == 0 && i + 1 < argc) {
            palette_bank = atoi(argv[++i]);
            if (palette_bank < 0) palette_bank = 0;
            if (palette_bank > 3) palette_bank = 3;
        } else if (strcmp(argv[i], "--dump-packs") == 0 && i + 1 < argc) {
            dump_packs_file = argv[++i];
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--dump-disk-labels") == 0) {
            dump_disk_labels_flag = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--dump-chikei") == 0) {
            dump_chikei_flag = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--gallery") == 0 && i + 1 < argc) {
            gallery_pack = atoi(argv[++i]);
            if (gallery_pack < 0) gallery_pack = 0;
            if (gallery_pack >= GALLERY_PACK_COUNT) gallery_pack = GALLERY_PACK_COUNT - 1;
            gallery_mode = true;
            gallery_loaded_pack = -1;
        } else if (strcmp(argv[i], "--lang") == 0 && i + 1 < argc) {
            EncodingLang lang;
            if (encoding_parse_lang(argv[++i], &lang)) {
                encoding_set_lang(lang);
            } else {
                fprintf(stderr, "[WARN] unknown --lang '%s' (ja|zh)\n", argv[i]);
            }
        } else if (strcmp(argv[i], "--v9-selftest") == 0) {
            v9_selftest = true;
        } else if (strcmp(argv[i], "--v10-selftest") == 0) {
            v10_selftest = true;
        } else if (strcmp(argv[i], "--v17-selftest") == 0) {
            v17_selftest = true;
        } else if (strcmp(argv[i], "--v18-selftest") == 0) {
            v18_selftest = true;
        } else if (strcmp(argv[i], "--v19-selftest") == 0) {
            v19_selftest = true;
        } else if (strcmp(argv[i], "--v20-selftest") == 0) {
            v20_selftest = true;
        } else if (strcmp(argv[i], "--v21-selftest") == 0) {
            v21_selftest = true;
        } else if (strcmp(argv[i], "--v22-selftest") == 0) {
            v22_selftest = true;
        } else if (strcmp(argv[i], "--v23-selftest") == 0) {
            v23_selftest = true;
        } else if (strcmp(argv[i], "--v24-selftest") == 0) {
            v24_selftest = true;
        } else if (strcmp(argv[i], "--v25-selftest") == 0) {
            v25_selftest = true;
        } else if (strcmp(argv[i], "--v26-selftest") == 0) {
            v26_selftest = true;
        } else if (strcmp(argv[i], "--v27-selftest") == 0) {
            v27_selftest = true;
        } else if (strcmp(argv[i], "--v29-selftest") == 0) {
            v29_selftest = true;
        } else if (strcmp(argv[i], "--v30-selftest") == 0) {
            v30_selftest = true;
        } else if (strcmp(argv[i], "--v31-selftest") == 0) {
            v31_selftest = true;
        } else if (strcmp(argv[i], "--v33-selftest") == 0) {
            v33_selftest = true;
        } else if (strcmp(argv[i], "--v35-selftest") == 0) {
            v35_selftest = true;
        } else if (strcmp(argv[i], "--v36-selftest") == 0) {
            v36_selftest = true;
        } else if (strcmp(argv[i], "--v37-selftest") == 0) {
            v37_selftest = true;
        } else if (strcmp(argv[i], "--v38-selftest") == 0) {
            v38_selftest = true;
        } else if (strcmp(argv[i], "--v39-selftest") == 0) {
            v39_selftest = true;
        } else if (strcmp(argv[i], "--v40-selftest") == 0) {
            v40_selftest = true;
        } else if (strcmp(argv[i], "--vm38cd-selftest") == 0) {
            vm38cd_selftest = true;
        } else if (strcmp(argv[i], "--vm38cd-hal-selftest") == 0) {
            vm38cd_hal_selftest = true;
        } else if (strcmp(argv[i], "--run-vm38cd-turn") == 0) {
            do_run_vm38cd_turn = true;
        } else if (strcmp(argv[i], "--run-vm38cd-battle") == 0) {
            do_run_vm38cd_battle = true;
        } else if (strcmp(argv[i], "--vm38cd-sdl") == 0) {
            do_vm38cd_sdl = true;
        } else if (strcmp(argv[i], "--vm38cd-sdl-selftest") == 0) {
            do_vm38cd_sdl_selftest = true;
        } else if (strcmp(argv[i], "--vm38cd-verify") == 0) {
            do_vm38cd_verify = true;
        } else if (strcmp(argv[i], "--vm38cd-native-smoke") == 0) {
            do_vm38cd_native_smoke = true;
        } else if (strcmp(argv[i], "--run-vm38cd-campaign") == 0) {
            vm38cd_campaign_months = 6;
            if (i + 1 < argc && argv[i + 1][0] >= '1' && argv[i + 1][0] <= '9') {
                vm38cd_campaign_months = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "--dump-kisetsu") == 0) {
            dump_kisetsu = true;
        } else if (strcmp(argv[i], "--dump-music") == 0) {
            dump_music = true;
        } else if (strcmp(argv[i], "--play-music") == 0 && i + 1 < argc) {
            play_music_track = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--render-wav") == 0 && i + 2 < argc) {
            render_wav_track = atoi(argv[++i]);
            render_wav_path = argv[++i];
        } else if (strcmp(argv[i], "--dump-officers") == 0) {
            dump_officers = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--dump-messages") == 0) {
            dump_messages = true;
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--dump-code-table") == 0 && i + 1 < argc) {
            dump_table = argv[++i];
            if (max_frames == 0) max_frames = 1;
        } else if (strcmp(argv[i], "--plugin-dir") == 0 && i + 1 < argc) {
            plugin_dir = argv[++i];
        }
    }

    if (v9_selftest) {
        v9_selftest_run();
        return 0;
    }
    if (v10_selftest) {
        v10_selftest_run();
        return 0;
    }
    if (v17_selftest) {
        v17_selftest_run();
        return 0;
    }
    if (v18_selftest) {
        v18_selftest_run();
        return 0;
    }
    if (v19_selftest) {
        v19_selftest_run();
        return 0;
    }
    if (v20_selftest) {
        v20_selftest_run();
        return 0;
    }
    if (v21_selftest) {
        v21_selftest_run();
        return 0;
    }
    if (v22_selftest) {
        v22_selftest_run();
        return 0;
    }
    if (v23_selftest) {
        v23_selftest_run();
        return 0;
    }
    if (v24_selftest) {
        v24_selftest_run();
        return 0;
    }
    if (v25_selftest) {
        v25_selftest_run();
        return 0;
    }
    if (v26_selftest) {
        v26_selftest_run();
        return 0;
    }
    if (v27_selftest) {
        v27_selftest_run();
        return 0;
    }
    if (v29_selftest) {
        v29_selftest_run();
        return 0;
    }
    if (v30_selftest) {
        v30_selftest_run();
        return 0;
    }
    if (v31_selftest) {
        v31_selftest_run();
        return 0;
    }
    if (v33_selftest) {
        v33_selftest_run();
        return 0;
    }
    if (v35_selftest) {
        v35_selftest_run();
        return 0;
    }
    if (v36_selftest) {
        v36_selftest_run();
        return 0;
    }
    if (v37_selftest) {
        v37_selftest_run();
        return 0;
    }
    if (v38_selftest) {
        v38_selftest_run();
        return 0;
    }
    if (v39_selftest) {
        v39_selftest_run();
        return 0;
    }
    if (v40_selftest) {
        v40_selftest_run();
        return 0;
    }
    if (vm38cd_selftest) {
        vm38cd_selftest_run();
        return 0;
    }
    if (vm38cd_hal_selftest) {
        vm38cd_hal_selftest_run();
        return 0;
    }
    if (do_vm38cd_native_smoke) {
        run_vm38cd_native_smoke();
        return 0;
    }
    if (do_run_vm38cd_turn) {
        run_vm38cd_turn(do_vm38cd_verify);
        return 0;
    }
    if (do_run_vm38cd_battle) {
        run_vm38cd_battle(do_vm38cd_verify);
        return 0;
    }
    if (do_vm38cd_sdl_selftest) {
        run_vm38cd_sdl(true);
        return 0;
    }
    if (do_vm38cd_sdl) {
        run_vm38cd_sdl(false);
        return 0;
    }
    if (vm38cd_campaign_months > 0) {
        run_vm38cd_campaign(vm38cd_campaign_months, do_vm38cd_verify);
        return 0;
    }
    if (dump_kisetsu) {
        dump_kisetsu_run();
        return 0;
    }
    if (dump_music) {
        dump_music_run();
        return 0;
    }
    if (render_wav_track >= 0 && render_wav_path) {
        FmdrvBank bank;
        if (!fmdrv_bank_load(&bank, s_asset_dir)) {
            fprintf(stderr, "[FMDRV] failed to load music bank\n");
            return 1;
        }
        int peak = 0;
        double rms = 0.0;
        bool ok = fmdrv_render_wav(&bank, render_wav_track, render_wav_path, 5, &peak, &rms);
        printf("[FMDRV] render_wav track=%d path=%s ok=%d peak=%d rms=%.1f\n",
               render_wav_track, render_wav_path, ok ? 1 : 0, peak, rms);
        fmdrv_bank_free(&bank);
        return ok ? 0 : 1;
    }

    // 子任务 12: parse Plugins code tables and announce the text
    // backend. --lang has already been applied by the argument loop.
    {
        char pdir[512];
        if (plugin_dir) {
            snprintf(pdir, sizeof(pdir), "%s", plugin_dir);
        } else if (file_exists("Plugins/koei.txt") || file_exists("Plugins/GBK.txt")) {
            snprintf(pdir, sizeof(pdir), "Plugins");
        } else {
            snprintf(pdir, sizeof(pdir), "%s/../../Plugins", s_asset_dir);
        }
        encoding_init(pdir);
        char summary[160];
        encoding_table_summary(summary, sizeof(summary));
        printf("[+] Encoding: %s lang=%s tables: %s zh-hans=%d\n",
               encoding_backend(), encoding_lang_code(), summary,
               encoding_zh_hans_count());
        if (dump_table) dump_code_table(dump_table);
    }

    // 子任务 13: multi-pack containers, disk labels and the Hchikei terrain grid.
    if (dump_packs_file) dump_packs(dump_packs_file);
    if (dump_disk_labels_flag) dump_disk_labels();
    if (dump_chikei_flag) dump_chikei();

    // 子任务 10: resolve the DOS Savedata.gp path (defaults to the asset dir).
    char dos_path[512];
    if (dos_save_path) {
        snprintf(dos_path, sizeof(dos_path), "%s", dos_save_path);
    } else {
        snprintf(dos_path, sizeof(dos_path), "%s/Savedata.gp", s_asset_dir);
    }

    // --select-castle renders the strategic map with the chosen castle selected
    // and its info card open, so a headless --frames/--screenshot run captures
    // exactly that state.
    if (select_castle_mode) {
        start_map_mode = true;
        show_castle_card = true;
    }

    // --test-msg renders the dialogue box over the strategic map with the
    // requested Message.gp string, for headless screenshot verification.
    if (test_msg >= 0) {
        cur_msg = test_msg;
        start_map_mode = true;
        show_castle_card = false;
        show_dialog = true;
    }

    // --do-cmd / --end-turn: run domestic commands headlessly and show the
    // resulting report over the strategic map.
    if (do_cmd != TURN_CMD_NONE || end_turns > 0) {
        start_map_mode = true;
        show_castle_card = true;
        show_cmd_menu = (do_cmd == TURN_CMD_NONE || do_cmd == TURN_CMD_OFFICERS);
    }

    // 子任务 7: --ai-step / --trigger-event / --defend all run over the map.
    if (ai_step || trigger_event >= 0 || defend_from >= 0) {
        start_map_mode = true;
        show_castle_card = true;
        show_cmd_menu = false;
    }

    // 子任务 9: road network overlay / heirloom viewer.
    if (show_roads || item_show >= 0) {
        start_map_mode = true;
        show_castle_card = false;
        show_cmd_menu = false;
    }
    if (grant_item >= 0) {
        start_map_mode = true;
        show_castle_card = false;
        show_cmd_menu = false;
    }
    if (dos_import_slot >= 0) {
        start_map_mode = true;
        show_castle_card = true;
        show_cmd_menu = false;
    }
    if (dos_export_slot >= 0 && dos_import_slot < 0) {
        start_map_mode = true;
        show_castle_card = false;
        show_cmd_menu = false;
    }
    if (testbench_flag || guide_flag) {
        start_map_mode = true;
        show_castle_card = true;
    }

    // 子任务 8: the opening flow (Logo.gp title -> scenario -> daimyo -> map)
    // only runs for a plain launch. Every "jump" argument keeps the original
    // direct-to-map behaviour so all existing CLI regression paths are intact.
    bool cli_jump = start_map_mode || select_castle_mode || test_msg >= 0 ||
                    do_cmd != TURN_CMD_NONE || end_turns > 0 || ai_step ||
                    trigger_event >= 0 || attack_from >= 0 || defend_from >= 0 ||
                    preview_npk_name != NULL || preview_raw_name != NULL ||
                    gallery_mode || unified_debug ||
                    load_path != NULL || save_path != NULL || dump_state ||
                    show_roads || item_show >= 0 || grant_item >= 0 ||
                    dump_officers || dump_messages || dump_table != NULL ||
                    dump_packs_file != NULL || dump_disk_labels_flag ||
                    dump_chikei_flag ||
                    dos_import_slot >= 0 || dos_export_slot >= 0 ||
                    scenario_given || castle_given || officer_given ||
                    faction_override >= 0 ||
                    testbench_flag || guide_flag || movie_arg != NULL;
    bool opening_mode = !cli_jump;

    if (!hal_video_init("《源平合戦》 - Linux Native Video Engine (SDL2/PC-98)", 2)) {
        return 1;
    }

    // 1. Load the selected palette bank (子任务 13: Mainpal/Losepal x 0..3).
    const bool palette_lose = (strcmp(palette_name, "lose") == 0);
    const char *pld_file = palette_lose ? "Losepal.pld" : "Mainpal.pld";
    size_t pld_size = 0;
    uint8_t *pld_data = load_file(pld_file, &pld_size);
    if (pld_data) {
        hal_video_load_pld_bank(pld_data, palette_bank);
        printf("[+] Loaded %s Bank %d (16-color PC-98 GBR palette)\n",
               pld_file, palette_bank);
        printf("[+] Palette: source=%s bank=%d\n",
               palette_lose ? "lose" : "main", palette_bank);
    } else {
        fprintf(stderr, "[WARN] cannot load %s\n", pld_file);
    }
    FmdrvBank g_music_bank;
    FmdrvPlayer g_fmdrv;
    bool g_music_loaded = false;
    memset(&g_music_bank, 0, sizeof(g_music_bank));
    memset(&g_fmdrv, 0, sizeof(g_fmdrv));
    if (play_music_track >= 0 || max_frames == 0) {
        g_music_loaded = fmdrv_bank_load(&g_music_bank, s_asset_dir);
        fmdrv_player_init(&g_fmdrv, FMDRV_SAMPLE_RATE, true);
        if (g_music_loaded) {
            int start_t = (play_music_track >= 0) ? play_music_track : 0;
            if (fmdrv_play_track(&g_fmdrv, &g_music_bank, start_t, true)) {
                printf("[FMDRV] playing track=%02d (%s[%d]) audio_open=%d\n",
                       start_t,
                       g_music_bank.tracks[start_t].source_name,
                       g_music_bank.tracks[start_t].sub_index,
                       g_fmdrv.audio_open ? 1 : 0);
            }
        }
    }
    // 子任务 15: Enddat.gp plays against the defeat/loss palette.
    size_t lose_pld_size = 0;
    uint8_t *lose_pld_data = load_file("Losepal.pld", &lose_pld_size);
    (void)lose_pld_size;

    // 2. Load JIS.FNT & FONT.CHR
    size_t jis_size = 0, chr_size = 0;
    uint8_t *jis_data = load_file("JIS.FNT", &jis_size);
    uint8_t *chr_data = load_file("FONT.CHR", &chr_size);
    if (jis_data && chr_data) {
        hal_video_load_fonts(jis_data, jis_size, chr_data, chr_size);
        printf("[+] Loaded JIS.FNT (%zu bytes) & FONT.CHR (%zu bytes)\n", jis_size, chr_size);
    }

    // 3. Load Main.exe officer table (90 portraits)
    size_t exe_size = 0;
    uint8_t *exe_data = load_file("Main.exe", &exe_size);
    uint32_t officer_offsets[90] = {0};
    if (exe_data && exe_size >= 0x4D3BB + 89 * 4) {
        for (int i = 1; i <= 89; i++) {
            uint32_t off = exe_data[0x4D3BB + (i - 1) * 4] |
                          (exe_data[0x4D3BB + (i - 1) * 4 + 1] << 8) |
                          (exe_data[0x4D3BB + (i - 1) * 4 + 2] << 16) |
                          (exe_data[0x4D3BB + (i - 1) * 4 + 3] << 24);
            officer_offsets[i] = off;
        }
        printf("[+] Parsed 90 officer offsets from Main.exe:0x4d3bb\n");
    }

    // 4. Load Kaodata.gp
    size_t kao_size = 0;
    uint8_t *kao_data = load_file("Kaodata.gp", &kao_size);
    if (!kao_data) {
        fprintf(stderr, "[ERROR] Failed to load Kaodata.gp\n");
        return 1;
    }
    printf("[+] Loaded Kaodata.gp (%zu bytes)\n", kao_size);

    // 5. Load Scenic backgrounds
    size_t bg_hik_sz = 0;
    uint8_t *bg_hik_data = load_file("Hikback.gp", &bg_hik_sz);
    ImageDecoded bg_hik = {0};
    if (bg_hik_data) {
        nup4_decompress_block(bg_hik_data, bg_hik_sz, 0, &bg_hik, NULL);
    }

    size_t bg_cmd_sz = 0;
    uint8_t *bg_cmd_data = load_file("Maincmd2.gp", &bg_cmd_sz);
    ImageDecoded bg_palace = {0};
    if (bg_cmd_data) {
        nup4_decompress_block(bg_cmd_data, bg_cmd_sz, 0, &bg_palace, NULL);
        printf("[+] Loaded Maincmd2.gp palace screen (640x400)\n");
    }

    // V20: Load Kisetsu.gp (11x 160x128), Maincmd.gp (96x1275), Montage.gp (51x 96x96)
    KisetsuBank g_kisetsu_bank = {0};
    RawSprite   g_maincmd_sheet = {0};
    RawSpriteBank g_montage_bank = {0};
    bool kisetsu_expanded = false;
    bool show_montage = false;
    int  montage_idx = 0;
    // V37: March Phase GUI, Faction Overview Map & Hidden Debug Menu state
    GameSettings      g_settings;
    turn_settings_default(&g_settings);
    MarchCorps        g_march_corps;
    memset(&g_march_corps, 0, sizeof(g_march_corps));
    CampaignChronicle g_chronicle;
    event_chronicle_init(&g_chronicle);
    bool show_march_panel = false;
    bool show_faction_map = false;
    bool show_debug_menu  = false;
    int  debug_sel        = 0;
    uint32_t v37_rng      = 0x11800901u;
    // V38: Settings & Chronicle modal state + INI auto-load
    turn_settings_load(&g_settings, "yphz_settings.ini");
    event_chronicle_add(&g_chronicle, 1180, 9, 0, "Campaign Begun");
    bool show_settings_panel = false;
    int  settings_sel        = 0;
    bool show_chronicle      = false;
    int  chronicle_scroll    = 0;
    s_live_fmdrv     = &g_fmdrv;
    s_live_settings  = &g_settings;
    s_live_chronicle = &g_chronicle;
    StoryPlayer g_story;
    memset(&g_story, 0, sizeof(g_story));
    {
        char k_path[512], m_path[512], mo_path[512];
        snprintf(k_path, sizeof(k_path), "%s/Kisetsu.gp", s_asset_dir);
        snprintf(m_path, sizeof(m_path), "%s/Maincmd.gp", s_asset_dir);
        snprintf(mo_path, sizeof(mo_path), "%s/Montage.gp", s_asset_dir);
        if (hud_kisetsu_load(&g_kisetsu_bank, k_path)) {
            printf("[+] Loaded Kisetsu.gp (%d seasonal 160x128 frames)\n", g_kisetsu_bank.count);
        }
        if (raw_sprite_load_sheet_width(m_path, 96, &g_maincmd_sheet)) {
            hud_toolbar_set_maincmd(&g_maincmd_sheet);
            printf("[+] Loaded Maincmd.gp (%dx%d command bitmap)\n",
                   g_maincmd_sheet.width, g_maincmd_sheet.height);
        }
        if (raw_sprite_load_tile_bank(mo_path, 96, 96, 64, &g_montage_bank)) {
            printf("[+] Loaded Montage.gp (%d tiles 96x96)\n", g_montage_bank.count);
        }
        char hg_path[512], hk_path[512], hkei_path[512], ma_path[512];
        snprintf(hg_path, sizeof(hg_path), "%s/Hground.gp", s_asset_dir);
        snprintf(hk_path, sizeof(hk_path), "%s/Hikuchi.gp", s_asset_dir);
        snprintf(hkei_path, sizeof(hkei_path), "%s/Hkei.gp", s_asset_dir);
        snprintf(ma_path, sizeof(ma_path), "%s/Mainanm.gp", s_asset_dir);
        if (raw_sprite_load_tile_bank(hg_path, 48, 48, 128, &s_hground_bank)) {
            printf("[+] Loaded Hground.gp (%d tiles 48x48)\n", s_hground_bank.count);
        }
        if (raw_sprite_load_tile_bank_3plane(hk_path, 80, 48, 64, &s_hikuchi_bank)) {
            printf("[+] Loaded Hikuchi.gp (%d frames 80x48)\n", s_hikuchi_bank.count);
        }
        if (raw_sprite_load_sheet_width_3plane(hkei_path, 192, &s_hkei_sheet)) {
            printf("[+] Loaded Hkei.gp (%dx%d 3-plane)\n", s_hkei_sheet.width, s_hkei_sheet.height);
        }
        if (raw_sprite_load_sheet_width_3plane(ma_path, 320, &s_mainanm_sheet)) {
            printf("[+] Loaded Mainanm.gp (%dx%d 3-plane anim)\n", s_mainanm_sheet.width, s_mainanm_sheet.height);
        }
        char haikei_path[512];
        snprintf(haikei_path, sizeof(haikei_path), "%s/Haikei.gp", s_asset_dir);
        if (raw_sprite_load_tile_bank_3plane(haikei_path, 128, 96, 16, &s_haikei_bank)) {
            printf("[+] Loaded Haikei.gp (%d scenes 128x96 3-plane)\n", s_haikei_bank.count);
        }
    }
    bool show_mainanm = false;
    bool show_haikei = false;
    int  haikei_idx = 0;

    // 6. Load & Seamlessly Stitch Strategic Japan Map (1696x360)
    size_t map_file_sz = 0;
    uint8_t *map_file_data = load_file("Mainmap.gp", &map_file_sz);
    uint8_t *japan_map_pixels = NULL;
    int map_w = 1696;
    int map_h = 360;
    if (map_file_data) {
        japan_map_pixels = (uint8_t*)calloc(1, map_w * map_h);
        if (japan_map_pixels) {
            size_t off = 0;
            int cur_x = 0;
            for (int b = 0; b < 20; b++) {
                while (off + 6 <= map_file_sz && memcmp(map_file_data + off, "NPK016", 6) != 0) {
                    off++;
                }
                if (off + 6 > map_file_sz) break;
                ImageDecoded blk = {0};
                size_t consumed = 0;
                if (nup4_decompress_block(map_file_data, map_file_sz, off, &blk, &consumed)) {
                    if (b == 4 || b == 8 || b == 12 || b == 16) {
                        cur_x -= 16; // Eliminate overlap seam
                    }
                    for (int y = 0; y < blk.height && y < map_h; y++) {
                        memcpy(japan_map_pixels + y * map_w + cur_x, blk.pixels + y * blk.width, blk.width);
                    }
                    cur_x += blk.width;
                    free_decoded_image(&blk);
                }
                off += consumed;
            }
            printf("[+] Seamlessly stitched Mainmap.gp into 1696x360 strategic Japan map\n");
        }
    }

    // 7. Load Scenario Subsystem (Sndata.gp)
    char snd_path[512];
    snprintf(snd_path, sizeof(snd_path), "%s/Sndata.gp", s_asset_dir);

    // 子任务 10: the DOS slot summary carries its own scenario id and date, so
    // it must be probed *before* Sndata is loaded with a scenario index.
    if (dos_import_slot >= 0) {
        if (dos_save_read_info(dos_path, dos_import_slot, snd_path, &dos_info)) {
            printf("[DOS] slot=%d used=%d date=%d/%d scenario=%d\n",
                   dos_import_slot, dos_info.used ? 1 : 0, dos_info.year,
                   dos_info.month, dos_info.scenario_idx);
            if (dos_info.used && dos_info.scenario_idx >= 0) {
                cur_scenario = dos_info.scenario_idx;
            } else if (!dos_info.used) {
                fprintf(stderr, "[WARN] DOS slot %d is an empty template\n",
                        dos_import_slot);
            }
        } else {
            fprintf(stderr, "[ERROR] --import-dos-save failed: %s slot %d\n",
                    dos_path, dos_import_slot);
        }
    }

    Scenario g_scenario = {0};
    if (!scenario_load(snd_path, cur_scenario, &g_scenario)) {
        scenario_load("Sndata.gp", cur_scenario, &g_scenario);
    }

    if (dos_import_slot >= 0 && dos_info.used && dos_info.scenario_idx >= 0) {
        if (dos_save_apply(dos_path, dos_import_slot, &g_scenario, &dos_info)) {
            dos_imported = true;
            cur_scenario = g_scenario.scenario_idx;
        }
    }

    // 子任务 12: --dump-officers writes every officer and castle as UTF-8
    // (and as Simplified Chinese under --lang zh).
    if (dump_officers) dump_officer_table(&g_scenario);

    // 8. Load Message.gp dialogue (LS11 text container)
    MessageFile g_messages = {0};
    {
        char msg_path[512];
        snprintf(msg_path, sizeof(msg_path), "%s/Message.gp", s_asset_dir);
        if (!message_load(msg_path, &g_messages)) {
            message_load("Message.gp", &g_messages);
        }
        if (g_messages.loaded) {
            printf("[+] Loaded Message.gp: %d LS11 entries (%d strings in entry %d)\n",
                   g_messages.num_entries, message_string_count(&g_messages, 0), 0);
        }
    }
    if (dump_messages) {
        if (g_messages.loaded) dump_message_table(&g_messages);
        else fprintf(stderr, "[WARN] --dump-messages: Message.gp not loaded\n");
    }

    // 9. Turn / domestic state (子任务 3)
    int player_faction;
    if (faction_override >= 0) {
        player_faction = faction_override;
    } else if (dos_imported && dos_info.player_faction >= 0) {
        // 子任务 10: the imported DOS slot's leader decides the player clan.
        player_faction = dos_info.player_faction;
    } else if (attack_from >= 0 && attack_from < g_scenario.num_castles) {
        // --attack launches from the given castle's clan.
        player_faction = g_scenario.castles[attack_from].faction_id;
    } else if (defend_to >= 0 && defend_to < g_scenario.num_castles) {
        // --defend: the human commands the garrison of defend_to.
        player_faction = g_scenario.castles[defend_to].faction_id;
    } else if ((do_cmd != TURN_CMD_NONE || end_turns > 0) &&
               cur_castle >= 0 && cur_castle < g_scenario.num_castles) {
        // Headless domestic tests operate on the selected castle's clan.
        player_faction = g_scenario.castles[cur_castle].faction_id;
    } else {
        player_faction = g_scenario.castles[30].faction_id;  // 鎌倉 (源氏)
    }
    if (player_faction < 0) player_faction = 0;
    turn_init(&g_turn, &g_scenario, player_faction);

    if (dos_imported) {
        // Follow the imported leader, so the map opens on the saved daimyo.
        if (dos_info.leader_officer >= 0 &&
            dos_info.leader_officer < g_scenario.num_officers) {
            cur_officer = dos_info.leader_officer;
        }
        if (dos_info.leader_castle >= 0 &&
            dos_info.leader_castle < g_scenario.num_castles) {
            cur_castle = dos_info.leader_castle;
        }
    }

    // 子任务 8: --load restores a snapshot before any headless commands run.
    if (load_path) {
        if (load_game(load_path, &g_scenario, &g_turn)) {
            printf("[LOAD] read %s (%zu bytes) hash=0x%08x\n",
                   load_path, save_snapshot_size(),
                   save_state_hash(&g_scenario, &g_turn));
            player_faction = g_turn.player_faction;
        } else {
            fprintf(stderr, "[ERROR] --load failed: %s\n", load_path);
        }
    }

    show_cmd_menu = false;
    if (show_castle_card && cur_castle >= 0 && cur_castle < g_scenario.num_castles) {
        show_cmd_menu = (g_scenario.castles[cur_castle].faction_id == player_faction);
    }
    printf("[+] Turn state: faction %d, %d/%d\n",
           g_turn.player_faction, g_turn.year, g_turn.month);

    // 子任务 9: heirloom icons + strategic road diagnostics.
    ensure_items_loaded();
    if (show_roads) {
        printf("[ROADS] castles=%d edges=%d\n", g_scenario.num_castles,
               scenario_road_edge_count(&g_scenario));
        for (int i = 0; i < g_scenario.num_castles; i++) {
            const ScenarioCastle *c = &g_scenario.castles[i];
            printf("[ROADS] %02d", i);
            for (int k = 0; k < c->num_conns; k++) {
                printf(" %02d", c->conns[k]);
            }
            printf("\n");
        }
    }
    if (item_show >= 0) {
        TreasureBonus b = treasure_bonus(item_show);
        int owner = g_turn.treasures.owner_faction[item_show];
        printf("[ITEM] id=%d owner=%d lead+%d war+%d intel+%d pol+%d\n",
               item_show, owner, b.lead, b.war, b.intel, b.politics);
        show_treasure = true;
        treasure_sel = item_show;
    }
    if (grant_item >= 0) {
        int target = scenario_faction_leader(&g_scenario, g_turn.player_faction);
        if (target < 0 && cur_castle >= 0 && cur_castle < g_scenario.num_castles) {
            target = g_scenario.castles[cur_castle].lord_officer_id;
        }
        bool ok = false;
        if (target >= 0) {
            ok = treasure_grant(&g_turn.treasures, &g_scenario, grant_item, target);
        }
        show_treasure = true;
        treasure_sel = grant_item;
        if (ok) {
            TreasureBonus b = treasure_officer_bonus(&g_turn.treasures, target);
            printf("[ITEM] grant item=%d officer=%d lead+%d war+%d intel+%d pol+%d\n",
                   grant_item, target, b.lead, b.war, b.intel, b.politics);
            snprintf(treasure_msg, sizeof(treasure_msg), "\x8e\xf6\x97\x5e\x81\x46%s",
                     g_scenario.officers[target].full_name_sjis);
        } else {
            printf("[ITEM] grant failed item=%d target=%d owner=%d\n",
                   grant_item, target, g_turn.treasures.owner_faction[grant_item]);
            snprintf(treasure_msg, sizeof(treasure_msg), "\x8e\xb8\x94\x73");
        }
    }

    // --unified: force every castle into the player's faction and show the
    // 天下統一 ending CG (headless verification of the final condition).
    if (unified_debug) {
        for (int i = 0; i < g_scenario.num_castles; i++) {
            g_scenario.castles[i].faction_id = player_faction;
        }
        printf("[ENDING] forced unification: all %d castles -> faction %d\n",
               g_scenario.num_castles, player_faction);
        ending_enter();
    }

    // Initial officer decode
    ImageDecoded cur_kao = {0};
    refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);

    // Portrait embedded in domestic-affairs report dialogues.
    ImageDecoded dlg_kao = {0};

    // 子任务 14: overlays requested on the command line.
    if (testbench_flag) {
        hud_testbench_open(&g_testbench);
        printf("[TESTBENCH] open tab=0\n");
    }
    if (guide_flag) {
        hud_guide_open(&g_guide);
        printf("[GUIDE] open step=0\n");
    }

    // 子任务 8: start the opening flow for a plain launch (no jump CLI args).
    // 子任务 15: an interactive launch first plays the Opendat.gp intro; any
    // input skips it and opens the title. Headless runs skip it so the
    // existing opening regression clicks stay aligned.
    if (opening_mode) {
        const bool interactive_intro = (max_frames == 0 && !screenshot_path);
        if (interactive_intro &&
            movie_start(&g_movie, MOVIE_KIND_OPEN, false, s_asset_dir)) {
            intro_pending = true;
            g_last_movie_bank = -1;
        } else {
            opening_begin(&g_opening, s_asset_dir);
        }
    }

    // 子任务 15: --movie <open|end> headless animation player.
    if (movie_arg) {
        int kind = (strcmp(movie_arg, "end") == 0) ? MOVIE_KIND_END
                                                   : MOVIE_KIND_OPEN;
        if (movie_start(&g_movie, kind, false, s_asset_dir)) {
            g_last_movie_bank = -1;
            printf("[MOVIE] cli kind=%s\n",
                   kind == MOVIE_KIND_END ? "end" : "open");
        }
    }

    // --preview-npk: decode one NPK016 block and display it standalone.
    if (preview_npk_name) {
        if (npk_load(&preview_pack, s_asset_dir, preview_npk_name) &&
            npk_decode(&preview_pack, preview_npk_index, &preview_img)) {
            preview_mode = true;
            printf("[+] Preview %s block %d/%d: %dx%d (palette=%s#%d)\n",
                   preview_npk_name, preview_npk_index, preview_pack.count,
                   preview_img.width, preview_img.height,
                   palette_lose ? "lose" : "main", palette_bank);
        } else {
            fprintf(stderr, "[ERROR] --preview-npk failed: %s block %d\n",
                    preview_npk_name, preview_npk_index);
        }
    }

    // --preview-raw <file> [tile]: decode one raw 4-plane sheet/tile and
    // display it standalone (子任务 10 part 2).
    if (preview_raw_name) {
        char raw_path[512];
        snprintf(raw_path, sizeof(raw_path), "%s/%s", s_asset_dir, preview_raw_name);
        FILE *rf = fopen(raw_path, "rb");
        if (!rf) {
            snprintf(raw_path, sizeof(raw_path), "%s", preview_raw_name);
            rf = fopen(raw_path, "rb");
        }
        if (rf) {
            fseek(rf, 0, SEEK_END);
            long rsize = ftell(rf);
            rewind(rf);
            uint8_t *rdata = (uint8_t *)malloc((size_t)(rsize > 0 ? rsize : 1));
            if (rdata && rsize > 0 &&
                fread(rdata, 1, (size_t)rsize, rf) == (size_t)rsize) {
                RawSprite rs;
                // The solved raw sheets use the game's native planar order
                // with a 24 px scanline (12 byte stride); --preview-raw <n>
                // shows the n-th unit sprite (24x32) of such a sheet.
                // 子任务 13: --raw-width / --raw-height re-interpret the file
                // as an arbitrary planar sheet or tile bank so the remaining
                // raw assets (Maincmd/Montage/Kisetsu) can be inspected.
                bool ok = false;
                const uint16_t sheet_w = (raw_width > 0) ? (uint16_t)raw_width
                                                         : (uint16_t)RAW_SPRITE_WIDTH;
                const size_t row_bytes = (size_t)4 * ((sheet_w + 7) / 8);

                if (raw_width > 0 && raw_height > 0) {
                    const size_t tile_bytes = row_bytes * (size_t)raw_height;
                    const size_t tile_idx = (preview_raw_index > 0)
                                                ? (size_t)(preview_raw_index - 1) : 0;
                    const size_t off = tile_idx * tile_bytes;
                    ok = tile_bytes > 0 && off + tile_bytes <= (size_t)rsize &&
                         raw_sprite_decode_4plane(rdata + off, tile_bytes, sheet_w,
                                                  (uint16_t)raw_height, &rs);
                } else if (raw_width > 0) {
                    const uint16_t rows = row_bytes > 0
                                              ? (uint16_t)((size_t)rsize / row_bytes) : 0;
                    ok = rows > 0 &&
                         raw_sprite_decode_4plane(rdata, (size_t)rsize, sheet_w, rows, &rs);
                } else if (preview_raw_index > 0) {
                    const int top = (preview_raw_index - 1) * RAW_SPRITE_UNIT_PITCH;
                    const size_t off = (size_t)top * RAW_SPRITE_ROW_BYTES;
                    ok = off + (size_t)RAW_SPRITE_ROW_BYTES * KASSEN_UNIT_TILE_H <= (size_t)rsize &&
                         raw_sprite_decode_4plane(rdata + off,
                                                  (size_t)RAW_SPRITE_ROW_BYTES * KASSEN_UNIT_TILE_H,
                                                  RAW_SPRITE_WIDTH, KASSEN_UNIT_TILE_H, &rs);
                } else {
                    const uint16_t rows = (uint16_t)(rsize / RAW_SPRITE_ROW_BYTES);
                    ok = raw_sprite_decode_4plane(rdata, (size_t)rsize,
                                                  RAW_SPRITE_WIDTH, rows, &rs);
                }
                if (ok) {
                    preview_raw_img.width = rs.width;
                    preview_raw_img.height = rs.height;
                    preview_raw_img.pixels = rs.pixels;
                    preview_raw_img.mask = NULL;
                    preview_mode = true;
                    printf("[+] Raw %s: %dx%d (4-plane, width=%u, stride=%zu)\n",
                           preview_raw_name, rs.width, rs.height,
                           (unsigned)rs.width, row_bytes);
                } else {
                    fprintf(stderr, "[ERROR] --preview-raw failed: %s\n",
                            preview_raw_name);
                }
            }
            free(rdata);
            fclose(rf);
        } else {
            fprintf(stderr, "[ERROR] --preview-raw failed: %s\n", preview_raw_name);
        }
    }

    // --trigger-event <n>: show a historical Mainevt.gp CG immediately so a
    // headless --screenshot captures the event演出.
    if (trigger_event >= 0) {
        event_enter(trigger_event, &g_messages);
    }

    bool running = true;
    bool use_mask = true;
    int bg_mode = 1;
    bool map_mode = start_map_mode;
    
    // Set initial camera to center on selected castle
    int camera_x = g_scenario.castles[cur_castle].map_x - 320;
    if (camera_x < 0) camera_x = 0;
    if (camera_x > map_w - PC98_WIDTH) camera_x = map_w - PC98_WIDTH;

    int frame_count = 0;

    // --- Headless battle (--attack <from,to>) -------------------------------
    // Starts the 合戦 before the first frame so --screenshot captures the
    // battle screen, and --battle-plan can drive it deterministically.
    if (attack_from >= 0 && attack_to >= 0) {
        if (attack_from < g_scenario.num_castles &&
            attack_to < g_scenario.num_castles) {
            int off = turn_find_attack_officer(&g_scenario, &g_turn, attack_from);
            if (off < 0) off = g_scenario.castles[attack_from].lord_officer_id;
            player_faction = g_scenario.castles[attack_from].faction_id;
            g_turn.player_faction = player_faction;
            map_mode = true;
            cur_castle = attack_to;
            show_castle_card = false;
            if (battle_enter(&g_scenario, attack_from, attack_to, off,
                             kao_data, kao_size, officer_offsets, false)) {
                if (off >= 0) g_turn.acted[off] = 1;
                printf("[+] Battle: castle %d -> %d (officer %d)\n",
                       attack_from, attack_to, off);
            } else {
                fprintf(stderr, "[ERROR] --attack invalid: %d -> %d\n",
                        attack_from, attack_to);
            }
        } else {
            fprintf(stderr, "[ERROR] --attack out of range: %s\n", attack_spec);
        }
    }

    // --- Headless defensive battle (--defend <from,to>) ---------------------
    // The AI marches on the player's castle; the human answers as the garrison.
    if (defend_from >= 0 && defend_to >= 0) {
        if (defend_from < g_scenario.num_castles &&
            defend_to < g_scenario.num_castles) {
            int ai_faction = g_scenario.castles[defend_from].faction_id;
            int off = turn_find_attack_officer_faction(&g_scenario, &g_turn,
                                                       ai_faction, defend_from);
            if (off < 0) off = g_scenario.castles[defend_from].lord_officer_id;
            map_mode = true;
            cur_castle = defend_to;
            show_castle_card = false;
            if (battle_enter(&g_scenario, defend_from, defend_to, off,
                             kao_data, kao_size, officer_offsets, true)) {
                printf("[+] Defence: AI castle %d -> player castle %d (officer %d)\n",
                       defend_from, defend_to, off);
            } else {
                fprintf(stderr, "[ERROR] --defend invalid: %d -> %d\n",
                        defend_from, defend_to);
            }
        } else {
            fprintf(stderr, "[ERROR] --defend out of range: %s\n", defend_spec);
        }
    }

    // --- Headless AI month (--ai-step) --------------------------------------
    // Advance one month and let every non-player clan act, then print the log.
    if (ai_step) {
        TurnResult r;
        turn_end(&g_turn, &g_scenario, &r);
        if (ai_original) {
            ai_run_turn_original(&g_turn, &g_scenario, &ai_report);
        } else {
            ai_run_turn(&g_turn, &g_scenario, &ai_report);
        }
        print_ai_report(&ai_report);
        pending_idx = 0;
        printf("[AI] date=%d/%d domestic=%d attacks=%d captures=%d pending=%d\n",
               g_turn.year, g_turn.month, ai_report.domestic, ai_report.attacks,
               ai_report.captures, ai_report.pending_count);

        // Historical event for the new month (shown before any defence battle).
        g_queued_event = event_match_date(g_turn.year, g_turn.month);
    }

    // --- Headless domestic-command execution (--do-cmd / --end-turn) --------
    // Runs before the first frame so --screenshot captures the resulting state.
    if (do_cmd != TURN_CMD_NONE || end_turns > 0) {
        show_cmd_menu = false;

        if (do_cmd == TURN_CMD_OFFICERS) {
            roster_count = turn_list_castle_officers(&g_scenario, player_faction,
                                                     cur_castle, roster_ids, MAX_OFFICERS);
            roster_scroll = 0;
            show_officer_list = true;
            printf("[TURN] roster castle=%d officers=%d\n", cur_castle, roster_count);
        } else if (do_cmd == TURN_CMD_MOVE) {
            const ScenarioCastle *before = &g_scenario.castles[cur_castle];
            int tr0 = before->troops;
            int dest = move_to_castle;
            if (dest < 0) {
                int targets[MAX_CASTLE_CONNS];
                int n = turn_list_move_targets(&g_scenario, cur_castle,
                                               player_faction, targets, MAX_CASTLE_CONNS);
                if (n > 0) dest = targets[0];
            }

            TurnResult r;
            turn_move_officer(&g_turn, &g_scenario, cur_castle, dest, -1, &r);

            printf("[TURN] MOVE castle=%d -> %d officer=%d ok=%d troops %d -> %d\n",
                   cur_castle, dest, r.officer_id, r.ok ? 1 : 0, tr0,
                   g_scenario.castles[cur_castle].troops);
            if (dest >= 0 && dest < g_scenario.num_castles) {
                printf("[TURN]   DEST %d troops=%d\n", dest,
                       g_scenario.castles[dest].troops);
            }
            printf("[TURN]   DATE   %d/%d\n", g_turn.year, g_turn.month);

            show_dialog = true;
            dlg_custom = true;
            dlg_officer = r.officer_id;
            snprintf(dlg_custom_text, sizeof(dlg_custom_text), "%s", r.text);
            if (r.officer_id >= 0) {
                decode_officer_portrait(r.officer_id, &g_scenario, kao_data, kao_size,
                                        officer_offsets, &dlg_kao);
            }
        } else if (do_cmd != TURN_CMD_NONE) {
            const ScenarioCastle *before = &g_scenario.castles[cur_castle];
            int rice0 = before->rice, gold0 = before->gold, tr0 = before->troops;
            int df0 = before->defense, mo0 = before->morale;

            TurnResult r;
            turn_run_command(&g_turn, &g_scenario, cur_castle, do_cmd, &r);

            const ScenarioCastle *after = &g_scenario.castles[cur_castle];
            printf("[TURN] %s castle=%d officer=%d ok=%d\n",
                   turn_cmd_ascii(do_cmd), cur_castle, r.officer_id, r.ok ? 1 : 0);
            printf("[TURN]   BEFORE rice=%d gold=%d troops=%d def=%d morale=%d\n",
                   rice0, gold0, tr0, df0, mo0);
            printf("[TURN]   AFTER  rice=%d gold=%d troops=%d def=%d morale=%d\n",
                   after->rice, after->gold, after->troops, after->defense, after->morale);
            printf("[TURN]   DATE   %d/%d\n", g_turn.year, g_turn.month);

            show_dialog = true;
            dlg_custom = true;
            dlg_officer = r.officer_id;
            snprintf(dlg_custom_text, sizeof(dlg_custom_text), "%s", r.text);
            if (r.officer_id >= 0) {
                decode_officer_portrait(r.officer_id, &g_scenario, kao_data, kao_size,
                                        officer_offsets, &dlg_kao);
            }
        }

        for (int t = 0; t < end_turns; t++) {
            TurnResult r;
            turn_end(&g_turn, &g_scenario, &r);
            printf("[TURN] END -> %d/%d  player_gold=%+d player_rice=%+d\n",
                   g_turn.year, g_turn.month, r.d_gold, r.d_rice);
            if (t == end_turns - 1) {
                show_dialog = true;
                dlg_custom = true;
                dlg_officer = -1;
                snprintf(dlg_custom_text, sizeof(dlg_custom_text), "%s", r.text);
            }
        }
    }

    // 子任务 14: context shared by the CLI testbench action and the F2 overlay.
    TestbenchCtx tb_ctx;
    memset(&tb_ctx, 0, sizeof(tb_ctx));
    tb_ctx.sc = &g_scenario;
    tb_ctx.ts = &g_turn;
    tb_ctx.snd_path = snd_path;
    tb_ctx.data_dir = s_asset_dir;
    tb_ctx.msgs = &g_messages;
    tb_ctx.kao_data = kao_data;
    tb_ctx.kao_size = kao_size;
    tb_ctx.officer_offsets = officer_offsets;
    tb_ctx.movie = &g_movie;
    tb_ctx.cur_castle = &cur_castle;
    tb_ctx.cur_officer = &cur_officer;
    tb_ctx.cur_scenario = &cur_scenario;
    tb_ctx.player_faction = &player_faction;
    tb_ctx.show_dialog = &show_dialog;
    tb_ctx.dlg_custom = &dlg_custom;
    tb_ctx.dlg_officer = &dlg_officer;
    tb_ctx.dlg_text = dlg_custom_text;
    tb_ctx.dlg_size = sizeof(dlg_custom_text);
    tb_ctx.dlg_kao = &dlg_kao;
    tb_ctx.cur_kao = &cur_kao;

    if (testbench_action) {
        int act = tb_parse_action(testbench_action);
        if (act != HUD_TB_NONE) {
            run_testbench_action(&tb_ctx, act);
            // A headless action should show its result: close the overlay for
            // modal scenes (battle/event/movie) and for scenario/faction jumps.
            if ((act >= HUD_TB_ATTACK && act <= HUD_TB_AUTO_RESOLVE) ||
                act >= HUD_TB_EVENT_BASE) {
                hud_testbench_close(&g_testbench);
            }
            camera_x = clamp_camera_x(g_scenario.castles[cur_castle].map_x - 320,
                                      map_w);
        } else {
            fprintf(stderr, "[WARN] unknown --testbench-action '%s'\n",
                    testbench_action);
        }
    }

    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);

    InputState in;
    input_init();

    // Strategic-map camera interaction: auto-scroll when the pointer hugs a
    // screen edge, and drag-panning when it does not start on a castle icon.
    const int EDGE_SCROLL_MARGIN = 32;
    const int EDGE_SCROLL_STEP = 14;
    bool dragging = false;

    while (running) {
        input_poll(&in);

        // --- Headless mouse injection (--click x,y[@frame]) ---
        for (int ci = 0; ci < click_count; ci++) {
            if (clicks[ci].frame == frame_count) {
                in.mouse_x = clicks[ci].x;
                in.mouse_y = clicks[ci].y;
                in.mouse_dx = 0;
                in.mouse_dy = 0;
                in.mouse_inside = true;
                if (clicks[ci].right) {
                    in.rbutton_pressed = true;
                    in.rbutton_down = true;
                } else {
                    in.lbutton_pressed = true;
                    in.lbutton_down = true;
                }
                in.synthetic = true;
                printf("[CLICK] frame=%d %s at (%d,%d)\n",
                       frame_count, clicks[ci].right ? "RIGHT" : "LEFT",
                       in.mouse_x, in.mouse_y);
            }
        }

        if (in.quit) running = false;

        const YphzKey key = in.key;

        // --- 子任务 14/15: continuous animation owns input while active -----
        // V22: Dynamic scene-based FM BGM auto-switching (unless --play-music locked)
        if (g_music_loaded && play_music_track < 0) {
            FmdrvScene want_scene;
            if (g_ending_mode) {
                want_scene = FMDRV_SCENE_ENDING;
            } else if (g_movie.active) {
                want_scene = (movie_arg && strcmp(movie_arg, "end") == 0)
                             ? FMDRV_SCENE_ENDING : FMDRV_SCENE_OPENING;
            } else if (opening_active(&g_opening)) {
                want_scene = FMDRV_SCENE_OPENING;
            } else if (g_battle_mode) {
                want_scene = g_kassen.duel_active ? FMDRV_SCENE_DUEL : FMDRV_SCENE_BATTLE;
            } else if (g_event_mode) {
                want_scene = FMDRV_SCENE_EVENT;
            } else if (g_council.visible) {
                want_scene = FMDRV_SCENE_COUNCIL;
            } else {
                want_scene = fmdrv_map_scene_for_month(g_turn.month);
            }
            if (fmdrv_player_sync_scene(&g_fmdrv, &g_music_bank, want_scene)) {
                printf("[FMDRV] scene=%s -> track=%02d\n",
                       fmdrv_scene_name(want_scene), fmdrv_scene_track(want_scene));
            }
        }

        if (g_movie.active) {
            bool skip = in.lbutton_pressed || in.rbutton_pressed ||
                        key != YPHZ_KEY_NONE;
            if (skip) {
                movie_stop(&g_movie);
                printf("[MOVIE] skipped\n");
            } else {
                movie_update(&g_movie);
            }
            if (g_movie.active) {
                if (movie_palette_count(&g_movie) > 0) {
                    movie_apply_palette(&g_movie);
                } else {
                    int bank = movie_palette_bank(&g_movie);
                    if (bank != g_last_movie_bank) {
                        const uint8_t *pal =
                            (g_movie.kind == MOVIE_KIND_END && lose_pld_data)
                                ? lose_pld_data : pld_data;
                        if (pal) hal_video_load_pld_bank(pal, bank);
                        g_last_movie_bank = bank;
                    }
                }
            } else if (pld_data) {
                hal_video_load_pld_bank(pld_data, 0);
            }
            if (!g_movie.active && intro_pending) {
                intro_pending = false;
                opening_begin(&g_opening, s_asset_dir);
            }
            goto render_frame;
        }

        // --- 子任务 14: testbench (F2) and onboarding (F1) ------------------
        if (key == YPHZ_KEY_F2) {
            if (g_testbench.visible) {
                hud_testbench_close(&g_testbench);
                printf("[TESTBENCH] close\n");
            } else {
                hud_testbench_open(&g_testbench);
                printf("[TESTBENCH] open tab=0\n");
            }
            goto render_frame;
        }
        if (key == YPHZ_KEY_F1 && !g_testbench.visible) {
            if (g_guide.active) {
                hud_guide_close(&g_guide);
                printf("[GUIDE] close\n");
            } else {
                hud_guide_open(&g_guide);
                printf("[GUIDE] open step=0\n");
            }
            goto render_frame;
        }

        if (g_testbench.visible) {
            if (show_dialog) {
                if (key != YPHZ_KEY_NONE || in.lbutton_pressed ||
                    in.rbutton_pressed) {
                    show_dialog = false;
                }
                goto render_frame;
            }
            if (key == YPHZ_KEY_ESCAPE || in.rbutton_pressed) {
                hud_testbench_close(&g_testbench);
                printf("[TESTBENCH] close\n");
                goto render_frame;
            }

            int dtab = 0, dsel = 0;
            if (key == YPHZ_KEY_LEFT)  dtab = -1;
            if (key == YPHZ_KEY_RIGHT) dtab = 1;
            if (key == YPHZ_KEY_UP)    dsel = -1;
            if (key == YPHZ_KEY_DOWN)  dsel = 1;
            if (dtab || dsel) hud_testbench_move(&g_testbench, dtab, dsel);

            bool activate = (key == YPHZ_KEY_ENTER);
            if (in.lbutton_pressed && in.mouse_inside) {
                int t = hud_testbench_hit_tab(in.mouse_x, in.mouse_y);
                if (t >= 0) {
                    g_testbench.tab = t;
                    g_testbench.sel = 0;
                } else {
                    int it = hud_testbench_hit_item(&g_testbench,
                                                    in.mouse_x, in.mouse_y);
                    if (it >= 0) {
                        g_testbench.sel = it;
                        activate = true;
                    }
                }
            }

            if (activate) {
                int act = hud_testbench_action(g_testbench.tab,
                                               g_testbench.sel);
                if (act != HUD_TB_NONE) {
                    run_testbench_action(&tb_ctx, act);
                    if (act >= HUD_TB_ATTACK && act <= HUD_TB_AUTO_RESOLVE) {
                        hud_testbench_close(&g_testbench);
                    } else if (act >= HUD_TB_EVENT_BASE) {
                        hud_testbench_close(&g_testbench);
                    }
                    if (cur_castle >= 0 && cur_castle < g_scenario.num_castles) {
                        camera_x = clamp_camera_x(
                            g_scenario.castles[cur_castle].map_x - 320, map_w);
                    }
                    update_window_title(cur_officer, use_mask, bg_mode,
                                        map_mode, camera_x, cur_scenario,
                                        &g_scenario, cur_castle);
                }
            }
            goto render_frame;
        }

        if (g_guide.active) {
            if (key == YPHZ_KEY_ESCAPE || in.rbutton_pressed) {
                hud_guide_close(&g_guide);
                printf("[GUIDE] close\n");
            } else if (key == YPHZ_KEY_LEFT) {
                hud_guide_move(&g_guide, -1);
            } else if (key == YPHZ_KEY_RIGHT || key == YPHZ_KEY_ENTER) {
                hud_guide_move(&g_guide, 1);
            } else if (in.lbutton_pressed && in.mouse_inside) {
                int b = hud_guide_hit_button(in.mouse_x, in.mouse_y);
                if (b == 0) hud_guide_move(&g_guide, -1);
                else if (b == 1) hud_guide_move(&g_guide, 1);
                else if (b == 2) {
                    hud_guide_close(&g_guide);
                    printf("[GUIDE] close\n");
                }
            }
            goto render_frame;
        }

        // --- 子任务 15: council chamber owns input while open ---------------
        if (g_council.visible) {
            if (show_dialog) {
                if (key != YPHZ_KEY_NONE || in.lbutton_pressed ||
                    in.rbutton_pressed) {
                    show_dialog = false;
                }
                goto render_frame;
            }
            if (key == YPHZ_KEY_ESCAPE || in.rbutton_pressed) {
                hud_council_close(&g_council);
                printf("[COUNCIL] close\n");
                goto render_frame;
            }

            int dtab = 0, dsel = 0;
            if (key == YPHZ_KEY_LEFT)  dtab = -1;
            if (key == YPHZ_KEY_RIGHT) dtab = 1;
            if (key == YPHZ_KEY_UP)    dsel = -1;
            if (key == YPHZ_KEY_DOWN)  dsel = 1;
            if (dtab || dsel) hud_council_move(&g_council, dtab, dsel);

            bool activate = (key == YPHZ_KEY_ENTER);
            if (in.lbutton_pressed && in.mouse_inside) {
                int t = hud_council_hit_tab(in.mouse_x, in.mouse_y);
                if (t >= 0) {
                    g_council.tab = t;
                    g_council.sel = 0;
                } else {
                    int it = hud_council_hit_item(&g_council,
                                                  in.mouse_x, in.mouse_y);
                    if (it >= 0) {
                        g_council.sel = it;
                        activate = true;
                    }
                }
            }

            bool player_here = (cur_castle >= 0 &&
                                cur_castle < g_scenario.num_castles &&
                                g_scenario.castles[cur_castle].faction_id ==
                                    g_turn.player_faction);
            if (activate && player_here) {
                HudCouncilExtAction ext = hud_council_ext_action(g_council.tab,
                                                                 g_council.sel);
                TurnCommand cmd = hud_council_command(g_council.tab,
                                                      g_council.sel);
                if (ext != HUD_CO_EXT_NONE) {
                    TurnResult r;
                    bool ok = council_dispatch_ext(ext, &g_turn, &g_scenario, cur_castle, &r);
                    printf("[COUNCIL-EXT] act=%s ok=%d gold=%+d rice=%+d morale=%+d\n",
                           hud_council_ext_ascii(ext), ok ? 1 : 0,
                           r.d_gold, r.d_rice, r.d_morale);
                    if (r.text[0]) {
                        show_turn_result(&r, &show_dialog, &dlg_custom,
                                         &dlg_officer, dlg_custom_text,
                                         sizeof(dlg_custom_text), &dlg_kao,
                                         &g_scenario, kao_data, kao_size,
                                         officer_offsets);
                    }
                    update_window_title(cur_officer, use_mask, bg_mode,
                                        map_mode, camera_x, cur_scenario,
                                        &g_scenario, cur_castle);
                } else if (cmd == TURN_CMD_OFFICERS) {
                    roster_count = turn_list_castle_officers(
                        &g_scenario, g_turn.player_faction, cur_castle,
                        roster_ids, MAX_OFFICERS);
                    roster_scroll = 0;
                    roster_select_mode = false;
                    roster_cmd = TURN_CMD_NONE;
                    show_officer_list = true;
                    hud_council_close(&g_council);
                    printf("[COUNCIL] cmd=OFFICERS\n");
                } else if (cmd == TURN_CMD_MOVE || cmd == TURN_CMD_ATTACK) {
                    roster_count = turn_list_castle_officers(
                        &g_scenario, g_turn.player_faction, cur_castle,
                        roster_ids, MAX_OFFICERS);
                    roster_scroll = 0;
                    roster_select_mode = true;
                    roster_cmd = cmd;
                    show_officer_list = true;
                    hud_council_close(&g_council);
                    printf("[COUNCIL] cmd=%s pick officer\n",
                           turn_command_ascii(cmd));
                } else if (cmd == TURN_CMD_END) {
                    TurnResult r;
                    turn_run_command(&g_turn, &g_scenario, cur_castle, cmd, &r);
                    printf("[TURN] %s castle=%d ok=%d gold=%+d rice=%+d\n",
                           turn_command_ascii(cmd), cur_castle, r.ok ? 1 : 0,
                           r.d_gold, r.d_rice);
                    ai_run_turn(&g_turn, &g_scenario, &ai_report);
                    print_ai_report(&ai_report);
                    pending_idx = 0;
                    printf("[AI] date=%d/%d domestic=%d attacks=%d "
                           "captures=%d pending=%d\n",
                           g_turn.year, g_turn.month, ai_report.domestic,
                           ai_report.attacks, ai_report.captures,
                           ai_report.pending_count);
                    g_queued_event = event_match_date(g_turn.year, g_turn.month);
                    char ai_sum[256];
                    build_ai_summary(&ai_report, ai_sum, sizeof(ai_sum));
                    char combined[TURN_TEXT_MAX + 320];
                    snprintf(combined, sizeof(combined), "%s\n%s",
                             r.text, ai_sum);
                    show_dialog = true;
                    dlg_custom = true;
                    dlg_officer = -1;
                    snprintf(dlg_custom_text, sizeof(dlg_custom_text), "%.*s",
                             (int)sizeof(dlg_custom_text) - 1, combined);
                    hud_council_close(&g_council);
                    printf("[COUNCIL] end turn\n");
                    update_window_title(cur_officer, use_mask, bg_mode,
                                        map_mode, camera_x, cur_scenario,
                                        &g_scenario, cur_castle);
                } else if (cmd != TURN_CMD_NONE) {
                    TurnResult r;
                    turn_run_command(&g_turn, &g_scenario, cur_castle, cmd, &r);
                    printf("[COUNCIL] cmd=%s officer=%d ok=%d gold=%+d "
                           "rice=%+d troops=%+d morale=%+d\n",
                           turn_command_ascii(cmd), r.officer_id,
                           r.ok ? 1 : 0, r.d_gold, r.d_rice, r.d_troops,
                           r.d_morale);
                    if (r.text[0]) {
                        show_turn_result(&r, &show_dialog, &dlg_custom,
                                         &dlg_officer, dlg_custom_text,
                                         sizeof(dlg_custom_text), &dlg_kao,
                                         &g_scenario, kao_data, kao_size,
                                         officer_offsets);
                    }
                    update_window_title(cur_officer, use_mask, bg_mode,
                                        map_mode, camera_x, cur_scenario,
                                        &g_scenario, cur_castle);
                }
            }
            goto render_frame;
        }

        // --- 子任务 8: opening flow (title -> scenario -> daimyo) -----------
        // While it is on screen the opening owns all input; on the confirming
        // frame it hands a ready Scenario/TurnState back and we jump straight to
        // rendering so the map appears immediately.
        if (opening_active(&g_opening)) {
            if (opening_step(&g_opening, &g_scenario, &g_turn, &in, key, snd_path)) {
                player_faction = g_turn.player_faction;
                cur_scenario = g_scenario.scenario_idx;
                int leader = scenario_faction_leader(&g_scenario, player_faction);
                cur_officer = (leader >= 0) ? leader : 0;
                int lc = (leader >= 0) ? g_scenario.officers[leader].castle_id : -1;
                cur_castle = (lc >= 0 && lc < g_scenario.num_castles) ? lc : 0;
                map_mode = true;
                show_castle_card = true;
                show_cmd_menu = (g_scenario.castles[cur_castle].faction_id ==
                                 player_faction);
                camera_x = clamp_camera_x(g_scenario.castles[cur_castle].map_x - 320,
                                          map_w);
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data,
                                         kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode,
                                    camera_x, cur_scenario, &g_scenario, cur_castle);
                printf("[OPENING] enter map: faction=%d castle=%d officer=%d "
                       "date=%d/%d\n",
                       player_faction, cur_castle, cur_officer,
                       g_turn.year, g_turn.month);
                // 子任务 14: onboard a new game with the beginner's guide.
                hud_guide_open(&g_guide);
                printf("[GUIDE] open step=0\n");
            }
            goto render_frame;
        }

        // 天下統一 ending: any input ends the run.
        if (g_ending_mode) {
            if (in.lbutton_pressed || in.rbutton_pressed ||
                key != YPHZ_KEY_NONE) {
                running = false;
            }
        }

        // --- 合戦 (battle) mode owns all input while active ---
        if (g_battle_mode) {
            battle_input(&g_scenario, &in, key);

            // --battle-plan drives the battle headlessly: one command per frame,
            // indexed relative to the battle's own start so queued defensive
            // battles line up with the plan too.
            if (!g_kassen.finished && battle_plan_count > 0) {
                int idx = g_battle_frame;
                if (idx >= 0 && idx < battle_plan_count) {
                    battle_apply_command(&g_scenario,
                                         (KassenCommand)battle_plan[idx]);
                }
            }
            g_battle_frame++;
            if (g_kassen.finished) {
                if (g_battle_finished_frame < 0) {
                    g_battle_finished_frame = frame_count;
                }
                // Auto-apply a couple of frames after the result, so a
                // --screenshot can still capture the victory/defeat overlay.
                if (frame_count >= g_battle_finished_frame + 3) {
                    int to = g_kassen.to_castle;
                    battle_leave(&g_scenario);
                    cur_castle = to;
                    show_castle_card = true;
                    show_cmd_menu = false;
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode,
                                        camera_x, cur_scenario, &g_scenario,
                                        cur_castle);
                }
            }
        }

        // A victorious capture may unify the realm.
        if (!g_battle_mode && !g_ending_mode && !g_event_mode &&
            kassen_is_unified(&g_scenario)) {
            ending_enter();
        }

        // --- 歴史絵巻 (event) dismissal + AI aftermath sequencing -----------
        // Handled last so an overlaying event swallows exactly one input frame.
        if (g_event_mode) {
            bool dismiss = in.lbutton_pressed || in.rbutton_pressed ||
                           key != YPHZ_KEY_NONE;
            // Headless: auto-advance a couple of frames past --shot-frame so a
            // captured event CG still lets the run continue to later scenes.
            if (screenshot_path && frame_count >= shot_frame + 2) dismiss = true;
            if (dismiss) {
                g_event_mode = false;
                printf("[EVENT] dismissed\n");
            }
        } else if (!g_battle_mode && !g_ending_mode && !gallery_mode &&
                   !show_dialog) {
            if (g_queued_event >= 0) {
                int ev = g_queued_event;
                g_queued_event = -1;
                event_enter(ev, &g_messages);
            } else if (g_treasure_popup >= 0) {
                // 子任务 9: announce a heirloom seized from a captured castle.
                int item = g_treasure_popup;
                g_treasure_popup = -1;
                if (item >= 0 && item < TREASURE_COUNT) {
                    image_copy_into(&dlg_kao, &s_item_img[item]);
                    show_dialog = true;
                    dlg_custom = true;
                    dlg_officer = 0;   // non-negative => render the icon
                    snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                             "\x89\xc6\x95\xf3\x81\x46%s", // 家宝：
                             treasure_name_sjis(item));
                    printf("[ITEM] popup item=%d\n", item);
                }
            } else if (pending_idx < ai_report.pending_count) {
                AiPendingBattle pb = ai_report.pending[pending_idx++];
                if (pb.from >= 0 && pb.from < g_scenario.num_castles &&
                    pb.to >= 0 && pb.to < g_scenario.num_castles) {
                    cur_castle = pb.to;
                    show_castle_card = false;
                    show_cmd_menu = false;
                    printf("[AI] player defence triggered: %d -> %d officer=%d\n",
                           pb.from, pb.to, pb.officer);
                    battle_enter(&g_scenario, pb.from, pb.to, pb.officer,
                                 kao_data, kao_size, officer_offsets, true);
                }
            }
        }

        // --- 保存 / 復元 (F5 / F9) ----------------------------------------
        if (!g_battle_mode && !g_ending_mode && !g_event_mode &&
            !gallery_mode && !show_dialog) {
            if (key == YPHZ_KEY_F5) {
                bool ok = save_game(save_slot, &g_scenario, &g_turn);
                printf("[SAVE] %s %s (%zu bytes) hash=0x%08x\n",
                       ok ? "wrote" : "FAILED", save_slot,
                       save_snapshot_size(),
                       save_state_hash(&g_scenario, &g_turn));
                show_dialog = true;
                dlg_custom = true;
                dlg_officer = -1;
                snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                         "%s %s\n%.100s", SJIS_SAVE,
                         ok ? SJIS_DONE : SJIS_FAIL, save_slot);
            } else if (key == YPHZ_KEY_F9) {
                bool ok = load_game(save_slot, &g_scenario, &g_turn);
                printf("[LOAD] %s %s hash=0x%08x\n",
                       ok ? "read" : "FAILED", save_slot,
                       save_state_hash(&g_scenario, &g_turn));
                show_dialog = true;
                dlg_custom = true;
                dlg_officer = -1;
                snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                         "%s %s\n%.100s", SJIS_LOAD,
                         ok ? SJIS_DONE : SJIS_FAIL, save_slot);
                if (ok) {
                    if (cur_castle < 0 || cur_castle >= g_scenario.num_castles)
                        cur_castle = 0;
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id ==
                         g_turn.player_faction);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode,
                                        camera_x, cur_scenario, &g_scenario,
                                        cur_castle);
                }
            }
        }

        if (!g_battle_mode && !g_ending_mode && !g_event_mode &&
            key == YPHZ_KEY_ESCAPE) {
            // ESC walks back up the UI stack: NPK gallery -> dialogue ->
            // officer roster -> command menu -> castle card -> quit.
            if (gallery_mode) {
                gallery_mode = false;
            } else if (show_montage) {
                show_montage = false;
            } else if (show_mainanm) {
                show_mainanm = false;
            } else if (show_haikei) {
                show_haikei = false;
            } else if (show_treasure) {
                show_treasure = false;
            } else if (show_dialog) {
                show_dialog = false;
            } else if (list_mode != 0) {
                list_mode = 0;
                list_count = 0;
                list_actor = -1;
                show_cmd_menu = true;
            } else if (show_officer_list) {
                show_officer_list = false;
                roster_select_mode = false;
                roster_cmd = TURN_CMD_NONE;
                show_cmd_menu = true;
            } else if (map_mode && show_cmd_menu &&
                       g_scenario.castles[cur_castle].faction_id == g_turn.player_faction) {
                show_cmd_menu = false;
            } else if (map_mode && show_castle_card) {
                show_castle_card = false;
            } else {
                running = false;
            }
        }

        // Right-click walks back one level, mirroring ESC but never quits.
        if (in.rbutton_pressed && !g_battle_mode && !g_ending_mode && !g_event_mode) {
            if (show_montage) {
                show_montage = false;
            } else if (show_treasure) {
                show_treasure = false;
            } else if (show_dialog) {
                show_dialog = false;
            } else if (list_mode != 0) {
                list_mode = 0;
                list_count = 0;
                list_actor = -1;
                show_cmd_menu = true;
            } else if (show_officer_list) {
                show_officer_list = false;
                roster_select_mode = false;
                roster_cmd = TURN_CMD_NONE;
                show_cmd_menu = true;
            } else if (map_mode && show_cmd_menu &&
                       g_scenario.castles[cur_castle].faction_id == g_turn.player_faction) {
                show_cmd_menu = false;
            } else if (map_mode && show_castle_card) {
                show_castle_card = false;
            }
        }

        // --- NPK016 gallery (L) / item viewer (I) ---
        if (g_ending_mode) {
            // Ending screen is modal.
        } else if (g_battle_mode) {
            // 合戦 is modal: gallery / map input is suspended.
        } else if (g_event_mode) {
            // 歴史絵巻 is modal.
        } else if (gallery_mode) {
            if (key == YPHZ_KEY_LEFT) {
                gallery_block--;
            } else if (key == YPHZ_KEY_RIGHT) {
                gallery_block++;
            } else if (key == YPHZ_KEY_UP) {
                gallery_pack = (gallery_pack - 1 + GALLERY_PACK_COUNT) % GALLERY_PACK_COUNT;
                gallery_block = 0;
                gallery_loaded_pack = -1;
            } else if (key == YPHZ_KEY_DOWN) {
                gallery_pack = (gallery_pack + 1) % GALLERY_PACK_COUNT;
                gallery_block = 0;
                gallery_loaded_pack = -1;
            }

            if (gallery_update(gallery_pack, &gallery_block, &gallery_npk,
                               &gallery_img, &gallery_loaded_pack,
                               &gallery_loaded_block)) {
                gallery_block = gallery_loaded_block;
            }
        } else if (key == YPHZ_KEY_L) {
            gallery_mode = true;
            gallery_loaded_pack = -1;
        } else if (key == YPHZ_KEY_I) {
            gallery_mode = true;
            gallery_pack = 2;   // Mainitem.gp: 19 x 64x64 heirloom icons
            gallery_block = 0;
            gallery_loaded_pack = -1;
        } else if (key == YPHZ_KEY_B && map_mode) {
            // 子任务 9: 家宝 viewer / grant panel.
            show_treasure = !show_treasure;
            treasure_msg[0] = 0;
            show_castle_card = false;
            show_cmd_menu = false;
        }

        // Mode Toggle: M
        if (!g_ending_mode && !g_battle_mode && !gallery_mode && !g_event_mode &&
            key == YPHZ_KEY_M) {
            map_mode = !map_mode;
            dragging = false;
            update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
        }

        if (g_ending_mode) {
            // 天下統一 ending is modal.
        } else if (g_battle_mode) {
            // 合戦 modal: map/officer input is suspended.
        } else if (g_event_mode) {
            // 歴史絵巻 modal: map/officer input is suspended.
        } else if (gallery_mode) {
            // NPK gallery is modal: map/officer input is suspended.
        } else if (map_mode) {
            const bool player_castle =
                (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);

            // V20: K toggles expanded 160x128 Kisetsu.gp seasonal panel; V toggles Montage.gp viewer
            if (g_story.active) {
                if (key == YPHZ_KEY_ESCAPE) {
                    g_story.active = false;
                } else if (key == YPHZ_KEY_ENTER || key == YPHZ_KEY_SPACE || in.lbutton_pressed) {
                    story_player_advance(&g_story, &g_messages, true);
                    fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                } else if (key == 'n' || key == 'N') {
                    story_player_advance(&g_story, &g_messages, false);
                    fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                } else if (key == 'y' || key == 'Y') {
                    story_player_advance(&g_story, &g_messages, true);
                    fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                }
            } else
            if (key == 'k' || key == 'K') {
                kisetsu_expanded = !kisetsu_expanded;
            } else if (key == YPHZ_KEY_R) {
                show_march_panel = !show_march_panel;
                show_faction_map = false;
                show_debug_menu  = false;
            } else if (key == YPHZ_KEY_W) {
                show_faction_map = !show_faction_map;
                show_march_panel = false;
                show_debug_menu  = false;
            } else if (key == YPHZ_KEY_F12) {
                show_debug_menu  = !show_debug_menu;
                show_march_panel = false;
                show_faction_map = false;
                show_settings_panel = false;
                show_chronicle      = false;
            } else if (key == YPHZ_KEY_S) {
                show_settings_panel = !show_settings_panel;
                show_march_panel = false;
                show_faction_map = false;
                show_debug_menu  = false;
                show_chronicle   = false;
            } else if (key == YPHZ_KEY_H) {
                show_chronicle   = !show_chronicle;
                show_march_panel = false;
                show_faction_map = false;
                show_debug_menu  = false;
                show_settings_panel = false;
            } else if (show_settings_panel && key == YPHZ_KEY_UP) {
                settings_sel = (settings_sel + HUD_SETTINGS_ITEM_COUNT - 1) % HUD_SETTINGS_ITEM_COUNT;
            } else if (show_settings_panel && key == YPHZ_KEY_DOWN) {
                settings_sel = (settings_sel + 1) % HUD_SETTINGS_ITEM_COUNT;
            } else if (show_settings_panel && key == YPHZ_KEY_ENTER) {
                if (hud_settings_toggle(&g_settings, settings_sel)) {
                    turn_settings_save(&g_settings, "yphz_settings.ini");
                    fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                }
            } else if (show_chronicle && key == YPHZ_KEY_UP && chronicle_scroll > 0) {
                chronicle_scroll--;
            } else if (show_chronicle && key == YPHZ_KEY_DOWN && chronicle_scroll + 1 < g_chronicle.count) {
                chronicle_scroll++;
            } else if (show_march_panel && key >= YPHZ_KEY_1 && key <= YPHZ_KEY_7) {
                int mbtn = (int)(key - YPHZ_KEY_1);
                char mmsg[64];
                if (turn_march_exec_action(mbtn, &g_scenario, &g_turn, &g_march_corps,
                                           cur_castle, &v37_rng, mmsg, sizeof(mmsg))) {
                    printf("[MARCH] %s\n", mmsg);
                    fmdrv_play_se(&g_fmdrv, (mbtn == 0) ? OPL2_SE_HORN : OPL2_SE_CLICK, g_settings.se_enabled);
                }
            } else if (show_debug_menu && key == YPHZ_KEY_UP) {
                debug_sel = (debug_sel + HUD_DEBUG_ITEM_COUNT - 1) % HUD_DEBUG_ITEM_COUNT;
            } else if (show_debug_menu && key == YPHZ_KEY_DOWN) {
                debug_sel = (debug_sel + 1) % HUD_DEBUG_ITEM_COUNT;
            } else if (show_debug_menu && key == YPHZ_KEY_ENTER) {
                char dmsg[64];
                if (hud_debug_exec(debug_sel, &g_scenario, &g_turn, &g_settings,
                                   cur_castle, &v37_rng, dmsg, sizeof(dmsg))) {
                    printf("[DEBUG] %s\n", dmsg);
                }
            } else if ((show_march_panel || show_faction_map || show_debug_menu ||
                        show_settings_panel || show_chronicle) && key == YPHZ_KEY_ESCAPE) {
                show_march_panel    = false;
                show_faction_map    = false;
                show_debug_menu     = false;
                show_settings_panel = false;
                show_chronicle      = false;
            } else if (key == 'v' || key == 'V') {
                if (g_montage_bank.count > 0) show_montage = !show_montage;
            } else if (key == 'a' || key == 'A') {
                if (s_mainanm_sheet.pixels) show_mainanm = !show_mainanm;
            } else if (key == 'b' || key == 'B') {
                if (s_haikei_bank.count > 0) show_haikei = !show_haikei;
            } else if (show_haikei && s_haikei_bank.count > 0) {
                if (key == YPHZ_KEY_LEFT || key == '[') {
                    haikei_idx = (haikei_idx - 1 + s_haikei_bank.count) % s_haikei_bank.count;
                } else if (key == YPHZ_KEY_RIGHT || key == ']') {
                    haikei_idx = (haikei_idx + 1) % s_haikei_bank.count;
                }
            } else if (show_montage && g_montage_bank.count > 0) {
                if (key == YPHZ_KEY_LEFT || key == '[') {
                    montage_idx = (montage_idx - 1 + g_montage_bank.count) % g_montage_bank.count;
                } else if (key == YPHZ_KEY_RIGHT || key == ']') {
                    montage_idx = (montage_idx + 1) % g_montage_bank.count;
                }
            }

            // V38A: Mouse click dispatch for March, Debug & Settings modals
            if (in.lbutton_pressed && in.mouse_inside && show_march_panel) {
                int mbtn = hud_march_hit_btn(in.mouse_x, in.mouse_y);
                if (mbtn >= 0) {
                    char mmsg[64];
                    if (turn_march_exec_action(mbtn, &g_scenario, &g_turn, &g_march_corps,
                                               cur_castle, &v37_rng, mmsg, sizeof(mmsg))) {
                        printf("[MARCH] %s\n", mmsg);
                        fmdrv_play_se(&g_fmdrv, (mbtn == 0) ? OPL2_SE_HORN : OPL2_SE_CLICK, g_settings.se_enabled);
                    }
                }
            } else if (in.lbutton_pressed && in.mouse_inside && show_debug_menu) {
                int dbtn = hud_debug_hit_item(in.mouse_x, in.mouse_y);
                if (dbtn >= 0) {
                    debug_sel = dbtn;
                    char dmsg[64];
                    if (hud_debug_exec(dbtn, &g_scenario, &g_turn, &g_settings,
                                       cur_castle, &v37_rng, dmsg, sizeof(dmsg))) {
                        printf("[DEBUG] %s\n", dmsg);
                        event_chronicle_add(&g_chronicle, g_turn.year, g_turn.month, 1, dmsg);
                        fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                    }
                }
            } else if (in.lbutton_pressed && in.mouse_inside && show_settings_panel) {
                int sbtn = hud_settings_hit_item(in.mouse_x, in.mouse_y);
                if (sbtn >= 0) {
                    settings_sel = sbtn;
                    if (hud_settings_toggle(&g_settings, sbtn)) {
                        turn_settings_save(&g_settings, "yphz_settings.ini");
                        fmdrv_play_se(&g_fmdrv, OPL2_SE_CLICK, g_settings.se_enabled);
                    }
                }
            } else
            if (in.lbutton_pressed && in.mouse_inside && !show_dialog &&
                !show_treasure && !show_officer_list && list_mode == 0 &&
                !g_council.visible && !show_montage &&
                hud_kisetsu_hit(in.mouse_x, in.mouse_y, kisetsu_expanded)) {
                kisetsu_expanded = !kisetsu_expanded;
            } else             // 子任务 14: persistent HUD toolbar. It sits below every modal, so
            // clicks are accepted only when no dialogue/panel is open.
            if (in.lbutton_pressed && in.mouse_inside && !show_dialog &&
                !show_treasure && !show_officer_list && list_mode == 0 &&
                !g_council.visible) {
                int hb = hud_toolbar_hit(in.mouse_x, in.mouse_y);
                if (hb >= 0) {
                    ScenarioCastle *hc = &g_scenario.castles[cur_castle];
                    printf("[HUD] button=%s\n", hud_button_ascii(hb));
                    switch (hb) {
                        case HUD_BTN_COUNCIL:
                            if (hc->faction_id != g_turn.player_faction) {
                                show_dialog = true;
                                dlg_custom = true;
                                dlg_officer = -1;
                                snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                                         "\x8e\xa9\x90\xa8\x97\xcd\x82\xcc\x8f\xe9\x82\xcc\x82\xdd"); // 自勢力の城のみ
                            } else {
                                int lord = hc->lord_officer_id;
                                if (lord >= 0 && lord < g_scenario.num_officers) {
                                    cur_officer = lord;
                                    refresh_officer_portrait(
                                        cur_officer, &g_scenario, kao_data,
                                        kao_size, officer_offsets, &cur_kao);
                                }
                                hud_council_open(&g_council);
                                show_castle_card = false;
                                show_cmd_menu = false;
                                printf("[COUNCIL] open castle=%d\n", cur_castle);
                            }
                            break;
                        case HUD_BTN_MAP:
                            map_mode = true;
                            show_castle_card = false;
                            show_cmd_menu = false;
                            break;
                        case HUD_BTN_TREASURE:
                            show_treasure = true;
                            treasure_msg[0] = 0;
                            show_castle_card = false;
                            show_cmd_menu = false;
                            break;
                        case HUD_BTN_ROSTER:
                            roster_count = turn_list_castle_officers(
                                &g_scenario, g_turn.player_faction, cur_castle,
                                roster_ids, MAX_OFFICERS);
                            roster_scroll = 0;
                            roster_select_mode = false;
                            roster_cmd = TURN_CMD_NONE;
                            show_officer_list = true;
                            show_castle_card = false;
                            show_cmd_menu = false;
                            break;
                        case HUD_BTN_SAVE: {
                            bool ok = save_game(save_slot, &g_scenario, &g_turn);
                            printf("[SAVE] %s %s (%zu bytes) hash=0x%08x\n",
                                   ok ? "wrote" : "FAILED", save_slot,
                                   save_snapshot_size(),
                                   save_state_hash(&g_scenario, &g_turn));
                            show_dialog = true;
                            dlg_custom = true;
                            dlg_officer = -1;
                            snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                                     "%s %s\n%.100s", SJIS_SAVE,
                                     ok ? SJIS_DONE : SJIS_FAIL, save_slot);
                            break;
                        }
                        case HUD_BTN_LOAD: {
                            bool ok = load_game(save_slot, &g_scenario, &g_turn);
                            printf("[LOAD] %s %s hash=0x%08x\n",
                                   ok ? "read" : "FAILED", save_slot,
                                   save_state_hash(&g_scenario, &g_turn));
                            show_dialog = true;
                            dlg_custom = true;
                            dlg_officer = -1;
                            snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                                     "%s %s\n%.100s", SJIS_LOAD,
                                     ok ? SJIS_DONE : SJIS_FAIL, save_slot);
                            if (ok) {
                                player_faction = g_turn.player_faction;
                                if (cur_castle < 0 ||
                                    cur_castle >= g_scenario.num_castles) {
                                    cur_castle = 0;
                                }
                                if (cur_officer < 0 ||
                                    cur_officer >= g_scenario.num_officers) {
                                    cur_officer = 0;
                                }
                                refresh_officer_portrait(
                                    cur_officer, &g_scenario, kao_data,
                                    kao_size, officer_offsets, &cur_kao);
                                show_cmd_menu = (g_scenario.castles[cur_castle]
                                                     .faction_id ==
                                                 g_turn.player_faction);
                                update_window_title(cur_officer, use_mask,
                                                    bg_mode, map_mode,
                                                    camera_x, cur_scenario,
                                                    &g_scenario, cur_castle);
                            }
                            break;
                        }
                        case HUD_BTN_GUIDE:
                            hud_guide_open(&g_guide);
                            printf("[GUIDE] open step=0\n");
                            break;
                        case HUD_BTN_TESTBENCH:
                            hud_testbench_open(&g_testbench);
                            printf("[TESTBENCH] open tab=0\n");
                            break;
                        default:
                            break;
                    }
                    goto render_frame;
                }
            }

            const bool modal_open = show_dialog || show_officer_list ||
                                    show_treasure ||
                                    (show_cmd_menu && player_castle);

            if (show_treasure) {
                // ---- 家宝 panel: browse 19 heirlooms, G grants to the lord ----
                int col = treasure_sel % TREASURE_GRID_COLS;
                int row = treasure_sel / TREASURE_GRID_COLS;
                if (key == YPHZ_KEY_LEFT) {
                    col = (col + TREASURE_GRID_COLS - 1) % TREASURE_GRID_COLS;
                } else if (key == YPHZ_KEY_RIGHT) {
                    col = (col + 1) % TREASURE_GRID_COLS;
                } else if (key == YPHZ_KEY_UP) {
                    row = (row + 3) % 4;
                } else if (key == YPHZ_KEY_DOWN) {
                    row = (row + 1) % 4;
                }
                int next = row * TREASURE_GRID_COLS + col;
                if (next >= TREASURE_COUNT) next = TREASURE_COUNT - 1;
                if (next != treasure_sel) {
                    treasure_sel = next;
                    treasure_msg[0] = 0;
                }

                if (in.lbutton_pressed && in.mouse_inside) {
                    int gx = (in.mouse_x - TREASURE_GRID_X) / TREASURE_CELL;
                    int gy = (in.mouse_y - TREASURE_GRID_Y) / TREASURE_CELL;
                    int idx = gy * TREASURE_GRID_COLS + gx;
                    if (gx >= 0 && gx < TREASURE_GRID_COLS && gy >= 0 && gy < 4 &&
                        idx >= 0 && idx < TREASURE_COUNT) {
                        treasure_sel = idx;
                        treasure_msg[0] = 0;
                    }
                }

                if (key == YPHZ_KEY_G) {
                    int lord = -1;
                    bool player_here = false;
                    if (cur_castle >= 0 && cur_castle < g_scenario.num_castles) {
                        lord = g_scenario.castles[cur_castle].lord_officer_id;
                        player_here = (g_scenario.castles[cur_castle].faction_id ==
                                       g_turn.player_faction);
                    }
                    if (!player_here) {
                        snprintf(treasure_msg, sizeof(treasure_msg),
                                 "\x8e\xa9\x90\xa8\x97\xcd\x82\xcc\x8f\xe9\x82\xcc\x82\xdd"); // 自勢力の城のみ
                    } else if (lord < 0) {
                        snprintf(treasure_msg, sizeof(treasure_msg),
                                 "\x8f\xe9\x8e\xe5\x95\x73\x8d\xdd"); // 城主不在
                    } else if (!treasure_owned_by(&g_turn.treasures, treasure_sel,
                                                  g_turn.player_faction)) {
                        snprintf(treasure_msg, sizeof(treasure_msg),
                                 "\x91\xbc\x89\xc6\x82\xcc\x89\xc6\x95\xf3"); // 他家の家宝
                    } else if (treasure_grant(&g_turn.treasures, &g_scenario,
                                              treasure_sel, lord)) {
                        printf("[ITEM] grant item=%d officer=%d\n",
                               treasure_sel, lord);
                        snprintf(treasure_msg, sizeof(treasure_msg),
                                 "\x8e\xf6\x97\x5e\x81\x46%s",
                                 g_scenario.officers[lord].full_name_sjis); // 授与：
                    } else {
                        snprintf(treasure_msg, sizeof(treasure_msg),
                                 "\x8e\xb8\x94\x73"); // 失敗
                    }
                }
            } else if (list_mode != 0) {
                // ---- Castle picker (移動 destinations / 出陣 targets) ----
                int sel = -1;
                if (key >= YPHZ_KEY_1 && key <= YPHZ_KEY_8) {
                    int idx = key - YPHZ_KEY_1;
                    if (idx < list_count) sel = idx;
                }
                if (in.lbutton_pressed && in.mouse_inside) {
                    int h = list_panel_hit(in.mouse_x, in.mouse_y, list_count);
                    if (h >= 0) sel = h;
                }

                if (sel >= 0) {
                    int dest = list_items[sel];
                    if (list_mode == 1) {
                        TurnResult r;
                        turn_move_officer(&g_turn, &g_scenario, cur_castle, dest,
                                          list_actor, &r);
                        printf("[TURN] MOVE castle=%d -> %d officer=%d ok=%d\n",
                               cur_castle, dest, r.officer_id, r.ok ? 1 : 0);
                        show_turn_result(&r, &show_dialog, &dlg_custom, &dlg_officer,
                                         dlg_custom_text, sizeof(dlg_custom_text),
                                         &dlg_kao, &g_scenario, kao_data, kao_size,
                                         officer_offsets);
                        show_cmd_menu = false;
                        update_window_title(cur_officer, use_mask, bg_mode, map_mode,
                                            camera_x, cur_scenario, &g_scenario, cur_castle);
                    } else {
                        if (battle_enter(&g_scenario, cur_castle, dest, list_actor,
                                         kao_data, kao_size, officer_offsets, false)) {
                            if (list_actor >= 0) g_turn.acted[list_actor] = 1;
                            printf("[KASSEN] attack %d -> %d officer=%d\n",
                                   cur_castle, dest, list_actor);
                            show_cmd_menu = false;
                            show_castle_card = false;
                        }
                    }
                    list_mode = 0;
                    list_count = 0;
                    list_actor = -1;
                }
            } else if (show_officer_list) {
                // ---- Officer roster (武将一覧) ----
                int max_scroll = roster_count - ROSTER_ROWS;
                if (max_scroll < 0) max_scroll = 0;

                if (key == YPHZ_KEY_UP) {
                    if (roster_scroll > 0) roster_scroll--;
                } else if (key == YPHZ_KEY_DOWN) {
                    if (roster_scroll < max_scroll) roster_scroll++;
                } else if (in.lbutton_pressed && in.mouse_inside) {
                    int rows_top = ROSTER_Y + ROSTER_ROWS_TOP;
                    int row = (in.mouse_y - rows_top) / ROSTER_ROW_H;
                    if (in.mouse_x >= ROSTER_X && in.mouse_x < ROSTER_X + ROSTER_W &&
                        in.mouse_y >= rows_top &&
                        in.mouse_y < rows_top + ROSTER_ROWS * ROSTER_ROW_H &&
                        row >= 0 && row < ROSTER_ROWS) {
                        int idx = roster_scroll + row;
                        if (idx >= 0 && idx < roster_count) {
                            int oid = roster_ids[idx];
                            if (roster_select_mode) {
                                // Choose the officer who will execute the
                                // pending command.
                                if (!turn_officer_has_acted(&g_turn, oid)) {
                                    if (roster_cmd == TURN_CMD_MOVE) {
                                        int targets[MAX_CASTLE_CONNS];
                                        list_count = turn_list_move_targets(
                                            &g_scenario, cur_castle, player_faction,
                                            targets, MAX_CASTLE_CONNS);
                                        for (int t = 0; t < list_count; t++)
                                            list_items[t] = targets[t];
                                        list_mode = 1;
                                        list_actor = oid;
                                        show_officer_list = false;
                                        roster_select_mode = false;
                                        printf("[TURN] MOVE pick officer=%d targets=%d\n",
                                               oid, list_count);
                                    } else if (roster_cmd == TURN_CMD_ATTACK) {
                                        int targets[MAX_CASTLE_CONNS];
                                        list_count = kassen_list_targets(
                                            &g_scenario, cur_castle, player_faction,
                                            targets, MAX_CASTLE_CONNS);
                                        for (int t = 0; t < list_count; t++)
                                            list_items[t] = targets[t];
                                        list_mode = 2;
                                        list_actor = oid;
                                        show_officer_list = false;
                                        roster_select_mode = false;
                                        printf("[TURN] ATTACK pick officer=%d targets=%d\n",
                                               oid, list_count);
                                    } else {
                                        TurnResult r;
                                        turn_run_command_officer(&g_turn, &g_scenario,
                                                                 cur_castle, roster_cmd,
                                                                 oid, &r);
                                        printf("[TURN] %s castle=%d officer=%d ok=%d "
                                               "gold=%+d rice=%+d troops=%+d morale=%+d def=%+d\n",
                                               turn_cmd_ascii(roster_cmd), cur_castle,
                                               r.officer_id, r.ok ? 1 : 0,
                                               r.d_gold, r.d_rice, r.d_troops,
                                               r.d_morale, r.d_defense);
                                        show_turn_result(&r, &show_dialog, &dlg_custom,
                                                         &dlg_officer, dlg_custom_text,
                                                         sizeof(dlg_custom_text), &dlg_kao,
                                                         &g_scenario, kao_data, kao_size,
                                                         officer_offsets);
                                        show_officer_list = false;
                                        roster_select_mode = false;
                                        roster_cmd = TURN_CMD_NONE;
                                        update_window_title(cur_officer, use_mask, bg_mode,
                                                            map_mode, camera_x, cur_scenario,
                                                            &g_scenario, cur_castle);
                                    }
                                }
                            } else {
                                const ScenarioOfficer *o = &g_scenario.officers[oid];
                                TreasureBonus eff =
                                    treasure_officer_bonus(&g_turn.treasures, oid);
                                char tre_line[192];
                                if (treasure_names_for_officer(&g_turn.treasures, oid,
                                                               tre_line,
                                                               sizeof(tre_line)) <= 0) {
                                    snprintf(tre_line, sizeof(tre_line), "\x82\xc8\x82\xb5"); // なし
                                }
                                dlg_custom = true;
                                dlg_officer = oid;
                                snprintf(dlg_custom_text, sizeof(dlg_custom_text),
                                         "%s\n"
                                         "\x93\x9d\x97\xa6 %d(+%d)  \x95\x90\x97\xcd %d(+%d)  \x92\x6d\x96\x64 %d(+%d)\n"
                                         "\x90\xad\x8e\xa1 %d  \x92\x89\x90\xbd %d  \x95\xba\x97\xcd %d\n"
                                         "\x89\xc6\x95\xf3 %s",
                                         o->full_name_sjis,
                                         o->lead, eff.lead, o->war, eff.war,
                                         o->intel, eff.intel,
                                         o->politics, o->loyalty, o->troops,
                                         tre_line);
                                decode_officer_portrait(oid, &g_scenario, kao_data, kao_size,
                                                        officer_offsets, &dlg_kao);
                                show_dialog = true;
                                show_officer_list = false;
                            }
                        }
                    }
                }
            } else if (show_dialog) {
                // Dialogue dismissal is handled centrally by ESC / right-click.
            } else if (show_cmd_menu && player_castle) {
                // ---- Castle command menu (指令) ----
                int sel = -1;
                if (key >= YPHZ_KEY_1 && key <= YPHZ_KEY_7) {
                    sel = key - YPHZ_KEY_1;
                }
                if (in.lbutton_pressed && in.mouse_inside) {
                    int h = cmd_menu_hit(in.mouse_x, in.mouse_y);
                    if (h >= 0) sel = h;
                }

                if (sel >= 0) {
                    TurnCommand cmd = (TurnCommand)(TURN_CMD_DEVELOP + sel);
                    if (cmd == TURN_CMD_OFFICERS) {
                        // Roster view-only (no action consumed).
                        roster_count = turn_list_castle_officers(
                            &g_scenario, player_faction, cur_castle,
                            roster_ids, MAX_OFFICERS);
                        roster_scroll = 0;
                        roster_select_mode = false;
                        roster_cmd = TURN_CMD_NONE;
                        show_officer_list = true;
                        show_cmd_menu = false;
                    } else if (cmd == TURN_CMD_END) {
                        TurnResult r;
                        turn_run_command(&g_turn, &g_scenario, cur_castle, cmd, &r);
                        printf("[TURN] %s castle=%d ok=%d gold=%+d rice=%+d\n",
                               turn_cmd_ascii(cmd), cur_castle, r.ok ? 1 : 0,
                               r.d_gold, r.d_rice);

                        // Non-player clans take their month (子任务 7).
                        ai_run_turn(&g_turn, &g_scenario, &ai_report);
                        print_ai_report(&ai_report);
                        pending_idx = 0;
                        printf("[AI] date=%d/%d domestic=%d attacks=%d "
                               "captures=%d pending=%d\n",
                               g_turn.year, g_turn.month, ai_report.domestic,
                               ai_report.attacks, ai_report.captures,
                               ai_report.pending_count);

                        // Historical event keyed to the new calendar month.
                        g_queued_event = event_match_date(g_turn.year, g_turn.month);

                        char ai_sum[256];
                        build_ai_summary(&ai_report, ai_sum, sizeof(ai_sum));
                        char combined[TURN_TEXT_MAX + 320];
                        snprintf(combined, sizeof(combined), "%s\n%s",
                                 r.text, ai_sum);

                        show_dialog = true;
                        dlg_custom = true;
                        dlg_officer = -1;
                        snprintf(dlg_custom_text, sizeof(dlg_custom_text), "%.*s",
                                 (int)sizeof(dlg_custom_text) - 1, combined);
                        show_cmd_menu = false;
                        update_window_title(cur_officer, use_mask, bg_mode, map_mode,
                                            camera_x, cur_scenario, &g_scenario, cur_castle);
                    } else {
                        // DEVELOP / RECRUIT / TAX: pick the acting officer first.
                        roster_count = turn_list_castle_officers(
                            &g_scenario, player_faction, cur_castle,
                            roster_ids, MAX_OFFICERS);
                        roster_scroll = 0;
                        roster_select_mode = true;
                        roster_cmd = cmd;
                        show_officer_list = true;
                        show_cmd_menu = false;
                    }
                }
            } else {
                // Scenario hot-switching: 1, 2, 3, 4
                if (key >= YPHZ_KEY_1 && key <= YPHZ_KEY_4) {
                    cur_scenario = key - YPHZ_KEY_1;
                    scenario_load(snd_path, cur_scenario, &g_scenario);
                    turn_init(&g_turn, &g_scenario, player_faction);
                    refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                }
                // Castle selection: [ and ]
                else if (key == YPHZ_KEY_LEFTBRACKET) {
                    cur_castle = (cur_castle - 1 + MAX_CASTLES) % MAX_CASTLES;
                    camera_x = clamp_camera_x(g_scenario.castles[cur_castle].map_x - 320, map_w);
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                } else if (key == YPHZ_KEY_RIGHTBRACKET) {
                    cur_castle = (cur_castle + 1) % MAX_CASTLES;
                    camera_x = clamp_camera_x(g_scenario.castles[cur_castle].map_x - 320, map_w);
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                }
                // Inspect Castle Lord in Officer Mode: O or ENTER
                else if (key == YPHZ_KEY_O || key == YPHZ_KEY_ENTER) {
                    ScenarioCastle *sel = &g_scenario.castles[cur_castle];
                    if (sel->lord_officer_id >= 0 && sel->lord_officer_id < g_scenario.num_officers) {
                        cur_officer = sel->lord_officer_id;
                        map_mode = false;
                        show_cmd_menu = false;
                        show_officer_list = false;
                        refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                        update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                    }
                }
                // Toggle Castle Details Card: C or SPACE
                else if (key == YPHZ_KEY_C || key == YPHZ_KEY_SPACE) {
                    show_castle_card = !show_castle_card;
                    show_officer_list = false;
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                }
                // Jump to major strategic headquarters: TAB
                else if (key == YPHZ_KEY_TAB) {
                    static const int major_castles[] = {0, 6, 16, 17, 25, 30, 38};
                    static int m_idx = 0;
                    m_idx = (m_idx + 1) % 7;
                    cur_castle = major_castles[m_idx];
                    camera_x = clamp_camera_x(g_scenario.castles[cur_castle].map_x - 320, map_w);
                    show_cmd_menu = show_castle_card &&
                        (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                }
                // Message.gp dialogue box: T opens it, further presses advance
                else if (key == YPHZ_KEY_T) {
                    int n = message_string_count(&g_messages, msg_entry);
                    if (!show_dialog) {
                        show_dialog = true;
                    } else if (n > 0) {
                        cur_msg = (cur_msg + 1) % n;
                    }
                }
                // Smooth manual camera scroll (keyboard)
                else if (key == YPHZ_KEY_LEFT || key == YPHZ_KEY_A) {
                    camera_x = clamp_camera_x(camera_x - 40, map_w);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                } else if (key == YPHZ_KEY_RIGHT || key == YPHZ_KEY_D) {
                    camera_x = clamp_camera_x(camera_x + 40, map_w);
                    update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                }
            }

            // Map mouse interaction is disabled while a modal panel is up.
            if (!modal_open) {
                // --- Mouse: edge auto-scroll ---
                if (in.mouse_inside && !in.synthetic) {
                    if (in.mouse_x < EDGE_SCROLL_MARGIN) {
                        camera_x = clamp_camera_x(camera_x - EDGE_SCROLL_STEP, map_w);
                    } else if (in.mouse_x >= PC98_WIDTH - EDGE_SCROLL_MARGIN) {
                        camera_x = clamp_camera_x(camera_x + EDGE_SCROLL_STEP, map_w);
                    }
                }

                // --- Mouse: click a castle to select it; empty space starts a drag ---
                if (in.lbutton_pressed) {
                    int hit = in.mouse_inside
                                  ? map_castle_hit_test(&g_scenario, camera_x, in.mouse_x, in.mouse_y)
                                  : -1;
                    if (hit >= 0) {
                        cur_castle = hit;
                        show_castle_card = true;
                        show_officer_list = false;
                        show_cmd_menu =
                            (g_scenario.castles[cur_castle].faction_id == g_turn.player_faction);
                        update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
                    } else {
                        dragging = true;
                    }
                }
                if (!in.lbutton_down) {
                    dragging = false;
                } else if (dragging) {
                    // Drag pans the panorama: the terrain follows the pointer.
                    camera_x = clamp_camera_x(camera_x - in.mouse_dx, map_w);
                }
            }
        } else {
            // Officer Showcase Controls: Full 401 Officer Database
            if (key == YPHZ_KEY_RIGHT) {
                cur_officer = (cur_officer + 1) % g_scenario.num_officers;
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_LEFT) {
                cur_officer = (cur_officer - 1 + g_scenario.num_officers) % g_scenario.num_officers;
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_DOWN) {
                cur_officer = (cur_officer + 10) % g_scenario.num_officers;
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_UP) {
                cur_officer = (cur_officer - 10 + g_scenario.num_officers) % g_scenario.num_officers;
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_F) {
                // Jump to next historical officer with dedicated portrait
                int next_off = cur_officer;
                for (int step = 1; step < g_scenario.num_officers; step++) {
                    int check = (cur_officer + step) % g_scenario.num_officers;
                    if (g_scenario.officers[check].face_id >= 0) {
                        next_off = check;
                        break;
                    }
                }
                cur_officer = next_off;
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key >= YPHZ_KEY_1 && key <= YPHZ_KEY_4) {
                cur_scenario = key - YPHZ_KEY_1;
                scenario_load(snd_path, cur_scenario, &g_scenario);
                refresh_officer_portrait(cur_officer, &g_scenario, kao_data, kao_size, officer_offsets, &cur_kao);
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_SPACE) {
                use_mask = !use_mask;
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            } else if (key == YPHZ_KEY_TAB) {
                bg_mode = (bg_mode + 1) % 3;
                update_window_title(cur_officer, use_mask, bg_mode, map_mode, camera_x, cur_scenario, &g_scenario, cur_castle);
            }
        }

        // --- Render Frame ---
    render_frame:
        hal_video_clear(0);

        if (g_movie.active) {
            // 子任务 14/15: Opendat/Enddat animation player.
            movie_render(&g_movie);
        } else if (opening_active(&g_opening)) {
            // 子任务 8: title / scenario / daimyo screens.
            opening_render(&g_opening, &g_scenario, kao_data, kao_size,
                           officer_offsets);
        } else if (preview_mode && preview_raw_img.pixels) {
            // Standalone raw 4-plane sheet/tile viewer (--preview-raw).
            draw_centered_image(&preview_raw_img);
            char cap[128];
            char raw_name[64];
            snprintf(raw_name, sizeof(raw_name), "%s",
                     preview_raw_name ? preview_raw_name : "?");
            ascii_upper(raw_name);
            snprintf(cap, sizeof(cap), "RAW %s  %dx%d  4-PLANE  PAL %s#%d",
                     raw_name, preview_raw_img.width, preview_raw_img.height,
                     palette_lose ? "LOSE" : "MAIN", palette_bank);
            hal_video_fill_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 7);
            hal_video_draw_text_sjis(16, PC98_HEIGHT - 18, cap, 7);
        } else if (preview_mode) {
            // Standalone NPK016 block viewer (--preview-npk).
            draw_centered_image(&preview_img);
            char cap[128];
            char npk_name[64];
            snprintf(npk_name, sizeof(npk_name), "%s",
                     preview_npk_name ? preview_npk_name : "?");
            ascii_upper(npk_name);
            snprintf(cap, sizeof(cap), "NPK %s  BLOCK %d/%d  %dx%d  PAL %s#%d",
                     npk_name, preview_npk_index, preview_pack.count,
                     preview_img.width, preview_img.height,
                     palette_lose ? "LOSE" : "MAIN", palette_bank);
            hal_video_fill_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, PC98_HEIGHT - 20, PC98_WIDTH, 20, 7);
            hal_video_draw_text_sjis(16, PC98_HEIGHT - 18, cap, 7);
        } else if (gallery_mode) {
            // In-game NPK gallery (L) / heirloom icons (I).
            draw_centered_image(&gallery_img);
            draw_gallery_overlay(gallery_pack, gallery_block, gallery_npk.count,
                                 gallery_img.width, gallery_img.height);
        } else if (g_ending_mode) {
            render_ending(&g_scenario, &g_turn);
        } else if (g_event_mode) {
            // 歴史絵巻 (Mainevt.gp CG + Message.gp narration).
            render_event();
        } else if (g_council.visible) {
            // 子任务 15: 政庁/評定 council chamber (Maincmd2.gp).
            hud_council_render(&g_council, &g_scenario, &g_turn, cur_castle,
                               &bg_palace, &cur_kao);
        } else if (g_battle_mode) {
            // 合戦 (Hkeshiki.gp background + portraits + commands).
            render_battle(&g_scenario);
        } else if (map_mode && japan_map_pixels) {
            // ===============================================================
            // Strategic Map Mode (1696x360 Full Japan Seamless Panorama)
            // ===============================================================
            hal_video_blit_indexed(0, 20, PC98_WIDTH, 360, japan_map_pixels + camera_x, map_w);

            // 子任务 9: draw the 39-castle road network beneath the flags.
            draw_map_roads(&g_scenario, camera_x, show_roads,
                           (list_mode != 0 ? cur_castle : -1),
                           list_items, list_count);

            // Draw faction flags over all visible castles
            for (int i = 0; i < g_scenario.num_castles; i++) {
                ScenarioCastle *cs = &g_scenario.castles[i];
                if (cs->map_x >= camera_x && cs->map_x < camera_x + PC98_WIDTH) {
                    int sx = cs->map_x - camera_x;
                    int sy = cs->map_y + 20;
                    const FactionDef *fac = scenario_get_faction(cs->faction_id);
                    // Flag pole
                    for (int h = 0; h < 14; h++) {
                        hal_video_draw_pixel(sx, sy - 16 + h, 7);
                    }
                    // Flag pennant (12x8 colored rectangle with white outline)
                    hal_video_fill_rect(sx + 1, sy - 16, 12, 8, fac->flag_color);
                    hal_video_draw_rect(sx + 1, sy - 16, 12, 8, 7);
                }
            }

            // Draw animated gold reticle for currently selected castle
            ScenarioCastle *sel = &g_scenario.castles[cur_castle];
            if (sel->map_x >= camera_x && sel->map_x < camera_x + PC98_WIDTH) {
                int sx = sel->map_x - camera_x;
                int sy = sel->map_y + 20;
                int anim_color = (frame_count / 15) % 2 ? 6 : 7;
                hal_video_draw_rect(sx - 16, sy - 12, 32, 24, anim_color);
                hal_video_draw_pixel(sx - 17, sy - 13, 7);
                hal_video_draw_pixel(sx + 16, sy - 13, 7);
                hal_video_draw_pixel(sx - 17, sy + 12, 7);
                hal_video_draw_pixel(sx + 16, sy + 12, 7);
            }

            // Top Status Bar (Color 1 Navy Blue)
            hal_video_fill_rect(0, 0, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, 0, PC98_WIDTH, 20, 7);
            if (g_scenario.title_sjis) {
                hal_video_draw_text_sjis(16, 2, g_scenario.title_sjis, 7);
            }
            // Current calendar (kept in sync by turn_end()).
            char date_str[64];
            snprintf(date_str, sizeof(date_str), "%d\x94\x4e%d\x8c\x8e",
                     g_turn.year, g_turn.month);
            hal_video_draw_text_sjis(320, 2, date_str, 6);
            hal_video_draw_text_sjis(400, 2, "\x81\x6d\x31\x2d\x34\x3a\x8c\x80\x96\x7b\x20\x43\x3a\x8f\xda\x8f\xee\x20\x81\x6d\x81\x6e\x3a\x8a\xb7\x8f\xe9\x20\x4d\x3a\x95\x90\x8f\xab\x81\x6e", 6); // ［1-4:劇本 C:詳情 ［］:換城 M:武将］

            // Bottom Status Bar
            hal_video_fill_rect(0, 380, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, 380, PC98_WIDTH, 20, 7);
            
            // Format quick bottom bar info
            const FactionDef *fac = scenario_get_faction(sel->faction_id);
            const char *lord_name = (sel->lord_officer_id >= 0 && sel->lord_officer_id < g_scenario.num_officers) ?
                                    g_scenario.officers[sel->lord_officer_id].full_name_sjis : "\x81\x69\x96\xb3\x81\x6a";
            char bot_str[160];
            snprintf(bot_str, sizeof(bot_str),
                     "\x81\x79%s\x81\x7a %s(%s) \x8f\xe9\x8e\xe5\x81\x46%s  \x95\xba\x97\xcd\x81\x46%5d  \x90\xce\x8d\x82\x81\x46%5d  \x8a\x58\x93\xb9\x81\x46%d\x89\xd3\x8f\x8a",
                     sel->name_sjis, fac->name_sjis, fac->flag_sjis, lord_name, sel->troops, sel->rice, sel->num_conns);
            hal_video_draw_text_sjis(16, 382, bot_str, 7);

            // V20: Seasonal Kisetsu.gp HUD panel on strategic map
            hud_kisetsu_render_panel(&g_kisetsu_bank, g_turn.month, kisetsu_expanded);

            // 子任务 14: persistent clickable HUD toolbar (with Maincmd.gp icons).
            int hud_hover = in.mouse_inside
                                ? hud_toolbar_hit(in.mouse_x, in.mouse_y) : -1;
            hud_toolbar_render(hud_hover);

            // Castle Detail Card Modal Overlay (hidden while the 移動/出陣
            // picker is open so the highlighted road lanes stay visible).
            if (show_castle_card && list_mode == 0) {
                bool card_player = (sel->faction_id == g_turn.player_faction);
                int cx = card_player ? 52 : 70;
                int cy = 40;
                int cw = card_player ? 436 : 500;
                int ch = 310;
                hal_video_fill_rect(cx, cy, cw, ch, 1);      // Navy background
                hal_video_draw_rect(cx, cy, cw, ch, 6);      // Gold outer
                hal_video_draw_rect(cx + 2, cy + 2, cw - 4, ch - 4, 7); // White inner

                // Header: 【城池詳報】 城名（管轄地区）
                char hdr[128];
                const char *circ_name = scenario_get_circuit_name(sel->circuit_id);
                snprintf(hdr, sizeof(hdr), "\x81\x79\x8f\xe9\x92\x72\x8f\xda\x95\xf1\x81\x7a %s \x81\x69%s\x81\x6a",
                         sel->name_sjis, circ_name);
                hal_video_draw_text_sjis(cx + 16, cy + 12, hdr, 6);

                // V22: Castle backdrop from Haikei.gp (128x96 3-plane)
                if (s_haikei_bank.count > 0) {
                    const RawSprite *hb = &s_haikei_bank.tiles[cur_castle % s_haikei_bank.count];
                    if (hb->pixels && hb->width == 128 && hb->height == 96) {
                        int bx = cx + cw - 140;
                        int by = cy + ch - 108;
                        hal_video_draw_rect(bx - 1, by - 1, 130, 98, 6);
                        hal_video_blit_indexed(bx, by, 128, 96, hb->pixels, 128);
                    }
                }

                // Row 1: 支配勢力
                char row1[128];
                snprintf(row1, sizeof(row1), "\x8e\x78\x94\x7a\x81\x46%s \x81\x69%s\x81\x6a",
                         fac->name_sjis, fac->flag_sjis);
                hal_video_draw_text_sjis(cx + 16, cy + 38, row1, 7);

                // Row 2: 城主太守
                char row2[128];
                if (sel->lord_officer_id >= 0 && sel->lord_officer_id < g_scenario.num_officers) {
                    ScenarioOfficer *lord = &g_scenario.officers[sel->lord_officer_id];
                    snprintf(row2, sizeof(row2), "\x8f\xe9\x8e\xe5\x81\x46%s \x81\x69\x93\x9d\x97\xa6\x81\x46%2d \x95\x90\x97\xcd\x81\x46%2d \x92\x6d\x96\x64\x81\x46%2d\x81\x6a",
                             lord->full_name_sjis, lord->lead, lord->war, lord->intel);
                } else {
                    snprintf(row2, sizeof(row2), "\x8f\xe9\x8e\xe5\x81\x46\x81\x69\x96\xb3\x81\x6a");
                }
                hal_video_draw_text_sjis(cx + 16, cy + 62, row2, 7);

                // Divider 1
                hal_video_draw_rect(cx + 14, cy + 86, cw - 28, 1, 7);

                // Row 3: 兵力 / 城防御
                char row3[128];
                snprintf(row3, sizeof(row3), "\x95\xba\x97\xcd\x81\x46%5d           \x96\x68\x8c\xe4\x81\x46%4d",
                         sel->troops, sel->defense);
                hal_video_draw_text_sjis(cx + 16, cy + 96, row3, 7);

                // Row 4: 士気 / 訓練
                char row4[128];
                snprintf(row4, sizeof(row4), "\x8e\x6d\x8b\x43\x81\x46%3d             \x8c\x50\x97\xfb\x81\x46%3d",
                         sel->morale, sel->training);
                hal_video_draw_text_sjis(cx + 16, cy + 120, row4, 7);

                // Row 5: 石高 / 兵糧
                char row5[128];
                snprintf(row5, sizeof(row5), "\x90\xce\x8d\x82\x81\x46%5d           \x95\xba\x97\xc6\x81\x46%5d",
                         sel->rice, sel->gold);
                hal_video_draw_text_sjis(cx + 16, cy + 144, row5, 7);

                // Divider 2
                hal_video_draw_rect(cx + 14, cy + 168, cw - 28, 1, 7);

                // Row 6: 街道接続 (Connected Castles list)
                hal_video_draw_text_sjis(cx + 16, cy + 178, "\x8a\x58\x93\xb9\x90\xda\x91\xb1\x81\x46", 6); // 街道接続：
                
                char conn_line1[256] = {0};
                char conn_line2[256] = {0};
                for (int c_idx = 0; c_idx < sel->num_conns; c_idx++) {
                    int neighbor_id = sel->conns[c_idx];
                    if (neighbor_id >= 0 && neighbor_id < g_scenario.num_castles) {
                        const char *c_name = g_scenario.castles[neighbor_id].name_sjis;
                        if (c_idx < 4) {
                            if (conn_line1[0]) strncat(conn_line1, " \x81\x45 ", sizeof(conn_line1)-1);
                            strncat(conn_line1, c_name, sizeof(conn_line1)-1);
                        } else {
                            if (conn_line2[0]) strncat(conn_line2, " \x81\x45 ", sizeof(conn_line2)-1);
                            strncat(conn_line2, c_name, sizeof(conn_line2)-1);
                        }
                    }
                }
                hal_video_draw_text_sjis(cx + 32, cy + 202, conn_line1, 7);
                if (conn_line2[0]) {
                    hal_video_draw_text_sjis(cx + 32, cy + 224, conn_line2, 7);
                }

                // Footer hint
                if (card_player) {
                    hal_video_draw_text_sjis(cx + 16, cy + 276,
                        "\x81\x6d\x31\x2d\x37\x81\x46\x8e\x77\x97\xdf\x20\x20\x45\x53\x43\x81\x46\x96\xdf\x82\xe9\x81\x6e",
                        6); // ［1-7:指令  ESC:戻る］
                } else {
                    hal_video_draw_text_sjis(cx + 16, cy + 276,
                        "\x81\x6d\x88\xc2\x20\x43\x20\x8c\xae\x95\xc2\x20\x20\x20\x81\x6d\x20\x81\x6e\x90\xd8\x91\xd6\x8f\xe9\x92\x72\x20\x20\x20\x31\x2d\x34\x90\xd8\x91\xd6\x8c\x80\x96\x7b\x81\x6e",
                        6); // ［按 C 鍵閉   ［ ］切替城池   1-4切替劇本］
                }

                // Command menu beside the card (player-owned castles only).
                if (card_player && show_cmd_menu) {
                    int hover = in.mouse_inside
                                    ? cmd_menu_hit(in.mouse_x, in.mouse_y) : -1;
                    draw_command_menu(hover);
                }
            }

            // Officer roster modal overlays the card.
            if (show_officer_list) {
                draw_officer_roster(&g_scenario, &g_turn, roster_ids,
                                    roster_count, roster_scroll,
                                    roster_select_mode ? turn_command_name(roster_cmd)
                                                       : SJIS_ROSTER);
            }

            // 移動 / 出陣 castle picker overlays the card.
            if (list_mode != 0) {
                int rows = list_count;
                int h = (LIST_TOP - LIST_Y) + rows * LIST_ROW_H + 12;
                if (h < 60) h = 60;
                hal_video_fill_rect(LIST_X, LIST_Y, LIST_W, h, 1);
                hal_video_draw_rect(LIST_X, LIST_Y, LIST_W, h, 6);
                hal_video_draw_rect(LIST_X + 2, LIST_Y + 2, LIST_W - 4, h - 4, 7);
                const char *title = (list_mode == 1) ? "\x88\xda\x93\xae"
                                                     : "\x8f\x6f\x90\x77";
                hal_video_draw_text_sjis(LIST_X + 10, LIST_Y + 6, title, 6);

                int hover = in.mouse_inside
                                ? list_panel_hit(in.mouse_x, in.mouse_y, list_count)
                                : -1;
                if (rows == 0) {
                    hal_video_draw_text_sjis(LIST_X + 10, LIST_TOP,
                        "\x97\xd7\x90\xda\x8f\xe9\x82\xc8\x82\xb5", 3); // 隣接城なし
                }
                for (int i = 0; i < rows; i++) {
                    int cs = list_items[i];
                    int ry = LIST_TOP + i * LIST_ROW_H;
                    bool hl = (i == hover);
                    if (hl) {
                        hal_video_fill_rect(LIST_X + 4, ry - 2, LIST_W - 8,
                                            LIST_ROW_H - 2, 5);
                    }
                    char line[96];
                    snprintf(line, sizeof(line), "%d %s  \x95\xba\x97\xcd %d",
                             i + 1, g_scenario.castles[cs].name_sjis,
                             g_scenario.castles[cs].troops);
                    hal_video_draw_text_sjis(LIST_X + 10, ry, line, hl ? 0 : 7);
                }
            }

            // 子任务 9: 家宝 (heirloom) panel overlays everything on the map.
            if (show_treasure) {
                draw_treasure_panel(&g_turn.treasures, treasure_sel, treasure_msg);
            }

        } else {
            // ===============================================================
            // Officer Showcase Mode: Full 401 Historical Officers from Scenario
            // ===============================================================
            if (bg_mode == 1 && bg_palace.pixels) {
                hal_video_blit_indexed(0, 0, bg_palace.width, bg_palace.height, bg_palace.pixels, bg_palace.width);
            } else if (bg_mode == 2 && bg_hik.pixels) {
                int bg_x = (PC98_WIDTH - bg_hik.width) / 2;
                int bg_y = 40;
                hal_video_blit_indexed(bg_x, bg_y, bg_hik.width, bg_hik.height, bg_hik.pixels, bg_hik.width);
                hal_video_draw_rect(bg_x - 1, bg_y - 1, bg_hik.width + 2, bg_hik.height + 2, 7);
            }

            const ScenarioOfficer *off = &g_scenario.officers[cur_officer];
            int fid = off->face_id;
            int use_fid = (fid >= 0 && fid < 90) ? fid : (off->id % 15) + 40;
            bool is_npc = (use_fid >= 80 && use_fid <= 88);
            int frame_w = is_npc ? 64 : 128;
            int frame_h = is_npc ? 80 : 160;
            int card_x = 36;
            int card_y = 36;

            hal_video_fill_rect(card_x - 4, card_y - 4, frame_w + 8, frame_h + 8, 1);
            hal_video_draw_rect(card_x - 4, card_y - 4, frame_w + 8, frame_h + 8, 6);
            hal_video_draw_rect(card_x - 2, card_y - 2, frame_w + 4, frame_h + 4, 7);

            if (cur_kao.pixels) {
                if (use_mask && cur_kao.mask) {
                    hal_video_blit_masked(card_x, card_y, frame_w, frame_h, cur_kao.pixels, cur_kao.mask, cur_kao.width);
                } else {
                    hal_video_blit_indexed(card_x, card_y, frame_w, frame_h, cur_kao.pixels, cur_kao.width);
                }
            }

            // Portrait label under image
            char kao_tag[64];
            if (fid >= 0) {
                snprintf(kao_tag, sizeof(kao_tag), "\x81\x79\x90\xea\x97\x70\x97\xa7\x8a\x47\x20\x23%02d\x81\x7a", fid); // 【専用立絵 #xx】
                hal_video_draw_text_sjis(card_x, card_y + frame_h + 10, kao_tag, 6);
            } else {
                snprintf(kao_tag, sizeof(kao_tag), "\x81\x79\x94\xc4\x97\x70\x97\xa7\x8a\x47\x20\x23%02d\x81\x7a", use_fid); // 【汎用立絵 #xx】
                hal_video_draw_text_sjis(card_x, card_y + frame_h + 10, kao_tag, 3);
            }

            int info_x = 184;
            int info_y = card_y;
            int info_w = PC98_WIDTH - info_x - 30; // ~426 px wide
            int info_h = 280;

            hal_video_fill_rect(info_x, info_y, info_w, info_h, 1); // Navy Blue
            hal_video_draw_rect(info_x, info_y, info_w, info_h, 6); // Gold border
            hal_video_draw_rect(info_x + 2, info_y + 2, info_w - 4, info_h - 4, 7); // White inner

            // 1. Officer Full Name & Kana & ID
            char name_line[128];
            snprintf(name_line, sizeof(name_line), "%s \x81\x69%s %s\x81\x6a",
                     off->full_name_sjis, off->family_kana, off->given_kana);
            hal_video_draw_text_sjis(info_x + 16, info_y + 12, name_line, 7);

            char id_tag[32];
            snprintf(id_tag, sizeof(id_tag), "No.%03d", cur_officer + 1);
            hal_video_draw_text_sjis(info_x + info_w - 76, info_y + 12, id_tag, 6);

            // 2. Faction & Location
            const FactionDef *fac = scenario_get_faction(off->faction_id);
            const char *c_name = (off->castle_id >= 0 && off->castle_id < MAX_CASTLES) ?
                                  g_scenario.castles[off->castle_id].name_sjis : "\x81\x69\x96\xec\x95\xfa\x81\x6a";
            bool is_lord = (off->castle_id >= 0 && g_scenario.castles[off->castle_id].lord_officer_id == off->id);
            char fac_line[128];
            snprintf(fac_line, sizeof(fac_line), "\x90\xa8\x97\xcd\x81\x46%s(%s)  \x8f\x8a\x8d\xdd\x81\x46%s%s",
                     (off->faction_id >= 0) ? fac->name_sjis : "\x96\xb3\x8f\x8a\x91\xae",
                     (off->faction_id >= 0) ? fac->flag_sjis : "\x96\xb3",
                     c_name, is_lord ? " \x81\x79\x8f\xe9\x8e\xe5\x81\x7a" : "");
            hal_video_draw_text_sjis(info_x + 16, info_y + 38, fac_line, (off->faction_id >= 0) ? fac->flag_color : 7);

            // Divider line
            hal_video_draw_rect(info_x + 14, info_y + 64, info_w - 28, 1, 7);

            // 3. Age, Loyalty, Troops
            char stat_line1[128];
            snprintf(stat_line1, sizeof(stat_line1),
                     "\x94\x4e\x97\xee\x81\x46%2d \x8d\xce    \x92\x89\x90\xdf\x81\x46%3d    \x95\xba\x90\x94\x81\x46%5d",
                     off->age, off->loyalty, off->troops);
            hal_video_draw_text_sjis(info_x + 16, info_y + 74, stat_line1, 6);

            // 4. Martial & Cultural Attributes: 武力 / 知才 / 優雅 / 弓術
            char stat_line2[128];
            snprintf(stat_line2, sizeof(stat_line2),
                     "\x95\x90\x97\xcd\x81\x46%2d   \x92\x6d\x8d\xcb\x81\x46%2d   \x97\x44\x89\xeb\x81\x46%2d   \x8b\x7c\x8f\x70\x81\x46%2d",
                     off->war, off->intel, off->politics, off->charm);
            hal_video_draw_text_sjis(info_x + 16, info_y + 102, stat_line2, 7);

            // 5. Drill & Rank
            const char *rank_name = "\x8e\x98\x81\x45\x8c\x52\x8e\x6d"; // 侍・軍士
            if (off->id == 0 || off->id == 20 || off->id == 45 || off->id == 78 || off->id == 5) {
                rank_name = "\x93\x8f\x97\xc0\x81\x45\x91\xe5\x96\xbc"; // 棟梁・大名
            } else if (is_lord) {
                rank_name = "\x91\xe5\x8f\xab\x81\x45\x91\xe3\x8a\xaf"; // 大将・代官
            } else if (off->faction_id < 0) {
                rank_name = "\x98\x51\x90\x6c\x81\x45\x8d\xdd\x96\xec"; // 浪人・在野
            }
            char stat_line3[128];
            (void)rank_name;
            char sk_buf[32];
            hud_format_officer_skills_ascii(off->skill_bits, sk_buf, sizeof(sk_buf));
            snprintf(stat_line3, sizeof(stat_line3),
                     "\x95\xba\x8e\xbf\x81\x46%2d  ST:%d  EL:%d  SK:%s  [%s]",
                     off->lead, off->stamina, off->elegance, sk_buf,
                     scenario_status_name(off->status));
            hal_video_draw_text_sjis(info_x + 16, info_y + 130, stat_line3, 7);

            // Divider line
            hal_video_draw_rect(info_x + 14, info_y + 158, info_w - 28, 1, 7);

            // 6. Current Scenario
            char sc_hdr[128];
            snprintf(sc_hdr, sizeof(sc_hdr), "\x81\x79\x8c\x80\x96\x7b%d\x81\x7a %s",
                     cur_scenario + 1, g_scenario.title_sjis);
            hal_video_draw_text_sjis(info_x + 16, info_y + 170, sc_hdr, 6);

            // 7. Navigation hints
            hal_video_draw_text_sjis(info_x + 16, info_y + 200,
                "\x81\x6d\x8d\xb6\x89\x45\x81\x46\x90\xd8\x8a\xb7\x95\x90\x8f\xab\x20\x20\x20\x8f\xe3\x89\xba\x81\x46\x81\x7d\x31\x30\x20\x20\x20\x46\x81\x46\x96\xbc\x8f\xab\x81\x6e", 7);
            hal_video_draw_text_sjis(info_x + 16, info_y + 228,
                "\x81\x6d\x31\x2d\x34\x81\x46\x90\xd8\x8a\xb7\x8c\x80\x96\x7b\x20\x20\x20\x4d\x81\x46\x91\xe5\x92\x6e\x90\x7d\x20\x20\x20\x54\x41\x42\x81\x46\x8a\xb7\x8c\x69\x81\x6e", 6);

            // Top Banner
            hal_video_fill_rect(0, 0, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, 0, PC98_WIDTH, 20, 7);
            hal_video_draw_text_sjis(16, 2, "\x81\x73\x8c\xb9\x95\xbd\x8d\x87\x90\xed\x81\x74\x20\x91\x53\x8e\x6c\x95\x53\x88\xea\x96\xbc\x95\x90\x8f\xab\x96\xbc\x8a\xd3", 7);
            char top_right[64];
            snprintf(top_right, sizeof(top_right), "\x81\x6d%d\x94\x4e%d\x8c\x8e\x20\x4d\x81\x46\x91\xe5\x92\x6e\x90\x7d\x81\x6e", g_scenario.year, g_scenario.month);
            hal_video_draw_text_sjis(450, 2, top_right, 6);

            // Palette Swatches at the bottom
            int sw_x = 36;
            int sw_y = 345;
            int sw_w = 34;
            int sw_h = 16;
            for (int c = 0; c < 16; c++) {
                hal_video_fill_rect(sw_x + c * (sw_w + 2), sw_y, sw_w, sw_h, c);
                hal_video_draw_rect(sw_x + c * (sw_w + 2), sw_y, sw_w, sw_h, 7);
            }

            // Bottom Status Bar
            char bot_status[160];
            snprintf(bot_status, sizeof(bot_status),
                     "\x95\x90\x8f\xab\x81\x46%s  \x90\xa8\x97\xcd\x81\x46%s  \x8f\x8a\x8d\xdd\x81\x46%s  \x95\xba\x90\x94\x81\x46%d  \x81\x6d\x4d\x81\x46\x91\xe5\x92\x6e\x90\x7d\x81\x6e",
                     off->full_name_sjis, (off->faction_id >= 0) ? fac->name_sjis : "\x96\xb3", c_name, off->troops);
            hal_video_fill_rect(0, 380, PC98_WIDTH, 20, 1);
            hal_video_draw_rect(0, 380, PC98_WIDTH, 20, 7);
            hal_video_draw_text_sjis(16, 382, bot_status, 7);
        }

        // 子任务 14: testbench sits above the base view but below its result
        // dialogue; the guide is the topmost modal.
        if (g_testbench.visible && !g_movie.active) {
            hud_testbench_render(&g_testbench, &g_scenario, &g_turn,
                                 cur_castle);
        }

        // Dialogue box overlays both modes (drawn last so it sits on top).
        if (show_dialog) {
            char tag[64];
            const char *text = NULL;
            const ImageDecoded *portrait = NULL;

            if (dlg_custom) {
                text = dlg_custom_text;
                snprintf(tag, sizeof(tag), "\x81\x79\x8c\x8b\x89\xca\x81\x7a"); // 【結果】
                if (dlg_officer >= 0 && dlg_kao.pixels) {
                    portrait = &dlg_kao;
                }
            } else if (g_messages.loaded) {
                char dlg[1024];
                message_get_text(&g_messages, msg_entry, cur_msg, dlg, sizeof(dlg));
                text = dlg;
                snprintf(tag, sizeof(tag),
                         "\x81\x79\x89\xef\x98\x62\x81\x7a[%d:%04d]", msg_entry, cur_msg);
            }

            if (text) {
                draw_dialog_box(text, tag, portrait);
            }
        }

        if (g_guide.active && !g_movie.active) {
            if (show_montage) {
                hud_montage_render_modal(&g_montage_bank, montage_idx);
            }
            if (show_haikei && s_haikei_bank.count > 0) {
                const RawSprite *hb = &s_haikei_bank.tiles[haikei_idx % s_haikei_bank.count];
                int mx = 224, my = 110, mw = 192, mh = 148;
                hal_video_fill_rect(mx, my, mw, mh, 1);
                hal_video_draw_rect(mx, my, mw, mh, 6);
                if (hb->pixels) {
                    hal_video_draw_rect(mx + 31, my + 11, 130, 98, 7);
                    hal_video_blit_indexed(mx + 32, my + 12, 128, 96, hb->pixels, 128);
                }
                char hbuf[64];
                snprintf(hbuf, sizeof(hbuf), "Haikei #%d/%d [B/ESC]",
                         haikei_idx + 1, s_haikei_bank.count);
                hal_video_draw_text_sjis(mx + 14, my + 120, hbuf, 6);
            }
            if (show_mainanm && s_mainanm_sheet.pixels && s_mainanm_sheet.height >= 48) {
                int y_off = ((frame_count / 8) * 48) % (s_mainanm_sheet.height - 48);
                int mx = 152, my = 120, mw = 336, mh = 86;
                hal_video_fill_rect(mx, my, mw, mh, 1);
                hal_video_draw_rect(mx, my, mw, mh, 6);
                hal_video_blit_indexed(mx + 8, my + 8, 320, 48,
                                       s_mainanm_sheet.pixels + (size_t)y_off * 320, 320);
                char abuf[64];
                snprintf(abuf, sizeof(abuf), "Mainanm.gp 320x48 y=%d [A/ESC]", y_off);
                hal_video_draw_text_sjis(mx + 12, my + 62, abuf, 6);
            }
            hud_guide_render(&g_guide, &cur_kao, &g_scenario, &g_turn,
                             cur_castle);
        }


        // V37: Render March Phase GUI, Faction Overview Map, or Hidden Debug Menu
        if (show_march_panel && !g_movie.active) {
            hud_march_render(&g_scenario, &g_march_corps, cur_castle);
        }
        if (show_faction_map && !g_movie.active) {
            hud_faction_map_render(&g_scenario, &g_turn);
        }
        if (show_debug_menu && !g_movie.active) {
            hud_debug_menu_render(&g_scenario, &g_turn, &g_settings, cur_castle, debug_sel);
        }

        if (show_settings_panel && !g_movie.active) {
            hud_settings_render(&g_settings, settings_sel);
        }
        if (show_chronicle && !g_movie.active) {
            hud_chronicle_render(&g_chronicle, chronicle_scroll);
        }

        if (g_story.active && !g_movie.active) {
            story_player_tick(&g_story, g_settings.msg_speed);
            hud_story_render(&g_story, s_event_img.pixels ? &s_event_img : NULL,
                             cur_kao.pixels ? &cur_kao : NULL, frame_count);
        }

        hal_video_present();

        if (screenshot_path && frame_count == shot_frame) {
            hal_video_save_bmp(screenshot_path);
            printf("[+] Captured engine screenshot to %s\n", screenshot_path);
        }

        frame_count++;
        if (max_frames > 0 && frame_count >= max_frames) {
            running = false;
        }

        SDL_Delay(16); // ~60 FPS
    }

    free_decoded_image(&cur_kao);
    free_decoded_image(&dlg_kao);
    free_decoded_image(&preview_img);
    free_decoded_image(&preview_raw_img);
    npk_free(&preview_pack);
    free_decoded_image(&gallery_img);
    npk_free(&gallery_npk);
    free_decoded_image(&s_battle_bg);
    // 子任务 8: write the requested snapshot / state digest at exit.
    if (save_path) {
        if (save_game(save_path, &g_scenario, &g_turn)) {
            printf("[SAVE] wrote %s (%zu bytes) hash=0x%08x\n",
                   save_path, save_snapshot_size(),
                   save_state_hash(&g_scenario, &g_turn));
        } else {
            fprintf(stderr, "[ERROR] --save failed: %s\n", save_path);
        }
    }
    if (dump_state) {
        printf("[STATE] date=%d/%d faction=%d hash=0x%08x\n",
               g_turn.year, g_turn.month, g_turn.player_faction,
               save_state_hash(&g_scenario, &g_turn));
    }

    // 子任务 10: write the live state back into an original DOS slot.
    if (dos_export_slot >= 0) {
        if (dos_save_export(dos_path, dos_export_slot, snd_path, &g_scenario,
                            &g_turn)) {
            printf("[DOS] wrote slot %d to %s\n", dos_export_slot, dos_path);
        } else {
            fprintf(stderr, "[ERROR] --export-dos-save failed: slot %d\n",
                    dos_export_slot);
        }
    }

    free_decoded_image(&s_battle_duel);
    free_decoded_image(&s_battle_kao[0]);
    free_decoded_image(&s_battle_kao[1]);
    opening_free(&g_opening);
    for (int i = 0; i < TREASURE_COUNT; i++) {
        free_decoded_image(&s_item_img[i]);
    }
    npk_free(&s_item_pack);
    npk_free(&s_hke_pack);
    npk_free(&s_hkumi_pack);
    npk_free(&s_hikback_pack);
    free_decoded_image(&s_ending_img);
    npk_free(&s_ending_pack);
    free_decoded_image(&s_event_img);
    npk_free(&s_event_pack);
    movie_free(&g_movie);
    if (bg_hik.pixels) free_decoded_image(&bg_hik);
    if (bg_palace.pixels) free_decoded_image(&bg_palace);
    hud_kisetsu_free(&g_kisetsu_bank);
    raw_sprite_free(&g_maincmd_sheet);
    raw_sprite_free_bank(&g_montage_bank);
    raw_sprite_free_bank(&s_hground_bank);
    raw_sprite_free_bank(&s_hikuchi_bank);
    raw_sprite_free(&s_hkei_sheet);
    raw_sprite_free(&s_mainanm_sheet);
    raw_sprite_free_bank(&s_haikei_bank);
    if (japan_map_pixels) free(japan_map_pixels);
    if (pld_data) free(pld_data);
    if (lose_pld_data) free(lose_pld_data);
    if (jis_data) free(jis_data);
    if (chr_data) free(chr_data);
    if (exe_data) free(exe_data);
    if (kao_data) free(kao_data);
    if (map_file_data) free(map_file_data);
    message_free(&g_messages);
    encoding_shutdown();

    if (play_music_track >= 0 || max_frames == 0) {
        fmdrv_player_shutdown(&g_fmdrv);
        if (g_music_loaded) fmdrv_bank_free(&g_music_bank);
    }
    hal_video_shutdown();
    printf("[+] Engine cleanly stopped.\n");
    return 0;
}
