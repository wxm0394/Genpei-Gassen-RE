#ifndef YPHZ_AI_H
#define YPHZ_AI_H

#include <stdbool.h>

#include "scenario.h"
#include "turn.h"

// ---------------------------------------------------------------------------
// Non-player faction AI.
//
// ai_run_turn() is called once per month, right after the player presses 終了
// (turn_end resets the action flags first).  Every living clan other than the
// human's gets:
//
//   1. Domestic orders  — 徴兵 when the garrison is under-strength and gold +
//      provisions allow it, otherwise 徴税 when the treasury is low, otherwise
//      開発.  Handled through turn_run_faction_command().
//   2. Strategic attacks — a castle with a comfortable troop margin may march
//      on a markedly weaker adjacent enemy castle.  AI-vs-AI sieges are
//      auto-resolved through the kassen damage model; attacks aimed at the
//      *player* are queued so the host can launch an interactive defence.
//
// Everything is deterministic (a per-(year,month,faction) xorshift), so
// headless runs with --ai-step are reproducible.
// ---------------------------------------------------------------------------

#define AI_MAX_PENDING 8
#define AI_LOG_LINES   192
#define AI_LOG_LEN     128

#pragma pack(push, 1)

typedef struct {
    int from;       // attacking (AI) castle
    int to;         // defending (player) castle
    int officer;    // AI commander
} AiPendingBattle;

typedef struct {
    int domestic;       // AI domestic commands executed
    int attacks;        // AI attacks launched (both kinds)
    int captures;       // AI-vs-AI captures
    int pending_count;  // attacks on the player awaiting an interactive battle
    int pending_idx;    // next pending battle to play (host bookkeeping)
    AiPendingBattle pending[AI_MAX_PENDING];
    int  log_count;
    char log[AI_LOG_LINES][AI_LOG_LEN];
} AiReport;

#pragma pack(pop)

// Run one AI month for every non-player faction.
void ai_run_turn(TurnState *ts, Scenario *sc, AiReport *report);

// ---------------------------------------------------------------------------
// V10/V13: strategic adjacent-target selector (43B3 overlay, linear 0x22856)
// and 3B1A:5BC8 ROI ratio calculator.
//
// The original function is reached from the per-castle decision context
// prepared at linear 0x226E0. Its inputs are the shared words:
//   0x920A acting castle, 0x920C reference castle A, 0x920E reference castle B,
//   0x9210 actor faction, 0x9212 route-cost source / active faction,
//   0x9216 current ratio.
//
// 3B1A:5BC8 computes:
//   ratio = (value * 100) / (value + cost), or 50 when value == cost == 0.
// ---------------------------------------------------------------------------

// 3B1A:5BC8 ROI ratio calculator.
int ai_calc_ratio_5bc8(int value, int cost);

typedef int (*AiTargetScoreFn)(const Scenario *sc, int castle_id, void *user);

typedef struct {
    int castle;     // chosen adjacent castle, or -1
    int reference;  // reference castle actually used (A or B)
    int distance;   // matrix[candidate][reference]
    int officers;   // officer count at the candidate
    int ratio;      // chosen candidate's 8-bit ratio; actor's current ratio when castle == -1
} AiAdjacentTarget;

int ai_choose_adjacent_target_22856(const Scenario *sc, int castle_id,
                                    int own_faction, int ref_castle_a,
                                    int ref_castle_b, int route_source,
                                    int current_ratio,
                                    AiTargetScoreFn score_fn, void *user,
                                    AiAdjacentTarget *out);

// ---------------------------------------------------------------------------
// V16/V17: Per-castle decision context (DS:0x9202..0x9220, built at 0x226E0).
//
// Live DOSBox dynamic tracing (V16/V17) confirmed:
//   - Script VM 0x38CD:12E0 writes DS:0x9212 (active faction / route context)
//   - VM return trampoline 0x38CD:0A26 dispatches 0x226E0 (void ctx builder)
//   - VM return trampoline 0x38CD:0A48 dispatches 0x22F60 (gate) & 0x2337E (act4)
// ---------------------------------------------------------------------------
typedef struct {
    int castle_id;       // DS:0x920A acting castle
    int ref_a;           // DS:0x920C nearest enemy castle
    int ref_b;           // DS:0x920E nearest friendly castle
    int faction_id;      // DS:0x9210 actor faction
    int ds9212_faction;  // DS:0x9212 VM-written active faction context
    int value_71b8;      // castle economic/garrison value
    int roi_5bc8;        // DS:0x9216 ROI ratio via 3B1A:5BC8 (0..100)
    int stance;          // DS:0x9220 stance (4=aggressive, 1=defensive)
} AiContext9202;

bool ai_build_context_226e0(const Scenario *sc, int faction, int castle_id,
                            int owned_castles, AiContext9202 *out);

// ---------------------------------------------------------------------------
// V13: Original 0x22D82 army dispatch executor and 31CA:0A22 march worker.
//
// In Main.exe at file offset 0x12834 (runtime 0x22D82):
//   - Verifies governor of source castle;
//   - Checks destination capacity (strictly <= 15 officers);
//   - Preserves at least 5 officers if the clan daimyo is present;
//   - Scales garrison transfer by ROI ratio [0x9216] and stance [0x9220]
//     (div 3 on stance 4, div 2 otherwise);
//   - Calls 31CA:0A22 to reassign officers and transfer garrison.
// Returns the number of officers dispatched, or 0 on rejection.
// ---------------------------------------------------------------------------
int ai_dispatch_army_22d82(TurnState *ts, Scenario *sc, int src_castle,
                           int dst_castle, int stance, int roi_ratio);

// ---------------------------------------------------------------------------
// V13/V17: Original 0x2303C (0x12bb6) 6-way action dispatcher
// (overlay 31CA:100C..12B8 / linear 0x32C0C..0x32EB8).
//
// Actions:
//   0: Charity / Peasant Loyalty (Morale boost)
//   1: Fortification Repair (Defense boost)
//   2: Land Development (Kokudaka / Rice boost)
//   3: Military Drill (Training boost, capped at 100 — V17 live trace verified)
//   4: Troop Recruitment (Garrison boost)
//   5: Officer Reward (Loyalty boost)
//
// ai_dispatch_action_2303c() executes a specific action_id (0..5), returning
// action_id on success or -1 if preconditions/resources fail.
// ai_domestic_eval_and_act_2303c() tries branches 0..5 in order (legacy V13).
// ---------------------------------------------------------------------------
int ai_dispatch_action_2303c(TurnState *ts, Scenario *sc, int faction,
                             int castle, int action_id, AiReport *rep);

int ai_domestic_eval_and_act_2303c(TurnState *ts, Scenario *sc, int faction,
                                   int castle, AiReport *rep);

// Run the full original decision pipeline (V16/V17 0x226E0 context ->
// 0x22F60 strategic gate [offensive attack + 0x22856/0x22D82 reinforce] ->
// balanced 6-way 0x2303C domestic dispatch).
void ai_run_turn_original(TurnState *ts, Scenario *sc, AiReport *report);


// ---------------------------------------------------------------------------
// V35: Exact Main.exe native 8086 AI strength, neighbor attack & BFS hop
// (3B1A:5BC8, 28FD:70F0, 28FD:71B8, 2078:307C, 2078:2130)
// ---------------------------------------------------------------------------
int ai_strength_ratio_pct_native(uint16_t my_str, uint16_t enemy_str);
uint16_t ai_castle_defense_strength_native(const Scenario *sc, int castle_id);
int ai_eval_neighbor_attack_native(const Scenario *sc, int castle_id, uint16_t my_str,
                                   int rand_pct, int *out_best_ratio);
int ai_pick_reinforce_hop_native(const Scenario *sc, int src_castle, int target_castle,
                                 int *out_hop_dist);


// ---------------------------------------------------------------------------
// V40: Bit-exact Main.exe mod07..mod08 P-Code AI competence & unit AP formulas
// (2078:43FA / 0x24B7A, 2078:4660 / 0x24DE0)
// ---------------------------------------------------------------------------
bool ai_officer_competent_2078_43fa(const ScenarioOfficer *o);
int  ai_unit_ap_2078_4660(int morale, bool on_castle, bool has_skill_flag, int cmd_lead);


// V43: Bit-exact Main.exe mod18/mod19/mod20 P-Code officer qualification formulas
// (31CA:0258 / 0x31EF8, 31CA:013E / 0x31DDE, 31CA:1062 / 0x32D02)
bool ai_officer_court_qual_31ca_0258(const ScenarioOfficer *o);
bool ai_officer_civil_spec_31ca_013e(const ScenarioOfficer *o);
bool ai_officer_commander_qual_31ca_1062(const ScenarioOfficer *o);


// V45: Live execution telemetry verifying V40-V44 formulas run inside active loops
void ai_live_formula_stats(uint32_t *out_dom_75, uint32_t *out_cmd_qual, uint32_t *out_war_dip);

#endif // YPHZ_AI_H
