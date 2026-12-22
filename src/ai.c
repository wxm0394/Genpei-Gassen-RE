#include "ai.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "kassen.h"

// ---------------------------------------------------------------------------
// Tuning knobs
// ---------------------------------------------------------------------------

#define AI_MAX_TARGETS         8    // a castle never has more than 8 neighbours
#define AI_DOMESTIC_PER_CASTLE 2    // domestic orders per castle per month
#define AI_ATTACKS_PER_FACTION 1    // strategic attacks per clan per month
#define AI_ATTACK_TROOP_MIN    400  // need this much of a garrison to march
#define AI_ATTACK_MARGIN       180  // ... and this much advantage over the target
#define AI_ATTACK_CHANCE       40   // percent chance to launch, per candidate

// ---------------------------------------------------------------------------
// Deterministic RNG (xorshift32) — seeded per (year, month, faction) so that
// --ai-step output is byte-for-byte reproducible across runs.
// ---------------------------------------------------------------------------

static uint32_t ai_rng(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static void ai_log(AiReport *rep, const char *fmt, ...) {
    if (!rep || rep->log_count >= AI_LOG_LINES) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(rep->log[rep->log_count], AI_LOG_LEN, fmt, ap);
    va_end(ap);
    rep->log_count++;
}

static const char *ai_cmd_ascii(TurnCommand cmd) {
    switch (cmd) {
        case TURN_CMD_DEVELOP: return "DEVELOP";
        case TURN_CMD_RECRUIT: return "RECRUIT";
        case TURN_CMD_TAX:     return "TAX";
        default:               return "NONE";
    }
}

// Run one domestic order, trying the preferred command then falling back.
// Returns the command that succeeded, or TURN_CMD_NONE.
static uint32_t s_ai_live_dom_75 = 0u;
static uint32_t s_ai_live_cmd_qual = 0u;
static uint32_t s_ai_live_war_dip = 0u;

void ai_live_formula_stats(uint32_t *out_dom_75, uint32_t *out_cmd_qual, uint32_t *out_war_dip) {
    if (out_dom_75)   *out_dom_75   = s_ai_live_dom_75;
    if (out_cmd_qual) *out_cmd_qual = s_ai_live_cmd_qual;
    if (out_war_dip)  *out_war_dip  = s_ai_live_war_dip;
}

static int ai_pick_live_commander_v45(const Scenario *sc, const TurnState *ts,
                                      int faction, int castle) {
    int best_qual = -1;
    int best_comp = -1;
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->faction_id != faction || o->castle_id != castle) continue;
        if (turn_officer_has_acted(ts, i)) continue;
        s_ai_live_cmd_qual++;
        if (ai_officer_commander_qual_31ca_1062(o)) {
            if (best_qual < 0 || o->lead > sc->officers[best_qual].lead) best_qual = i;
        } else if (ai_officer_competent_2078_43fa(o)) {
            if (best_comp < 0 || o->lead > sc->officers[best_comp].lead) best_comp = i;
        }
    }
    if (best_qual >= 0) return best_qual;
    if (best_comp >= 0) return best_comp;
    int oid = turn_find_attack_officer_faction(sc, ts, faction, castle);
    return (oid >= 0) ? oid : sc->castles[castle].lord_officer_id;
}

static TurnCommand ai_do_domestic(TurnState *ts, Scenario *sc, int faction,
                                  int castle, AiReport *rep) {
    ScenarioCastle *cs = &sc->castles[castle];
    TurnCommand order[3];
    int n = 0;

    int cap = turn_recruit_cap(cs);
    int gold_cost = turn_recruit_gold_cost(cs);
    int rice_cost = turn_recruit_rice_cost(cs);

    s_ai_live_dom_75++;
    if (kassen_supply_retreat_need_28fd_0c22(cs->troops, cap, false) && cs->gold >= gold_cost && cs->rice >= rice_cost) {
        order[n++] = TURN_CMD_RECRUIT;
    }
    if (cs->gold < 800) order[n++] = TURN_CMD_TAX;
    order[n++] = TURN_CMD_DEVELOP;
    if (order[n - 1] != TURN_CMD_TAX) order[n++] = TURN_CMD_TAX;

    for (int i = 0; i < n; i++) {
        TurnResult res;
        if (turn_run_faction_command(ts, sc, faction, castle, order[i], -1, &res)) {
            ai_log(rep, "faction=%2d castle=%2d %-7s officer=%3d",
                   faction, castle, ai_cmd_ascii(order[i]), res.officer_id);
            return order[i];
        }
    }
    return TURN_CMD_NONE;
}

// ---------------------------------------------------------------------------
// Monthly AI pass
// ---------------------------------------------------------------------------

void ai_run_turn(TurnState *ts, Scenario *sc, AiReport *report) {
    if (!ts || !sc || !report) return;

    memset(report, 0, sizeof(*report));

    const int player = ts->player_faction;

    for (int f = 0; f < 15; f++) {
        if (f == player) continue;

        // Only living clans act (they must still hold at least one castle).
        int owns = 0;
        for (int c = 0; c < sc->num_castles; c++) {
            if (sc->castles[c].faction_id == f) owns++;
        }
        if (owns == 0) continue;

        uint32_t rng = (uint32_t)(sc->year * 131u + sc->month * 17u +
                                  (uint32_t)f * 977u + 7u);
        ai_rng(&rng);   // discard the seed value

        // ---- 1. domestic orders -------------------------------------------
        for (int c = 0; c < sc->num_castles; c++) {
            if (sc->castles[c].faction_id != f) continue;
            for (int k = 0; k < AI_DOMESTIC_PER_CASTLE; k++) {
                TurnCommand done = ai_do_domestic(ts, sc, f, c, report);
                if (done == TURN_CMD_NONE) break;
                report->domestic++;
            }
        }

        // ---- 2. strategic attacks -----------------------------------------
        int launched = 0;
        for (int c = 0; c < sc->num_castles && launched < AI_ATTACKS_PER_FACTION; c++) {
            if (sc->castles[c].faction_id != f) continue;
            ScenarioCastle *cs = &sc->castles[c];
            if (cs->troops <= AI_ATTACK_TROOP_MIN) continue;

            int targets[AI_MAX_TARGETS];
            int nt = kassen_list_targets(sc, c, f, targets, AI_MAX_TARGETS);

            // Prefer the weakest target we clearly outnumber.
            int target = -1;
            int target_troops = 0;
            for (int t = 0; t < nt; t++) {
                ScenarioCastle *tc = &sc->castles[targets[t]];
                if (tc->troops + AI_ATTACK_MARGIN >= cs->troops) continue;
                if (target < 0 || tc->troops < target_troops) {
                    target = targets[t];
                    target_troops = tc->troops;
                }
            }
            if (target < 0) continue;

            if ((int)(ai_rng(&rng) % 100u) >= AI_ATTACK_CHANCE) continue;

            int officer = ai_pick_live_commander_v45(sc, ts, f, c);
            if (officer < 0) continue;

            // The commander is committed for the month either way.
            ts->acted[officer] = 1;
            launched++;
            report->attacks++;
            turn_diplomacy_war_penalty_2078_15f6(ts, sc, f, NULL);
            s_ai_live_war_dip++;

            if (sc->castles[target].faction_id == player) {
                if (report->pending_count < AI_MAX_PENDING) {
                    AiPendingBattle *pb = &report->pending[report->pending_count++];
                    pb->from = c;
                    pb->to = target;
                    pb->officer = officer;
                    ai_log(report, "faction=%2d ATTACKS PLAYER castle=%2d from=%2d officer=%3d",
                           f, target, c, officer);
                }
            } else {
                KassenState ks;
                bool captured = kassen_auto_resolve(sc, c, target, officer, &ks);
                if (captured) {
                    report->captures++;
                    ai_log(report, "faction=%2d CAPTURED castle=%2d (from %2d)",
                           f, target, c);
                } else {
                    ai_log(report, "faction=%2d assault on castle=%2d repelled",
                           f, target);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// V10/V13: 3B1A:5BC8 ROI ratio calculator.
//
// In Main.exe at file offset 0x301c9 (runtime 3B1A:5BC8):
//   ratio = (value * 100) / (value + cost), or 50 when value == cost == 0.
// ---------------------------------------------------------------------------

int ai_calc_ratio_5bc8(int value, int cost) {
    if (value <= 0 && cost <= 0) return 50;
    if (value <= 0) return 0;
    int total = value + cost;
    if (total <= 0) return 100;
    int res = (value * 100) / total;
    if (res > 100) res = 100;
    if (res < 0) res = 0;
    return res;
}

// ---------------------------------------------------------------------------
// V10: strategic adjacent-target selector (linear 0x22856).
//
// The disassembly of 0x22856..0x229A5 establishes the complete control flow:
//   - 5E1A(actor) == 0, refA == -1, refB == -1, actor faction == -1,
//     actor == refA, or route source == -1 -> return -1;
//   - best_ref = (matrix[actor][refB] <= matrix[actor][refA]) ? refB : refA;
//   - initial best = (officers(actor), min distance, 0x9216);
//   - each of the seven adjacency slots is rejected on -1, on a foreign owner
//     that is not 0xFFFF, or on officers >= 15;
//   - candidates are compared as (distance, officers, ratio), smallest wins;
//   - only a strict improvement over the actor is accepted.
// ---------------------------------------------------------------------------

int ai_choose_adjacent_target_22856(const Scenario *sc, int castle_id,
                                    int own_faction, int ref_castle_a,
                                    int ref_castle_b, int route_source,
                                    int current_ratio,
                                    AiTargetScoreFn score_fn, void *user,
                                    AiAdjacentTarget *out) {
    if (out) {
        memset(out, 0, sizeof(*out));
        out->castle = -1;
    }
    if (!sc) return -1;
    const int n = sc->num_castles;
    if (n <= 0 || n > MAX_CASTLES) return -1;
    if (castle_id < 0 || castle_id >= n) return -1;

    const int actor_officers =
        officer_count_at_castle_5e1a(sc, castle_id);
    if (actor_officers == 0) return -1;
    if (ref_castle_a == -1) return -1;
    if (ref_castle_b == -1) return -1;
    if (own_faction == -1) return -1;
    if (castle_id == ref_castle_a) return -1;
    if (route_source == -1) return -1;
    // C-side safety: 30FE has no bounds check, but an out-of-range reference
    // would index outside the local 39x39 matrix.
    if (ref_castle_a < 0 || ref_castle_a >= n) return -1;
    if (ref_castle_b < 0 || ref_castle_b >= n) return -1;
    if (route_source < 0 || route_source >= n) return -1;

    uint8_t matrix[MAX_CASTLES * MAX_CASTLES];
    if (!scenario_castle_distance_matrix(sc, matrix, MAX_CASTLES,
                                         MAX_CASTLES)) {
        return -1;
    }

    const int d_a = matrix[castle_id * MAX_CASTLES + ref_castle_a];
    const int d_b = matrix[castle_id * MAX_CASTLES + ref_castle_b];

    // The original compares d1 (refA) with d2 (refB) and uses `jbe`, so a tie
    // keeps refB.
    int best_ref;
    int best_dist;
    if (d_b > d_a) {
        best_ref = ref_castle_a;
        best_dist = d_a;
    } else {
        best_ref = ref_castle_b;
        best_dist = d_b;
    }

    int best_castle = -1;
    int best_officers = actor_officers;
    int best_ratio = current_ratio;

    const ScenarioCastle *actor = &sc->castles[castle_id];
    for (int i = 0; i < actor->num_conns; i++) {
        const int cand = actor->conns[i];
        if (cand < 0 || cand >= n) continue;

        // 43B3:21A8 returns the +0x28 faction field.  43B3:221E is the
        // "unowned" test: it returns true when that field is 0xFFFF.
        const int owner = sc->castles[cand].faction_id;
        if (owner != own_faction && owner != -1) continue;

        const int officers = officer_count_at_castle_5e1a(sc, cand);
        // 0x2295C: `cmp di, 0xf; jae skip`.
        if (officers >= 15) continue;

        // 0x22926: 30FE(cand, best_ref) -> matrix[cand][best_ref].
        const int dist = matrix[cand * MAX_CASTLES + best_ref];

        // 0x2294F calls 5BC8 and then masks the result with `sub ah, ah`.
        // With no score callback the candidate keeps the actor's ratio, so
        // the comparison only exercises distance and officer count.
        int ratio = best_ratio;
        if (score_fn) ratio = score_fn(sc, cand, user) & 0xFF;

        bool accept = false;
        if (best_dist > dist) {
            accept = true;
        } else if (best_dist == dist) {
            if (best_officers != officers) {
                accept = (best_officers > officers);
            } else {
                accept = (best_ratio > ratio);
            }
        }
        if (!accept) continue;

        best_castle = cand;
        best_officers = officers;
        best_dist = dist;
        best_ratio = ratio;
    }

    if (out) {
        out->castle = best_castle;
        out->reference = best_ref;
        out->distance = best_dist;
        out->officers = best_officers;
        out->ratio = best_ratio;
    }
    return best_castle;
}

// ---------------------------------------------------------------------------
// V16/V17: Per-castle decision context builder (0x226E0 -> DS:0x9202..0x9220).
// ---------------------------------------------------------------------------
bool ai_build_context_226e0(const Scenario *sc, int faction, int castle_id,
                            int owned_castles, AiContext9202 *out) {
    if (!sc || !out) return false;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;
    const ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != faction) return false;

    memset(out, 0, sizeof(*out));
    out->castle_id = castle_id;
    out->ref_a = scenario_nearest_enemy_castle(sc, faction, castle_id);
    out->ref_b = scenario_nearest_friendly_castle(sc, faction, castle_id);
    out->faction_id = faction;
    out->ds9212_faction = faction;
    out->value_71b8 = cs->rice + cs->gold + cs->troops;
    out->roi_5bc8 = ai_calc_ratio_5bc8(cs->troops + cs->rice / 2,
                                       cs->defense + 200);
    out->stance = (owned_castles >= 3) ? 4 : 1;
    return true;
}

// ---------------------------------------------------------------------------
// V13: Original 0x22D82 army dispatch executor and 31CA:0A22 march worker.
//
// In Main.exe:
//   - Line 0x12834: checks source governor. Returns 0 if none.
//   - Checks destination castle capacity: dst_officers must be < 15.
//   - Max dispatchable count is min(dispatch, 15 - dst_officers).
//   - Evaluates source retention:
//       if src_officers > 15: dispatch = min(dispatch, src_officers - 15)
//       else: dispatch = min(dispatch, min(10, roi_ratio / 10))
//   - Border castle stance moderation:
//       if stance == 4: max_dispatch = candidate_count / 3
//       else: max_dispatch = candidate_count / 2
//       dispatch = min(dispatch, max_dispatch)
//   - Daimyo preservation rule:
//       if daimyo is present in src_castle: dispatch + 5 <= src_officers,
//       otherwise reject (dx = 1 -> abort to 0x12a0c).
//   - 31CA:0A22 march execution:
//       Transfers `dispatch` officers to dst_castle, along with proportional
//       troops, keeping at least 50 garrison in source castle.
// ---------------------------------------------------------------------------
int ai_dispatch_army_22d82(TurnState *ts, Scenario *sc, int src_castle,
                           int dst_castle, int stance, int roi_ratio) {
    if (!ts || !sc) return 0;
    if (src_castle < 0 || src_castle >= sc->num_castles) return 0;
    if (dst_castle < 0 || dst_castle >= sc->num_castles) return 0;
    if (src_castle == dst_castle) return 0;

    ScenarioCastle *src = &sc->castles[src_castle];
    ScenarioCastle *dst = &sc->castles[dst_castle];
    if (src->faction_id != dst->faction_id) return 0;
    int faction = src->faction_id;

    // Check governor (335E:2238)
    int governor = src->lord_officer_id;
    if (governor < 0 || governor >= sc->num_officers) return 0;

    // Is governor the clan daimyo? (2AC5:7F9A)
    int leader = scenario_faction_leader(sc, faction);
    bool is_daimyo = (leader >= 0 && leader == governor);

    // Enumerate officers at src and dst (335E:2ED6)
    int src_officers = 0;
    int dst_officers = 0;
    int candidates[MAX_OFFICERS];
    int cand_count = 0;

    for (int i = 0; i < sc->num_officers; i++) {
        ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->faction_id != faction) continue;
        if (o->castle_id == src_castle) {
            src_officers++;
            // Daimyo never marches away from his seat as a subordinate
            if (!is_daimyo || i != governor) {
                if (!ts || !turn_officer_has_acted(ts, i)) {
                    candidates[cand_count++] = i;
                }
            }
        } else if (o->castle_id == dst_castle) {
            dst_officers++;
        }
    }

    if (cand_count == 0) return 0;
    if (dst_officers >= 15) return 0; // 15-officer ceiling gate at 0x1292f

    int dispatch = cand_count;
    // Destination capacity clamp: dispatch = min(dispatch, 15 - dst_officers)
    if (!is_daimyo) {
        int room = 15 - dst_officers;
        if (dispatch > room) dispatch = room;
    }

    // Source retention check at 0x12956
    if (src_officers > 15) {
        int excess = src_officers - 15;
        if (dispatch > excess) dispatch = excess;
    } else {
        int scaled = roi_ratio / 10;
        if (scaled > 10) scaled = 10;
        if (scaled < 1) scaled = 1;
        if (dispatch > scaled) dispatch = scaled;
    }

    // Check border castle status (335E:2D30)
    bool is_border = false;
    for (int k = 0; k < src->num_conns; k++) {
        int neigh = src->conns[k];
        if (neigh >= 0 && neigh < sc->num_castles &&
            sc->castles[neigh].faction_id != faction) {
            is_border = true;
            break;
        }
    }

    if (is_border) {
        // Stance modulation at 0x129a2: stance 4 leaves 1/3, else 1/2
        int max_dispatch = (stance == 4) ? (cand_count / 3) : (cand_count / 2);
        if (max_dispatch < 1) max_dispatch = 1;
        if (dispatch > max_dispatch) dispatch = max_dispatch;
    }

    // Daimyo preservation rule at 0x129df:
    // If daimyo is present, source must retain at least 5 officers!
    if (is_daimyo) {
        if (dispatch + 5 > src_officers) {
            dispatch = src_officers - 5;
        }
    }

    if (dispatch <= 0) return 0;

    // Execute march worker 31CA:0A22
    // Transfer proportional troops, preserving at least 50 garrison
    int transfer_troops = 0;
    if (src->troops > 50) {
        int available = src->troops - 50;
        transfer_troops = (available * dispatch) / (src_officers > 0 ? src_officers : 1);
        if (transfer_troops < 0) transfer_troops = 0;
        if (transfer_troops > available) transfer_troops = available;
    }

    src->troops -= transfer_troops;
    dst->troops += transfer_troops;

    for (int i = 0; i < dispatch; i++) {
        int oid = candidates[i];
        sc->officers[oid].castle_id = dst_castle;
        if (ts) ts->acted[oid] = 1;
    }

    // If governor was dispatched (non-daimyo), assign new governor
    if (governor >= 0 && sc->officers[governor].castle_id != src_castle) {
        int new_gov = -1;
        for (int i = 0; i < sc->num_officers; i++) {
            ScenarioOfficer *o = &sc->officers[i];
            if (o->is_active && o->faction_id == faction && o->castle_id == src_castle) {
                new_gov = i;
                break;
            }
        }
        src->lord_officer_id = new_gov;
    }

    return dispatch;
}

// ---------------------------------------------------------------------------
// V13/V17: Original 0x2303C (0x12bb6) 6-way action dispatcher.
//
// In Main.exe (overlay 31CA:100C..12B8 / linear 0x32C0C..0x32EB8):
//   di = min(gold / 50, min(10, general_stat))
//   delta = (rand() % di) + 1
//
// Actions:
//   0: Charity / Relief       (morale < 100, gold >= 50) -> morale += delta, gold -= di*50
//   1: Repair / Fortification (defense < 1000, gold >= 50) -> defense += delta*10, gold -= di*50
//   2: Land Development       (gold >= 100) -> rice += delta*20, gold -= di*50
//   3: Military Drill         (training < 100, rice >= 50) -> training += delta*3 (cap 100), rice -= di*20
//   4: Recruitment            (troops < cap, gold >= 100, rice >= 50) -> troops += delta*15
//   5: Officer Reward         (any officer loyalty < 100, gold >= 50) -> loyalty += delta
// ---------------------------------------------------------------------------
int ai_dispatch_action_2303c(TurnState *ts, Scenario *sc, int faction,
                             int castle, int action_id, AiReport *rep) {
    if (!ts || !sc || castle < 0 || castle >= sc->num_castles) return -1;
    if (action_id < 0 || action_id > 5) return -1;
    ScenarioCastle *cs = &sc->castles[castle];
    if (cs->faction_id != faction) return -1;

    int oid = turn_find_idle_officer_faction(sc, ts, faction, castle);
    if (oid < 0) return -1;
    ScenarioOfficer *o = &sc->officers[oid];

    // Calculate input points di: min(gold / 50, min(10, stat))
    int stat = o->politics / 10;
    if (stat > 10) stat = 10;
    if (stat < 1) stat = 1;

    int gold_units = cs->gold / 50;
    int di = gold_units < stat ? gold_units : stat;
    if (di < 1) di = 1;

    // Deterministic pseudo-RNG
    uint32_t seed = (uint32_t)(sc->year * 131u + sc->month * 17u +
                              (uint32_t)faction * 977u + (uint32_t)castle * 37u +
                              (uint32_t)oid * 7u + (uint32_t)action_id * 13u + 1u);
    ai_rng(&seed);
    int delta = (int)(seed % (uint32_t)di) + 1;

    switch (action_id) {
        case 0: // Charity (0x32C0C)
            if (cs->morale < 100 && cs->gold >= 50) {
                int cost = di * 50;
                if (cost > cs->gold) cost = cs->gold;
                cs->gold -= cost;
                cs->morale += delta;
                if (cs->morale > 100) cs->morale = 100;
                ts->acted[oid] = 1;
                ai_log(rep, "faction=%2d castle=%2d DOMESTIC 0 (CHARITY) +%d morale (gold -%d)",
                       faction, castle, delta, cost);
                return 0;
            }
            return -1;

        case 1: // Fortification Repair (0x32C48)
            if (cs->defense < 1000 && cs->gold >= 50) {
                int cost = di * 50;
                if (cost > cs->gold) cost = cs->gold;
                cs->gold -= cost;
                int boost = delta * 10;
                cs->defense += boost;
                if (cs->defense > 1000) cs->defense = 1000;
                ts->acted[oid] = 1;
                ai_log(rep, "faction=%2d castle=%2d DOMESTIC 1 (REPAIR) +%d def (gold -%d)",
                       faction, castle, boost, cost);
                return 1;
            }
            return -1;

        case 2: // Land Development (0x32C70)
            if (cs->gold >= 100) {
                int cost = di * 50;
                if (cost > cs->gold) cost = cs->gold;
                cs->gold -= cost;
                int boost = delta * 20;
                cs->rice += boost;
                ts->acted[oid] = 1;
                ai_log(rep, "faction=%2d castle=%2d DOMESTIC 2 (DEVELOP) +%d rice (gold -%d)",
                       faction, castle, boost, cost);
                return 2;
            }
            return -1;

        case 3: // Military Drill (0x32C9C — V17 live trace: updates training, cap 100)
            if (cs->training < 100 && cs->rice >= 50) {
                int cost = di * 20;
                if (cost > cs->rice) cost = cs->rice;
                cs->rice -= cost;
                int gain = delta * 3;
                if (cs->training + gain > 100) gain = 100 - cs->training;
                cs->training += gain;
                ts->acted[oid] = 1;
                ai_log(rep, "faction=%2d castle=%2d DOMESTIC 3 (DRILL) +%d training (rice -%d)",
                       faction, castle, gain, cost);
                return 3;
            }
            return -1;

        case 4: { // Recruitment (0x32CE4)
            int cap = turn_recruit_cap(cs);
            if (cs->troops < cap && cs->gold >= 100 && cs->rice >= 50) {
                int gold_cost = di * 40;
                int rice_cost = di * 20;
                if (gold_cost > cs->gold) gold_cost = cs->gold;
                if (rice_cost > cs->rice) rice_cost = cs->rice;
                cs->gold -= gold_cost;
                cs->rice -= rice_cost;
                int gain = delta * 15;
                if (cs->troops + gain > cap) gain = cap - cs->troops;
                cs->troops += gain;
                ts->acted[oid] = 1;
                ai_log(rep, "faction=%2d castle=%2d DOMESTIC 4 (RECRUIT) +%d troops",
                       faction, castle, gain);
                return 4;
            }
            return -1;
        }

        case 5: // Officer Reward (0x32D42)
            if (cs->gold >= 50) {
                for (int i = 0; i < sc->num_officers; i++) {
                    ScenarioOfficer *target = &sc->officers[i];
                    if (target->is_active && target->faction_id == faction &&
                        target->castle_id == castle && target->loyalty < 100) {
                        cs->gold -= 50;
                        target->loyalty += delta;
                        if (target->loyalty > 100) target->loyalty = 100;
                        ts->acted[oid] = 1;
                        ai_log(rep, "faction=%2d castle=%2d DOMESTIC 5 (REWARD) officer=%3d +%d loyalty",
                               faction, castle, i, delta);
                        return 5;
                    }
                }
            }
            return -1;

        default:
            return -1;
    }
}

int ai_domestic_eval_and_act_2303c(TurnState *ts, Scenario *sc, int faction,
                                   int castle, AiReport *rep) {
    for (int action_id = 0; action_id < 6; action_id++) {
        int done = ai_dispatch_action_2303c(ts, sc, faction, castle, action_id, rep);
        if (done >= 0) return done;
    }
    return -1;
}

static bool ai_has_low_loyalty_officer(const Scenario *sc, int faction,
                                       int castle, int threshold) {
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (o->is_active && o->faction_id == faction &&
            o->castle_id == castle && o->loyalty < threshold) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// V17: Full Original Decision Pipeline
//   1. 0x226E0 context builder (AiContext9202)
//   2. 0x22F60 strategic gate:
//        - Offensive siege when border castle has garrison & ROI margin
//          (kassen_auto_resolve for AI-vs-AI, pending[] queue for AI-vs-player)
//        - Friendly reinforcement via 0x22856 target selector + 0x22D82 march
//   3. Balanced 6-way 0x2303C action dispatch (avoids Branch-1 starvation)
// ---------------------------------------------------------------------------
void ai_run_turn_original(TurnState *ts, Scenario *sc, AiReport *report) {
    if (!ts || !sc || !report) return;

    memset(report, 0, sizeof(*report));
    const int player = ts->player_faction;

    for (int f = 0; f < 15; f++) {
        if (f == player) continue;

        int owns = 0;
        for (int c = 0; c < sc->num_castles; c++) {
            if (sc->castles[c].faction_id == f) owns++;
        }
        if (owns == 0) continue;

        uint32_t rng = (uint32_t)(sc->year * 131u + sc->month * 17u +
                                  (uint32_t)f * 977u + 19u);
        ai_rng(&rng);

        int launched = 0;

        for (int c = 0; c < sc->num_castles; c++) {
            if (sc->castles[c].faction_id != f) continue;

            // Step 1: 0x226E0 Context Preparation
            AiContext9202 ctx;
            if (!ai_build_context_226e0(sc, f, c, owns, &ctx)) continue;

            ScenarioCastle *cs = &sc->castles[c];
            bool strategic_done = false;

            // Step 2a: 0x22F60 Strategic Gate — Offensive Attack
            if (launched < AI_ATTACKS_PER_FACTION &&
                cs->troops > AI_ATTACK_TROOP_MIN &&
                ctx.roi_5bc8 >= 40) {
                int targets[AI_MAX_TARGETS];
                int nt = kassen_list_targets(sc, c, f, targets, AI_MAX_TARGETS);
                int target = -1;
                int target_troops = 0;
                for (int t = 0; t < nt; t++) {
                    ScenarioCastle *tc = &sc->castles[targets[t]];
                    if (tc->troops + AI_ATTACK_MARGIN >= cs->troops) continue;
                    if (target < 0 || tc->troops < target_troops) {
                        target = targets[t];
                        target_troops = tc->troops;
                    }
                }
                if (target >= 0 && (int)(ai_rng(&rng) % 100u) < AI_ATTACK_CHANCE) {
                    int officer = ai_pick_live_commander_v45(sc, ts, f, c);
                    if (officer >= 0) {
                        ts->acted[officer] = 1;
                        launched++;
                        report->attacks++;
                        turn_diplomacy_war_penalty_2078_15f6(ts, sc, f, NULL);
                        s_ai_live_war_dip++;
                        strategic_done = true;

                        if (sc->castles[target].faction_id == player) {
                            if (report->pending_count < AI_MAX_PENDING) {
                                AiPendingBattle *pb =
                                    &report->pending[report->pending_count++];
                                pb->from = c;
                                pb->to = target;
                                pb->officer = officer;
                                ai_log(report,
                                       "faction=%2d ORIG ATTACKS PLAYER castle=%2d from=%2d officer=%3d",
                                       f, target, c, officer);
                            }
                        } else {
                            KassenState ks;
                            bool captured =
                                kassen_auto_resolve(sc, c, target, officer, &ks);
                            if (captured) {
                                report->captures++;
                                ai_log(report,
                                       "faction=%2d ORIG CAPTURED castle=%2d (from %2d)",
                                       f, target, c);
                            } else {
                                ai_log(report,
                                       "faction=%2d ORIG assault on castle=%2d repelled",
                                       f, target);
                            }
                        }
                    }
                }
            }

            // Step 2b: 0x22856 + 0x22D82 Friendly Reinforcement
            if (!strategic_done && cs->troops > AI_ATTACK_TROOP_MIN) {
                AiAdjacentTarget sel;
                int chosen = ai_choose_adjacent_target_22856(
                    sc, c, f, ctx.ref_a, ctx.ref_b, c, ctx.roi_5bc8,
                    NULL, NULL, &sel);
                if (chosen >= 0) {
                    int count = ai_dispatch_army_22d82(
                        ts, sc, c, chosen, ctx.stance, ctx.roi_5bc8);
                    if (count > 0) {
                        strategic_done = true;
                        ai_log(report,
                               "faction=%2d REINFORCE castle=%2d -> %2d (officers=%d)",
                               f, c, chosen, count);
                    }
                }
            }

            // Step 3: Balanced 6-way 0x2303C Domestic Dispatch
            if (!strategic_done) {
                int last_action = -1;
                for (int k = 0; k < AI_DOMESTIC_PER_CASTLE; k++) {
                    int order[6];
                    int n = 0;
                    bool used[6] = {false, false, false, false, false, false};

                    int cap = turn_recruit_cap(cs);
                    if (cs->morale < 75 && last_action != 0 && !used[0]) {
                        order[n++] = 0; used[0] = true;
                    }
                    if (cs->training < 75 && last_action != 3 && !used[3]) {
                        order[n++] = 3; used[3] = true;
                    }
                    if (cs->troops < cap * 3 / 4 && last_action != 4 && !used[4]) {
                        order[n++] = 4; used[4] = true;
                    }
                    if (cs->defense < 500 && last_action != 1 && !used[1]) {
                        order[n++] = 1; used[1] = true;
                    }
                    if (ai_has_low_loyalty_officer(sc, f, c, 85) && last_action != 5 && !used[5]) {
                        order[n++] = 5; used[5] = true;
                    }
                    static const int fallback[6] = {2, 4, 1, 3, 5, 0};
                    for (int fi = 0; fi < 6; fi++) {
                        int a = fallback[fi];
                        if (a != last_action && !used[a]) {
                            order[n++] = a;
                            used[a] = true;
                        }
                    }
                    if (last_action >= 0 && last_action < 6 && !used[last_action]) {
                        order[n++] = last_action;
                        used[last_action] = true;
                    }

                    int executed = -1;
                    for (int oi = 0; oi < n; oi++) {
                        executed = ai_dispatch_action_2303c(ts, sc, f, c, order[oi], report);
                        if (executed >= 0) break;
                    }
                    if (executed < 0) break;
                    last_action = executed;
                    report->domestic++;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// V35: Exact Main.exe native 8086 AI strength, neighbor attack & BFS hop
// ---------------------------------------------------------------------------

static uint16_t ai_sat_add_u16(uint16_t a, uint16_t b, uint16_t cap) {
    uint32_t sum = (uint32_t)a + (uint32_t)b;
    return (sum > (uint32_t)cap) ? cap : (uint16_t)sum;
}

int ai_strength_ratio_pct_native(uint16_t my_str, uint16_t enemy_str) {
    // 3B1A:5BC8
    if (my_str == 0 && enemy_str == 0) return 50;
    uint16_t total = ai_sat_add_u16(my_str, enemy_str, 0xFFFFu);
    if (total == 0) return 50;
    uint32_t pct = ((uint32_t)my_str * 100u) / (uint32_t)total;
    return (pct > 100u) ? 100 : (int)pct;
}

uint16_t ai_castle_defense_strength_native(const Scenario *sc, int castle_id) {
    // 28FD:71B8 + 28FD:70F0
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) return 1;
    const ScenarioCastle *c = &sc->castles[castle_id];

    uint16_t scores[MAX_OFFICERS];
    int n = 0;
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->castle_id != castle_id) continue;
        uint32_t troops = (o->troops > 0) ? (uint32_t)o->troops : 0u;
        uint32_t factor = (uint32_t)((o->war > 0 ? o->war : 0) + (c->training > 0 ? c->training : 0));
        uint32_t p = (troops * factor) / 500u; // 0x1F4 = 500
        if (p > 10000u) p = 10000u;
        scores[n++] = (uint16_t)p;
    }
    if (n == 0) return 1;

    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (scores[j] > scores[best]) best = j;
        }
        if (best != i) {
            uint16_t tmp = scores[i];
            scores[i] = scores[best];
            scores[best] = tmp;
        }
    }

    int top_k = (n < 5) ? n : 5;
    uint16_t top5_power = 0;
    for (int i = 0; i < top_k; i++) {
        top5_power = ai_sat_add_u16(top5_power, scores[i], 10000u);
    }

    int extra = (n > 5) ? (n - 5) : 0;
    if (extra > 20) extra = 20; // 0x14
    uint16_t extra_power = (uint16_t)(extra * 150); // 0x96 = 150

    uint32_t res = (c->troops > 0) ? (uint32_t)c->troops : 0u;
    if (res > 20000u) res = 20000u; // 0x4E20
    uint32_t disc = (c->training > 0) ? (uint32_t)c->training : 50u;
    uint16_t gar_power = (uint16_t)((res * disc) / 500u);

    uint16_t total = ai_sat_add_u16(top5_power, ai_sat_add_u16(gar_power, extra_power, 30000u), 30000u); // 0x7530
    return total ? total : 1;
}

int ai_eval_neighbor_attack_native(const Scenario *sc, int castle_id, uint16_t my_str,
                                   int rand_pct, int *out_best_ratio) {
    // 2078:307C
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) {
        if (out_best_ratio) *out_best_ratio = 0;
        return 0;
    }
    const ScenarioCastle *c = &sc->castles[castle_id];
    int best = 0;
    int max_adj = (c->num_conns < 7) ? c->num_conns : 7;
    for (int i = 0; i < max_adj; i++) {
        int nb = c->conns[i];
        if (nb < 0 || nb >= sc->num_castles) continue;
        if (sc->castles[nb].faction_id == c->faction_id) continue;
        uint16_t en_str = ai_castle_defense_strength_native(sc, nb);
        int ratio = ai_strength_ratio_pct_native(my_str, en_str);
        if (ratio >= 90) { // 0x5A
            if (out_best_ratio) *out_best_ratio = ratio;
            return 1;
        }
        if (ratio > best) best = ratio;
    }
    if (out_best_ratio) *out_best_ratio = best;
    if (best < 25) return 0; // 0x19
    return ((rand_pct % 100) < best) ? 1 : 0;
}

static int ai_bfs_hop_distance(const Scenario *sc, int src, int dst) {
    if (!sc || src < 0 || src >= sc->num_castles || dst < 0 || dst >= sc->num_castles) return 99;
    if (src == dst) return 0;
    int dist[MAX_CASTLES];
    int q[MAX_CASTLES];
    for (int i = 0; i < sc->num_castles; i++) dist[i] = 99;
    dist[src] = 0;
    int head = 0, tail = 0;
    q[tail++] = src;
    while (head < tail) {
        int u = q[head++];
        const ScenarioCastle *cu = &sc->castles[u];
        for (int k = 0; k < cu->num_conns; k++) {
            int v = cu->conns[k];
            if (v >= 0 && v < sc->num_castles && dist[v] == 99) {
                dist[v] = dist[u] + 1;
                if (v == dst) return dist[v];
                q[tail++] = v;
            }
        }
    }
    return 99;
}

int ai_pick_reinforce_hop_native(const Scenario *sc, int src_castle, int target_castle,
                                 int *out_hop_dist) {
    // 2078:2130
    if (!sc || src_castle < 0 || src_castle >= sc->num_castles ||
        target_castle < 0 || target_castle >= sc->num_castles) {
        if (out_hop_dist) *out_hop_dist = 99;
        return -1;
    }
    const ScenarioCastle *src = &sc->castles[src_castle];
    int best_nb = -1;
    int best_dist = ai_bfs_hop_distance(sc, src_castle, target_castle);
    int best_offs = 999;
    int best_ratio = 999;

    int max_adj = (src->num_conns < 7) ? src->num_conns : 7;
    for (int i = 0; i < max_adj; i++) {
        int nb = src->conns[i];
        if (nb < 0 || nb >= sc->num_castles) continue;
        if (sc->castles[nb].faction_id != src->faction_id) continue;

        int offs = 0;
        for (int j = 0; j < sc->num_officers; j++) {
            if (sc->officers[j].is_active && sc->officers[j].castle_id == nb) offs++;
        }
        if (offs >= 15) continue; // cmp di, 0x0F

        int d = ai_bfs_hop_distance(sc, nb, target_castle);
        uint16_t def_s = ai_castle_defense_strength_native(sc, nb);
        int ratio = ai_strength_ratio_pct_native(def_s, 1000u);

        bool better = false;
        if (d < best_dist) better = true;
        else if (d == best_dist && offs < best_offs) better = true;
        else if (d == best_dist && offs == best_offs && ratio < best_ratio) better = true;

        if (better) {
            best_nb = nb;
            best_dist = d;
            best_offs = offs;
            best_ratio = ratio;
        }
    }
    if (out_hop_dist) *out_hop_dist = best_dist;
    return best_nb;
}

// ---------------------------------------------------------------------------
// V40: Bit-exact Main.exe mod07..mod08 P-Code AI competence & unit AP formulas
// ---------------------------------------------------------------------------

// fn_2078_43FA @ 0x24B7A (mod07_seg2078.c):
//   (((off_loyalty + off_charm + off_lead) / 3) >= 50)
bool ai_officer_competent_2078_43fa(const ScenarioOfficer *o) {
    if (!o) return false;
    int avg = ((int)o->loyalty + (int)o->charm + (int)o->lead) / 3;
    return avg >= 50;
}

// fn_2078_4660 @ 0x24DE0 (mod08_seg2078.c):
//   ap = 8 - ((100 - morale) / 40);
//   if (on_castle) { if (has_skill_flag) ap++; }
//   else           { if (cmd_lead >= 80) ap++; }
int ai_unit_ap_2078_4660(int morale, bool on_castle, bool has_skill_flag, int cmd_lead) {
    if (morale < 0) morale = 0;
    if (morale > 100) morale = 100;
    int ap = 8 - ((100 - morale) / 40);
    if (on_castle) {
        if (has_skill_flag) ap++;
    } else {
        if (cmd_lead >= 80) ap++;
    }
    return ap;
}

// ---------------------------------------------------------------------------
// V43: Bit-exact Main.exe mod18/mod19/mod20 P-Code officer qualification checks
// ---------------------------------------------------------------------------

// fn_31CA_0258 @ 0x31EF8 (mod18_seg31CA.c):
//   (43B3:0886(war) + 43B3:0BB6(merit) + 43B3:0B08(elegance)) >= 210.
bool ai_officer_court_qual_31ca_0258(const ScenarioOfficer *o) {
    if (!o) return false;
    return (o->war + o->merit + o->elegance) >= 210;
}

// fn_31CA_013E @ 0x31DDE (mod19_seg31CA.c):
//   (43B3:09D0(intel) + 43B3:0B08(elegance)) >= 140
//   and !(43B3:07D8(lead) >= 70 && 43B3:09D0(intel) < 60).
bool ai_officer_civil_spec_31ca_013e(const ScenarioOfficer *o) {
    if (!o) return false;
    if ((o->intel + o->elegance) < 140) return false;
    if (o->lead >= 70 && o->intel < 60) return false;
    return true;
}

// fn_31CA_1062 @ 0x32D02 (mod20_seg31CA.c):
//   (43B3:0886(war) + 43B3:07D8(lead) + 43B3:0B08(elegance)) >= 210.
bool ai_officer_commander_qual_31ca_1062(const ScenarioOfficer *o) {
    if (!o) return false;
    return (o->war + o->lead + o->elegance) >= 210;
}
