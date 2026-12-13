#ifndef YPHZ_HUD_H
#define YPHZ_HUD_H

#include <stdbool.h>

#include "decompress.h"
#include "raw_sprite.h"
#include "scenario.h"
#include "turn.h"
#include "event.h"

// ---------------------------------------------------------------------------
// 子任务 14/15: in-game HUD, onboarding, testbench and council chamber.
//
// This module owns *presentation only*: geometry, hit-testing and drawing.
// main.c performs the actions (turn commands, battles, events, movies,
// scenario switches) so the gameplay state stays in one place.
// ---------------------------------------------------------------------------

#define HUD_TOOLBAR_BUTTONS 8
#define HUD_TOOLBAR_Y 358
#define HUD_TOOLBAR_H 20
#define HUD_TOOLBAR_W (PC98_WIDTH / HUD_TOOLBAR_BUTTONS)

typedef enum {
    HUD_BTN_COUNCIL = 0,   // 政庁/評定
    HUD_BTN_MAP,           // 地図
    HUD_BTN_TREASURE,      // 家宝
    HUD_BTN_ROSTER,        // 武将
    HUD_BTN_SAVE,          // 保存 F5
    HUD_BTN_LOAD,          // 読込 F9
    HUD_BTN_GUIDE,         // 案内 F1
    HUD_BTN_TESTBENCH      // 試験 F2
} HudButton;

void        hud_toolbar_render(int hover);
int         hud_toolbar_hit(int mx, int my);
const char *hud_button_label(int index);   // SJIS
const char *hud_button_ascii(int index);

// ---------------------------------------------------------------------------
// Beginner's guide (F1 / [案内])
// ---------------------------------------------------------------------------

#define HUD_GUIDE_STEPS 6

typedef struct {
    bool active;
    int  step;
} HudGuide;

void hud_guide_open(HudGuide *g);
void hud_guide_close(HudGuide *g);
void hud_guide_move(HudGuide *g, int delta);
void hud_guide_render(const HudGuide *g, const ImageDecoded *advisor,
                      const Scenario *sc, const TurnState *ts, int castle_id);
// Returns 0 = prev, 1 = next, 2 = close, -1 = none.
int  hud_guide_hit_button(int mx, int my);

// ---------------------------------------------------------------------------
// Fast testbench (F2 / [試験])
// ---------------------------------------------------------------------------

typedef enum {
    HUD_TB_TAB_DOMESTIC = 0,
    HUD_TB_TAB_BATTLE,
    HUD_TB_TAB_EVENT,
    HUD_TB_TAB_SCENARIO,
    HUD_TB_TAB_COUNT
} HudTbTab;

typedef enum {
    HUD_TB_NONE = 0,
    HUD_TB_DEVELOP,
    HUD_TB_RECRUIT,
    HUD_TB_TAX,
    HUD_TB_DIPLOMACY,
    HUD_TB_ESPIONAGE,
    HUD_TB_RECRUIT_OFFICER,
    HUD_TB_MAX_RESOURCES,
    HUD_TB_RESET_ACTIONS,
    HUD_TB_ATTACK,
    HUD_TB_DEFEND,
    HUD_TB_DUEL,
    HUD_TB_GRAPPLE,
    HUD_TB_AUTO_RESOLVE,
    HUD_TB_MOVIE_OPEN,
    HUD_TB_MOVIE_END
} HudTestAction;

// Event / scenario / faction items are offset by these bases.
#define HUD_TB_EVENT_BASE     100
#define HUD_TB_SCENARIO_BASE  200
#define HUD_TB_FACTION_BASE   300

typedef struct {
    bool visible;
    int  tab;
    int  sel;
} HudTestbench;

void hud_testbench_open(HudTestbench *tb);
void hud_testbench_close(HudTestbench *tb);
void hud_testbench_move(HudTestbench *tb, int dtab, int dsel);
int  hud_testbench_item_count(int tab);
const char *hud_testbench_item_label(int tab, int idx);
int  hud_testbench_action(int tab, int idx);   // HudTestAction or base+index
int  hud_testbench_hit_tab(int mx, int my);    // 0..3, -1
int  hud_testbench_hit_item(const HudTestbench *tb, int mx, int my);
void hud_testbench_render(const HudTestbench *tb, const Scenario *sc,
                          const TurnState *ts, int castle_id);

// ---------------------------------------------------------------------------
// Council chamber ([政庁/評定], Maincmd2.gp)
// ---------------------------------------------------------------------------

typedef enum {
    HUD_COUNCIL_TAB_DOMESTIC = 0,
    HUD_COUNCIL_TAB_PERSONNEL,
    HUD_COUNCIL_TAB_DIPLOMACY,
    HUD_COUNCIL_TAB_ESPIONAGE,
    HUD_COUNCIL_TAB_MILITARY,
    HUD_COUNCIL_TAB_COUNT
} HudCouncilTab;

typedef struct {
    bool visible;
    int  tab;
    int  sel;
} HudCouncil;

void hud_council_open(HudCouncil *c);
void hud_council_close(HudCouncil *c);
void hud_council_move(HudCouncil *c, int dtab, int dsel);
int  hud_council_item_count(int tab);
const char *hud_council_item_label(int tab, int idx);
// V31: Extended council actions wiring V24-V30 subsystems into GUI buttons
typedef enum {
    HUD_CO_EXT_NONE = 0,
    HUD_CO_EXT_RICE_TRADE,   // Tab 0: 米市取引 (V26)
    HUD_CO_EXT_INSPECT_MINE, // Tab 0: 巡検 (V30)
    HUD_CO_EXT_WAKA_BANQUET, // Tab 1: 歌会を開く (V29)
    HUD_CO_EXT_NPC_COURT,    // Tab 1: 政子 (V30)
    HUD_CO_EXT_MERCHANT,     // Tab 1: 商人・珍宝 (V29)
    HUD_CO_EXT_COERCE,       // Tab 2: 脅迫・服従要請 (V30)
    HUD_CO_EXT_PILGRIMAGE,   // Tab 2: 寺社参拝 (V29)
    HUD_CO_EXT_DELEGATE,     // Tab 2: 委任切替 (V30)
    HUD_CO_EXT_SPY,          // Tab 3: 密偵 (V27)
    HUD_CO_EXT_ARSON,        // Tab 3: 焼き討ち (V27)
    HUD_CO_EXT_RAID,         // Tab 3: 兵奪 (V27)
    HUD_CO_EXT_KAMURO,       // Tab 3: かむろ (V27)
    HUD_CO_EXT_TRAIN,        // Tab 4: 流鏑馬・訓練 (V26)
    HUD_CO_EXT_TRANSPORT,    // Tab 4: 軍資輸送 (V29)
    HUD_CO_EXT_HUNT          // Tab 4: 狩猟 (V30)
} HudCouncilExtAction;

TurnCommand         hud_council_command(int tab, int idx);
HudCouncilExtAction hud_council_ext_action(int tab, int idx);
const char         *hud_council_ext_ascii(HudCouncilExtAction ext);
int  hud_council_hit_tab(int mx, int my);
int  hud_council_hit_item(const HudCouncil *c, int mx, int my);
void hud_council_render(const HudCouncil *c, const Scenario *sc,
                        const TurnState *ts, int castle_id,
                        const ImageDecoded *palace,
                        const ImageDecoded *portrait);


// ---------------------------------------------------------------------------
// V20: Kisetsu.gp (seasonal 160x128), Maincmd.gp (command icons), Montage.gp
// ---------------------------------------------------------------------------

#define HUD_KISETSU_MAX_FRAMES 11

typedef struct {
    ImageDecoded frames[HUD_KISETSU_MAX_FRAMES];
    int          count;
    bool         loaded;
} KisetsuBank;

bool        hud_kisetsu_load(KisetsuBank *kb, const char *path);
void        hud_kisetsu_free(KisetsuBank *kb);
int         hud_kisetsu_block_for_month(int month);
const char *hud_season_label_sjis(int month);
const char *hud_season_ascii(int month);
void        hud_kisetsu_render_panel(const KisetsuBank *kb, int month, bool expanded);
bool        hud_kisetsu_hit(int mx, int my, bool expanded);

void        hud_toolbar_set_maincmd(const RawSprite *sheet);
void        hud_montage_render_modal(const RawSpriteBank *bank, int tile_idx);


// ---------------------------------------------------------------------------
// V37A/B/C: March Phase GUI, 8-Skill Badges, Faction Overview Map & Debug Menu
// ---------------------------------------------------------------------------

#define HUD_MARCH_BTN_COUNT  7
#define HUD_DEBUG_ITEM_COUNT 6

void hud_format_officer_skills_ascii(uint8_t skill_bits, char *out, size_t out_sz);

void hud_march_render(const Scenario *sc, const MarchCorps *corps, int castle_id);
int  hud_march_hit_btn(int mx, int my);

void hud_faction_map_render(const Scenario *sc, const TurnState *ts);

void hud_debug_menu_render(const Scenario *sc, const TurnState *ts,
                           const GameSettings *cfg, int castle_id, int selected_idx);
int  hud_debug_hit_item(int mx, int my);
bool hud_debug_exec(int action_idx, Scenario *sc, TurnState *ts,
                    GameSettings *cfg, int castle_id, uint32_t *rng,
                    char *out_msg, size_t out_sz);


// V38A: Environment Settings GUI Modal & Campaign Chronicle Viewer
#define HUD_SETTINGS_ITEM_COUNT 5

void hud_settings_render(const GameSettings *cfg, int selected_idx);
int  hud_settings_hit_item(int mx, int my);
bool hud_settings_toggle(GameSettings *cfg, int item_idx);

void hud_chronicle_render(const CampaignChronicle *chron, int scroll);


// ---------------------------------------------------------------------------
// V40C: Authentic PC-98 640x400 Double-Bevel UI Frame & Multi-Page Story Box
// ---------------------------------------------------------------------------

#define PC98_UI_TOPBAR_H    20
#define PC98_UI_BOTBAR_Y    380
#define PC98_UI_BOTBAR_H    20
#define PC98_UI_STORY_X     24
#define PC98_UI_STORY_Y     272
#define PC98_UI_STORY_W     592
#define PC98_UI_STORY_H     104
#define PC98_UI_PORTRAIT_X  36
#define PC98_UI_PORTRAIT_Y  284
#define PC98_UI_CG_X        232
#define PC98_UI_CG_Y        48

void hud_pc98_draw_frame(int x, int y, int w, int h, uint8_t bg_col,
                         uint8_t outer_col, uint8_t inner_col);
void hud_story_render(const StoryPlayer *sp, const ImageDecoded *cg,
                      const ImageDecoded *portrait, int frame_cnt);

#endif // YPHZ_HUD_H
