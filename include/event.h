#ifndef YPHZ_EVENT_H
#define YPHZ_EVENT_H

#include <stdbool.h>
#include "scenario.h"

// ---------------------------------------------------------------------------
// Historical event triggers (子任务 7).
//
// A light table links calendar dates and castle-fall milestones to a Mainevt.gp
// CG block plus an optional Message.gp keyword used to pick a line of narration.
// The host (main.c) owns the rendering; this module only answers "does an event
// fire now?".
//
// Dates follow the Genpei war chronology.  Because turn_end() advances the
// calendar *before* the AI pass, matching happens against the post-advance
// (year, month).
//
//   Mainevt.gp: 13 blocks — 0..3 = 160x128, 4..7 = 128x128, 8..12 = 32x64 icons.
// ---------------------------------------------------------------------------

#pragma pack(push, 1)

typedef struct {
    int         year;
    int         month;
    int         block;          // Mainevt.gp block (0..12)
    int         trigger_castle; // castle id whose capture fires this, or -1
    const char *name_sjis;      // headline shown over the CG
    const char *name_ascii;     // headless log label
    const char *keyword_sjis;   // Message.gp substring search, or NULL
} HistoricalEvent;

#pragma pack(pop)

int event_count(void);
const HistoricalEvent *event_at(int index);

// Index of the date-triggered event for (year, month), or -1.
int event_match_date(int year, int month);

// Index of the event fired by the fall of `castle_id`, or -1.
int event_match_castle_fall(int castle_id);


// V25: Gameplay effect applied when a historical event fires.
typedef struct {
    int d_gold;
    int d_morale;
    int d_prestige;
    int affected_castles;
} EventEffectResult;

bool event_apply_effect(int event_index, Scenario *sc, int player_faction,
                        int *prestige_inout, EventEffectResult *out);


// V33: Exact Main.exe 38CD P-Code 9-bit historical event triggers (18A6:4478..4E49)
#define EVT_BIT_KISEGAWA        0x0001u // 18A6:4478 (Scenario 0, 1180/11-1181/06, #78 & #0)
#define EVT_BIT_RETURN_KYOTO    0x0002u // 18A6:45EC (Scenario 0, 1180/12+, #45@16 & #0@30, #17<50)
#define EVT_BIT_KIYOMORI_DEATH  0x0004u // 18A6:46F0 (Scenario 0, 1181/02+, #45 & #0, rel<60)
#define EVT_BIT_YOSHINAKA_KYOTO 0x0008u // 18A6:4906 (Scenario 1, 1183/08-12, #20)
#define EVT_BIT_FUJIKAWA        0x0020u // 18A6:4A8E (Battle: Minamoto vs Taira, def<60, atk>=50)
#define EVT_BIT_KURIKARA        0x0040u // 18A6:4B2C (Battle: #20 Yoshinaka vs Taira)
#define EVT_BIT_ICHINOTANI      0x0080u // 18A6:4BBC (Battle: #1 Yoshitsune vs Taira -> -(40+r%11))
#define EVT_BIT_YASHIMA_FAN     0x0100u // 18A6:4CF2 (Battle: #1 + #40 Nasu Yoichi -> morale=100)
#define EVT_BIT_ASARI_ARROW     0x0200u // 18A6:4DD2 (Battle: #98 + #10 Asari Yoichi, no #40)

uint16_t event_check_strategic_pcode(const Scenario *sc, int scenario_idx,
                                     int year, int month, int rel_genpei,
                                     uint16_t *fired_mask);

uint16_t event_check_battle_pcode(int atk_faction, int atk_officer_id,
                                  int atk_morale, int def_faction,
                                  int def_officer_stat, int def_morale,
                                  bool has_nasu_yoichi, bool has_asari_yoichi,
                                  uint16_t *fired_mask,
                                  int *d_atk_morale, int *d_def_morale,
                                  uint32_t *rng);


// V37C: Multi-Faction Historical Endings & Campaign Chronicle
typedef enum {
    ENDING_KAMAKURA_SHOGUNATE = 0, // 源氏 (#0) -> 鎌倉幕府開創
    ENDING_HEIKE_DYNASTY,          // 平氏 (#1) -> 平家栄華再興
    ENDING_ASAHI_SHOGUN,           // 木曾源氏 (#2) -> 朝日将軍入洛
    ENDING_OSHU_GOLDEN,            // 奥州藤原氏 (#3) -> 奥州黄金王国
    ENDING_UNIFIED_REALM           // 其他大名 -> 天下泰平
} EndingVariant;

typedef struct {
    EndingVariant variant;
    int           score;
    char          grade;          // 'S', 'A', 'B', 'C'
    int           months_elapsed;
    int           castles_held;
} EndingEvaluation;

void        event_eval_ending_variant(const Scenario *sc, int winner_faction,
                                      int start_year, int start_month,
                                      int end_year, int end_month,
                                      EndingEvaluation *out);
const char *event_ending_name(EndingVariant v);
const char *event_ending_sjis(EndingVariant v);

#define CHRONICLE_MAX_ENTRIES 64

typedef struct {
    int     year;
    int     month;
    uint8_t kind;    // 0=history, 1=conquest, 2=recruit, 3=annual
    char    text[64];
} ChronicleEntry;

typedef struct {
    ChronicleEntry entries[CHRONICLE_MAX_ENTRIES];
    int            count;
} CampaignChronicle;

void event_chronicle_init(CampaignChronicle *c);
bool event_chronicle_add(CampaignChronicle *c, int year, int month,
                         uint8_t kind, const char *text);


// V39B: Campaign Chronicle text persistence (yphz_chronicle.txt)
bool event_chronicle_save(const CampaignChronicle *c, const char *path);
bool event_chronicle_load(CampaignChronicle *c, const char *path);

#endif // YPHZ_EVENT_H

