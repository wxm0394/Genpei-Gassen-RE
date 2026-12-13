#include "hud.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "encoding.h"
#include "event.h"
#include "hal_video.h"

// ---------------------------------------------------------------------------
// 子任务 14/15: HUD, onboarding, testbench and council-chamber rendering.
//
// Presentation only. Every action is reported back to main.c, which owns the
// gameplay state. Source literals are UTF-8 and converted to cp932 on demand
// for the PC-98 font; ASCII is always upper-case because FONT.CHR has no
// reliable lower-case glyphs.
// ---------------------------------------------------------------------------

#define SJ_RING 128
#define SJ_SIZE 512

static const char *sj(const char *utf8) {
    static char ring[SJ_RING][SJ_SIZE];
    static unsigned next;
    char *dst = ring[next++ % SJ_RING];
    size_t n = encoding_utf8_to_sjis(utf8, dst, SJ_SIZE);
    if (n == 0) {
        snprintf(dst, SJ_SIZE, "%s", utf8);
    }
    return dst;
}

// Width in pixels of one line (16 px full-width, 8 px half-width/ASCII).
static int text_width(const char *s) {
    int w = 0;
    while (s && *s) {
        unsigned char c = (unsigned char)*s;
        if (c == '\n') break;
        if (c < 0x80 || (c >= 0xa1 && c <= 0xdf)) {
            w += 8;
            s++;
        } else if (c >= 0x81 && c <= 0x9f) {
            w += 16;
            s += 2;
        } else if (c >= 0xe0) {
            w += 16;
            s += 2;
        } else {
            w += 8;
            s++;
        }
    }
    return w;
}

static void text(int x, int y, const char *s, uint8_t color) {
    if (s && s[0]) hal_video_draw_text_sjis(x, y, s, color);
}

static void text_centered(int x, int w, int y, const char *s, uint8_t color) {
    int tw = text_width(s);
    text(x + (w - tw) / 2, y, s, color);
}

static void panel(int x, int y, int w, int h) {
    hal_video_fill_rect(x, y, w, h, 1);
    hal_video_draw_rect(x, y, w, h, 7);
    hal_video_draw_rect(x + 2, y + 2, w - 4, h - 4, 6);
}

static void draw_multiline(int x, int y, const char *s, int line_h,
                           uint8_t color) {
    if (!s) return;
    char line[256];
    int cx = x;
    int cy = y;
    size_t n = 0;
    for (const char *p = s;; p++) {
        if (*p == '\n' || *p == '\0') {
            line[n] = '\0';
            text(cx, cy, line, color);
            n = 0;
            cy += line_h;
            if (*p == '\0') break;
        } else if (n + 1 < sizeof(line)) {
            line[n++] = *p;
        }
    }
}

static void draw_portrait(const ImageDecoded *img, int x, int y) {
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

// ---------------------------------------------------------------------------
// Persistent toolbar
// ---------------------------------------------------------------------------

static const char *const s_button_label[HUD_TOOLBAR_BUTTONS] = {
    "政庁", "地図", "家宝 B", "武将一覧", "保存 F5", "読込 F9",
    "案内 F1", "試験台 F2"
};

static const char *const s_button_ascii[HUD_TOOLBAR_BUTTONS] = {
    "council", "map", "treasure", "roster", "save", "load",
    "guide", "testbench"
};

const char *hud_button_label(int index) {
    if (index < 0 || index >= HUD_TOOLBAR_BUTTONS) return "";
    return sj(s_button_label[index]);
}

const char *hud_button_ascii(int index) {
    if (index < 0 || index >= HUD_TOOLBAR_BUTTONS) return "?";
    return s_button_ascii[index];
}

static const RawSprite *s_maincmd_sheet = NULL;

void hud_toolbar_set_maincmd(const RawSprite *sheet) {
    s_maincmd_sheet = sheet;
}

void hud_toolbar_render(int hover) {
    hal_video_fill_rect(0, HUD_TOOLBAR_Y, PC98_WIDTH, HUD_TOOLBAR_H, 1);
    hal_video_draw_rect(0, HUD_TOOLBAR_Y, PC98_WIDTH, HUD_TOOLBAR_H, 7);
    bool has_icons = (s_maincmd_sheet && s_maincmd_sheet->pixels &&
                      s_maincmd_sheet->width >= 96 && s_maincmd_sheet->height >= 64);
    for (int i = 0; i < HUD_TOOLBAR_BUTTONS; i++) {
        int x = i * HUD_TOOLBAR_W;
        if (hover == i) {
            hal_video_fill_rect(x + 1, HUD_TOOLBAR_Y + 1,
                                HUD_TOOLBAR_W - 2, HUD_TOOLBAR_H - 2, 5);
        }
        if (i > 0) {
            hal_video_draw_rect(x, HUD_TOOLBAR_Y + 2, 1,
                                HUD_TOOLBAR_H - 4, 6);
        }
        if (has_icons) {
            int sx = (i % 6) * 16;
            int sy = (i < 6) ? 10 : 38;
            int dx = x + 3;
            int dy = HUD_TOOLBAR_Y + 2;
            for (int py = 0; py < 16; py++) {
                const uint8_t *row = s_maincmd_sheet->pixels +
                                     (size_t)(sy + py) * s_maincmd_sheet->width + sx;
                for (int px = 0; px < 16; px++) {
                    uint8_t c = row[px];
                    if (c != 0) hal_video_draw_pixel(dx + px, dy + py, c);
                }
            }
            text_centered(x + 18, HUD_TOOLBAR_W - 20, HUD_TOOLBAR_Y + 3,
                          hud_button_label(i), (hover == i) ? 0 : 7);
        } else {
            text_centered(x, HUD_TOOLBAR_W, HUD_TOOLBAR_Y + 3,
                          hud_button_label(i), (hover == i) ? 0 : 7);
        }
    }
}

int hud_toolbar_hit(int mx, int my) {
    if (my < HUD_TOOLBAR_Y || my >= HUD_TOOLBAR_Y + HUD_TOOLBAR_H) return -1;
    if (mx < 0 || mx >= PC98_WIDTH) return -1;
    return mx / HUD_TOOLBAR_W;
}

// ---------------------------------------------------------------------------
// Beginner's guide
// ---------------------------------------------------------------------------

static const char *const s_guide_title[HUD_GUIDE_STEPS] = {
    "目的", "内政", "人事", "外交", "計略", "合戦"
};

static const char *const s_guide_body[HUD_GUIDE_STEPS] = {
    "天下統一を目指します。\n"
    "隣国へ出陣し、全ての城を\n"
    "自勢力のものにしましょう。\n"
    "\n"
    "画面下のボタンからマウスで\n"
    "全て操作できます。",

    "開発: 金を費やし石高と城防を\n"
    "上げます。\n"
    "徴兵: 金と兵糧で兵力を増やします。\n"
    "徴税: 金を得ますが士気が下がります。\n"
    "施し: 金と兵糧で士気を戻します。",

    "登用: 在野の武将を仲間にします。\n"
    "褒美: 金で武将の忠誠を上げます。\n"
    "移動: 隣接する自城へ武将と兵を\n"
    "移します。",

    "親善: 隣国の友好度を上げ、\n"
    "80以上で停戦になります。\n"
    "朝廷献金: 朝廷に金を納め、\n"
    "威望と位を上げ、全城の士気を\n"
    "高めます。",

    "調略: 隣国武将を寝返らせます。\n"
    "知謀が高いほど成功しやすい。\n"
    "流言: 隣国の士気と兵力を下げます。",

    "街道で繋がる敵城へ出陣できます。\n"
    "突撃/斉射/一騎討/退却、\n"
    "守城では籠城を選べます。\n"
    "一騎討は武力、調略は知謀が\n"
    "重要です。"
};

#define GUIDE_X 16
#define GUIDE_Y 14
#define GUIDE_W 608
#define GUIDE_H 372
#define GUIDE_BTN_Y (GUIDE_Y + GUIDE_H - 68)
#define GUIDE_BTN_W 110
#define GUIDE_BTN_H 28

void hud_guide_open(HudGuide *g) {
    if (!g) return;
    g->active = true;
    g->step = 0;
}

void hud_guide_close(HudGuide *g) {
    if (!g) return;
    g->active = false;
}

void hud_guide_move(HudGuide *g, int delta) {
    if (!g) return;
    g->step += delta;
    if (g->step < 0) g->step = 0;
    if (g->step >= HUD_GUIDE_STEPS) g->step = HUD_GUIDE_STEPS - 1;
}

void hud_guide_render(const HudGuide *g, const ImageDecoded *advisor,
                      const Scenario *sc, const TurnState *ts,
                      int castle_id) {
    if (!g || !g->active) return;
    int step = g->step;
    if (step < 0) step = 0;
    if (step >= HUD_GUIDE_STEPS) step = HUD_GUIDE_STEPS - 1;

    panel(GUIDE_X, GUIDE_Y, GUIDE_W, GUIDE_H);

    hal_video_fill_rect(GUIDE_X + 4, GUIDE_Y + 4, GUIDE_W - 8, 28, 5);
    text(GUIDE_X + 14, GUIDE_Y + 10, sj("案内  初心者ガイド"), 0);
    char counter[64];
    snprintf(counter, sizeof(counter), "%d/%d", step + 1, HUD_GUIDE_STEPS);
    text(GUIDE_X + GUIDE_W - 70, GUIDE_Y + 10, counter, 0);

    // Section heading + body.
    text(GUIDE_X + 20, GUIDE_Y + 44, sj(s_guide_title[step]), 6);
    hal_video_draw_rect(GUIDE_X + 20, GUIDE_Y + 66,
                        GUIDE_W - 180, 1, 6);
    draw_multiline(GUIDE_X + 20, GUIDE_Y + 78, sj(s_guide_body[step]),
                   20, 7);

    // Advisor portrait.
    draw_portrait(advisor, GUIDE_X + GUIDE_W - 152, GUIDE_Y + 52);

    // Context line: current clan / castle / date.
    char ctx[256];
    const char *fac_name = "?";
    const char *castle_name = "?";
    if (sc && castle_id >= 0 && castle_id < sc->num_castles) {
        castle_name = sc->castles[castle_id].name_sjis;
        const FactionDef *f = scenario_get_faction(
            sc->castles[castle_id].faction_id);
        if (f) fac_name = f->name_sjis;
    }
    snprintf(ctx, sizeof(ctx), "%s  %s  %d\x94\x4e%d\x8c\x8e",
             fac_name, castle_name, ts ? ts->year : 0, ts ? ts->month : 0);
    text(GUIDE_X + 20, GUIDE_Y + GUIDE_H - 88, ctx, 6);

    // Navigation buttons.
    const int bx[3] = { GUIDE_X + 20, GUIDE_X + 150,
                        GUIDE_X + GUIDE_W - 130 };
    const char *bl[3] = { "前へ", "次へ", "閉じる" };
    for (int i = 0; i < 3; i++) {
        hal_video_fill_rect(bx[i], GUIDE_BTN_Y, GUIDE_BTN_W,
                            GUIDE_BTN_H, 6);
        hal_video_draw_rect(bx[i], GUIDE_BTN_Y, GUIDE_BTN_W,
                            GUIDE_BTN_H, 7);
        text_centered(bx[i], GUIDE_BTN_W, GUIDE_BTN_Y + 6,
                      sj(bl[i]), 0);
    }
    text(GUIDE_X + 20, GUIDE_Y + GUIDE_H - 28,
         sj("ESC:閉じる  ←→:ページ クリックでも操作可"), 7);
}

int hud_guide_hit_button(int mx, int my) {
    if (my < GUIDE_BTN_Y || my >= GUIDE_BTN_Y + GUIDE_BTN_H) return -1;
    int xs[3] = { GUIDE_X + 20, GUIDE_X + 150, GUIDE_X + GUIDE_W - 130 };
    for (int i = 0; i < 3; i++) {
        if (mx >= xs[i] && mx < xs[i] + GUIDE_BTN_W) return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Fast testbench
// ---------------------------------------------------------------------------

#define TB_X 10
#define TB_Y 8
#define TB_W 620
#define TB_H 384
#define TB_TAB_X 24
#define TB_TAB_Y 44
#define TB_TAB_W 146
#define TB_TAB_H 24
#define TB_ITEM_X 34
#define TB_ITEM_Y 80
#define TB_ITEM_W 572
#define TB_ITEM_H 26
#define TB_VISIBLE 10
#define TB_FOOTER_Y 350

static const char *const s_tb_tab[HUD_TB_TAB_COUNT] = {
    "内政・外交", "合戦・一騎討", "歴史・動画", "シナリオ・勢力"
};

static const char *const s_tb_domestic[8] = {
    "開発", "徴兵", "徴税", "親善", "調略", "登用",
    "金・兵糧・兵力 MAX", "全員未行動リセット"
};

static const char *const s_tb_battle[5] = {
    "出陣テスト (最寄り敵城)", "守城戦テスト", "一騎討テスト",
    "組討テスト", "自動決着テスト"
};

static char s_tb_buf[192];

void hud_testbench_open(HudTestbench *tb) {
    if (!tb) return;
    tb->visible = true;
    tb->tab = 0;
    tb->sel = 0;
}

void hud_testbench_close(HudTestbench *tb) {
    if (tb) tb->visible = false;
}

void hud_testbench_move(HudTestbench *tb, int dtab, int dsel) {
    if (!tb) return;
    tb->tab += dtab;
    if (tb->tab < 0) tb->tab = HUD_TB_TAB_COUNT - 1;
    if (tb->tab >= HUD_TB_TAB_COUNT) tb->tab = 0;
    tb->sel += dsel;
    int n = hud_testbench_item_count(tb->tab);
    if (tb->sel < 0) tb->sel = 0;
    if (tb->sel >= n) tb->sel = n - 1;
}

int hud_testbench_item_count(int tab) {
    switch (tab) {
        case HUD_TB_TAB_DOMESTIC: return 8;
        case HUD_TB_TAB_BATTLE:   return 5;
        case HUD_TB_TAB_EVENT:    return 10;
        case HUD_TB_TAB_SCENARIO: return 4 + MAX_FACTIONS;
        default:                  return 0;
    }
}

const char *hud_testbench_item_label(int tab, int idx) {
    if (idx < 0 || idx >= hud_testbench_item_count(tab)) return "";
    switch (tab) {
        case HUD_TB_TAB_DOMESTIC:
            return sj(s_tb_domestic[idx]);
        case HUD_TB_TAB_BATTLE:
            return sj(s_tb_battle[idx]);
        case HUD_TB_TAB_EVENT:
            if (idx < event_count()) {
                const HistoricalEvent *ev = event_at(idx);
                return ev ? ev->name_sjis : "";
            }
            return idx == 8 ? "OPENDAT 52 FRAMES" : "ENDDAT 84 FRAMES";
        case HUD_TB_TAB_SCENARIO:
            if (idx < MAX_SCENARIOS) {
                snprintf(s_tb_buf, sizeof(s_tb_buf), "SCENARIO %d  %s",
                         idx + 1, scenario_get_title(idx));
                return s_tb_buf;
            } else {
                int f = idx - MAX_SCENARIOS;
                const FactionDef *fac = scenario_get_faction(f);
                snprintf(s_tb_buf, sizeof(s_tb_buf), "FACTION %02d  %s",
                         f, fac ? fac->name_sjis : "?");
                return s_tb_buf;
            }
        default:
            return "";
    }
}

int hud_testbench_action(int tab, int idx) {
    if (idx < 0 || idx >= hud_testbench_item_count(tab)) return HUD_TB_NONE;
    switch (tab) {
        case HUD_TB_TAB_DOMESTIC: {
            static const int acts[8] = {
                HUD_TB_DEVELOP, HUD_TB_RECRUIT, HUD_TB_TAX,
                HUD_TB_DIPLOMACY, HUD_TB_ESPIONAGE,
                HUD_TB_RECRUIT_OFFICER, HUD_TB_MAX_RESOURCES,
                HUD_TB_RESET_ACTIONS
            };
            return acts[idx];
        }
        case HUD_TB_TAB_BATTLE: {
            static const int acts[5] = {
                HUD_TB_ATTACK, HUD_TB_DEFEND, HUD_TB_DUEL,
                HUD_TB_GRAPPLE, HUD_TB_AUTO_RESOLVE
            };
            return acts[idx];
        }
        case HUD_TB_TAB_EVENT:
            if (idx < event_count()) return HUD_TB_EVENT_BASE + idx;
            return (idx == 8) ? HUD_TB_MOVIE_OPEN : HUD_TB_MOVIE_END;
        case HUD_TB_TAB_SCENARIO:
            if (idx < MAX_SCENARIOS) return HUD_TB_SCENARIO_BASE + idx;
            return HUD_TB_FACTION_BASE + (idx - MAX_SCENARIOS);
        default:
            return HUD_TB_NONE;
    }
}

int hud_testbench_hit_tab(int mx, int my) {
    if (my < TB_TAB_Y || my >= TB_TAB_Y + TB_TAB_H) return -1;
    for (int i = 0; i < HUD_TB_TAB_COUNT; i++) {
        int x = TB_TAB_X + i * TB_TAB_W;
        if (mx >= x && mx < x + TB_TAB_W - 4) return i;
    }
    return -1;
}

static int tb_scroll(const HudTestbench *tb) {
    int scroll = tb->sel - (TB_VISIBLE - 1);
    if (scroll < 0) scroll = 0;
    return scroll;
}

int hud_testbench_hit_item(const HudTestbench *tb, int mx, int my) {
    if (!tb) return -1;
    if (mx < TB_ITEM_X || mx >= TB_ITEM_X + TB_ITEM_W) return -1;
    if (my < TB_ITEM_Y || my >= TB_ITEM_Y + TB_VISIBLE * TB_ITEM_H) {
        return -1;
    }
    int row = (my - TB_ITEM_Y) / TB_ITEM_H;
    int idx = tb_scroll(tb) + row;
    if (idx < 0 || idx >= hud_testbench_item_count(tb->tab)) return -1;
    return idx;
}

void hud_testbench_render(const HudTestbench *tb, const Scenario *sc,
                          const TurnState *ts, int castle_id) {
    if (!tb || !tb->visible) return;
    panel(TB_X, TB_Y, TB_W, TB_H);

    hal_video_fill_rect(TB_X + 4, TB_Y + 4, TB_W - 8, 28, 5);
    text(TB_X + 14, TB_Y + 10, sj("試験台  TESTBENCH"), 0);

    char info[192];
    const char *cname = "?";
    if (sc && castle_id >= 0 && castle_id < sc->num_castles) {
        cname = sc->castles[castle_id].name_sjis;
    }
    snprintf(info, sizeof(info),
             "%s  %d\x94\x4e%d\x8c\x8e  \x88\xd0\x96\x5d %d",
             cname, ts ? ts->year : 0, ts ? ts->month : 0,
             ts ? ts->prestige : 0);
    text(TB_X + TB_W - 250, TB_Y + 10, info, 0);

    // Category tabs.
    for (int i = 0; i < HUD_TB_TAB_COUNT; i++) {
        int x = TB_TAB_X + i * TB_TAB_W;
        bool on = (i == tb->tab);
        hal_video_fill_rect(x, TB_TAB_Y, TB_TAB_W - 4, TB_TAB_H,
                            on ? 6 : 1);
        hal_video_draw_rect(x, TB_TAB_Y, TB_TAB_W - 4, TB_TAB_H, 7);
        text_centered(x, TB_TAB_W - 4, TB_TAB_Y + 4,
                      sj(s_tb_tab[i]), on ? 0 : 7);
    }

    // Item list.
    int count = hud_testbench_item_count(tb->tab);
    int scroll = tb_scroll(tb);
    for (int row = 0; row < TB_VISIBLE; row++) {
        int idx = scroll + row;
        if (idx >= count) break;
        int y = TB_ITEM_Y + row * TB_ITEM_H;
        bool on = (idx == tb->sel);
        hal_video_fill_rect(TB_ITEM_X, y, TB_ITEM_W, TB_ITEM_H - 2,
                            on ? 5 : 1);
        hal_video_draw_rect(TB_ITEM_X, y, TB_ITEM_W, TB_ITEM_H - 2,
                            on ? 7 : 6);
        char num[16];
        snprintf(num, sizeof(num), "%02d", idx + 1);
        text(TB_ITEM_X + 10, y + 4, num, on ? 0 : 6);
        text(TB_ITEM_X + 48, y + 4,
             hud_testbench_item_label(tb->tab, idx), on ? 0 : 7);
    }
    if (scroll > 0) {
        text(TB_ITEM_X + TB_ITEM_W - 40, TB_ITEM_Y - 14, "UP", 6);
    }
    if (scroll + TB_VISIBLE < count) {
        text(TB_ITEM_X + TB_ITEM_W - 40,
             TB_ITEM_Y + TB_VISIBLE * TB_ITEM_H - 4, "DN", 6);
    }

    // Footer.
    hal_video_draw_rect(TB_X + 12, TB_FOOTER_Y - 4, TB_W - 24, 1, 6);
    text(TB_X + 16, TB_FOOTER_Y,
         sj("ENTER:実行  ESC/F2:閉じる  上下:選択  左右:分類"), 7);
    char foot[192];
    snprintf(foot, sizeof(foot), "%d/%d", tb->sel + 1, count);
    text(TB_X + TB_W - 70, TB_FOOTER_Y, sj(foot), 6);
}

// ---------------------------------------------------------------------------
// Council chamber (Maincmd2.gp)
// ---------------------------------------------------------------------------

#define CO_PORTRAIT_X 16
#define CO_PORTRAIT_Y 50
#define CO_TAB_X 158
#define CO_TAB_Y 42
#define CO_TAB_W 92
#define CO_TAB_H 22
#define CO_ITEM_X 158
#define CO_ITEM_Y 72
#define CO_ITEM_W 466
#define CO_ITEM_H 24
#define CO_MAX_ITEMS 6
#define CO_INFO_Y 226

static const char *const s_co_tab[HUD_COUNCIL_TAB_COUNT] = {
    "内政", "人事", "外交・朝廷", "計略", "軍事"
};

static const TurnCommand s_co_cmd[HUD_COUNCIL_TAB_COUNT][CO_MAX_ITEMS] = {
    { TURN_CMD_DEVELOP, TURN_CMD_RECRUIT, TURN_CMD_TAX,
      TURN_CMD_CHARITY, TURN_CMD_NONE, TURN_CMD_NONE },
    { TURN_CMD_RECRUIT_OFFICER, TURN_CMD_REWARD, TURN_CMD_MOVE,
      TURN_CMD_NONE, TURN_CMD_NONE, TURN_CMD_NONE },
    { TURN_CMD_DIPLOMACY, TURN_CMD_COURT, TURN_CMD_NONE,
      TURN_CMD_NONE, TURN_CMD_NONE, TURN_CMD_NONE },
    { TURN_CMD_ENTICE, TURN_CMD_RUMOR, TURN_CMD_NONE,
      TURN_CMD_NONE, TURN_CMD_NONE, TURN_CMD_NONE },
    { TURN_CMD_ATTACK, TURN_CMD_OFFICERS, TURN_CMD_END,
      TURN_CMD_NONE, TURN_CMD_NONE, TURN_CMD_NONE }
};

static const HudCouncilExtAction s_co_ext[HUD_COUNCIL_TAB_COUNT][CO_MAX_ITEMS] = {
    { HUD_CO_EXT_NONE, HUD_CO_EXT_NONE, HUD_CO_EXT_NONE,
      HUD_CO_EXT_NONE, HUD_CO_EXT_RICE_TRADE, HUD_CO_EXT_INSPECT_MINE },
    { HUD_CO_EXT_NONE, HUD_CO_EXT_NONE, HUD_CO_EXT_NONE,
      HUD_CO_EXT_WAKA_BANQUET, HUD_CO_EXT_NPC_COURT, HUD_CO_EXT_MERCHANT },
    { HUD_CO_EXT_NONE, HUD_CO_EXT_NONE, HUD_CO_EXT_COERCE,
      HUD_CO_EXT_PILGRIMAGE, HUD_CO_EXT_DELEGATE, HUD_CO_EXT_NONE },
    { HUD_CO_EXT_NONE, HUD_CO_EXT_NONE, HUD_CO_EXT_SPY,
      HUD_CO_EXT_ARSON, HUD_CO_EXT_RAID, HUD_CO_EXT_KAMURO },
    { HUD_CO_EXT_NONE, HUD_CO_EXT_NONE, HUD_CO_EXT_NONE,
      HUD_CO_EXT_TRAIN, HUD_CO_EXT_TRANSPORT, HUD_CO_EXT_HUNT }
};

static const int s_co_count[HUD_COUNCIL_TAB_COUNT] = { 6, 6, 5, 6, 6 };

void hud_council_open(HudCouncil *c) {
    if (!c) return;
    c->visible = true;
    c->tab = 0;
    c->sel = 0;
}

void hud_council_close(HudCouncil *c) {
    if (c) c->visible = false;
}

void hud_council_move(HudCouncil *c, int dtab, int dsel) {
    if (!c) return;
    c->tab += dtab;
    if (c->tab < 0) c->tab = HUD_COUNCIL_TAB_COUNT - 1;
    if (c->tab >= HUD_COUNCIL_TAB_COUNT) c->tab = 0;
    c->sel += dsel;
    int n = s_co_count[c->tab];
    if (c->sel < 0) c->sel = 0;
    if (c->sel >= n) c->sel = n - 1;
}

int hud_council_item_count(int tab) {
    if (tab < 0 || tab >= HUD_COUNCIL_TAB_COUNT) return 0;
    return s_co_count[tab];
}

TurnCommand hud_council_command(int tab, int idx) {
    if (tab < 0 || tab >= HUD_COUNCIL_TAB_COUNT) return TURN_CMD_NONE;
    if (idx < 0 || idx >= s_co_count[tab]) return TURN_CMD_NONE;
    return s_co_cmd[tab][idx];
}

HudCouncilExtAction hud_council_ext_action(int tab, int idx) {
    if (tab < 0 || tab >= HUD_COUNCIL_TAB_COUNT) return HUD_CO_EXT_NONE;
    if (idx < 0 || idx >= s_co_count[tab]) return HUD_CO_EXT_NONE;
    return s_co_ext[tab][idx];
}

const char *hud_council_ext_ascii(HudCouncilExtAction ext) {
    switch (ext) {
        case HUD_CO_EXT_RICE_TRADE:   return "RICE-TRADE";
        case HUD_CO_EXT_INSPECT_MINE: return "INSPECT";
        case HUD_CO_EXT_WAKA_BANQUET: return "WAKA-BANQUET";
        case HUD_CO_EXT_NPC_COURT:    return "MASAKO";
        case HUD_CO_EXT_MERCHANT:     return "MERCHANT";
        case HUD_CO_EXT_COERCE:       return "COERCE";
        case HUD_CO_EXT_PILGRIMAGE:   return "PILGRIMAGE";
        case HUD_CO_EXT_DELEGATE:     return "DELEGATE";
        case HUD_CO_EXT_SPY:          return "SPY";
        case HUD_CO_EXT_ARSON:        return "ARSON";
        case HUD_CO_EXT_RAID:         return "RAID";
        case HUD_CO_EXT_KAMURO:       return "KAMURO";
        case HUD_CO_EXT_TRAIN:        return "TRAIN-YABUSAME";
        case HUD_CO_EXT_TRANSPORT:    return "TRANSPORT";
        case HUD_CO_EXT_HUNT:         return "HUNT";
        default:                      return "NONE";
    }
}

const char *hud_council_item_label(int tab, int idx) {
    HudCouncilExtAction ext = hud_council_ext_action(tab, idx);
    switch (ext) {
        case HUD_CO_EXT_RICE_TRADE:   return sj("米市取引 (米買・米売)");
        case HUD_CO_EXT_INSPECT_MINE: return sj("巡検 (領内視察)");
        case HUD_CO_EXT_WAKA_BANQUET: return sj("歌会を開く");
        case HUD_CO_EXT_NPC_COURT:    return sj("政子 (威信・忠誠)");
        case HUD_CO_EXT_MERCHANT:     return sj("商人・珍宝");
        case HUD_CO_EXT_COERCE:       return sj("脅迫・服従要請");
        case HUD_CO_EXT_PILGRIMAGE:   return sj("寺社参拝 (加護)");
        case HUD_CO_EXT_DELEGATE:     return sj("委任切替 (AI自治)");
        case HUD_CO_EXT_SPY:          return sj("密偵 (敵情偵察)");
        case HUD_CO_EXT_ARSON:        return sj("焼き討ち");
        case HUD_CO_EXT_RAID:         return sj("兵奪");
        case HUD_CO_EXT_KAMURO:       return sj("かむろ (諜報網)");
        case HUD_CO_EXT_TRAIN:        return sj("流鏑馬・訓練");
        case HUD_CO_EXT_TRANSPORT:    return sj("軍資輸送");
        case HUD_CO_EXT_HUNT:         return sj("狩猟 (武力・訓練)");
        default: break;
    }
    TurnCommand cmd = hud_council_command(tab, idx);
    if (cmd == TURN_CMD_END) return sj("評定終了");
    return turn_command_name(cmd);
}

int hud_council_hit_tab(int mx, int my) {
    if (my < CO_TAB_Y || my >= CO_TAB_Y + CO_TAB_H) return -1;
    for (int i = 0; i < HUD_COUNCIL_TAB_COUNT; i++) {
        int x = CO_TAB_X + i * CO_TAB_W;
        if (mx >= x && mx < x + CO_TAB_W) return i;
    }
    return -1;
}

int hud_council_hit_item(const HudCouncil *c, int mx, int my) {
    if (!c) return -1;
    if (mx < CO_ITEM_X || mx >= CO_ITEM_X + CO_ITEM_W) return -1;
    if (my < CO_ITEM_Y || my >= CO_ITEM_Y + CO_MAX_ITEMS * CO_ITEM_H) return -1;
    int idx = (my - CO_ITEM_Y) / CO_ITEM_H;
    if (idx < 0 || idx >= s_co_count[c->tab]) return -1;
    return idx;
}

void hud_council_render(const HudCouncil *c, const Scenario *sc,
                        const TurnState *ts, int castle_id,
                        const ImageDecoded *palace,
                        const ImageDecoded *portrait) {
    if (!c || !c->visible) return;

    if (palace && palace->pixels) {
        hal_video_blit_indexed(0, 0, palace->width, palace->height,
                               palace->pixels, palace->width);
    } else {
        hal_video_fill_rect(0, 0, PC98_WIDTH, 400, 1);
    }

    // Header.
    hal_video_fill_rect(0, 0, PC98_WIDTH, 30, 1);
    hal_video_draw_rect(0, 0, PC98_WIDTH, 30, 7);
    text(12, 7, sj("政庁 / 評定"), 6);

    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) return;
    const ScenarioCastle *cs = &sc->castles[castle_id];
    const FactionDef *fac = scenario_get_faction(cs->faction_id);

    char head[256];
    snprintf(head, sizeof(head), "%s  %s  %d\x94\x4e%d\x8c\x8e",
             fac ? fac->name_sjis : "?", cs->name_sjis,
             ts ? ts->year : 0, ts ? ts->month : 0);
    text(PC98_WIDTH - 280, 7, head, 7);

    // Category tabs.
    for (int i = 0; i < HUD_COUNCIL_TAB_COUNT; i++) {
        int x = CO_TAB_X + i * CO_TAB_W;
        bool on = (i == c->tab);
        hal_video_fill_rect(x, CO_TAB_Y, CO_TAB_W - 4, CO_TAB_H,
                            on ? 6 : 1);
        hal_video_draw_rect(x, CO_TAB_Y, CO_TAB_W - 4, CO_TAB_H, 7);
        text_centered(x, CO_TAB_W - 4, CO_TAB_Y + 3,
                      sj(s_co_tab[i]), on ? 0 : 7);
    }

    // Command list.
    int n = s_co_count[c->tab];
    for (int i = 0; i < n; i++) {
        int y = CO_ITEM_Y + i * CO_ITEM_H;
        bool on = (i == c->sel);
        hal_video_fill_rect(CO_ITEM_X, y, CO_ITEM_W, CO_ITEM_H - 3,
                            on ? 5 : 1);
        hal_video_draw_rect(CO_ITEM_X, y, CO_ITEM_W, CO_ITEM_H - 3,
                            on ? 7 : 6);
        text(CO_ITEM_X + 12, y + 3, hud_council_item_label(c->tab, i),
             on ? 0 : 7);
    }

    // Portrait + commander.
    draw_portrait(portrait, CO_PORTRAIT_X, CO_PORTRAIT_Y);
    const char *lord = "?";
    if (cs->lord_officer_id >= 0 &&
        cs->lord_officer_id < sc->num_officers) {
        lord = sc->officers[cs->lord_officer_id].full_name_sjis;
    }
    text(CO_PORTRAIT_X, CO_PORTRAIT_Y + 168, lord, 7);
    text(CO_PORTRAIT_X, CO_PORTRAIT_Y + 186, fac ? fac->name_sjis : "?", 6);

    // Castle stats.
    hal_video_fill_rect(CO_ITEM_X, CO_INFO_Y, CO_ITEM_W, 134, 1);
    hal_video_draw_rect(CO_ITEM_X, CO_INFO_Y, CO_ITEM_W, 134, 7);
    char line[256];
    snprintf(line, sizeof(line), "金 %d   兵糧 %d   兵力 %d",
             cs->gold, cs->rice, cs->troops);
    text(CO_ITEM_X + 10, CO_INFO_Y + 8, sj(line), 7);
    snprintf(line, sizeof(line), "士気 %d   城防 %d   訓練 %d   威望 %d",
             cs->morale, cs->defense, cs->training, ts ? ts->prestige : 0);
    text(CO_ITEM_X + 10, CO_INFO_Y + 30, sj(line), 7);
    char rline[256];
    snprintf(rline, sizeof(rline), "%s  %s:%d  %s:%d  %s:%s",
             ts ? turn_court_rank_name_sjis(ts->court_rank) : "?",
             sj("加護"), ts ? ts->blessing_turns : 0,
             sj("かむろ"), ts ? ts->kamuro_level : 0,
             sj("委任"), (ts && turn_is_castle_delegated(ts, castle_id)) ? "ON" : "OFF");
    text(CO_ITEM_X + 10, CO_INFO_Y + 52, rline, 6);

    // Lowest-relation adjacent clan (the natural diplomacy target).
    int best_rel = 101;
    const char *best_name = "?";
    if (ts) {
        for (int k = 0; k < cs->num_conns; k++) {
            int cc = cs->conns[k];
            if (cc < 0 || cc >= sc->num_castles) continue;
            int cf = sc->castles[cc].faction_id;
            if (cf < 0 || cf == cs->faction_id) continue;
            int rel = turn_relation(ts, cs->faction_id, cf);
            if (rel < best_rel) {
                best_rel = rel;
                const FactionDef *ef = scenario_get_faction(cf);
                best_name = ef ? ef->name_sjis : "?";
            }
        }
    }
    if (best_rel > 100) best_rel = 0;
    const char *rel_label = sj("隣国友好: ");
    snprintf(line, sizeof(line), "%s%s %d", rel_label, best_name, best_rel);
    text(CO_ITEM_X + 10, CO_INFO_Y + 74, line, 6);

    text(CO_ITEM_X + 10, CO_INFO_Y + 95,
         sj("親善は友好80以上で停戦。"), 6);
    text(CO_ITEM_X + 10, CO_INFO_Y + 114,
         sj("ESC:閉じる  ENTER:実行"), 6);
}


// ---------------------------------------------------------------------------
// V20: Kisetsu.gp (seasonal 160x128) & Montage.gp (96x96) HUD presentation
// ---------------------------------------------------------------------------

bool hud_kisetsu_load(KisetsuBank *kb, const char *path) {
    if (!kb || !path) return false;
    memset(kb, 0, sizeof(*kb));

    FILE *fp = fopen(path, "rb");
    if (!fp) return false;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return false; }
    long fsize = ftell(fp);
    if (fsize <= 0) { fclose(fp); return false; }
    rewind(fp);

    uint8_t *data = (uint8_t *)malloc((size_t)fsize);
    if (!data) { fclose(fp); return false; }
    size_t got = fread(data, 1, (size_t)fsize, fp);
    fclose(fp);
    if (got != (size_t)fsize) { free(data); return false; }

    size_t off = 0;
    while (off + 4 <= got && kb->count < HUD_KISETSU_MAX_FRAMES) {
        size_t consumed = 0;
        if (!kisetsu_decompress_block(data, got, off,
                                      &kb->frames[kb->count], &consumed)) {
            break;
        }
        if (consumed == 0) break;
        off += consumed;
        kb->count++;
    }
    free(data);
    kb->loaded = (kb->count > 0);
    return kb->loaded;
}

void hud_kisetsu_free(KisetsuBank *kb) {
    if (!kb) return;
    for (int i = 0; i < kb->count && i < HUD_KISETSU_MAX_FRAMES; i++) {
        free_decoded_image(&kb->frames[i]);
    }
    kb->count = 0;
    kb->loaded = false;
}

int hud_kisetsu_block_for_month(int month) {
    static const int k_map[12] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 8, 10 };
    if (month < 1 || month > 12) return 0;
    return k_map[month - 1];
}

const char *hud_season_label_sjis(int month) {
    if (month >= 3 && month <= 5)  return sj("春");
    if (month >= 6 && month <= 8)  return sj("夏");
    if (month >= 9 && month <= 11) return sj("秋");
    return sj("冬");
}

const char *hud_season_ascii(int month) {
    if (month >= 3 && month <= 5)  return "Spring";
    if (month >= 6 && month <= 8)  return "Summer";
    if (month >= 9 && month <= 11) return "Autumn";
    return "Winter";
}

void hud_kisetsu_render_panel(const KisetsuBank *kb, int month, bool expanded) {
    if (!kb || !kb->loaded || kb->count <= 0) return;
    int blk = hud_kisetsu_block_for_month(month);
    if (blk < 0 || blk >= kb->count) blk = 0;
    const ImageDecoded *img = &kb->frames[blk];
    if (!img->pixels || img->width <= 0 || img->height <= 0) return;

    char tag[48];
    snprintf(tag, sizeof(tag), "%s %d [K]",
             hud_season_label_sjis(month), (month >= 1 && month <= 12) ? month : 1);

    if (!expanded) {
        int px = 550, py = 24, pw = 84, ph = 82;
        hal_video_fill_rect(px, py, pw, ph, 1);
        hal_video_draw_rect(px, py, pw, ph, 6);
        int dw = img->width / 2;
        int dh = img->height / 2;
        for (int y = 0; y < dh; y++) {
            for (int x = 0; x < dw; x++) {
                uint8_t c = img->pixels[(y * 2) * img->width + (x * 2)];
                hal_video_draw_pixel(px + 2 + x, py + 2 + y, c);
            }
        }
        text(px + 6, py + 66, tag, 6);
    } else {
        int px = 468, py = 24, pw = 164, ph = 148;
        hal_video_fill_rect(px, py, pw, ph, 1);
        hal_video_draw_rect(px, py, pw, ph, 6);
        hal_video_blit_indexed(px + 2, py + 2, img->width, img->height,
                               img->pixels, img->width);
        text(px + 8, py + 131, tag, 6);
    }
}

bool hud_kisetsu_hit(int mx, int my, bool expanded) {
    if (!expanded) {
        return (mx >= 550 && mx < 550 + 84 && my >= 24 && my < 24 + 82);
    }
    return (mx >= 468 && mx < 468 + 164 && my >= 24 && my < 24 + 148);
}

void hud_montage_render_modal(const RawSpriteBank *bank, int tile_idx) {
    if (!bank || bank->count <= 0) return;
    if (tile_idx < 0) tile_idx = 0;
    if (tile_idx >= bank->count) tile_idx = bank->count - 1;

    const int mx = 180, my = 100, mw = 280, mh = 152;
    hal_video_fill_rect(mx, my, mw, mh, 1);
    hal_video_draw_rect(mx, my, mw, mh, 6);
    hal_video_draw_rect(mx + 2, my + 2, mw - 4, mh - 4, 7);

    char hdr[64];
    snprintf(hdr, sizeof(hdr), "%s (%d/%d)", sj("人物部品"), tile_idx + 1, bank->count);
    text(mx + 14, my + 10, hdr, 6);

    const RawSprite *spr = &bank->tiles[tile_idx];
    if (spr->pixels && spr->width > 0 && spr->height > 0) {
        hal_video_draw_rect(mx + 13, my + 33, spr->width + 2, spr->height + 2, 7);
        hal_video_blit_indexed(mx + 14, my + 34, spr->width, spr->height,
                               spr->pixels, spr->width);
    }

    char info1[48];
    snprintf(info1, sizeof(info1), "Montage.gp #%d", tile_idx);
    text(mx + 124, my + 42, info1, 7);
    text(mx + 124, my + 64, "96x96 (4-plane)", 7);
    text(mx + 124, my + 92, sj("[ / ] : 切替"), 6);
    text(mx + 124, my + 112, sj("V / ESC : 閉じる"), 6);
}

// ---------------------------------------------------------------------------
// V37A/B/C: March Phase GUI, 8-Skill Badges, Faction Overview Map & Debug Menu
// ---------------------------------------------------------------------------

void hud_format_officer_skills_ascii(uint8_t skill_bits, char *out, size_t out_sz) {
    static const char *k_abbr[8] = { "Ki", "So", "Bo", "On", "Ky", "Wa", "Ka", "Mu" };
    if (!out || out_sz == 0) return;
    out[0] = '\0';
    size_t pos = 0;
    for (int i = 0; i < 8; i++) {
        if (skill_bits & (uint8_t)(1u << i)) {
            if (pos > 0 && pos + 1 < out_sz) {
                out[pos++] = '/';
                out[pos] = '\0';
            }
            int n = snprintf(out + pos, out_sz - pos, "%s", k_abbr[i]);
            if (n > 0) {
                pos += (size_t)n;
                if (pos >= out_sz) pos = out_sz - 1;
            }
        }
    }
    if (pos == 0) {
        snprintf(out, out_sz, "-");
    }
}

// March panel geometry (centered modal on 640x400)
#define MARCH_PX 96
#define MARCH_PY 66
#define MARCH_PW 448
#define MARCH_PH 246
#define MARCH_BX (MARCH_PX + 14)
#define MARCH_BY (MARCH_PY + 148)
#define MARCH_BW 100
#define MARCH_BH 26
#define MARCH_BGAP_X 6
#define MARCH_BGAP_Y 8

static void march_btn_rect(int idx, int *x, int *y, int *w, int *h) {
    int col = idx % 4;
    int row = idx / 4;
    *x = MARCH_BX + col * (MARCH_BW + MARCH_BGAP_X);
    *y = MARCH_BY + row * (MARCH_BH + MARCH_BGAP_Y);
    *w = MARCH_BW;
    *h = MARCH_BH;
}

int hud_march_hit_btn(int mx, int my) {
    for (int i = 0; i < HUD_MARCH_BTN_COUNT; i++) {
        int bx, by, bw, bh;
        march_btn_rect(i, &bx, &by, &bw, &bh);
        if (mx >= bx && mx < bx + bw && my >= by && my < by + bh) {
            return i;
        }
    }
    return -1;
}

void hud_march_render(const Scenario *sc, const MarchCorps *corps, int castle_id) {
    static const char *k_btns_utf8[HUD_MARCH_BTN_COUNT] = {
        "1:出陣", "2:物見", "3:管弦", "4:兵施",
        "5:調達", "6:休養", "7:帰還"
    };
    hal_video_fill_rect(MARCH_PX, MARCH_PY, MARCH_PW, MARCH_PH, 1);
    hal_video_draw_rect(MARCH_PX, MARCH_PY, MARCH_PW, MARCH_PH, 6);
    hal_video_draw_rect(MARCH_PX + 2, MARCH_PY + 2, MARCH_PW - 4, MARCH_PH - 4, 7);

    char hdr[96];
    const char *cname = (sc && castle_id >= 0 && castle_id < sc->num_castles)
                      ? sc->castles[castle_id].name_sjis : "?";
    snprintf(hdr, sizeof(hdr), "%s  [%s]", sj("行軍戦略"), cname);
    text(MARCH_PX + 14, MARCH_PY + 10, hdr, 6);

    char line[128];
    if (corps && corps->active) {
        int upkeep = (corps->troops + 9) / 10;
        const char *lname = (sc && corps->leader_id >= 0 && corps->leader_id < sc->num_officers)
                          ? sc->officers[corps->leader_id].full_name_sjis : "?";
        char sk[32];
        uint8_t sbits = (sc && corps->leader_id >= 0 && corps->leader_id < sc->num_officers)
                      ? sc->officers[corps->leader_id].skill_bits : 0;
        hud_format_officer_skills_ascii(sbits, sk, sizeof(sk));

        snprintf(line, sizeof(line), "%s:%s (%d%s)  SK:%s",
                 sj("大将"), lname, corps->num_officers, sj("名"), sk);
        text(MARCH_PX + 14, MARCH_PY + 38, line, 7);

        snprintf(line, sizeof(line), "TROOPS:%d  GOLD:%d  FOOD:%d",
                 corps->troops, corps->gold, corps->food);
        text(MARCH_PX + 14, MARCH_PY + 62, line, 7);

        snprintf(line, sizeof(line), "DISC:%d  MORALE:%d  %s:%d/M",
                 corps->discipline, corps->morale, sj("月消費量"), upkeep);
        text(MARCH_PX + 14, MARCH_PY + 86, line, 6);
    } else {
        text(MARCH_PX + 14, MARCH_PY + 46,
             sj("待機中 — 「出陣」で野外行軍団を編成"), 7);
        text(MARCH_PX + 14, MARCH_PY + 74,
             sj("月消費量 = 兵数 / 10 (兵糧)"), 6);
    }

    for (int i = 0; i < HUD_MARCH_BTN_COUNT; i++) {
        int bx, by, bw, bh;
        march_btn_rect(i, &bx, &by, &bw, &bh);
        bool enabled = (i == 0) ? !(corps && corps->active) : (corps && corps->active);
        hal_video_fill_rect(bx, by, bw, bh, enabled ? 4 : 0);
        hal_video_draw_rect(bx, by, bw, bh, enabled ? 6 : 7);
        text(bx + 10, by + 5, sj(k_btns_utf8[i]), enabled ? 7 : 6);
    }

    text(MARCH_PX + 14, MARCH_PY + MARCH_PH - 22,
         sj("R / ESC : 閉じる"), 6);
}

static void hud_draw_line_i(int x0, int y0, int x1, int y1, uint8_t col) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    for (int steps = 0; steps < 1024; steps++) {
        if (x0 >= 0 && x0 < PC98_WIDTH && y0 >= 0 && y0 < PC98_HEIGHT) {
            hal_video_draw_pixel(x0, y0, col);
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = err * 2;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void hud_faction_map_render(const Scenario *sc, const TurnState *ts) {
    if (!sc) return;
    hal_video_fill_rect(0, 0, PC98_WIDTH, PC98_HEIGHT, 1);
    hal_video_draw_rect(4, 4, PC98_WIDTH - 8, PC98_HEIGHT - 8, 6);

    char hdr[96];
    snprintf(hdr, sizeof(hdr), "%s  %d/%02d  (W / ESC : CLOSE)",
             sj("勢力地図"), ts ? ts->year : sc->year, ts ? ts->month : sc->month);
    text(16, 10, hdr, 6);

    // Map viewport: x [16..420], y [34..376]
    const int vx = 16, vy = 34, vw = 404, vh = 342;
    hal_video_fill_rect(vx, vy, vw, vh, 0);
    hal_video_draw_rect(vx, vy, vw, vh, 7);

    // Find bounding box of castle world coords
    int min_x = 100000, max_x = -100000, min_y = 100000, max_y = -100000;
    for (int i = 0; i < sc->num_castles; i++) {
        int cx = sc->castles[i].map_x;
        int cy = sc->castles[i].map_y;
        if (cx < min_x) min_x = cx;
        if (cx > max_x) max_x = cx;
        if (cy < min_y) min_y = cy;
        if (cy > max_y) max_y = cy;
    }
    int span_x = (max_x > min_x) ? (max_x - min_x) : 1;
    int span_y = (max_y > min_y) ? (max_y - min_y) : 1;

    int sx_arr[MAX_CASTLES];
    int sy_arr[MAX_CASTLES];
    for (int i = 0; i < sc->num_castles; i++) {
        sx_arr[i] = vx + 14 + ((sc->castles[i].map_x - min_x) * (vw - 28)) / span_x;
        sy_arr[i] = vy + 14 + ((sc->castles[i].map_y - min_y) * (vh - 28)) / span_y;
    }

    // Draw road network
    for (int i = 0; i < sc->num_castles; i++) {
        for (int k = 0; k < sc->castles[i].num_conns; k++) {
            int j = sc->castles[i].conns[k];
            if (j > i && j < sc->num_castles) {
                hud_draw_line_i(sx_arr[i], sy_arr[i], sx_arr[j], sy_arr[j], 4);
            }
        }
    }

    // Count castles per faction & draw nodes
    int counts[MAX_FACTIONS];
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < sc->num_castles; i++) {
        int fid = sc->castles[i].faction_id;
        uint8_t col = 7;
        if (fid >= 0 && fid < MAX_FACTIONS) {
            counts[fid]++;
            const FactionDef *fd = scenario_get_faction(fid);
            if (fd) col = fd->flag_color;
        }
        hal_video_fill_rect(sx_arr[i] - 3, sy_arr[i] - 3, 7, 7, col);
        hal_video_draw_rect(sx_arr[i] - 4, sy_arr[i] - 4, 9, 9, 7);
    }

    // Right sidebar: faction castle bar chart
    const int rx = 430, ry = 34, rw = 196, rh = 342;
    hal_video_fill_rect(rx, ry, rw, rh, 1);
    hal_video_draw_rect(rx, ry, rw, rh, 7);
    text(rx + 10, ry + 8, sj("勢力別領城数"), 6);

    int row = 0;
    for (int f = 0; f < MAX_FACTIONS && row < 12; f++) {
        if (counts[f] == 0) continue;
        const FactionDef *fd = scenario_get_faction(f);
        uint8_t col = fd ? fd->flag_color : 7;
        int y = ry + 34 + row * 24;
        char fline[48];
        snprintf(fline, sizeof(fline), "%s:%2d", fd ? fd->name_sjis : "?", counts[f]);
        text(rx + 8, y, fline, 7);
        int bar_w = (counts[f] * 80) / (sc->num_castles > 0 ? sc->num_castles : 1);
        if (bar_w < 4) bar_w = 4;
        hal_video_fill_rect(rx + 106, y + 3, bar_w, 10, col);
        hal_video_draw_rect(rx + 106, y + 3, 80, 10, 7);
        row++;
    }
}

// Hidden Debug Menu geometry (F12)
#define DBG_PX 160
#define DBG_PY 72
#define DBG_PW 320
#define DBG_PH 244
#define DBG_IY (DBG_PY + 42)
#define DBG_IH 26

int hud_debug_hit_item(int mx, int my) {
    if (mx < DBG_PX + 12 || mx >= DBG_PX + DBG_PW - 12) return -1;
    for (int i = 0; i < HUD_DEBUG_ITEM_COUNT; i++) {
        int y = DBG_IY + i * (DBG_IH + 4);
        if (my >= y && my < y + DBG_IH) return i;
    }
    return -1;
}

void hud_debug_menu_render(const Scenario *sc, const TurnState *ts,
                           const GameSettings *cfg, int castle_id, int selected_idx) {
    static const char *k_items_utf8[HUD_DEBUG_ITEM_COUNT] = {
        "1. 城資源 MAX (金/米/兵/士気)",
        "2. 隣接敵城を即座に占領",
        "3. 1年経過 (武将加齢・寿命判定)",
        "4. 静観するモード切替",
        "5. 難易度切替 (初級 / 上級)",
        "6. エンディング評価プレビュー"
    };
    (void)sc;
    hal_video_fill_rect(DBG_PX, DBG_PY, DBG_PW, DBG_PH, 1);
    hal_video_draw_rect(DBG_PX, DBG_PY, DBG_PW, DBG_PH, 3);
    hal_video_draw_rect(DBG_PX + 2, DBG_PY + 2, DBG_PW - 4, DBG_PH - 4, 6);

    char hdr[96];
    snprintf(hdr, sizeof(hdr), "%s [C#%d] %s/%s",
             sj("デバッグ"), castle_id,
             turn_difficulty_name(cfg ? cfg->difficulty : 0),
             (cfg && cfg->spectate_mode) ? "SPEC" : "PLAY");
    text(DBG_PX + 14, DBG_PY + 12, hdr, 6);

    for (int i = 0; i < HUD_DEBUG_ITEM_COUNT; i++) {
        int y = DBG_IY + i * (DBG_IH + 4);
        bool sel = (i == selected_idx);
        hal_video_fill_rect(DBG_PX + 12, y, DBG_PW - 24, DBG_IH, sel ? 4 : 0);
        hal_video_draw_rect(DBG_PX + 12, y, DBG_PW - 24, DBG_IH, sel ? 6 : 7);
        text(DBG_PX + 20, y + 5, sj(k_items_utf8[i]), sel ? 6 : 7);
    }

    char foot[64];
    snprintf(foot, sizeof(foot), "Y:%d/%02d  F12 / ESC : CLOSE",
             ts ? ts->year : 1180, ts ? ts->month : 9);
    text(DBG_PX + 14, DBG_PY + DBG_PH - 22, foot, 6);
}

bool hud_debug_exec(int action_idx, Scenario *sc, TurnState *ts,
                    GameSettings *cfg, int castle_id, uint32_t *rng,
                    char *out_msg, size_t out_sz) {
    if (!sc || !ts) return false;
    switch (action_idx) {
        case 0: { // Max resources on selected castle
            if (castle_id < 0 || castle_id >= sc->num_castles) return false;
            ScenarioCastle *cs = &sc->castles[castle_id];
            cs->gold   = 9999;
            cs->rice   = 9999;
            cs->troops = 5000;
            cs->morale = 100;
            if (out_msg && out_sz > 0) snprintf(out_msg, out_sz, "MAX_RES C#%d", castle_id);
            return true;
        }
        case 1: { // Annex first adjacent enemy castle (fallback: any enemy castle)
            int target = -1;
            if (castle_id >= 0 && castle_id < sc->num_castles) {
                const ScenarioCastle *cs = &sc->castles[castle_id];
                for (int k = 0; k < cs->num_conns; k++) {
                    int nb = cs->conns[k];
                    if (nb >= 0 && nb < sc->num_castles &&
                        sc->castles[nb].faction_id != ts->player_faction) {
                        target = nb;
                        break;
                    }
                }
            }
            if (target < 0) {
                for (int i = 0; i < sc->num_castles; i++) {
                    if (sc->castles[i].faction_id != ts->player_faction) {
                        target = i;
                        break;
                    }
                }
            }
            if (target < 0) return false;
            sc->castles[target].faction_id = ts->player_faction;
            if (out_msg && out_sz > 0) snprintf(out_msg, out_sz, "ANNEX C#%d", target);
            return true;
        }
        case 2: { // Advance 1 year + officer aging
            ts->year++;
            sc->year = (uint16_t)ts->year;
            int deaths = 0, retires = 0;
            int aged = turn_officer_annual_aging(sc, rng, &deaths, &retires);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "YEAR+1 aged=%d d=%d r=%d", aged, deaths, retires);
            }
            return true;
        }
        case 3: { // Toggle spectate mode (静観する)
            if (!cfg) return false;
            cfg->spectate_mode = !cfg->spectate_mode;
            turn_set_mirumiru_mode(ts, cfg->spectate_mode);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "SPECTATE=%d", cfg->spectate_mode ? 1 : 0);
            }
            return true;
        }
        case 4: { // Toggle difficulty (初級 <-> 上級)
            if (!cfg) return false;
            cfg->difficulty = (cfg->difficulty == 0) ? 1 : 0;
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "DIFF=%s", turn_difficulty_name(cfg->difficulty));
            }
            return true;
        }
        case 5: { // Preview ending evaluation
            EndingEvaluation ev;
            event_eval_ending_variant(sc, ts->player_faction, 1180, 9,
                                      ts->year, ts->month, &ev);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "END=%s SCORE=%d GRADE=%c",
                         event_ending_name(ev.variant), ev.score, ev.grade);
            }
            return true;
        }
        default:
            return false;
    }
}

// ---------------------------------------------------------------------------
// V38A: Environment Settings Modal (S) & Campaign Chronicle Viewer (H)
// ---------------------------------------------------------------------------

#define SET_PX 160
#define SET_PY 80
#define SET_PW 320
#define SET_PH 224
#define SET_IY (SET_PY + 42)
#define SET_IH 26

int hud_settings_hit_item(int mx, int my) {
    if (mx < SET_PX + 12 || mx >= SET_PX + SET_PW - 12) return -1;
    for (int i = 0; i < HUD_SETTINGS_ITEM_COUNT; i++) {
        int y = SET_IY + i * (SET_IH + 4);
        if (my >= y && my < y + SET_IH) return i;
    }
    return -1;
}

bool hud_settings_toggle(GameSettings *cfg, int item_idx) {
    if (!cfg) return false;
    switch (item_idx) {
        case 0: cfg->difficulty = (cfg->difficulty == 0) ? 1 : 0; return true;
        case 1: cfg->msg_speed = (cfg->msg_speed + 1) % 3; return true;
        case 2: cfg->anim_enabled = !cfg->anim_enabled; return true;
        case 3: cfg->se_enabled = !cfg->se_enabled; return true;
        case 4: cfg->spectate_mode = !cfg->spectate_mode; return true;
        default: return false;
    }
}

void hud_settings_render(const GameSettings *cfg, int selected_idx) {
    GameSettings def;
    if (!cfg) { turn_settings_default(&def); cfg = &def; }

    hal_video_fill_rect(SET_PX, SET_PY, SET_PW, SET_PH, 1);
    hal_video_draw_rect(SET_PX, SET_PY, SET_PW, SET_PH, 6);
    hal_video_draw_rect(SET_PX + 2, SET_PY + 2, SET_PW - 4, SET_PH - 4, 7);

    text(SET_PX + 14, SET_PY + 12, sj("環境設定 (SETTINGS)"), 6);

    char rows[HUD_SETTINGS_ITEM_COUNT][64];
    snprintf(rows[0], sizeof(rows[0]), "%s : %s", sj("難易度"),
             cfg->difficulty ? sj("上級 (90%/120%)") : sj("初級 (115%/85%)"));
    snprintf(rows[1], sizeof(rows[1]), "%s : %s", sj("表示時間"),
             turn_msg_speed_name(cfg->msg_speed));
    snprintf(rows[2], sizeof(rows[2]), "%s : %s", sj("アニメ"),
             cfg->anim_enabled ? sj("見る (ON)") : sj("見ない (OFF)"));
    snprintf(rows[3], sizeof(rows[3]), "%s : %s", sj("効果音"),
             cfg->se_enabled ? "ON (OPL2)" : "OFF");
    snprintf(rows[4], sizeof(rows[4]), "%s : %s", sj("静観する"),
             cfg->spectate_mode ? "ON (AI)" : "OFF");

    for (int i = 0; i < HUD_SETTINGS_ITEM_COUNT; i++) {
        int y = SET_IY + i * (SET_IH + 4);
        bool sel = (i == selected_idx);
        hal_video_fill_rect(SET_PX + 12, y, SET_PW - 24, SET_IH, sel ? 4 : 0);
        hal_video_draw_rect(SET_PX + 12, y, SET_PW - 24, SET_IH, sel ? 6 : 7);
        text(SET_PX + 20, y + 5, rows[i], sel ? 6 : 7);
    }

    text(SET_PX + 14, SET_PY + SET_PH - 22, sj("CLICK/ENTER:切替  S/ESC:閉じる"), 6);
}

void hud_chronicle_render(const CampaignChronicle *chron, int scroll) {
    const int cx = 72, cy = 48, cw = 496, ch = 300;
    hal_video_fill_rect(cx, cy, cw, ch, 1);
    hal_video_draw_rect(cx, cy, cw, ch, 6);
    hal_video_draw_rect(cx + 2, cy + 2, cw - 4, ch - 4, 7);

    char hdr[64];
    snprintf(hdr, sizeof(hdr), "%s (%d/%d)", sj("戦績年表"),
             chron ? chron->count : 0, CHRONICLE_MAX_ENTRIES);
    text(cx + 14, cy + 10, hdr, 6);

    if (!chron || chron->count == 0) {
        text(cx + 20, cy + 56, sj("まだ記録はありません。"), 7);
    } else {
        int max_vis = 10;
        if (scroll < 0) scroll = 0;
        if (scroll > chron->count - 1) scroll = chron->count - 1;
        for (int i = 0; i < max_vis && (scroll + i) < chron->count; i++) {
            const ChronicleEntry *e = &chron->entries[scroll + i];
            char line[96];
            snprintf(line, sizeof(line), "%04d/%02d  %s", e->year, e->month, e->text);
            text(cx + 16, cy + 40 + i * 22, line, (e->kind == 1) ? 6 : 7);
        }
    }
    text(cx + 14, cy + ch - 22, sj("UP/DOWN:スクロール  H/ESC:閉じる"), 6);
}

// ---------------------------------------------------------------------------
// V40C: Authentic PC-98 640x400 Double-Bevel UI Frame & Story Scene Renderer
// ---------------------------------------------------------------------------

void hud_pc98_draw_frame(int x, int y, int w, int h, uint8_t bg_col,
                         uint8_t outer_col, uint8_t inner_col) {
    if (w < 8 || h < 8) return;
    hal_video_fill_rect(x, y, w, h, bg_col);
    hal_video_draw_rect(x, y, w, h, outer_col);
    hal_video_draw_rect(x + 2, y + 2, w - 4, h - 4, inner_col);
    // PC-98 KOEI corner ornament pixels
    hal_video_draw_pixel(x + 1, y + 1, outer_col);
    hal_video_draw_pixel(x + w - 2, y + 1, outer_col);
    hal_video_draw_pixel(x + 1, y + h - 2, outer_col);
    hal_video_draw_pixel(x + w - 2, y + h - 2, outer_col);
}

void hud_story_render(const StoryPlayer *sp, const ImageDecoded *cg,
                      const ImageDecoded *portrait, int frame_cnt) {
    if (!sp || !sp->active) return;

    // Top event title bar (PC-98 640x20)
    hal_video_fill_rect(0, 0, PC98_WIDTH, PC98_UI_TOPBAR_H, 1);
    hal_video_draw_rect(0, 0, PC98_WIDTH, PC98_UI_TOPBAR_H, 6);
    const StorySceneDef *def = story_scene_def(sp->scene_id);
    char hdr[96];
    snprintf(hdr, sizeof(hdr), "%s  [4:%04d]  %s",
             sj("歴史絵巻"), sp->cur_idx, def ? def->title_ascii : "");
    text(16, 2, hdr, 6);

    // Centered Mainevt.gp CG illustration above dialogue box
    if (cg && cg->pixels && cg->width > 0 && cg->height > 0) {
        int gx = (PC98_WIDTH - cg->width) / 2;
        int gy = PC98_UI_CG_Y;
        hud_pc98_draw_frame(gx - 8, gy - 8, cg->width + 16, cg->height + 16, 0, 6, 7);
        hal_video_blit_indexed(gx, gy, cg->width, cg->height, cg->pixels, cg->width);
    }

    // Bottom PC-98 double-bevel dialogue window (24, 272, 592, 104)
    hud_pc98_draw_frame(PC98_UI_STORY_X, PC98_UI_STORY_Y,
                        PC98_UI_STORY_W, PC98_UI_STORY_H, 1, 6, 7);

    int tx = PC98_UI_STORY_X + 16;
    if (portrait && portrait->pixels && portrait->width > 0 && portrait->height > 0) {
        hal_video_draw_rect(PC98_UI_PORTRAIT_X - 1, PC98_UI_PORTRAIT_Y - 1,
                            portrait->width + 2, portrait->height + 2, 6);
        hal_video_blit_indexed(PC98_UI_PORTRAIT_X, PC98_UI_PORTRAIT_Y,
                               portrait->width, portrait->height,
                               portrait->pixels, portrait->width);
        tx = PC98_UI_PORTRAIT_X + portrait->width + 16;
    }

    // Slice revealed prefix for typewriter effect and wrap cleanly at 42 bytes/line
    char vis[512];
    int rlen = sp->reveal_chars;
    if (rlen > (int)sizeof(vis) - 1) rlen = (int)sizeof(vis) - 1;
    if (rlen < 0) rlen = 0;
    memcpy(vis, sp->cur_text, (size_t)rlen);
    vis[rlen] = '\0';

    int ty = PC98_UI_STORY_Y + 14;
    const char *p = vis;
    for (int row = 0; row < 4 && *p; row++) {
        char line[80];
        int li = 0;
        while (*p && *p != '\n' && li < 48) {
            uint8_t c = (uint8_t)*p;
            if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
                if (li + 2 > 48 || p[1] == '\0') break;
                line[li++] = *p++;
                line[li++] = *p++;
            } else {
                line[li++] = *p++;
            }
        }
        if (*p == '\n') p++;
        line[li] = '\0';
        text(tx, ty + row * 19, line, 7);
    }

    // Interactive Y/N branch prompt or blinking PC-98 wait cursor
    if (story_player_is_waiting_choice(sp)) {
        hud_pc98_draw_frame(PC98_UI_STORY_X + PC98_UI_STORY_W - 196,
                            PC98_UI_STORY_Y - 34, 196, 30, 1, 6, 7);
        text(PC98_UI_STORY_X + PC98_UI_STORY_W - 184,
             PC98_UI_STORY_Y - 27, sj("Y:はい   N:いいえ"), 6);
    } else if (sp->reveal_chars >= sp->total_chars && ((frame_cnt / 15) & 1) == 0) {
        text(PC98_UI_STORY_X + PC98_UI_STORY_W - 28,
             PC98_UI_STORY_Y + PC98_UI_STORY_H - 22, sj("▼"), 6);
    }
}
