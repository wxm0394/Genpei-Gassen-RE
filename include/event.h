#ifndef YPHZ_EVENT_H
#define YPHZ_EVENT_H

#include <stdbool.h>
#include "scenario.h"
#include "message.h"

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


// ---------------------------------------------------------------------------
// V40B: Complete Message.gp Entry 4 Multi-Page Story & Historical Event Player
// ---------------------------------------------------------------------------

typedef enum {
    STORY_OPENING_S1_MINAMOTO = 0, // 4:0000..0004
    STORY_OPENING_S1_TAIRA,        // 4:0005..0009
    STORY_OPENING_S1_KISO,         // 4:0010..0014
    STORY_OPENING_S1_OSHU,         // 4:0015..0019
    STORY_OPENING_S2_MINAMOTO,     // 4:0020..0024
    STORY_OPENING_S2_TAIRA,        // 4:0025..0029
    STORY_OPENING_S2_KISO,         // 4:0030..0034
    STORY_OPENING_S2_OSHU,         // 4:0035..0039
    STORY_OPENING_S3_MINAMOTO,     // 4:0040..0044
    STORY_OPENING_S3_TAIRA,        // 4:0045..0049
    STORY_OPENING_S3_OSHU,         // 4:0050..0054
    STORY_OPENING_S4_MINAMOTO,     // 4:0055..0059
    STORY_OPENING_S4_YOSHITSUNE,   // 4:0060..0064
    STORY_OPENING_S4_OSHU,         // 4:0065..0069
    STORY_EVT_KISEGAWA,            // 0x0001: 4:0070..0082
    STORY_EVT_RETURN_KYOTO,        // 0x0002: 4:0083..0087 (choice @ 4:0084)
    STORY_EVT_KIYOMORI_DEATH,      // 0x0004: 4:0088..0093
    STORY_EVT_FUJIKAWA,            // 0x0020: 4:0094..0098
    STORY_EVT_KURIKARA,            // 0x0040: 4:0099..0102
    STORY_EVT_ICHINOTANI,          // 0x0080: 4:0103..0105
    STORY_EVT_YASHIMA_FAN,         // 0x0100: 4:0106..0114
    STORY_EVT_ASARI_ARROW,         // 0x0200: 4:0115..0121
    STORY_EVT_YOSHINAKA_KYOTO,     // 0x0008: 4:0122..0137 (choice @ 4:0130)
    STORY_SCENE_COUNT
} StorySceneId;

typedef struct {
    StorySceneId id;
    uint16_t     evt_bit;          // EVT_BIT_* or 0 for scenario opening
    int          cg_block;         // Mainevt.gp block (0..12) or -1
    int          speaker_officer;  // Primary speaker officer_id (Kaodata.gp portrait)
    int          start_idx;        // Entry 4 start string index
    int          end_idx;          // Entry 4 end string index (inclusive)
    int          choice_idx;       // Interactive Y/N prompt line in Entry 4, or -1
    int          yes_start;        // Branch if Yes
    int          yes_end;
    int          no_start;         // Branch if No
    int          no_end;
    const char  *title_ascii;
} StorySceneDef;

typedef struct {
    bool         active;
    StorySceneId scene_id;
    int          cur_idx;          // Current Entry 4 string index
    int          end_idx;          // Active branch end index
    int          page_num;         // 1-based page counter
    int          reveal_chars;     // Typewriter revealed byte count
    int          total_chars;      // Full byte length of cur_text
    bool         waiting_choice;   // True when at choice_idx awaiting Y/N
    bool         last_choice_yes;  // Recorded player decision
    int          cg_block;
    int          speaker_officer;
    char         cur_text[512];
} StoryPlayer;

const StorySceneDef *story_scene_def(StorySceneId id);
bool story_player_start(StoryPlayer *sp, StorySceneId id, const MessageFile *msgs);
bool story_player_start_for_event_bit(StoryPlayer *sp, uint16_t evt_bit, const MessageFile *msgs);
bool story_player_start_opening(StoryPlayer *sp, int scenario_idx, int faction_id, const MessageFile *msgs);
void story_player_tick(StoryPlayer *sp, int msg_speed);
bool story_player_advance(StoryPlayer *sp, const MessageFile *msgs, bool choice_yes);
bool story_player_is_waiting_choice(const StoryPlayer *sp);

#endif // YPHZ_EVENT_H

