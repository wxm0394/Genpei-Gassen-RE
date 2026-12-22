#ifndef YPHZ_TURN_H
#define YPHZ_TURN_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "scenario.h"
#include "treasure.h"
#include "event.h"

// ---------------------------------------------------------------------------
// Turn / domestic-affairs state machine.
//
// The game data (Sndata.gp) already carries the calendar and every castle's
// economy (rice = kokudaka, gold = treasury/provisions, troops, defense,
// morale, training). This module adds the missing *logic* layer: whose turn it
// is, which officers have already acted this month, the three domestic
// commands, and the end-of-month settlement.
//
// NOTE: the original scenario records have no separate "民忠 / public order"
// field, so morale (士気) doubles as the population-loyalty proxy for taxation.
// ---------------------------------------------------------------------------

#define TURN_TEXT_MAX 512

typedef enum {
    TURN_CMD_NONE = 0,
    TURN_CMD_DEVELOP,   // 開発  : spend gold -> raise kokudaka (rice) + defense
    TURN_CMD_RECRUIT,   // 徴兵  : spend gold + provisions -> raise troops
    TURN_CMD_TAX,       // 徴税  : raise gold, lower morale
    TURN_CMD_MOVE,      // 移動  : transfer an officer + troops to an own castle
    TURN_CMD_ATTACK,    // 出陣  : march on an adjacent enemy castle (starts 合戦)
    TURN_CMD_OFFICERS,  // 武将  : UI-only officer roster (no action consumed)
    TURN_CMD_END,       // 終了  : advance the calendar + settle income
    // 子任务 14/15: council-chamber commands (all consume one officer action).
    TURN_CMD_CHARITY,          // 施し      : gold + rice -> morale
    TURN_CMD_RECRUIT_OFFICER,  // 登用      : recruit an unaffiliated officer
    TURN_CMD_REWARD,           // 褒美      : gold -> officer loyalty
    TURN_CMD_DIPLOMACY,        // 親善      : gold -> faction relations / truce
    TURN_CMD_COURT,            // 朝廷献金  : gold -> prestige, rank + morale
    TURN_CMD_ENTICE,           // 調略      : gold -> enemy officer defects
    TURN_CMD_RUMOR             // 流言      : gold -> enemy morale/troops
} TurnCommand;

typedef struct {
    int     player_faction;         // clan the human is currently playing (0..14)
    int     year;                   // mirrors Scenario::year
    int     month;                  // mirrors Scenario::month (1..12)
    uint8_t acted[MAX_OFFICERS];    // 1 = this officer has already acted this month
    TreasureState treasures;        // 子任务 9: 家宝 ownership / grants
    // 子任务 14/15: court prestige and pairwise clan relations (0..100).
    int     prestige;               // 朝廷への貢献度
    int     court_rank;             // 0..5, derived from prestige
    uint8_t relations[MAX_FACTIONS][MAX_FACTIONS];
    // V27: Main.exe covert-ops intelligence state (密偵 / かむろ)
    uint8_t scouted[MAX_CASTLES];
    int     kamuro_level;           // 0..3 (かむろ spy network level)
    // V29: Shrine pilgrimage blessing counter (参拝 / 加護)
    int     blessing_turns;
    // V30: Delegation (委任), Mirumiru AI-watch (見る見る), 2P hotseat (最大2人)
    uint8_t delegated[MAX_CASTLES];
    bool    mirumiru_mode;
    int     player2_faction;        // -1 = single-player, 0..14 = 2P clan
} TurnState;

typedef struct {
    bool        ok;
    TurnCommand cmd;
    int         officer_id;         // acting officer (-1 for end-turn/failure)
    int         castle_id;
    char        text[TURN_TEXT_MAX];// SJIS/ASCII report for the dialogue box
    int         d_gold;
    int         d_rice;
    int         d_troops;
    int         d_morale;
    int         d_defense;
} TurnResult;

// Initialise the turn state, seeding year/month from the loaded scenario.
void turn_init(TurnState *ts, const Scenario *sc, int faction_id);

// Clear every officer's "already acted" flag (start of a new month).
void turn_reset_actions(TurnState *ts);

bool turn_officer_has_acted(const TurnState *ts, int officer_id);

// First idle, active officer of `faction_id` stationed at `castle_id`
// (the castle lord is preferred). Returns -1 when everyone has acted.
int turn_find_idle_officer(const Scenario *sc, const TurnState *ts, int castle_id);

// Same, for an explicit faction (used by the non-player AI).
int turn_find_idle_officer_faction(const Scenario *sc, const TurnState *ts,
                                   int faction_id, int castle_id);

// Enumerate the active officers of `faction_id` stationed at `castle_id`.
// Returns the number written to ids (up to max_ids), ordered by officer id.
int turn_list_castle_officers(const Scenario *sc, int faction_id, int castle_id,
                              int *ids, int max_ids);

// Enumerate adjacent castles owned by the same faction (移動 destinations).
int turn_list_move_targets(const Scenario *sc, int from_castle, int faction_id,
                           int *out, int max_out);

// Highest-war idle officer at `castle_id` (for 出陣), -1 when none is free.
int turn_find_attack_officer(const Scenario *sc, const TurnState *ts,
                             int castle_id);

// Same, for an explicit faction (used by the non-player AI).
int turn_find_attack_officer_faction(const Scenario *sc, const TurnState *ts,
                                     int faction_id, int castle_id);

// Transfer `officer_id` plus part of the garrison from `from_castle` to a
// connected friendly castle. Consumes the officer's action.
bool turn_move_officer(TurnState *ts, Scenario *sc, int from_castle, int to_castle,
                       int officer_id, TurnResult *res);

// Command costs / caps (used by the UI to grey out or explain actions).
int turn_develop_cost(const ScenarioCastle *cs);
int turn_recruit_gold_cost(const ScenarioCastle *cs);
int turn_recruit_rice_cost(const ScenarioCastle *cs);
int turn_recruit_cap(const ScenarioCastle *cs);

// Execute a domestic command for `castle_id`, auto-selecting the first idle
// officer. DEVELOP/RECRUIT/TAX consume that officer's action; END advances the
// month and settles income for every castle. Returns res->ok.
bool turn_run_command(TurnState *ts, Scenario *sc, int castle_id,
                      TurnCommand cmd, TurnResult *res);

// Same, but with an explicit acting officer (-1 = auto-select the first idle
// officer). Used by the roster-driven "choose an officer" UI flow.
bool turn_run_command_officer(TurnState *ts, Scenario *sc, int castle_id,
                              TurnCommand cmd, int officer_id, TurnResult *res);

// Faction-parameterised domestic command used by the non-player AI. Accepts
// DEVELOP / RECRUIT / TAX for any faction (not just the player) and marks the
// acting officer as spent. END / MOVE / ATTACK are rejected here.
bool turn_run_faction_command(TurnState *ts, Scenario *sc, int faction_id,
                              int castle_id, TurnCommand cmd, int officer_id,
                              TurnResult *res);

// End-of-month settlement: month++ (with year rollover), per-castle income,
// quarterly harvest growth, and action reset. Also used via TURN_CMD_END.
bool turn_end(TurnState *ts, Scenario *sc, TurnResult *res);

const char* turn_command_name(TurnCommand cmd);  // SJIS label
const char* turn_command_ascii(TurnCommand cmd); // headless log label

// 子任务 14/15: pairwise clan relations (0..100, initial 50, self 100).
int  turn_relation(const TurnState *ts, int a, int b);
void turn_set_relation(TurnState *ts, int a, int b, int value);

// V24: Original Main.exe (0x4ce50..0x4cedf) court rank table & diplomacy/court helpers.
#define TURN_COURT_RANK_COUNT 8

typedef struct {
    const char *name_sjis;
    const char *name_ascii;
    uint8_t     flags;
    uint8_t     tier;
    uint8_t     rank_sub;
    uint8_t     prestige_val;
    int         min_prestige;
} CourtRankDef;

const CourtRankDef *turn_court_rank_def(int rank);
const char         *turn_court_rank_name_sjis(int rank);
const char         *turn_court_rank_ascii(int rank);
int                 turn_court_rank_for_prestige(int prestige);

// Original diplomacy (友好度/持参金) and court petition (朝廷に奏上) evaluators.
int turn_diplomacy_eval(int politics, int charm, int gift_gold, int cur_rel);
int turn_court_eval(int politics, int gift_gold, int cur_prestige, int *out_rank);

// V26: Main.exe (0x51a55..0x51d45) 4-branch domestic dev, rice market & training
typedef enum {
    TURN_DEV_FARM = 0,   // 開墾 (Main.exe @ 0x51d08)
    TURN_DEV_COMMERCE,   // 商業奨励 (0x51d15)
    TURN_DEV_SECURITY,   // 治安活動 (0x51d1e)
    TURN_DEV_GOLDMINE,   // 金山開発 (0x51d27)
    TURN_DEV_KIND_COUNT
} TurnDevelopKind;

const char *turn_develop_kind_name(TurnDevelopKind kind);
const char *turn_develop_kind_ascii(TurnDevelopKind kind);
bool turn_run_develop_kind(TurnState *ts, Scenario *sc, int castle_id,
                           int officer_id, TurnDevelopKind kind, TurnResult *res);

// Rice market (米売 / 米買, Main.exe @ 0x51a55..0x51a5a): gold per 100 koku.
int  turn_rice_market_rate(int month);
bool turn_rice_trade(TurnState *ts, Scenario *sc, int castle_id, int officer_id,
                     bool buy_rice, int rice_amount, TurnResult *res);

// Troop training (雑兵訓練 / 流鏑馬, Main.exe @ 0x51a99..0x51ab2): training 0..100.
bool turn_train_troops(TurnState *ts, Scenario *sc, int castle_id, int officer_id,
                       bool yabusame, TurnResult *res);

// V27: Main.exe (0x50d04..0x50d9c) disasters & good/bad harvest years
typedef enum {
    TURN_SEASON_NORMAL = 0, // 平年 (100% harvest)
    TURN_SEASON_BUMPER,     // 豊作 (140% harvest, morale +3)
    TURN_SEASON_POOR,       // 凶作 (65% harvest, morale -4)
    TURN_SEASON_TYPHOON,    // 台風 (defense -12%, rice -10%, morale -5)
    TURN_SEASON_PLAGUE,     // 疫病 (troops -12%, morale -8)
    TURN_SEASON_EVENT_COUNT
} TurnSeasonEvent;

typedef struct {
    TurnSeasonEvent kind;
    int             circuit_id;       // 0..7 or -1 for nationwide
    int             harvest_mult_pct; // 65, 100, or 140
    int             affected_castles;
    int             total_d_rice;
    int             total_d_troops;
    int             total_d_defense;
} TurnSeasonReport;

const char     *turn_season_event_name(TurnSeasonEvent ev);
const char     *turn_season_event_ascii(TurnSeasonEvent ev);
TurnSeasonEvent turn_eval_season_event(int year, int month, int *out_circuit);
int             turn_projected_harvest(const ScenarioCastle *cs, TurnSeasonEvent ev);
bool            turn_apply_season_event(Scenario *sc, TurnSeasonEvent ev,
                                        int circuit_id, TurnSeasonReport *out);

// V27: Main.exe (0x51a5f..0x52020) covert operations (密偵 / 焼き討ち / 兵奪 / かむろ)
typedef enum {
    TURN_COVERT_SPY = 0,   // 密偵 (Main.exe @ 0x51b0b, 0x5201b)
    TURN_COVERT_ARSON,     // 焼き討ち (Main.exe @ 0x51b10, 0x52012)
    TURN_COVERT_RAID,      // 兵奪 (Main.exe @ 0x51b28)
    TURN_COVERT_KAMURO,    // かむろ (Main.exe @ 0x4ee57, 0x51a5f)
    TURN_COVERT_OP_COUNT
} TurnCovertOp;

typedef struct {
    bool ok;
    bool success;
    int  chance_pct;
    int  target_castle;
    int  intel_troops;
    int  intel_defense;
    int  intel_gold;
    int  intel_rice;
    int  intel_morale;
    int  d_enemy_rice;
    int  d_enemy_defense;
    int  d_enemy_troops;
    int  d_own_troops;
    char text[TURN_TEXT_MAX];
} TurnCovertResult;

const char *turn_covert_op_name(TurnCovertOp op);
const char *turn_covert_op_ascii(TurnCovertOp op);
bool        turn_run_covert_op(TurnState *ts, Scenario *sc, int from_castle,
                               int target_castle, int officer_id,
                               TurnCovertOp op, TurnCovertResult *out);

// V29: Main.exe (0x51a71..0x51f90) transport, waka banquet, shrine pilgrimage,
//      merchant treasure trade & officer appoint/dismiss
bool turn_transport_supplies(TurnState *ts, Scenario *sc, int from_castle,
                             int to_castle, int officer_id,
                             int gold_amt, int rice_amt, int troop_amt,
                             TurnResult *res);
bool turn_hold_waka_banquet(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, TurnResult *res);
bool turn_shrine_pilgrimage(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, TurnResult *res);
bool turn_merchant_treasure(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, int item_id, bool buy,
                            TurnResult *res);
bool turn_appoint_lord(TurnState *ts, Scenario *sc, int castle_id,
                       int new_lord_id, TurnResult *res);
bool turn_dismiss_officer(TurnState *ts, Scenario *sc, int castle_id,
                          int target_officer_id, TurnResult *res);

// V30: Remaining Main.exe menu commands (脅迫/服従要請, 委任, 巡検, 編成,
//      白拍子/政子/狩猟, 見る見るモード, 2P hotseat)
typedef enum {
    TURN_NPC_SHIRABYOSHI = 0, // 白拍子 (Main.exe @ 0x51ad9)
    TURN_NPC_MASAKO,          // 政子   (Main.exe @ 0x51ae2)
    TURN_NPC_HUNT,            // 狩猟   (Main.exe @ 0x511b4)
    TURN_NPC_ACTION_COUNT
} TurnNpcAction;

bool turn_coerce_vassal(TurnState *ts, Scenario *sc, int from_castle,
                        int target_castle, int officer_id, TurnResult *res);
void turn_set_castle_delegated(TurnState *ts, int castle_id, bool delegated);
bool turn_is_castle_delegated(const TurnState *ts, int castle_id);
bool turn_run_inspection(TurnState *ts, Scenario *sc, int castle_id,
                         int officer_id, TurnResult *res);
bool turn_reorganize_troops(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, int assign_troops, TurnResult *res);
bool turn_run_npc_action(TurnState *ts, Scenario *sc, int castle_id,
                         int officer_id, TurnNpcAction action, TurnResult *res);
void turn_set_mirumiru_mode(TurnState *ts, bool enabled);
void turn_set_player2_faction(TurnState *ts, int faction_id);

// Testbench cheats (子任务 14): fill the selected castle's coffers/garrison
// and clear every officer's monthly action flag.
void turn_cheat_max(TurnState *ts, Scenario *sc, int castle_id);
void turn_cheat_reset_actions(TurnState *ts);


// V33: Exact Main.exe 38CD P-Code domestic & court probability helpers (31CA)
int turn_waka_success_prob_pcode(int charm);      // 31CA:35AE -> (charm >> 1) + 50
int turn_pilgrimage_success_prob_pcode(int stat); // 31CA:1F68 -> (stat * 2) / 3


// V36: March Phase (行軍戦略) field corps & commands (2078:6CA2..71AE)
typedef struct {
    int  faction_id;
    int  home_castle;
    int  cur_castle;
    int  leader_id;
    int  officer_ids[8];
    int  num_officers;
    int  gold;
    int  food;
    int  troops;
    int  discipline;
    int  morale;
    bool active;
} MarchCorps;

typedef struct {
    int enemy_troops;
    int enemy_gold;
    int enemy_food;
    int enemy_officers;
    bool exact;
} MarchScoutReport;

bool turn_march_deploy(Scenario *sc, int src_castle, const int *officer_ids, int num_officers,
                       int gold, int food, int troops, MarchCorps *out_corps);
int  turn_march_monthly_upkeep(MarchCorps *corps, int *out_deserted);
bool turn_march_scout(const Scenario *sc, const MarchCorps *corps, int target_castle,
                      MarchScoutReport *out_rep);
int  turn_march_kangen(Scenario *sc, MarchCorps *corps, uint32_t *rng, int *out_loyalty_hits);
int  turn_march_heishi(const Scenario *sc, MarchCorps *corps, bool forage_gold,
                       uint32_t *rng, int *out_morale_gain);
bool turn_march_procure(Scenario *sc, MarchCorps *corps, int friendly_castle,
                        int take_gold, int take_food, int take_troops);
int  turn_march_rest(Scenario *sc, MarchCorps *corps, uint32_t *rng, int *out_morale_gain);
bool turn_march_return(Scenario *sc, MarchCorps *corps, int friendly_castle);

// V36: Officer lifecycle (annual aging/mortality, free/ronin recruitment, merit promotion)
int  turn_officer_annual_aging(Scenario *sc, uint32_t *rng, int *out_deaths, int *out_retirements);
bool turn_officer_recruit_free(Scenario *sc, int faction_id, int castle_id,
                               int lord_id, int target_officer_id, uint32_t *rng);
int  turn_officer_eval_promotion(ScenarioOfficer *o);


// V37B: Environment Settings & Difficulty Scaling (難易度 / 表示時間 / アニメ / 効果音 / 静観する)
typedef struct {
    int  difficulty;    // 0 = 初級 (Easy: player 115%, AI 85%), 1 = 上級 (Hard: player 90%, AI 120%)
    int  msg_speed;     // 0 = 速い (Fast), 1 = 標準 (Normal), 2 = 遅い (Slow)
    bool anim_enabled;  // アニメ (見る/見ない)
    bool se_enabled;    // 効果音 (ON/OFF)
    bool spectate_mode; // 静観する (full AI spectator mode)
} GameSettings;

void        turn_settings_default(GameSettings *s);
int         turn_difficulty_income_scale(const GameSettings *s, bool is_player);
const char *turn_difficulty_name(int difficulty);
const char *turn_msg_speed_name(int msg_speed);


// V38A/B/C: Difficulty-scaled month end + March upkeep, interactive March action dispatcher, INI persistence
bool turn_end_with_settings(TurnState *ts, Scenario *sc, const GameSettings *cfg,
                            MarchCorps *corps, int *out_march_eaten, TurnResult *res);
bool turn_march_exec_action(int btn_idx, Scenario *sc, const TurnState *ts,
                            MarchCorps *corps, int castle_id, uint32_t *rng,
                            char *out_msg, size_t out_sz);
bool turn_settings_save(const GameSettings *s, const char *path);
bool turn_settings_load(GameSettings *s, const char *path);


// V39B: Authoritative monthly campaign cycle (difficulty turn_end + march upkeep + Jan aging + P-Code events + chronicle)
bool turn_run_month_cycle(TurnState *ts, Scenario *sc, int scenario_idx,
                          const GameSettings *cfg, MarchCorps *corps,
                          CampaignChronicle *chron, uint16_t *fired_events,
                          uint32_t *rng, TurnResult *res,
                          int *out_aged, int *out_eaten, uint16_t *out_evt);


// V40: Bit-exact Main.exe mod07/mod10 P-Code diplomacy & raid attrition formulas
// (2078:15F6 / 0x21D76, 2078:1798 / 0x21F18, 2078:656A / 0x26CEA)
int  turn_diplomacy_war_penalty_2078_15f6(TurnState *ts, const Scenario *sc,
                                          int actor_faction,
                                          const int *clan_hostility_16);
int  turn_clan_inherit_diplomacy_2078_1798(TurnState *ts, int old_faction,
                                           int new_faction);
void turn_army_raid_attrition_2078_656a(TurnState *ts, int atk_faction, int def_faction,
                                        int *def_gold, int *def_rice,
                                        int *def_troops, int *def_morale,
                                        int *atk_morale, uint32_t *rng);


// V42: Bit-exact Main.exe mod14 P-Code castle court-ready officer filter (28FD:149E / 0x2A46E)
int  turn_collect_elegance100_28fd_149e(const Scenario *sc, int castle_id,
                                        bool skip_lord, int *out_ids, int max_out);


// V43: Bit-exact Main.exe mod16/mod17/mod18/mod20 P-Code quota, exchange & dev formulas
// (28FD:180E / 0x2A7DE, 31CA:0068 / 0x31D08, 31CA:0046 / 0x31CE6, 31CA:05A8 / 0x32248)
int  turn_clan_quota_28fd_180e(bool clan_active, int base_limit, int clan_stat);
int  turn_castle_gold_to_rice_31ca_0068(ScenarioCastle *c, int gold_spent);
int  turn_castle_rice_to_gold_31ca_0046(ScenarioCastle *c, int rice_spent);
int  turn_castle_dev_gain_31ca_05a8(ScenarioCastle *c, const ScenarioOfficer *o, int gold_spent);


// V44: Bit-exact Main.exe mod22/mod26 P-Code formatter & DMA helper
// (3B1A:6814 / 0x419B4, 544F:0D34 / 0x55224)
int  turn_fmt_u16_dec_3b1a_6814(uint16_t val, char *out, size_t out_sz);
int  turn_dma_blocks_544f_0d34(bool active, int byte_len);


// V45: Live execution telemetry verifying V40-V44 formulas run inside turn_run_month_cycle
void turn_live_formula_stats(uint32_t *out_cycles, uint32_t *out_eleg, uint32_t *out_quota,
                             uint32_t *out_fmt, uint32_t *out_dma);

#endif // YPHZ_TURN_H

