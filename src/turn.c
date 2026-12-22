#include "turn.h"

#include <stdio.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Domestic commands + monthly settlement
// ---------------------------------------------------------------------------

#define SJIS_DEVELOP   "\x8a\x4a\x94\xad"  // 開発
#define SJIS_RECRUIT   "\x92\xa5\x95\xba"  // 徴兵
#define SJIS_TAX       "\x92\xa5\x90\xc5"  // 徴税
#define SJIS_MOVE      "\x88\xda\x93\xae"  // 移動
#define SJIS_ATTACK    "\x8f\x6f\x90\x77"  // 出陣
#define SJIS_OFFICERS  "\x95\x90\x8f\xab"  // 武将
#define SJIS_END       "\x8f\x49\x97\xb9"  // 終了

#define SJIS_RICE      "\x90\xce\x8d\x82"  // 石高
#define SJIS_TROOPS    "\x95\xba\x97\xcd"  // 兵力
#define SJIS_GOLD      "\x8b\xe0"          // 金
#define SJIS_PROVISION "\x95\xba\x97\xc6"  // 兵糧
#define SJIS_MORALE    "\x8e\x6d\x8b\x43"  // 士気
#define SJIS_DEFENSE   "\x8f\xe9\x96\x68"  // 城防
#define SJIS_DONE      "\x8a\xae\x97\xb9"  // 完了
#define SJIS_NO_NEIGH  "\x97\xd7\x90\xda\x8f\xe9\x82\xc8\x82\xb5" // 隣接城なし
#define SJIS_NO_OFF    "\x91\xce\x8f\xdb\x95\x90\x8f\xab\x82\xc8\x82\xb5" // 対象武将なし
#define SJIS_ALL_ACTED "\x91\x53\x88\xf5 \x8d\x73\x93\xae\x8d\xcf"        // 全員 行動済
#define SJIS_NO_GOLD   "\x8b\xe0\x95\x73\x91\xab"                        // 金不足
#define SJIS_NO_RICE   "\x95\xba\x97\xc6\x95\x73\x91\xab"                // 兵糧不足
#define SJIS_LORD_ONLY "\x91\xe5\x96\xbc \x82\xcc \x8f\xe9 \x82\xcc\x82\xdd" // 大名 の 城 のみ
#define SJIS_END_TITLE "\x95\x5d\x92\xe8\x8f\x49\x97\xb9"                // 評定終了
#define SJIS_INCOME    "\x8e\xfb\x93\xfc"                                // 収入
#define SJIS_YEAR      "\x94\x4e"                                        // 年
#define SJIS_MONTH     "\x8c\x8e"                                        // 月
#define SJIS_ROSTER    "\x95\x90\x8f\xab\x88\xea\x97\x97"                // 武将一覧

// 子任务 14/15: council-chamber commands.
#define SJIS_CHARITY   "\x8e\x7b\x82\xb5"                    // 施し
#define SJIS_APPOINT   "\x93\x6f\x97\x70"                    // 登用
#define SJIS_REWARD    "\x95\x9d\x94\xfc"                    // 褒美
#define SJIS_DIPLOMACY "\x90\x65\x91\x50"                    // 親善
#define SJIS_COURT     "\x92\xa9\x92\xe3\x8c\x5b\x8b\xe0"    // 朝廷献金
#define SJIS_ENTICE    "\x92\xb2\x97\xa5"                    // 調略
#define SJIS_RUMOR     "\x97\xac\x8c\xbe"                    // 流言
#define SJIS_FAIL      "\x8e\xb8\x94\x73"                    // 失敗
#define SJIS_TRUCE     "\x92\xe2\x90\xed"                    // 停戦

const char* turn_command_name(TurnCommand cmd) {
    switch (cmd) {
        case TURN_CMD_DEVELOP:  return SJIS_DEVELOP;
        case TURN_CMD_RECRUIT:  return SJIS_RECRUIT;
        case TURN_CMD_TAX:      return SJIS_TAX;
        case TURN_CMD_MOVE:     return SJIS_MOVE;
        case TURN_CMD_ATTACK:   return SJIS_ATTACK;
        case TURN_CMD_OFFICERS: return SJIS_OFFICERS;
        case TURN_CMD_END:      return SJIS_END;
        case TURN_CMD_CHARITY:  return SJIS_CHARITY;
        case TURN_CMD_RECRUIT_OFFICER: return SJIS_APPOINT;
        case TURN_CMD_REWARD:   return SJIS_REWARD;
        case TURN_CMD_DIPLOMACY:return SJIS_DIPLOMACY;
        case TURN_CMD_COURT:    return SJIS_COURT;
        case TURN_CMD_ENTICE:   return SJIS_ENTICE;
        case TURN_CMD_RUMOR:    return SJIS_RUMOR;
        default:                return "";
    }
}

const char* turn_command_ascii(TurnCommand cmd) {
    switch (cmd) {
        case TURN_CMD_DEVELOP:  return "DEVELOP";
        case TURN_CMD_RECRUIT:  return "RECRUIT";
        case TURN_CMD_TAX:      return "TAX";
        case TURN_CMD_MOVE:     return "MOVE";
        case TURN_CMD_ATTACK:   return "ATTACK";
        case TURN_CMD_OFFICERS: return "OFFICERS";
        case TURN_CMD_END:      return "END";
        case TURN_CMD_CHARITY:  return "CHARITY";
        case TURN_CMD_RECRUIT_OFFICER: return "APPOINT";
        case TURN_CMD_REWARD:   return "REWARD";
        case TURN_CMD_DIPLOMACY:return "DIPLOMACY";
        case TURN_CMD_COURT:    return "COURT";
        case TURN_CMD_ENTICE:   return "ENTICE";
        case TURN_CMD_RUMOR:    return "RUMOR";
        default:                return "NONE";
    }
}

void turn_init(TurnState *ts, const Scenario *sc, int faction_id) {
    if (!ts) return;
    memset(ts, 0, sizeof(*ts));
    ts->player_faction = faction_id;
    ts->year = sc ? sc->year : 1180;
    ts->month = sc ? sc->month : 9;
    treasure_init(&ts->treasures, sc);
    ts->player2_faction = -1;

    // 子任务 14: all clans start neutral (50); a clan is always friendly with
    // itself. The table is symmetric and clamped to 0..100.
    for (int a = 0; a < MAX_FACTIONS; a++) {
        for (int b = 0; b < MAX_FACTIONS; b++) {
            ts->relations[a][b] = (a == b) ? 100 : 50;
        }
    }
    ts->prestige = 0;
    ts->court_rank = 0;
}

int turn_relation(const TurnState *ts, int a, int b) {
    if (!ts || a < 0 || a >= MAX_FACTIONS || b < 0 || b >= MAX_FACTIONS) {
        return 50;
    }
    return ts->relations[a][b];
}

void turn_set_relation(TurnState *ts, int a, int b, int value) {
    if (!ts || a < 0 || a >= MAX_FACTIONS || b < 0 || b >= MAX_FACTIONS) return;
    if (value < 0) value = 0;
    if (value > 100) value = 100;
    ts->relations[a][b] = (uint8_t)value;
    ts->relations[b][a] = (uint8_t)value;
}

void turn_cheat_max(TurnState *ts, Scenario *sc, int castle_id) {
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) return;
    ScenarioCastle *cs = &sc->castles[castle_id];
    cs->gold = 99999;
    cs->rice = 99999;
    cs->troops = 2000;
    cs->morale = MAX_CASTLE_MORALE;
    cs->defense = 1000;
    if (ts) {
        ts->prestige = 1000;
        ts->court_rank = 5;
    }
}

void turn_cheat_reset_actions(TurnState *ts) {
    turn_reset_actions(ts);
}

void turn_reset_actions(TurnState *ts) {
    if (!ts) return;
    memset(ts->acted, 0, sizeof(ts->acted));
}

bool turn_officer_has_acted(const TurnState *ts, int officer_id) {
    if (!ts || officer_id < 0 || officer_id >= MAX_OFFICERS) return false;
    return ts->acted[officer_id] != 0;
}

static bool officer_serves_at(const ScenarioOfficer *o, int faction_id, int castle_id) {
    return o->is_active && o->faction_id == faction_id && o->castle_id == castle_id;
}

int turn_find_idle_officer_faction(const Scenario *sc, const TurnState *ts,
                                   int faction_id, int castle_id) {
    if (!sc || !ts || castle_id < 0 || castle_id >= sc->num_castles) return -1;

    // The castle lord gets first crack at domestic affairs, then by officer id.
    int lord = sc->castles[castle_id].lord_officer_id;
    if (lord >= 0 && lord < sc->num_officers) {
        const ScenarioOfficer *o = &sc->officers[lord];
        if (officer_serves_at(o, faction_id, castle_id) &&
            !turn_officer_has_acted(ts, lord)) {
            return lord;
        }
    }

    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (officer_serves_at(o, faction_id, castle_id) &&
            !turn_officer_has_acted(ts, i)) {
            return i;
        }
    }
    return -1;
}

int turn_find_idle_officer(const Scenario *sc, const TurnState *ts, int castle_id) {
    return turn_find_idle_officer_faction(sc, ts, ts ? ts->player_faction : 0,
                                          castle_id);
}

int turn_list_castle_officers(const Scenario *sc, int faction_id, int castle_id,
                              int *ids, int max_ids) {
    if (!sc || !ids || max_ids <= 0) return 0;
    int n = 0;
    for (int i = 0; i < sc->num_officers && n < max_ids; i++) {
        if (officer_serves_at(&sc->officers[i], faction_id, castle_id)) {
            ids[n++] = i;
        }
    }
    return n;
}

int turn_list_move_targets(const Scenario *sc, int from_castle, int faction_id,
                           int *out, int max_out) {
    if (!sc || !out || max_out <= 0) return 0;
    if (from_castle < 0 || from_castle >= sc->num_castles) return 0;

    const ScenarioCastle *from = &sc->castles[from_castle];
    int n = 0;
    for (int i = 0; i < from->num_conns && n < max_out; i++) {
        int to = from->conns[i];
        if (to < 0 || to >= sc->num_castles) continue;
        if (sc->castles[to].faction_id == faction_id) out[n++] = to;
    }
    return n;
}

int turn_find_attack_officer_faction(const Scenario *sc, const TurnState *ts,
                                     int faction_id, int castle_id) {
    if (!sc || !ts || castle_id < 0 || castle_id >= sc->num_castles) return -1;

    int best = -1;
    int best_war = -1;
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (!officer_serves_at(o, faction_id, castle_id)) continue;
        if (turn_officer_has_acted(ts, i)) continue;
        if (o->war > best_war) {
            best_war = o->war;
            best = i;
        }
    }
    if (best >= 0) return best;

    // Fall back to the lord even if flagged as acted (headless convenience).
    int lord = sc->castles[castle_id].lord_officer_id;
    if (lord >= 0 && lord < sc->num_officers &&
        officer_serves_at(&sc->officers[lord], faction_id, castle_id)) {
        return lord;
    }
    return -1;
}

int turn_find_attack_officer(const Scenario *sc, const TurnState *ts,
                             int castle_id) {
    return turn_find_attack_officer_faction(sc, ts, ts ? ts->player_faction : 0,
                                            castle_id);
}

bool turn_move_officer(TurnState *ts, Scenario *sc, int from_castle, int to_castle,
                       int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;

    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_MOVE;
    res->castle_id = from_castle;
    res->officer_id = -1;

    if (from_castle < 0 || from_castle >= sc->num_castles ||
        to_castle < 0 || to_castle >= sc->num_castles) {
        snprintf(res->text, sizeof(res->text), SJIS_NO_NEIGH);
        return false;
    }

    ScenarioCastle *from = &sc->castles[from_castle];
    ScenarioCastle *to = &sc->castles[to_castle];
    if (from->faction_id != ts->player_faction ||
        to->faction_id != ts->player_faction) {
        snprintf(res->text, sizeof(res->text), SJIS_LORD_ONLY);
        return false;
    }

    bool connected = false;
    for (int i = 0; i < from->num_conns; i++) {
        if (from->conns[i] == to_castle) { connected = true; break; }
    }
    if (!connected) {
        snprintf(res->text, sizeof(res->text), SJIS_NO_NEIGH);
        return false;
    }

    int oid = officer_id;
    if (oid < 0) oid = turn_find_idle_officer(sc, ts, from_castle);
    if (oid < 0 || oid >= sc->num_officers ||
        !officer_serves_at(&sc->officers[oid], ts->player_faction, from_castle)) {
        snprintf(res->text, sizeof(res->text), SJIS_NO_OFF);
        return false;
    }
    if (turn_officer_has_acted(ts, oid)) {
        res->officer_id = oid;
        snprintf(res->text, sizeof(res->text), "%s\n" SJIS_ALL_ACTED,
                 sc->officers[oid].full_name_sjis);
        return false;
    }

    // Transfer roughly a third of the garrison, keeping at least 20 behind.
    int troops = from->troops / 3;
    if (troops < 50) troops = from->troops / 2;
    if (troops > from->troops - 20) troops = from->troops - 20;
    if (troops < 0) troops = 0;

    from->troops -= troops;
    to->troops += troops;
    sc->officers[oid].castle_id = to_castle;
    ts->acted[oid] = 1;

    // If the lord left, appoint the next officer still stationed there.
    if (from->lord_officer_id == oid) {
        int new_lord = -1;
        for (int i = 0; i < sc->num_officers; i++) {
            const ScenarioOfficer *o = &sc->officers[i];
            if (i != oid && officer_serves_at(o, ts->player_faction, from_castle)) {
                new_lord = i;
                break;
            }
        }
        if (new_lord >= 0) from->lord_officer_id = new_lord;
    }

    res->officer_id = oid;
    res->ok = true;
    res->d_troops = troops;
    snprintf(res->text, sizeof(res->text),
             "%s\n" SJIS_MOVE " " SJIS_DONE "\n"
             SJIS_TROOPS " +%d  ->  %s",
             sc->officers[oid].full_name_sjis, troops, to->name_sjis);
    return true;
}

int turn_develop_cost(const ScenarioCastle *cs) {
    return cs ? 200 + cs->rice / 50 : 0;
}

int turn_recruit_gold_cost(const ScenarioCastle *cs) {
    return cs ? 300 + cs->troops / 2 : 0;
}

int turn_recruit_rice_cost(const ScenarioCastle *cs) {
    return cs ? 100 + cs->troops / 4 : 0;
}

int turn_recruit_cap(const ScenarioCastle *cs) {
    return cs ? 500 + cs->rice / 8 : 0;
}

// ---------------------------------------------------------------------------
// 子任务 14/15: council-chamber actions (charity / personnel / diplomacy /
// espionage). Each action consumes exactly one idle officer's monthly action,
// costs gold (and sometimes provisions), and is deterministic for neutral
// headless runs.
// ---------------------------------------------------------------------------

static uint32_t turn_rng(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int find_unaffiliated_officer(const Scenario *sc, int castle_id) {
    if (!sc) return -1;
    int fallback = -1;
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->faction_id >= 0) continue;
        if (o->castle_id == castle_id) return i;
        if (fallback < 0) fallback = i;
    }
    return fallback;
}

static int find_entice_target(const Scenario *sc, int castle_id, int own_faction,
                              int *out_castle, int *out_faction) {
    int best = -1;
    int best_loyalty = 101;
    int best_castle = -1;
    int best_faction = -1;
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) return -1;

    const ScenarioCastle *from = &sc->castles[castle_id];
    for (int k = 0; k < from->num_conns; k++) {
        int cc = from->conns[k];
        if (cc < 0 || cc >= sc->num_castles) continue;
        int cf = sc->castles[cc].faction_id;
        if (cf < 0 || cf == own_faction) continue;
        for (int i = 0; i < sc->num_officers; i++) {
            const ScenarioOfficer *o = &sc->officers[i];
            if (!o->is_active || o->faction_id != cf || o->castle_id != cc) continue;
            if (o->loyalty < best_loyalty) {
                best_loyalty = o->loyalty;
                best = i;
                best_castle = cc;
                best_faction = cf;
            }
        }
    }
    if (best >= 0) {
        if (out_castle) *out_castle = best_castle;
        if (out_faction) *out_faction = best_faction;
    }
    return best;
}

static int find_adjacent_enemy(const Scenario *sc, int castle_id, int own_faction) {
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) return -1;
    const ScenarioCastle *from = &sc->castles[castle_id];
    int best = -1;
    for (int k = 0; k < from->num_conns; k++) {
        int cc = from->conns[k];
        if (cc < 0 || cc >= sc->num_castles) continue;
        if (sc->castles[cc].faction_id == own_faction) continue;
        if (best < 0 || sc->castles[cc].troops < sc->castles[best].troops) {
            best = cc;
        }
    }
    return best;
}

static bool run_council_command(TurnState *ts, Scenario *sc, int faction_id,
                                int castle_id, TurnCommand cmd, int officer_id,
                                TurnResult *res) {
    ScenarioCastle *cs = &sc->castles[castle_id];
    const ScenarioOfficer *me;
    int oid = officer_id;

    if (oid >= 0) {
        if (oid >= sc->num_officers ||
            !officer_serves_at(&sc->officers[oid], faction_id, castle_id)) {
            snprintf(res->text, sizeof(res->text), SJIS_NO_OFF);
            return false;
        }
        if (turn_officer_has_acted(ts, oid)) {
            res->officer_id = oid;
            snprintf(res->text, sizeof(res->text), "%s\n" SJIS_ALL_ACTED,
                     sc->officers[oid].full_name_sjis);
            return false;
        }
    } else {
        oid = turn_find_idle_officer_faction(sc, ts, faction_id, castle_id);
        if (oid < 0) {
            snprintf(res->text, sizeof(res->text),
                     SJIS_NO_OFF "\n" SJIS_ALL_ACTED);
            return false;
        }
    }
    me = &sc->officers[oid];
    res->officer_id = oid;

    uint32_t rng = (uint32_t)(castle_id * 131u + ts->year * 17u +
                              ts->month * 7u + oid * 977u +
                              (uint32_t)cmd * 13u + 1u);
    turn_rng(&rng);  // discard the seed sample

    switch (cmd) {
        case TURN_CMD_CHARITY: {
            int gold_cost = 150 + cs->troops / 20;
            int rice_cost = 60;
            if (cs->gold < gold_cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            if (cs->rice < rice_cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_RICE,
                         me->full_name_sjis);
                return false;
            }
            int gain = 6 + me->politics / 15;
            int before = cs->morale;
            castle_sub_gold(cs, gold_cost);
            cs->rice -= rice_cost;
            castle_add_morale_capped_by_def(cs, gain);
            res->d_gold = -gold_cost;
            res->d_rice = -rice_cost;
            res->d_morale = cs->morale - before;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_CHARITY " " SJIS_DONE "\n"
                     SJIS_MORALE " +%d   " SJIS_GOLD " -%d   "
                     SJIS_PROVISION " -%d",
                     me->full_name_sjis, res->d_morale, gold_cost, rice_cost);
            break;
        }

        case TURN_CMD_RECRUIT_OFFICER: {
            int target = find_unaffiliated_officer(sc, castle_id);
            if (target < 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_OFF,
                         me->full_name_sjis);
                return false;
            }
            const int cost = 600;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            ScenarioOfficer *to = &sc->officers[target];
            int chance = 50 + me->charm / 2 + me->politics / 4 -
                         to->loyalty / 2;
            if (chance < 10) chance = 10;
            if (chance > 95) chance = 95;
            bool ok = ((int)(turn_rng(&rng) % 100u) < chance);
            cs->gold -= cost;
            res->d_gold = -cost;
            if (ok) {
                to->faction_id = faction_id;
                to->castle_id = castle_id;
                to->loyalty = 60;
                snprintf(res->text, sizeof(res->text),
                         "%s\n" SJIS_APPOINT " " SJIS_DONE "\n%s"
                         SJIS_GOLD " -%d",
                         me->full_name_sjis, to->full_name_sjis, cost);
            } else {
                to->loyalty += 5;
                if (to->loyalty > 100) to->loyalty = 100;
                snprintf(res->text, sizeof(res->text),
                         "%s\n" SJIS_APPOINT " " SJIS_FAIL "\n%s",
                         me->full_name_sjis, to->full_name_sjis);
            }
            break;
        }

        case TURN_CMD_REWARD: {
            int target = -1;
            int best = 101;
            for (int i = 0; i < sc->num_officers; i++) {
                const ScenarioOfficer *o = &sc->officers[i];
                if (!officer_serves_at(o, faction_id, castle_id)) continue;
                if (o->loyalty < best) {
                    best = o->loyalty;
                    target = i;
                }
            }
            if (target < 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_OFF,
                         me->full_name_sjis);
                return false;
            }
            const int cost = 250;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            ScenarioOfficer *to = &sc->officers[target];
            int gain = 8 + me->charm / 20;
            int before = to->loyalty;
            to->loyalty += gain;
            if (to->loyalty > 100) to->loyalty = 100;
            cs->gold -= cost;
            res->d_gold = -cost;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_REWARD " " SJIS_DONE "\n%s  "
                     "\x92\x89\x90\xbd %d -> %d   " SJIS_GOLD " -%d",
                     me->full_name_sjis, to->full_name_sjis, before,
                     to->loyalty, cost);
            break;
        }

        case TURN_CMD_DIPLOMACY: {
            int target = -1;
            int target_faction = -1;
            int best = 101;
            const ScenarioCastle *from = &sc->castles[castle_id];
            for (int k = 0; k < from->num_conns; k++) {
                int cc = from->conns[k];
                if (cc < 0 || cc >= sc->num_castles) continue;
                int cf = sc->castles[cc].faction_id;
                if (cf < 0 || cf == faction_id) continue;
                int rel = turn_relation(ts, faction_id, cf);
                if (rel < best) {
                    best = rel;
                    target = cc;
                    target_faction = cf;
                }
            }
            if (target < 0 || target_faction < 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_NEIGH,
                         me->full_name_sjis);
                return false;
            }
            const int cost = 400;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            int gain = 10 + me->politics / 10;
            int rel = turn_relation(ts, faction_id, target_faction) + gain;
            if (rel > 100) rel = 100;
            turn_set_relation(ts, faction_id, target_faction, rel);
            cs->gold -= cost;
            res->d_gold = -cost;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_DIPLOMACY " " SJIS_DONE "\n%s  "
                     "\x90\x65\x90\x6d\x90\xd7 %d%s",
                     me->full_name_sjis, sc->castles[target].name_sjis, rel,
                     (rel >= 80) ? "  " SJIS_TRUCE : "");
            break;
        }

        case TURN_CMD_COURT: {
            const int cost = 600;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            cs->gold -= cost;
            res->d_gold = -cost;
            ts->prestige += 30 + me->politics / 2;
            ts->court_rank = turn_court_rank_for_prestige(ts->prestige);

            int boost = 0;
            for (int i = 0; i < sc->num_castles; i++) {
                if (sc->castles[i].faction_id != faction_id) continue;
                castle_add_morale_capped_by_def(&sc->castles[i], 2);
                boost++;
            }
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_COURT " " SJIS_DONE "\n"
                     "\x95\x4c\x96\x59 %d  \x88\xca\x88\xca %d  "
                     SJIS_MORALE " +2 x%d",
                     me->full_name_sjis, ts->prestige, ts->court_rank, boost);
            break;
        }

        case TURN_CMD_ENTICE: {
            int target_castle = -1, target_faction = -1;
            int target = find_entice_target(sc, castle_id, faction_id,
                                            &target_castle, &target_faction);
            if (target < 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_OFF,
                         me->full_name_sjis);
                return false;
            }
            const int cost = 500;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            ScenarioOfficer *to = &sc->officers[target];
            int chance = 35 + me->intel * 2 - to->loyalty;
            if (chance < 5) chance = 5;
            if (chance > 95) chance = 95;
            bool ok = ((int)(turn_rng(&rng) % 100u) < chance);
            cs->gold -= cost;
            res->d_gold = -cost;
            if (ok) {
                to->faction_id = faction_id;
                to->castle_id = castle_id;
                to->loyalty = 55;
                snprintf(res->text, sizeof(res->text),
                         "%s\n" SJIS_ENTICE " " SJIS_DONE "\n%s  ->  %s",
                         me->full_name_sjis, to->full_name_sjis,
                         cs->name_sjis);
            } else {
                to->loyalty += 3;
                if (to->loyalty > 100) to->loyalty = 100;
                snprintf(res->text, sizeof(res->text),
                         "%s\n" SJIS_ENTICE " " SJIS_FAIL "\n%s",
                         me->full_name_sjis, to->full_name_sjis);
            }
            break;
        }

        case TURN_CMD_RUMOR: {
            int target = find_adjacent_enemy(sc, castle_id, faction_id);
            if (target < 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_NEIGH,
                         me->full_name_sjis);
                return false;
            }
            const int cost = 300;
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD,
                         me->full_name_sjis);
                return false;
            }
            ScenarioCastle *tc = &sc->castles[target];
            int morale_loss = 8 + me->intel / 12;
            int troop_loss = tc->troops / 10;
            if (troop_loss < 10) troop_loss = 10;
            if (troop_loss > 150) troop_loss = 150;
            if (troop_loss > tc->troops) troop_loss = tc->troops;
            int before = tc->morale;
            castle_sub_morale(tc, morale_loss);
            castle_sub_troops(tc, troop_loss);
            castle_sub_gold(cs, cost);
            res->d_gold = -cost;
            res->d_troops = -troop_loss;
            res->d_morale = tc->morale - before;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_RUMOR " " SJIS_DONE "\n%s  "
                     SJIS_MORALE " %d   " SJIS_TROOPS " -%d",
                     me->full_name_sjis, tc->name_sjis, res->d_morale,
                     troop_loss);
            break;
        }

        default:
            return false;
    }

    ts->acted[oid] = 1;
    res->ok = true;
    return true;
}

// Month advance + per-castle settlement. Shared with TURN_CMD_END.
bool turn_end(TurnState *ts, Scenario *sc, TurnResult *res) {
    if (!ts || !sc || !res) return false;

    ts->month++;
    if (ts->month > 12) {
        ts->month = 1;
        ts->year++;
    }
    // Keep the scenario's calendar in sync: the HUD and every renderer read it.
    sc->year = ts->year;
    sc->month = ts->month;

    int player_gold = 0;
    int player_rice = 0;
    bool harvest = (ts->month % 3 == 0);

    for (int i = 0; i < sc->num_castles; i++) {
        ScenarioCastle *cs = &sc->castles[i];

        // Monthly tax income scales with the castle's kokudaka.
        int gold_gain = cs->rice / 50;
        if (gold_gain < 20) gold_gain = 20;
        cs->gold += gold_gain;
        // 5362: treasury cannot exceed the castle's rice/kokudaka stock.
        castle_set_gold_bounded(cs, cs->gold);

        // Quarterly harvest: rice (kokudaka) grows.
        int rice_gain = 0;
        if (harvest) {
            rice_gain = cs->rice / 60;
            if (rice_gain < 10) rice_gain = 10;
            cs->rice += rice_gain;
        }

        if (cs->faction_id == ts->player_faction) {
            player_gold += gold_gain;
            player_rice += rice_gain;
        }
    }

    turn_reset_actions(ts);

    res->cmd = TURN_CMD_END;
    res->ok = true;
    res->officer_id = -1;
    res->castle_id = -1;
    res->d_gold = player_gold;
    res->d_rice = player_rice;
    snprintf(res->text, sizeof(res->text),
             SJIS_END_TITLE "  %d" SJIS_YEAR "%d" SJIS_MONTH "\n"
             SJIS_INCOME "  " SJIS_GOLD " +%d   " SJIS_PROVISION " +%d\n"
             SJIS_ALL_ACTED " RESET",
             ts->year, ts->month, player_gold, player_rice);
    return true;
}

static bool run_domestic_command(TurnState *ts, Scenario *sc, int faction_id,
                                 int castle_id, TurnCommand cmd, int officer_id,
                                 TurnResult *res);

bool turn_run_command(TurnState *ts, Scenario *sc, int castle_id,
                      TurnCommand cmd, TurnResult *res) {
    return turn_run_command_officer(ts, sc, castle_id, cmd, -1, res);
}

bool turn_run_command_officer(TurnState *ts, Scenario *sc, int castle_id,
                              TurnCommand cmd, int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;

    memset(res, 0, sizeof(*res));
    res->cmd = cmd;
    res->castle_id = castle_id;
    res->officer_id = -1;

    if (castle_id < 0 || castle_id >= sc->num_castles) {
        snprintf(res->text, sizeof(res->text), SJIS_NO_OFF);
        return false;
    }

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) {
        snprintf(res->text, sizeof(res->text), SJIS_LORD_ONLY);
        return false;
    }

    if (cmd == TURN_CMD_END) return turn_end(ts, sc, res);

    if (cmd == TURN_CMD_OFFICERS) {
        // Pure UI command: never consumes an officer action.
        snprintf(res->text, sizeof(res->text), SJIS_ROSTER);
        res->ok = true;
        return true;
    }

    switch (cmd) {
        case TURN_CMD_DEVELOP:
        case TURN_CMD_RECRUIT:
        case TURN_CMD_TAX:
            return run_domestic_command(ts, sc, ts->player_faction, castle_id,
                                        cmd, officer_id, res);
        case TURN_CMD_CHARITY:
        case TURN_CMD_RECRUIT_OFFICER:
        case TURN_CMD_REWARD:
        case TURN_CMD_DIPLOMACY:
        case TURN_CMD_COURT:
        case TURN_CMD_ENTICE:
        case TURN_CMD_RUMOR:
            return run_council_command(ts, sc, ts->player_faction, castle_id,
                                       cmd, officer_id, res);
        default:
            return false;
    }
}

// Domestic command for an arbitrary faction (non-player AI). Rejects the
// player-only UI/military commands so the AI can never end the turn itself.
bool turn_run_faction_command(TurnState *ts, Scenario *sc, int faction_id,
                              int castle_id, TurnCommand cmd, int officer_id,
                              TurnResult *res) {
    if (!ts || !sc || !res) return false;

    memset(res, 0, sizeof(*res));
    res->cmd = cmd;
    res->castle_id = castle_id;
    res->officer_id = -1;

    if (castle_id < 0 || castle_id >= sc->num_castles) {
        snprintf(res->text, sizeof(res->text), SJIS_NO_OFF);
        return false;
    }
    if (cmd != TURN_CMD_DEVELOP && cmd != TURN_CMD_RECRUIT && cmd != TURN_CMD_TAX) {
        snprintf(res->text, sizeof(res->text), SJIS_LORD_ONLY);
        return false;
    }
    if (sc->castles[castle_id].faction_id != faction_id) {
        snprintf(res->text, sizeof(res->text), SJIS_LORD_ONLY);
        return false;
    }

    return run_domestic_command(ts, sc, faction_id, castle_id, cmd, officer_id, res);
}

// Shared DEVELOP / RECRUIT / TAX executor (used by the player and the AI).
static bool run_domestic_command(TurnState *ts, Scenario *sc, int faction_id,
                                 int castle_id, TurnCommand cmd, int officer_id,
                                 TurnResult *res) {
    ScenarioCastle *cs = &sc->castles[castle_id];

    int oid;
    if (officer_id >= 0) {
        if (officer_id >= sc->num_officers ||
            !officer_serves_at(&sc->officers[officer_id], faction_id, castle_id)) {
            snprintf(res->text, sizeof(res->text), SJIS_NO_OFF);
            return false;
        }
        if (turn_officer_has_acted(ts, officer_id)) {
            res->officer_id = officer_id;
            snprintf(res->text, sizeof(res->text), "%s\n" SJIS_ALL_ACTED,
                     sc->officers[officer_id].full_name_sjis);
            return false;
        }
        oid = officer_id;
    } else {
        oid = turn_find_idle_officer_faction(sc, ts, faction_id, castle_id);
        if (oid < 0) {
            snprintf(res->text, sizeof(res->text), SJIS_NO_OFF "\n" SJIS_ALL_ACTED);
            return false;
        }
    }

    const ScenarioOfficer *o = &sc->officers[oid];
    res->officer_id = oid;

    switch (cmd) {
        case TURN_CMD_DEVELOP: {
            int cost = turn_develop_cost(cs);
            if (cs->gold < cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD, o->full_name_sjis);
                return false;
            }
            int rice_gain = 100 + o->politics * 3 + o->intel;
            int def_gain = 1 + o->politics / 25;
            castle_sub_gold(cs, cost);
            cs->rice += rice_gain;
            cs->defense += def_gain;

            res->d_gold = -cost;
            res->d_rice = rice_gain;
            res->d_defense = def_gain;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_DEVELOP " " SJIS_DONE "\n"
                     SJIS_RICE " +%d   " SJIS_DEFENSE " +%d   " SJIS_GOLD " -%d",
                     o->full_name_sjis, rice_gain, def_gain, cost);
            break;
        }

        case TURN_CMD_RECRUIT: {
            int gold_cost = turn_recruit_gold_cost(cs);
            int rice_cost = turn_recruit_rice_cost(cs);
            int cap = turn_recruit_cap(cs);

            if (cs->gold < gold_cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_GOLD, o->full_name_sjis);
                return false;
            }
            if (cs->rice < rice_cost) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_NO_RICE, o->full_name_sjis);
                return false;
            }

            int room = cap - cs->troops;
            if (room < 0) room = 0;
            int gain = 100 + o->lead * 2;
            if (gain > room) gain = room;
            if (gain <= 0) {
                snprintf(res->text, sizeof(res->text), "%s\n" SJIS_TROOPS " MAX", o->full_name_sjis);
                return false;
            }

            castle_sub_gold(cs, gold_cost);
            cs->rice -= rice_cost;
            castle_add_troops(cs, gain);

            res->d_gold = -gold_cost;
            res->d_rice = -rice_cost;
            res->d_troops = gain;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_RECRUIT " " SJIS_DONE "\n"
                     SJIS_TROOPS " +%d   " SJIS_PROVISION " -%d   " SJIS_GOLD " -%d",
                     o->full_name_sjis, gain, rice_cost, gold_cost);
            break;
        }

        case TURN_CMD_TAX: {
            int income = 100 + o->politics * 20;
            int loss = 3 + (100 - o->politics) / 25;
            if (loss < 1) loss = 1;
            int before = cs->morale;
            cs->gold += income;
            castle_sub_morale(cs, loss);

            res->d_gold = income;
            res->d_morale = cs->morale - before;
            snprintf(res->text, sizeof(res->text),
                     "%s\n" SJIS_TAX " " SJIS_DONE "\n"
                     SJIS_GOLD " +%d   " SJIS_MORALE " %d",
                     o->full_name_sjis, income, res->d_morale);
            break;
        }

        default:
            return false;
    }

    ts->acted[oid] = 1;
    res->ok = true;
    return true;
}

// ---------------------------------------------------------------------------
// V24: Original Main.exe (0x4ce50..0x4cedf) court rank table & diplomacy/court
// ---------------------------------------------------------------------------

static const CourtRankDef s_court_ranks[TURN_COURT_RANK_COUNT] = {
    { "\x91\xe5\x94\x5b\x8c\xbe", "Dainagon", 0xff, 0x2f, 0x10, 0x13, 0 }, // 大納言
    { "\x93\xe0\x91\xe5\x90\x62", "Naidaijin", 0xff, 0x30, 0x10, 0x14, 100 }, // 内大臣
    { "\x89\x45\x91\xe5\x90\x62", "Udaijin", 0x50, 0x30, 0x11, 0x14, 200 }, // 右大臣
    { "\x8d\xb6\x91\xe5\x90\x62", "Sadaijin", 0xff, 0x30, 0x12, 0x14, 300 }, // 左大臣
    { "\x92\xa9\x93\xfa\x8f\xab\x8c\x52", "Asahi Shogun", 0xff, 0x31, 0x14, 0x11, 400 }, // 朝日将軍
    { "\x90\xdb\x90\xad", "Sessho", 0x50, 0x32, 0x11, 0x14, 500 }, // 摂政
    { "\x91\xbe\x90\xad\x91\xe5\x90\x62", "Daijo-daijin", 0xff, 0x32, 0x12, 0x14, 650 }, // 太政大臣
    { "\x90\xaa\x88\xce\x91\xe5\x8f\xab\x8c\x52", "Seii Taishogun", 0xff, 0x32, 0x14, 0x13, 800 }, // 征夷大将軍
};

const CourtRankDef *turn_court_rank_def(int rank) {
    if (rank < 0) rank = 0;
    if (rank >= TURN_COURT_RANK_COUNT) rank = TURN_COURT_RANK_COUNT - 1;
    return &s_court_ranks[rank];
}

const char *turn_court_rank_name_sjis(int rank) {
    return turn_court_rank_def(rank)->name_sjis;
}

const char *turn_court_rank_ascii(int rank) {
    return turn_court_rank_def(rank)->name_ascii;
}

int turn_court_rank_for_prestige(int prestige) {
    int r = 0;
    for (int i = 0; i < TURN_COURT_RANK_COUNT; i++) {
        if (prestige >= s_court_ranks[i].min_prestige) r = i;
    }
    return r;
}

int turn_diplomacy_eval(int politics, int charm, int gift_gold, int cur_rel) {
    if (politics < 0) politics = 0;
    if (charm < 0) charm = 0;
    if (gift_gold < 0) gift_gold = 0;
    int gain = 8 + politics / 10 + charm / 20 + gift_gold / 100;
    int next_rel = cur_rel + gain;
    if (next_rel > 100) next_rel = 100;
    if (next_rel < 0) next_rel = 0;
    return next_rel;
}

int turn_court_eval(int politics, int gift_gold, int cur_prestige, int *out_rank) {
    if (politics < 0) politics = 0;
    if (gift_gold < 0) gift_gold = 0;
    int gain = 20 + politics / 2 + gift_gold / 60;
    int next_prestige = cur_prestige + gain;
    if (out_rank) *out_rank = turn_court_rank_for_prestige(next_prestige);
    return next_prestige;
}

// ---------------------------------------------------------------------------
// V26: Main.exe (0x51a55..0x51d45) 4-branch domestic dev, rice market & training
// ---------------------------------------------------------------------------

const char *turn_develop_kind_name(TurnDevelopKind kind) {
    switch (kind) {
        case TURN_DEV_FARM:     return "\x8a\x4a\x8d\xa4";     // 開墾
        case TURN_DEV_COMMERCE: return "\x8f\xa4\x8b\xc6\x8f\xa7\x97\xe3"; // 商業奨励
        case TURN_DEV_SECURITY: return "\x8e\xa1\x88\xc0\x8a\x88\x93\xae"; // 治安活動
        case TURN_DEV_GOLDMINE: return "\x8b\xe0\x8e\x52\x8a\x4a\x94\xad"; // 金山開発
        default:                return "\x8a\x4a\x8d\xa4";
    }
}

const char *turn_develop_kind_ascii(TurnDevelopKind kind) {
    switch (kind) {
        case TURN_DEV_FARM:     return "FARM";
        case TURN_DEV_COMMERCE: return "COMMERCE";
        case TURN_DEV_SECURITY: return "SECURITY";
        case TURN_DEV_GOLDMINE: return "GOLDMINE";
        default:                return "FARM";
    }
}

bool turn_run_develop_kind(TurnState *ts, Scenario *sc, int castle_id,
                           int officer_id, TurnDevelopKind kind, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_DEVELOP;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers) return false;
    if (ts->acted[oid]) return false;
    const ScenarioOfficer *o = &sc->officers[oid];
    if (!o->is_active || o->castle_id != castle_id ||
        o->faction_id != ts->player_faction) return false;

    int cost = turn_develop_cost(cs);
    if (kind == TURN_DEV_GOLDMINE) cost += 100;
    if (cs->gold < cost) return false;

    cs->gold -= cost;
    res->d_gold = -cost;

    switch (kind) {
        case TURN_DEV_FARM: {
            int rice_gain = 120 + o->politics * 3 + o->intel;
            cs->rice += rice_gain;
            res->d_rice = rice_gain;
            break;
        }
        case TURN_DEV_COMMERCE: {
            int rice_gain = 60 + o->politics * 2;
            int gold_ret = 80 + o->politics * 2;
            cs->rice += rice_gain;
            castle_set_gold_bounded(cs, cs->gold + gold_ret);
            res->d_rice = rice_gain;
            res->d_gold += gold_ret;
            break;
        }
        case TURN_DEV_SECURITY: {
            int def_gain = 14 + o->lead / 5;
            int m_gain = 6 + o->charm / 20;
            cs->defense += def_gain;
            if (cs->defense > 1000) cs->defense = 1000;
            castle_add_morale_capped_by_def(cs, m_gain);
            res->d_defense = def_gain;
            res->d_morale = m_gain;
            break;
        }
        case TURN_DEV_GOLDMINE: {
            int gold_yield = 260 + o->intel * 3 + o->politics * 2;
            castle_set_gold_bounded(cs, cs->gold + gold_yield);
            res->d_gold += gold_yield;
            break;
        }
        default:
            return false;
    }

    snprintf(res->text, sizeof(res->text), "%s\n%s " SJIS_DONE,
             o->full_name_sjis, turn_develop_kind_name(kind));
    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    return true;
}

int turn_rice_market_rate(int month) {
    int m = ((month - 1) % 12 + 12) % 12 + 1;
    // Spring/early summer scarcity raises price; autumn harvest lowers price.
    static const int rates[12] = {
        105, 110, 115, 120, 115, 105, 95, 90, 80, 85, 95, 100
    };
    return rates[m - 1];
}

bool turn_rice_trade(TurnState *ts, Scenario *sc, int castle_id, int officer_id,
                     bool buy_rice, int rice_amount, TurnResult *res) {
    if (!ts || !sc || !res || rice_amount <= 0) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_DEVELOP;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;

    int rate = turn_rice_market_rate(ts->month); // gold per 100 rice
    int gold_val = (rice_amount * rate + 50) / 100;
    if (gold_val < 1) gold_val = 1;

    if (buy_rice) {
        if (cs->gold < gold_val) return false;
        cs->gold -= gold_val;
        cs->rice += rice_amount;
        res->d_gold = -gold_val;
        res->d_rice = rice_amount;
        snprintf(res->text, sizeof(res->text), "%s\n\x95\xc4\x94\x83 +%d (-%dG)",
                 sc->officers[oid].full_name_sjis, rice_amount, gold_val);
    } else {
        if (cs->rice < rice_amount) return false;
        cs->rice -= rice_amount;
        int before_g = cs->gold;
        castle_set_gold_bounded(cs, cs->gold + gold_val);
        res->d_rice = -rice_amount;
        res->d_gold = cs->gold - before_g;
        snprintf(res->text, sizeof(res->text), "%s\n\x95\xc4\x94\x84 -%d (+%dG)",
                 sc->officers[oid].full_name_sjis, rice_amount, res->d_gold);
    }

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    return true;
}

bool turn_train_troops(TurnState *ts, Scenario *sc, int castle_id, int officer_id,
                       bool yabusame, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_DEVELOP;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;
    ScenarioOfficer *o = &sc->officers[oid];

    // V33: Main.exe 31CA:145A (流鏑馬) costs 50G per officer; 雑兵訓練 stays 120G.
    int cost = yabusame ? 50 : 120;
    if (cs->gold < cost) return false;

    cs->gold -= cost;
    res->d_gold = -cost;

    int train_gain = (yabusame ? 10 : 8) + o->lead / 15;
    int next_train = cs->training + train_gain;
    if (next_train > 100) next_train = 100;
    cs->training = next_train;

    if (yabusame) {
        // V33: Main.exe 31CA:1476 — if war < 100, 30% chance war+1 & loyalty+10, else loyalty+1.
        uint32_t roll = (uint32_t)((ts->year * 31 + ts->month * 17 + oid * 13 + castle_id * 7) % 100);
        if (o->war < 100 && roll < 30u) {
            o->war++;
            o->loyalty = (o->loyalty + 10 > 100) ? 100 : (o->loyalty + 10);
        } else if (o->loyalty < 100) {
            o->loyalty++;
        }
        int m_before = cs->morale;
        castle_add_morale_capped_by_def(cs, 4);
        res->d_morale = cs->morale - m_before;
    }

    snprintf(res->text, sizeof(res->text), "%s\n%s  \x8c\x50\x97\xfb %d",
             o->full_name_sjis,
             yabusame ? "\x97\xac\x93\x4c\x94\x6e" : "\x8e\x47\x95\xba\x8c\x50\x97\xfb",
             cs->training);
    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    return true;
}

// ---------------------------------------------------------------------------
// V27: Main.exe disasters / harvest years (0x50d04..0x50d9c) & covert ops
//      (密偵 / 焼き討ち / 兵奪 / かむろ, 0x51a5f..0x52020)
// ---------------------------------------------------------------------------

const char *turn_season_event_name(TurnSeasonEvent ev) {
    switch (ev) {
        case TURN_SEASON_NORMAL:  return "\x95\xbd\x94\x4e"; // 平年
        case TURN_SEASON_BUMPER:  return "\x96\x4c\x8d\xec"; // 豊作
        case TURN_SEASON_POOR:    return "\x8b\xa5\x8d\xec"; // 凶作
        case TURN_SEASON_TYPHOON: return "\x91\xe4\x95\x97"; // 台風
        case TURN_SEASON_PLAGUE:  return "\x89\x75\x95\x61"; // 疫病
        default:                  return "\x95\xbd\x94\x4e";
    }
}

const char *turn_season_event_ascii(TurnSeasonEvent ev) {
    switch (ev) {
        case TURN_SEASON_NORMAL:  return "NORMAL";
        case TURN_SEASON_BUMPER:  return "BUMPER";
        case TURN_SEASON_POOR:    return "POOR";
        case TURN_SEASON_TYPHOON: return "TYPHOON";
        case TURN_SEASON_PLAGUE:  return "PLAGUE";
        default:                  return "NORMAL";
    }
}

TurnSeasonEvent turn_eval_season_event(int year, int month, int *out_circuit) {
    int m = ((month - 1) % 12 + 12) % 12 + 1;
    uint32_t h = (uint32_t)(year * 2654435761u ^ (uint32_t)m * 40503u);
    int circuit = (int)(h % 8u);
    if (out_circuit) *out_circuit = (m == 9) ? -1 : circuit;

    if (m == 9) {
        int r = (int)((h >> 8) % 10u);
        if (r < 3) return TURN_SEASON_BUMPER;
        if (r < 6) return TURN_SEASON_POOR;
        return TURN_SEASON_NORMAL;
    }
    if (m == 7 || m == 8) {
        return (((h >> 8) % 4u) == 0) ? TURN_SEASON_TYPHOON : TURN_SEASON_NORMAL;
    }
    if (m >= 4 && m <= 6) {
        return (((h >> 8) % 5u) == 0) ? TURN_SEASON_PLAGUE : TURN_SEASON_NORMAL;
    }
    return TURN_SEASON_NORMAL;
}

int turn_projected_harvest(const ScenarioCastle *cs, TurnSeasonEvent ev) {
    if (!cs) return 0;
    int base = cs->rice / 10;
    if (base < 50) base = 50;
    int mult = 100;
    if (ev == TURN_SEASON_BUMPER) mult = 140;
    else if (ev == TURN_SEASON_POOR) mult = 65;
    else if (ev == TURN_SEASON_TYPHOON) mult = 85;
    return (base * mult) / 100;
}

bool turn_apply_season_event(Scenario *sc, TurnSeasonEvent ev,
                             int circuit_id, TurnSeasonReport *out) {
    if (!sc) return false;
    TurnSeasonReport rep;
    memset(&rep, 0, sizeof(rep));
    rep.kind = ev;
    rep.circuit_id = circuit_id;
    rep.harvest_mult_pct = (ev == TURN_SEASON_BUMPER) ? 140
                         : (ev == TURN_SEASON_POOR)   ? 65 : 100;

    if (ev == TURN_SEASON_NORMAL) {
        if (out) *out = rep;
        return true;
    }

    for (int i = 0; i < sc->num_castles; i++) {
        ScenarioCastle *cs = &sc->castles[i];
        if (circuit_id >= 0 && cs->circuit_id != circuit_id) continue;
        rep.affected_castles++;

        switch (ev) {
            case TURN_SEASON_BUMPER: {
                int gain = cs->rice / 12;
                if (gain < 40) gain = 40;
                cs->rice += gain;
                castle_add_morale_capped_by_def(cs, 3);
                rep.total_d_rice += gain;
                break;
            }
            case TURN_SEASON_POOR: {
                int loss = cs->rice / 10;
                if (loss > cs->rice) loss = cs->rice;
                cs->rice -= loss;
                castle_sub_morale(cs, 4);
                rep.total_d_rice -= loss;
                break;
            }
            case TURN_SEASON_TYPHOON: {
                int r_loss = cs->rice / 10;
                int d_loss = cs->defense / 8;
                if (d_loss < 8 && cs->defense >= 8) d_loss = 8;
                if (r_loss > cs->rice) r_loss = cs->rice;
                if (d_loss > cs->defense) d_loss = cs->defense;
                cs->rice -= r_loss;
                cs->defense -= d_loss;
                castle_sub_morale(cs, 5);
                rep.total_d_rice -= r_loss;
                rep.total_d_defense -= d_loss;
                break;
            }
            case TURN_SEASON_PLAGUE: {
                int t_loss = cs->troops / 8;
                if (t_loss < 10 && cs->troops >= 10) t_loss = 10;
                if (t_loss > cs->troops) t_loss = cs->troops;
                castle_sub_troops(cs, t_loss);
                castle_sub_morale(cs, 8);
                rep.total_d_troops -= t_loss;
                break;
            }
            default:
                break;
        }
    }

    if (out) *out = rep;
    return true;
}

const char *turn_covert_op_name(TurnCovertOp op) {
    switch (op) {
        case TURN_COVERT_SPY:    return "\x96\xa7\x92\xe3";     // 密偵
        case TURN_COVERT_ARSON:  return "\x8f\xc4\x82\xab\x93\xa2\x82\xbf"; // 焼き討ち
        case TURN_COVERT_RAID:   return "\x95\xba\x92\x44";     // 兵奪
        case TURN_COVERT_KAMURO: return "\x82\xa9\x82\xde\x82\xeb";   // かむろ
        default:                 return "\x96\xa7\x92\xe3";
    }
}

const char *turn_covert_op_ascii(TurnCovertOp op) {
    switch (op) {
        case TURN_COVERT_SPY:    return "SPY";
        case TURN_COVERT_ARSON:  return "ARSON";
        case TURN_COVERT_RAID:   return "RAID";
        case TURN_COVERT_KAMURO: return "KAMURO";
        default:                 return "SPY";
    }
}

bool turn_run_covert_op(TurnState *ts, Scenario *sc, int from_castle,
                        int target_castle, int officer_id,
                        TurnCovertOp op, TurnCovertResult *out) {
    if (!ts || !sc || !out) return false;
    memset(out, 0, sizeof(*out));
    out->target_castle = target_castle;

    if (from_castle < 0 || from_castle >= sc->num_castles) return false;
    ScenarioCastle *src_c = &sc->castles[from_castle];
    if (src_c->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, from_castle);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;
    const ScenarioOfficer *o = &sc->officers[oid];

    int cost = 150;
    if (op == TURN_COVERT_ARSON) cost = 300;
    else if (op == TURN_COVERT_RAID) cost = 350;
    else if (op == TURN_COVERT_KAMURO) cost = 250;
    if (src_c->gold < cost) return false;

    if (op != TURN_COVERT_KAMURO) {
        if (target_castle < 0 || target_castle >= sc->num_castles) return false;
        if (sc->castles[target_castle].faction_id == ts->player_faction) return false;
    }

    src_c->gold -= cost;
    ts->acted[oid] = 1;
    out->ok = true;

    if (op == TURN_COVERT_KAMURO) {
        if (ts->kamuro_level < 3) ts->kamuro_level++;
        out->success = true;
        out->chance_pct = 100;
        if (target_castle >= 0 && target_castle < sc->num_castles) {
            ts->scouted[target_castle] = 1;
        }
        snprintf(out->text, sizeof(out->text), "%s\n\x82\xa9\x82\xde\x82\xeb LV.%d",
                 o->full_name_sjis, ts->kamuro_level);
        return true;
    }

    ScenarioCastle *tc = &sc->castles[target_castle];
    int def_intel = 50;
    if (tc->lord_officer_id >= 0 && tc->lord_officer_id < sc->num_officers) {
        def_intel = sc->officers[tc->lord_officer_id].intel;
    }

    int chance = 55 + (o->intel - def_intel) / 2 + ts->kamuro_level * 10;
    if (op == TURN_COVERT_SPY) chance += 20;
    if (chance < 15) chance = 15;
    if (chance > 95) chance = 95;
    out->chance_pct = chance;

    uint32_t rng = (uint32_t)(from_castle * 313 + target_castle * 97 +
                              oid * 17 + ts->month * 13 + (int)op * 7 + 1);
    int roll = (int)(turn_rng(&rng) % 100u);
    out->success = (roll < chance);

    if (!out->success) {
        snprintf(out->text, sizeof(out->text), "%s\n%s " SJIS_FAIL,
                 o->full_name_sjis, turn_covert_op_name(op));
        return true;
    }

    ts->scouted[target_castle] = 1;
    out->intel_troops = tc->troops;
    out->intel_defense = tc->defense;
    out->intel_gold = tc->gold;
    out->intel_rice = tc->rice;
    out->intel_morale = tc->morale;

    if (op == TURN_COVERT_ARSON) {
        int r_burn = tc->rice * (15 + o->intel / 10) / 100;
        if (r_burn < 60 && tc->rice >= 60) r_burn = 60;
        if (r_burn > tc->rice) r_burn = tc->rice;
        int d_burn = 12 + o->intel / 8;
        if (d_burn > tc->defense) d_burn = tc->defense;
        tc->rice -= r_burn;
        tc->defense -= d_burn;
        castle_sub_morale(tc, 6);
        out->d_enemy_rice = -r_burn;
        out->d_enemy_defense = -d_burn;
    } else if (op == TURN_COVERT_RAID) {
        int stolen = 20 + o->intel / 2 + tc->troops / 12;
        if (stolen > 120) stolen = 120;
        if (stolen > tc->troops) stolen = tc->troops;
        castle_sub_troops(tc, stolen);
        castle_sub_morale(tc, 5);
        castle_set_troops(src_c, src_c->troops + stolen);
        out->d_enemy_troops = -stolen;
        out->d_own_troops = stolen;
    }

    snprintf(out->text, sizeof(out->text), "%s\n%s " SJIS_DONE " (%s)",
             o->full_name_sjis, turn_covert_op_name(op), tc->name_sjis);
    return true;
}

// ---------------------------------------------------------------------------
// V29: Main.exe (0x51a71..0x51f90) transport, waka banquet, shrine pilgrimage,
//      merchant treasure trade & officer appoint/dismiss
// ---------------------------------------------------------------------------

bool turn_transport_supplies(TurnState *ts, Scenario *sc, int from_castle,
                             int to_castle, int officer_id,
                             int gold_amt, int rice_amt, int troop_amt,
                             TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_MOVE;
    res->castle_id = from_castle;
    res->officer_id = -1;

    if (from_castle < 0 || from_castle >= sc->num_castles ||
        to_castle < 0 || to_castle >= sc->num_castles ||
        from_castle == to_castle) return false;
    if (gold_amt < 0 || rice_amt < 0 || troop_amt < 0) return false;
    if (gold_amt == 0 && rice_amt == 0 && troop_amt == 0) return false;

    ScenarioCastle *src_c = &sc->castles[from_castle];
    ScenarioCastle *dst_c = &sc->castles[to_castle];
    if (src_c->faction_id != ts->player_faction ||
        dst_c->faction_id != ts->player_faction) return false;

    // Verify road/sea adjacency
    bool adj = false;
    for (int i = 0; i < src_c->num_conns; i++) {
        if (src_c->conns[i] == to_castle) { adj = true; break; }
    }
    if (!adj) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, from_castle);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;

    if (gold_amt > src_c->gold || rice_amt > src_c->rice ||
        troop_amt > src_c->troops) return false;

    src_c->gold -= gold_amt;
    src_c->rice -= rice_amt;
    castle_sub_troops(src_c, troop_amt);

    dst_c->rice += rice_amt;
    castle_set_gold_bounded(dst_c, dst_c->gold + gold_amt);
    castle_set_troops(dst_c, dst_c->troops + troop_amt);

    res->d_gold = -gold_amt;
    res->d_rice = -rice_amt;
    res->d_troops = -troop_amt;
    res->officer_id = oid;
    ts->acted[oid] = 1;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "%s\n\x97\x41\x91\x97 %s->%s",
             sc->officers[oid].full_name_sjis, src_c->name_sjis, dst_c->name_sjis);
    return true;
}

bool turn_hold_waka_banquet(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_CHARITY;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;
    const ScenarioOfficer *o = &sc->officers[oid];

    const int cost = 200;
    if (cs->gold < cost) return false;
    cs->gold -= cost;
    res->d_gold = -cost;

    // V33: Main.exe 31CA:35AE — exact success probability = (charm >> 1) + 50, cost = 200G.
    int waka_prob = turn_waka_success_prob_pcode(o->charm);
    int waka_roll = (ts->year * 13 + ts->month * 29 + oid * 7) % 100;
    bool waka_ok = (waka_roll < waka_prob);
    int elegance = (o->charm + o->intel) / 2;
    int loy_gain = waka_ok ? (5 + elegance / 18) : (2 + elegance / 30);
    int boosted = 0;
    for (int i = 0; i < sc->num_officers; i++) {
        ScenarioOfficer *u = &sc->officers[i];
        if (!u->is_active || u->faction_id != ts->player_faction ||
            u->castle_id != castle_id) continue;
        u->loyalty += loy_gain;
        if (u->loyalty > 100) u->loyalty = 100;
        boosted++;
    }

    // Improve relations with adjacent clans & court prestige
    for (int i = 0; i < cs->num_conns; i++) {
        int nc = cs->conns[i];
        if (nc >= 0 && nc < sc->num_castles) {
            int nf = sc->castles[nc].faction_id;
            if (nf != ts->player_faction) {
                int rel = turn_relation(ts, ts->player_faction, nf) + 4;
                turn_set_relation(ts, ts->player_faction, nf, rel);
            }
        }
    }
    ts->prestige += 12 + elegance / 10;
    ts->court_rank = turn_court_rank_for_prestige(ts->prestige);

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "%s\n\x89\xcc\x89\xef +%d x%d",
             o->full_name_sjis, loy_gain, boosted);
    return true;
}

bool turn_shrine_pilgrimage(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_COURT;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;

    // V33: Main.exe 31CA:206F — exact cost = 100G per officer; 31CA:1F68 prob = (stat * 2) / 3.
    const int cost = 100;
    if (cs->gold < cost) return false;
    cs->gold -= cost;
    res->d_gold = -cost;

    ScenarioOfficer *po = &sc->officers[oid];
    int pilg_prob = turn_pilgrimage_success_prob_pcode(po->charm);
    int pilg_roll = (ts->year * 19 + ts->month * 23 + oid * 11) % 100;
    int m_boost = 6;
    if (pilg_roll < pilg_prob) {
        int bonus = ((po->charm > 0 ? (pilg_roll % po->charm) : 0) >> 5) + 1;
        po->loyalty = (po->loyalty + bonus > 100) ? 100 : (po->loyalty + bonus);
        m_boost = 8 + (pilg_roll % 5); // exact Main.exe 31CA:1FA3: 8 + rand(5)
    }
    int m_before = cs->morale;
    castle_add_morale_capped_by_def(cs, m_boost);
    res->d_morale = cs->morale - m_before;

    ts->blessing_turns += 3;
    if (ts->blessing_turns > 12) ts->blessing_turns = 12;
    ts->prestige += 15;
    ts->court_rank = turn_court_rank_for_prestige(ts->prestige);

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "%s\n\x8e\x51\x94\x71 \x89\xc1\x8c\xec+3",
             sc->officers[oid].full_name_sjis);
    return true;
}

bool turn_merchant_treasure(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, int item_id, bool buy,
                            TurnResult *res) {
    if (!ts || !sc || !res || item_id < 0 || item_id >= TREASURE_COUNT) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_REWARD;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;

    int price = treasure_price(item_id);
    if (buy) {
        if (ts->treasures.owner_faction[item_id] == ts->player_faction) return false;
        if (cs->gold < price) return false;
        cs->gold -= price;
        res->d_gold = -price;
        ts->treasures.owner_faction[item_id] = ts->player_faction;
        ts->treasures.owner_officer[item_id] = -1;
        snprintf(res->text, sizeof(res->text), "%s\n\x8f\xa4\x90\x6c \x92\xbf\x95\xf3 -%dG",
                 sc->officers[oid].full_name_sjis, price);
    } else {
        if (ts->treasures.owner_faction[item_id] != ts->player_faction) return false;
        if (ts->treasures.owner_officer[item_id] >= 0) return false; // must confiscate first
        int sell_val = (price * 70) / 100;
        int before_g = cs->gold;
        castle_set_gold_bounded(cs, cs->gold + sell_val);
        res->d_gold = cs->gold - before_g;
        ts->treasures.owner_faction[item_id] = -1;
        ts->treasures.owner_officer[item_id] = -1;
        snprintf(res->text, sizeof(res->text), "%s\n\x8f\xa4\x90\x6c +\x8d\xe0\x89\xdd %dG",
                 sc->officers[oid].full_name_sjis, res->d_gold);
    }

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    return true;
}

bool turn_appoint_lord(TurnState *ts, Scenario *sc, int castle_id,
                       int new_lord_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_REWARD;
    res->castle_id = castle_id;
    res->officer_id = new_lord_id;
    if (castle_id < 0 || castle_id >= sc->num_castles ||
        new_lord_id < 0 || new_lord_id >= sc->num_officers) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    ScenarioOfficer *o = &sc->officers[new_lord_id];
    if (cs->faction_id != ts->player_faction || !o->is_active ||
        o->faction_id != ts->player_faction || o->castle_id != castle_id) return false;

    cs->lord_officer_id = new_lord_id;
    o->loyalty += 10;
    if (o->loyalty > 100) o->loyalty = 100;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "\x94\x43\x96\xbd %s -> %s",
             o->full_name_sjis, cs->name_sjis);
    return true;
}

bool turn_dismiss_officer(TurnState *ts, Scenario *sc, int castle_id,
                          int target_officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_REWARD;
    res->castle_id = castle_id;
    res->officer_id = target_officer_id;
    if (castle_id < 0 || castle_id >= sc->num_castles ||
        target_officer_id < 0 || target_officer_id >= sc->num_officers) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    ScenarioOfficer *o = &sc->officers[target_officer_id];
    if (cs->faction_id != ts->player_faction || !o->is_active ||
        o->faction_id != ts->player_faction || o->castle_id != castle_id) return false;
    if (cs->lord_officer_id == target_officer_id) return false; // cannot dismiss castle lord

    o->faction_id = -1;
    o->castle_id = -1;
    o->troops = 0;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "\x89\xf0\x8c\xd9 %s", o->full_name_sjis);
    return true;
}

// ---------------------------------------------------------------------------
// V30: Remaining Main.exe menu commands (脅迫/服従要請, 委任, 巡検, 編成,
//      白拍子/政子/狩猟, 見る見るモード, 2P hotseat)
// ---------------------------------------------------------------------------

bool turn_coerce_vassal(TurnState *ts, Scenario *sc, int from_castle,
                        int target_castle, int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_DIPLOMACY;
    res->castle_id = from_castle;
    res->officer_id = -1;
    if (from_castle < 0 || from_castle >= sc->num_castles ||
        target_castle < 0 || target_castle >= sc->num_castles) return false;

    ScenarioCastle *src_c = &sc->castles[from_castle];
    ScenarioCastle *tgt_c = &sc->castles[target_castle];
    if (src_c->faction_id != ts->player_faction ||
        tgt_c->faction_id == ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, from_castle);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;
    const ScenarioOfficer *o = &sc->officers[oid];

    const int cost = 300;
    if (src_c->gold < cost) return false;
    src_c->gold -= cost;
    res->d_gold = -cost;

    int own_troops = 0, enemy_troops = 0;
    int tgt_faction = tgt_c->faction_id;
    for (int i = 0; i < sc->num_castles; i++) {
        if (sc->castles[i].faction_id == ts->player_faction) own_troops += sc->castles[i].troops;
        else if (sc->castles[i].faction_id == tgt_faction)   enemy_troops += sc->castles[i].troops;
    }

    int score = (o->charm + o->politics) / 2 + ts->prestige / 10;
    if (own_troops >= enemy_troops * 2) score += 35;
    else if (own_troops > enemy_troops) score += 15;
    int resist = tgt_c->defense / 8 + tgt_c->morale / 4;

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;

    if (score >= resist) {
        tgt_c->faction_id = ts->player_faction;
        for (int i = 0; i < sc->num_officers; i++) {
            if (sc->officers[i].is_active && sc->officers[i].castle_id == target_castle) {
                sc->officers[i].faction_id = ts->player_faction;
                sc->officers[i].loyalty = 65;
            }
        }
        snprintf(res->text, sizeof(res->text), "%s\n\x95\x9e\x8f\x5d\x97\x76\x90\xbf " SJIS_DONE " (%s)",
                 o->full_name_sjis, tgt_c->name_sjis);
    } else {
        int rel = turn_relation(ts, ts->player_faction, tgt_faction) - 15;
        turn_set_relation(ts, ts->player_faction, tgt_faction, rel);
        snprintf(res->text, sizeof(res->text), "%s\n\x8b\xba\x94\x97 " SJIS_FAIL " (%s)",
                 o->full_name_sjis, tgt_c->name_sjis);
    }
    return true;
}

void turn_set_castle_delegated(TurnState *ts, int castle_id, bool delegated) {
    if (!ts || castle_id < 0 || castle_id >= MAX_CASTLES) return;
    ts->delegated[castle_id] = delegated ? 1 : 0;
}

bool turn_is_castle_delegated(const TurnState *ts, int castle_id) {
    if (!ts || castle_id < 0 || castle_id >= MAX_CASTLES) return false;
    return ts->delegated[castle_id] != 0;
}

bool turn_run_inspection(TurnState *ts, Scenario *sc, int castle_id,
                         int officer_id, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_DEVELOP;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;

    const int cost = 100;
    if (cs->gold < cost) return false;
    cs->gold -= cost;
    res->d_gold = -cost;

    cs->rice += 60;
    cs->defense += 6;
    if (cs->defense > 1000) cs->defense = 1000;
    int m_before = cs->morale;
    castle_add_morale_capped_by_def(cs, 5);
    res->d_rice = 60;
    res->d_defense = 6;
    res->d_morale = cs->morale - m_before;

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "%s\n\x8f\x84\x8c\x9f " SJIS_DONE,
             sc->officers[oid].full_name_sjis);
    return true;
}

bool turn_reorganize_troops(TurnState *ts, Scenario *sc, int castle_id,
                            int officer_id, int assign_troops, TurnResult *res) {
    if (!ts || !sc || !res || assign_troops <= 0) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_RECRUIT;
    res->castle_id = castle_id;
    res->officer_id = officer_id;
    if (castle_id < 0 || castle_id >= sc->num_castles ||
        officer_id < 0 || officer_id >= sc->num_officers) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    ScenarioOfficer *o = &sc->officers[officer_id];
    if (cs->faction_id != ts->player_faction || !o->is_active ||
        o->faction_id != ts->player_faction || o->castle_id != castle_id) return false;
    if (assign_troops > cs->troops) return false;

    castle_sub_troops(cs, assign_troops);
    o->troops += assign_troops;
    res->d_troops = assign_troops;
    res->ok = true;
    snprintf(res->text, sizeof(res->text), "%s\n\x95\xd2\x90\xac +%d",
             o->full_name_sjis, assign_troops);
    return true;
}

bool turn_run_npc_action(TurnState *ts, Scenario *sc, int castle_id,
                         int officer_id, TurnNpcAction action, TurnResult *res) {
    if (!ts || !sc || !res) return false;
    memset(res, 0, sizeof(*res));
    res->cmd = TURN_CMD_CHARITY;
    res->castle_id = castle_id;
    res->officer_id = -1;
    if (castle_id < 0 || castle_id >= sc->num_castles) return false;

    ScenarioCastle *cs = &sc->castles[castle_id];
    if (cs->faction_id != ts->player_faction) return false;

    int oid = (officer_id >= 0) ? officer_id
                                : turn_find_idle_officer(sc, ts, castle_id);
    if (oid < 0 || oid >= sc->num_officers || ts->acted[oid]) return false;
    ScenarioOfficer *o = &sc->officers[oid];

    int cost = (action == TURN_NPC_SHIRABYOSHI) ? 180
             : (action == TURN_NPC_MASAKO)      ? 150 : 80;
    if (cs->gold < cost) return false;
    cs->gold -= cost;
    res->d_gold = -cost;

    switch (action) {
        case TURN_NPC_SHIRABYOSHI: { // 白拍子 (0x51ad9)
            int m_before = cs->morale;
            castle_add_morale_capped_by_def(cs, 8);
            res->d_morale = cs->morale - m_before;
            o->loyalty += 6;
            if (o->loyalty > 100) o->loyalty = 100;
            snprintf(res->text, sizeof(res->text), "%s\n\x94\x92\x94\x8f\x8e\x71 " SJIS_DONE,
                     o->full_name_sjis);
            break;
        }
        case TURN_NPC_MASAKO: { // 政子 (0x51ae2)
            ts->prestige += 20;
            ts->court_rank = turn_court_rank_for_prestige(ts->prestige);
            for (int i = 0; i < sc->num_officers; i++) {
                if (sc->officers[i].is_active &&
                    sc->officers[i].faction_id == ts->player_faction &&
                    sc->officers[i].castle_id == castle_id) {
                    sc->officers[i].loyalty += 5;
                    if (sc->officers[i].loyalty > 100) sc->officers[i].loyalty = 100;
                }
            }
            snprintf(res->text, sizeof(res->text), "%s\n\x90\xad\x8e\x71 " SJIS_DONE,
                     o->full_name_sjis);
            break;
        }
        case TURN_NPC_HUNT: { // 狩猟 (0x511b4)
            if (o->war < 100) o->war++;
            cs->training += 6;
            if (cs->training > 100) cs->training = 100;
            snprintf(res->text, sizeof(res->text), "%s\n\x8e\xeb\x97\xc2 " SJIS_DONE,
                     o->full_name_sjis);
            break;
        }
        default:
            return false;
    }

    ts->acted[oid] = 1;
    res->officer_id = oid;
    res->ok = true;
    return true;
}

void turn_set_mirumiru_mode(TurnState *ts, bool enabled) {
    if (!ts) return;
    ts->mirumiru_mode = enabled;
}

void turn_set_player2_faction(TurnState *ts, int faction_id) {
    if (!ts) return;
    if (faction_id < -1 || faction_id >= MAX_FACTIONS ||
        faction_id == ts->player_faction) {
        ts->player2_faction = -1;
        return;
    }
    ts->player2_faction = faction_id;
}

// V33: Exact Main.exe 38CD P-Code domestic/court probability formulas
int turn_waka_success_prob_pcode(int charm) {
    int p = (charm >> 1) + 50; // 31CA:35AE: (stat >> 1) + 50
    if (p < 0) p = 0;
    if (p > 100) p = 100;
    return p;
}

int turn_pilgrimage_success_prob_pcode(int stat) {
    if (stat <= 0) return 0;
    int p = (stat * 2) / 3; // 31CA:1F68: muldiv(stat, 2, 3) via 3B1A:5A0E
    if (p > 100) p = 100;
    return p;
}

// ---------------------------------------------------------------------------
// V36: March Phase (行軍戦略, 2078:6CA2..71AE) & Officer Lifecycle
// ---------------------------------------------------------------------------

static uint32_t turn_v36_lcg(uint32_t *rng) {
    uint32_t x = (rng && *rng) ? *rng : 0x51A3C91Du;
    x = x * 1664525u + 1013904223u;
    if (rng) *rng = x;
    return (x >> 16) & 0x7FFFu;
}

static uint16_t turn_v36_weighted_avg(int v1, int w1, int v2, int w2) {
    uint32_t total = (uint32_t)(w1 > 0 ? w1 : 0) + (uint32_t)(w2 > 0 ? w2 : 0);
    if (total == 0) return 0;
    uint32_t num = (uint32_t)(v1 > 0 ? v1 : 0) * (uint32_t)(w1 > 0 ? w1 : 0)
                 + (uint32_t)(v2 > 0 ? v2 : 0) * (uint32_t)(w2 > 0 ? w2 : 0);
    return (uint16_t)(num / total);
}

bool turn_march_deploy(Scenario *sc, int src_castle, const int *officer_ids, int num_officers,
                       int gold, int food, int troops, MarchCorps *out_corps) {
    if (!sc || !out_corps || !officer_ids || num_officers <= 0) return false;
    if (src_castle < 0 || src_castle >= sc->num_castles) return false;
    ScenarioCastle *c = &sc->castles[src_castle];
    if (gold < 0 || food < 0 || troops <= 0) return false;
    if (gold > c->gold) gold = c->gold;
    if (food > c->rice) food = c->rice;
    if (troops > c->troops) troops = c->troops;

    memset(out_corps, 0, sizeof(*out_corps));
    out_corps->faction_id  = c->faction_id;
    out_corps->home_castle = src_castle;
    out_corps->cur_castle  = src_castle;
    out_corps->num_officers = (num_officers > 8) ? 8 : num_officers;
    for (int i = 0; i < out_corps->num_officers; i++) {
        out_corps->officer_ids[i] = officer_ids[i];
    }
    out_corps->leader_id  = out_corps->officer_ids[0];
    out_corps->gold       = gold;
    out_corps->food       = food;
    out_corps->troops     = troops;
    out_corps->discipline = (c->training > 0) ? c->training : 50;
    out_corps->morale     = (c->morale > 0) ? c->morale : 60;
    out_corps->active     = true;

    c->gold   -= gold;
    c->rice   -= food;
    c->troops -= troops;
    return true;
}

int turn_march_monthly_upkeep(MarchCorps *corps, int *out_deserted) {
    // 月消費量: troops / 10 food per month; starvation causes morale drop & desertion
    if (out_deserted) *out_deserted = 0;
    if (!corps || !corps->active) return 0;
    int need = (corps->troops + 9) / 10;
    if (corps->food >= need) {
        corps->food -= need;
        return need;
    }
    int consumed = corps->food;
    corps->food = 0;
    int desert = corps->troops / 5;
    if (desert < 1 && corps->troops > 0) desert = corps->troops;
    corps->troops -= desert;
    corps->morale -= 12;
    if (corps->morale < 0) corps->morale = 0;
    if (out_deserted) *out_deserted = desert;
    return consumed;
}

bool turn_march_scout(const Scenario *sc, const MarchCorps *corps, int target_castle,
                      MarchScoutReport *out_rep) {
    // 物見: scout enemy castle; SKILL_BIT_KIRYAKU grants exact intelligence
    if (!sc || !corps || !corps->active || !out_rep) return false;
    if (target_castle < 0 || target_castle >= sc->num_castles) return false;
    const ScenarioCastle *tc = &sc->castles[target_castle];
    bool has_kiryaku = false;
    for (int i = 0; i < corps->num_officers; i++) {
        int oid = corps->officer_ids[i];
        if (oid >= 0 && oid < sc->num_officers &&
            scenario_officer_has_skill(&sc->officers[oid], SKILL_BIT_KIRYAKU)) {
            has_kiryaku = true;
            break;
        }
    }
    int offs = 0;
    for (int i = 0; i < sc->num_officers; i++) {
        if (sc->officers[i].is_active && sc->officers[i].castle_id == target_castle) offs++;
    }
    out_rep->exact          = has_kiryaku;
    out_rep->enemy_troops   = has_kiryaku ? tc->troops : ((tc->troops / 100) * 100);
    out_rep->enemy_gold     = has_kiryaku ? tc->gold   : ((tc->gold / 50) * 50);
    out_rep->enemy_food     = has_kiryaku ? tc->rice   : ((tc->rice / 50) * 50);
    out_rep->enemy_officers = offs;
    return true;
}

int turn_march_kangen(Scenario *sc, MarchCorps *corps, uint32_t *rng, int *out_loyalty_hits) {
    // 2078:6E1A (管弦): morale += (elegance / 17) + rand(5) + 1 (+3 if SKILL_BIT_ONGAKU);
    // 2 officers gain loyalty +(rand(2)+1), others 30% chance
    if (out_loyalty_hits) *out_loyalty_hits = 0;
    if (!sc || !corps || !corps->active || corps->num_officers <= 0) return 0;
    int lid = corps->leader_id;
    int eleg = (lid >= 0 && lid < sc->num_officers) ? sc->officers[lid].elegance : 50;
    bool has_music = (lid >= 0 && lid < sc->num_officers) &&
                     scenario_officer_has_skill(&sc->officers[lid], SKILL_BIT_ONGAKU);

    int m_gain = (eleg / 17) + (int)(turn_v36_lcg(rng) % 5u) + 1 + (has_music ? 3 : 0);
    corps->morale += m_gain;
    if (corps->morale > 100) corps->morale = 100;

    int hits = 0;
    for (int i = 0; i < corps->num_officers; i++) {
        int oid = corps->officer_ids[i];
        if (oid < 0 || oid >= sc->num_officers) continue;
        if (i < 2 || (int)(turn_v36_lcg(rng) % 100u) < 30) {
            int dl = (int)(turn_v36_lcg(rng) % 2u) + 1;
            sc->officers[oid].loyalty += dl;
            if (sc->officers[oid].loyalty > 100) sc->officers[oid].loyalty = 100;
            hits++;
        }
    }
    if (out_loyalty_hits) *out_loyalty_hits = hits;
    return m_gain;
}

int turn_march_heishi(const Scenario *sc, MarchCorps *corps, bool forage_gold,
                      uint32_t *rng, int *out_morale_gain) {
    // 2078:6EFA (food) & 2078:6F70 (gold): min(elegance * 7 + rand(200), 50000 - cur)
    if (out_morale_gain) *out_morale_gain = 0;
    if (!sc || !corps || !corps->active) return 0;
    int lid = corps->leader_id;
    int eleg = (lid >= 0 && lid < sc->num_officers) ? sc->officers[lid].elegance : 50;

    if (forage_gold) {
        // 2078:6F40 roll_percent(elegance / 3)
        if ((int)(turn_v36_lcg(rng) % 100u) >= (eleg / 3)) return 0;
    }
    int raw = eleg * 7 + (int)(turn_v36_lcg(rng) % 200u);
    int cur = forage_gold ? corps->gold : corps->food;
    int room = (cur < 50000) ? (50000 - cur) : 0;
    int gain = (raw < room) ? raw : room;
    if (forage_gold) corps->gold += gain;
    else             corps->food += gain;

    int m_gain = (eleg / 17) + (int)(turn_v36_lcg(rng) % 5u);
    corps->morale += m_gain;
    if (corps->morale > 100) corps->morale = 100;
    if (out_morale_gain) *out_morale_gain = m_gain;
    return gain;
}

bool turn_march_procure(Scenario *sc, MarchCorps *corps, int friendly_castle,
                        int take_gold, int take_food, int take_troops) {
    // 2078:6CA2 (調達): resupply from friendly castle + weighted_avg(disc/morale)
    if (!sc || !corps || !corps->active) return false;
    if (friendly_castle < 0 || friendly_castle >= sc->num_castles) return false;
    ScenarioCastle *c = &sc->castles[friendly_castle];
    if (c->faction_id != corps->faction_id) return false;

    if (take_gold > c->gold) take_gold = c->gold;
    if (take_food > c->rice) take_food = c->rice;
    if (take_troops > c->troops) take_troops = c->troops;
    if (take_gold < 0) take_gold = 0;
    if (take_food < 0) take_food = 0;
    if (take_troops < 0) take_troops = 0;

    if (take_troops > 0) {
        int c_disc = (c->training > 0) ? c->training : 50;
        corps->discipline = (int)turn_v36_weighted_avg(corps->discipline, corps->troops, c_disc, take_troops);
        corps->morale     = (int)turn_v36_weighted_avg(corps->morale, corps->troops, 50, take_troops);
        corps->troops    += take_troops;
        c->troops        -= take_troops;
    }
    corps->gold += take_gold; c->gold -= take_gold;
    corps->food += take_food; c->rice -= take_food;
    return true;
}

int turn_march_rest(Scenario *sc, MarchCorps *corps, uint32_t *rng, int *out_morale_gain) {
    // 2078:70F0 (休養): restore officers stamina -> 100; 60% chance morale +(rand(5)+3)
    if (out_morale_gain) *out_morale_gain = 0;
    if (!sc || !corps || !corps->active) return 0;
    int healed = 0;
    for (int i = 0; i < corps->num_officers; i++) {
        int oid = corps->officer_ids[i];
        if (oid >= 0 && oid < sc->num_officers && sc->officers[oid].stamina < 100) {
            sc->officers[oid].stamina = 100;
            healed++;
        }
    }
    if ((int)(turn_v36_lcg(rng) % 100u) < 60) {
        int mg = (int)(turn_v36_lcg(rng) % 5u) + 3;
        corps->morale += mg;
        if (corps->morale > 100) corps->morale = 100;
        if (out_morale_gain) *out_morale_gain = mg;
    }
    return healed;
}

bool turn_march_return(Scenario *sc, MarchCorps *corps, int friendly_castle) {
    // 2078:6D4C (帰還): merge corps resources & officers back into friendly castle
    if (!sc || !corps || !corps->active) return false;
    if (friendly_castle < 0 || friendly_castle >= sc->num_castles) return false;
    ScenarioCastle *c = &sc->castles[friendly_castle];
    if (c->faction_id != corps->faction_id) return false;
    c->gold   += corps->gold;
    c->rice   += corps->food;
    c->troops += corps->troops;
    for (int i = 0; i < corps->num_officers; i++) {
        int oid = corps->officer_ids[i];
        if (oid >= 0 && oid < sc->num_officers) {
            sc->officers[oid].castle_id = friendly_castle;
        }
    }
    corps->gold = corps->food = corps->troops = 0;
    corps->active = false;
    return true;
}

int turn_officer_annual_aging(Scenario *sc, uint32_t *rng, int *out_deaths, int *out_retirements) {
    if (out_deaths) *out_deaths = 0;
    if (out_retirements) *out_retirements = 0;
    if (!sc) return 0;
    int aged = 0, deaths = 0, retires = 0;
    for (int i = 0; i < sc->num_officers; i++) {
        ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->status == OFFICER_STATUS_DEAD) continue;
        o->age++;
        aged++;
        if (o->age >= 65) {
            int risk = (o->age - 63) * 4 + (100 - o->stamina) / 5;
            if (scenario_officer_has_skill(o, SKILL_BIT_KAGO)) risk /= 2;
            if (risk > 60) risk = 60;
            if ((int)(turn_v36_lcg(rng) % 100u) < risk) {
                if (scenario_officer_has_skill(o, SKILL_BIT_MUJO)) {
                    o->status = OFFICER_STATUS_ADVISOR;
                    o->troops = 0;
                    retires++;
                } else {
                    o->is_active = false;
                    o->status = OFFICER_STATUS_DEAD;
                    o->troops = 0;
                    deaths++;
                }
            }
        }
    }
    if (out_deaths) *out_deaths = deaths;
    if (out_retirements) *out_retirements = retires;
    return aged;
}

bool turn_officer_recruit_free(Scenario *sc, int faction_id, int castle_id,
                               int lord_id, int target_officer_id, uint32_t *rng) {
    if (!sc || target_officer_id < 0 || target_officer_id >= sc->num_officers) return false;
    ScenarioOfficer *t = &sc->officers[target_officer_id];
    if (!t->is_active) return false;
    if (t->status != OFFICER_STATUS_FREE && t->status != OFFICER_STATUS_RONIN) return false;

    int lord_charm = 60, lord_eleg = 60;
    bool bonus = false;
    if (lord_id >= 0 && lord_id < sc->num_officers) {
        const ScenarioOfficer *l = &sc->officers[lord_id];
        lord_charm = l->charm;
        lord_eleg  = l->elegance;
        bonus = scenario_officer_has_skill(l, SKILL_BIT_WAKA) ||
                scenario_officer_has_skill(l, SKILL_BIT_BODAI);
    }
    int prob = (lord_charm + lord_eleg) / 3 + (bonus ? 15 : 0);
    if (prob > 95) prob = 95;
    if ((int)(turn_v36_lcg(rng) % 100u) >= prob) return false;

    t->faction_id = faction_id;
    t->castle_id  = castle_id;
    t->status     = OFFICER_STATUS_GOKENIN;
    t->loyalty    = 75;
    return true;
}

int turn_officer_eval_promotion(ScenarioOfficer *o) {
    if (!o || !o->is_active) return OFFICER_STATUS_DEAD;
    if (o->status == OFFICER_STATUS_TORYO) return OFFICER_STATUS_TORYO;
    if (o->status == OFFICER_STATUS_GOKENIN && o->merit >= 30 && o->fame >= 40) {
        o->status = OFFICER_STATUS_GENERAL;
    } else if (o->status == OFFICER_STATUS_GENERAL && o->merit >= 60 && o->fame >= 65) {
        o->status = OFFICER_STATUS_DAIKAN;
    }
    return o->status;
}

// ---------------------------------------------------------------------------
// V37B: Environment Settings & Difficulty Income Scaling
// ---------------------------------------------------------------------------

void turn_settings_default(GameSettings *s) {
    if (!s) return;
    s->difficulty    = 0;     // Easy (初級)
    s->msg_speed     = 1;     // Normal (標準)
    s->anim_enabled  = true;
    s->se_enabled    = true;
    s->spectate_mode = false;
}

int turn_difficulty_income_scale(const GameSettings *s, bool is_player) {
    int diff = s ? s->difficulty : 0;
    if (diff == 1) {
        return is_player ? 90 : 120; // Hard (上級)
    }
    return is_player ? 115 : 85;     // Easy (初級)
}

const char *turn_difficulty_name(int difficulty) {
    return (difficulty == 1) ? "Hard" : "Easy";
}

const char *turn_msg_speed_name(int msg_speed) {
    switch (msg_speed) {
        case 0:  return "Fast";
        case 2:  return "Slow";
        default: return "Normal";
    }
}

// ---------------------------------------------------------------------------
// V38A/B/C: Difficulty-Scaled Turn End, Interactive March Dispatch & Settings INI
// ---------------------------------------------------------------------------

bool turn_end_with_settings(TurnState *ts, Scenario *sc, const GameSettings *cfg,
                            MarchCorps *corps, int *out_march_eaten, TurnResult *res) {
    if (out_march_eaten) *out_march_eaten = 0;
    if (!ts || !sc || !res) return false;

    ts->month++;
    if (ts->month > 12) {
        ts->month = 1;
        ts->year++;
    }
    sc->year = ts->year;
    sc->month = ts->month;

    int player_gold = 0;
    int player_rice = 0;
    bool harvest = (ts->month % 3 == 0);

    for (int i = 0; i < sc->num_castles; i++) {
        ScenarioCastle *cs = &sc->castles[i];
        bool is_player = (cs->faction_id == ts->player_faction);
        int scale = cfg ? turn_difficulty_income_scale(cfg, is_player) : 100;

        int gold_gain = cs->rice / 50;
        if (gold_gain < 20) gold_gain = 20;
        gold_gain = (gold_gain * scale) / 100;
        if (gold_gain < 10) gold_gain = 10;
        cs->gold += gold_gain;
        castle_set_gold_bounded(cs, cs->gold);

        int rice_gain = 0;
        if (harvest) {
            rice_gain = cs->rice / 60;
            if (rice_gain < 10) rice_gain = 10;
            rice_gain = (rice_gain * scale) / 100;
            if (rice_gain < 5) rice_gain = 5;
            cs->rice += rice_gain;
        }

        if (is_player) {
            player_gold += gold_gain;
            player_rice += rice_gain;
        }
    }

    if (corps && corps->active) {
        int deserted = 0;
        int eaten = turn_march_monthly_upkeep(corps, &deserted);
        if (out_march_eaten) *out_march_eaten = eaten;
    }

    turn_reset_actions(ts);

    res->cmd = TURN_CMD_END;
    res->ok = true;
    res->officer_id = -1;
    res->castle_id = -1;
    res->d_gold = player_gold;
    res->d_rice = player_rice;
    snprintf(res->text, sizeof(res->text),
             SJIS_END_TITLE "  %d" SJIS_YEAR "%d" SJIS_MONTH "\n"
             SJIS_INCOME "  " SJIS_GOLD " +%d   " SJIS_PROVISION " +%d\n"
             SJIS_ALL_ACTED " RESET",
             ts->year, ts->month, player_gold, player_rice);
    return true;
}

bool turn_march_exec_action(int btn_idx, Scenario *sc, const TurnState *ts,
                            MarchCorps *corps, int castle_id, uint32_t *rng,
                            char *out_msg, size_t out_sz) {
    if (!sc || !corps) return false;
    int player_fac = ts ? ts->player_faction : 0;

    switch (btn_idx) {
        case 0: { // 出陣 (Deploy)
            if (corps->active) return false;
            if (castle_id < 0 || castle_id >= sc->num_castles) return false;
            ScenarioCastle *c = &sc->castles[castle_id];
            if (c->faction_id != player_fac || c->troops <= 0) return false;
            int offs[8];
            int cnt = 0;
            for (int i = 0; i < sc->num_officers && cnt < 4; i++) {
                if (sc->officers[i].is_active &&
                    sc->officers[i].faction_id == player_fac &&
                    sc->officers[i].castle_id == castle_id) {
                    offs[cnt++] = i;
                }
            }
            if (cnt == 0) {
                for (int i = 0; i < sc->num_officers && cnt < 1; i++) {
                    if (sc->officers[i].is_active && sc->officers[i].faction_id == player_fac) {
                        offs[cnt++] = i;
                    }
                }
            }
            if (cnt == 0) return false;
            int g = (c->gold >= 400) ? 400 : c->gold / 2;
            int f = (c->rice >= 800) ? 800 : c->rice / 2;
            int t = (c->troops >= 1000) ? 1000 : (c->troops + 1) / 2;
            bool ok = turn_march_deploy(sc, castle_id, offs, cnt, g, f, t, corps);
            if (ok && out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "DEPLOY C#%d T=%d F=%d", castle_id, corps->troops, corps->food);
            }
            return ok;
        }
        case 1: { // 物見 (Scout)
            if (!corps->active) return false;
            int tgt = -1;
            if (castle_id >= 0 && castle_id < sc->num_castles) {
                const ScenarioCastle *c = &sc->castles[castle_id];
                for (int k = 0; k < c->num_conns; k++) {
                    int nb = c->conns[k];
                    if (nb >= 0 && nb < sc->num_castles && sc->castles[nb].faction_id != corps->faction_id) {
                        tgt = nb;
                        break;
                    }
                }
            }
            if (tgt < 0) {
                for (int i = 0; i < sc->num_castles; i++) {
                    if (sc->castles[i].faction_id != corps->faction_id) { tgt = i; break; }
                }
            }
            if (tgt < 0) tgt = 0;
            MarchScoutReport rep;
            bool ok = turn_march_scout(sc, corps, tgt, &rep);
            if (ok && out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "SCOUT C#%d T=%d EX=%d", tgt, rep.enemy_troops, rep.exact ? 1 : 0);
            }
            return ok;
        }
        case 2: { // 管弦 (Kangen)
            if (!corps->active) return false;
            int hits = 0;
            int mg = turn_march_kangen(sc, corps, rng, &hits);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "KANGEN M+%d LOY=%d", mg, hits);
            }
            return mg > 0;
        }
        case 3: { // 兵施 (Heishi / Forage food)
            if (!corps->active) return false;
            int mg = 0;
            int gain = turn_march_heishi(sc, corps, false, rng, &mg);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "HEISHI F+%d M+%d", gain, mg);
            }
            return gain > 0;
        }
        case 4: { // 調達 (Procure from home/selected friendly castle)
            if (!corps->active) return false;
            int fc = (castle_id >= 0 && castle_id < sc->num_castles &&
                      sc->castles[castle_id].faction_id == corps->faction_id)
                   ? castle_id : corps->home_castle;
            bool ok = turn_march_procure(sc, corps, fc, 100, 200, 100);
            if (ok && out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "PROCURE C#%d T=%d", fc, corps->troops);
            }
            return ok;
        }
        case 5: { // 休養 (Rest)
            if (!corps->active) return false;
            int mg = 0;
            int healed = turn_march_rest(sc, corps, rng, &mg);
            if (out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "REST HEAL=%d M+%d", healed, mg);
            }
            return true;
        }
        case 6: { // 帰還 (Return)
            if (!corps->active) return false;
            int fc = (castle_id >= 0 && castle_id < sc->num_castles &&
                      sc->castles[castle_id].faction_id == corps->faction_id)
                   ? castle_id : corps->home_castle;
            bool ok = turn_march_return(sc, corps, fc);
            if (ok && out_msg && out_sz > 0) {
                snprintf(out_msg, out_sz, "RETURN C#%d", fc);
            }
            return ok;
        }
        default:
            return false;
    }
}

bool turn_settings_save(const GameSettings *s, const char *path) {
    if (!s || !path) return false;
    FILE *fp = fopen(path, "w");
    if (!fp) return false;
    fprintf(fp, "difficulty=%d\n", s->difficulty);
    fprintf(fp, "msg_speed=%d\n", s->msg_speed);
    fprintf(fp, "anim_enabled=%d\n", s->anim_enabled ? 1 : 0);
    fprintf(fp, "se_enabled=%d\n", s->se_enabled ? 1 : 0);
    fprintf(fp, "spectate_mode=%d\n", s->spectate_mode ? 1 : 0);
    fclose(fp);
    return true;
}

bool turn_settings_load(GameSettings *s, const char *path) {
    if (!s || !path) return false;
    FILE *fp = fopen(path, "r");
    if (!fp) return false;
    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        int val = 0;
        if (sscanf(line, "difficulty=%d", &val) == 1) {
            s->difficulty = (val == 1) ? 1 : 0;
        } else if (sscanf(line, "msg_speed=%d", &val) == 1) {
            s->msg_speed = (val < 0) ? 0 : (val > 2 ? 2 : val);
        } else if (sscanf(line, "anim_enabled=%d", &val) == 1) {
            s->anim_enabled = (val != 0);
        } else if (sscanf(line, "se_enabled=%d", &val) == 1) {
            s->se_enabled = (val != 0);
        } else if (sscanf(line, "spectate_mode=%d", &val) == 1) {
            s->spectate_mode = (val != 0);
        }
    }
    fclose(fp);
    return true;
}

// ---------------------------------------------------------------------------
// V39B: Authoritative Monthly Campaign Cycle Driver
// ---------------------------------------------------------------------------

static uint32_t s_turn_live_cycles = 0u;
static uint32_t s_turn_live_eleg = 0u;
static uint32_t s_turn_live_quota = 0u;
static uint32_t s_turn_live_fmt = 0u;
static uint32_t s_turn_live_dma = 0u;

void turn_live_formula_stats(uint32_t *out_cycles, uint32_t *out_eleg, uint32_t *out_quota,
                             uint32_t *out_fmt, uint32_t *out_dma) {
    if (out_cycles) *out_cycles = s_turn_live_cycles;
    if (out_eleg)   *out_eleg   = s_turn_live_eleg;
    if (out_quota)  *out_quota  = s_turn_live_quota;
    if (out_fmt)    *out_fmt    = s_turn_live_fmt;
    if (out_dma)    *out_dma    = s_turn_live_dma;
}

bool turn_run_month_cycle(TurnState *ts, Scenario *sc, int scenario_idx,
                          const GameSettings *cfg, MarchCorps *corps,
                          CampaignChronicle *chron, uint16_t *fired_events,
                          uint32_t *rng, TurnResult *res,
                          int *out_aged, int *out_eaten, uint16_t *out_evt) {
    if (out_aged)  *out_aged  = 0;
    if (out_eaten) *out_eaten = 0;
    if (out_evt)   *out_evt   = 0;
    if (!ts || !sc || !res) return false;

    int eaten = 0;
    if (!turn_end_with_settings(ts, sc, cfg, corps, &eaten, res)) return false;
    if (out_eaten) *out_eaten = eaten;

    // January annual officer aging & mortality rollover
    if (ts->month == 1) {
        int deaths = 0, retires = 0;
        int aged = turn_officer_annual_aging(sc, rng, &deaths, &retires);
        if (out_aged) *out_aged = aged;
        if (chron) {
            char line[64];
            snprintf(line, sizeof(line), "Annual %d: aged=%d d=%d r=%d",
                     ts->year, aged, deaths, retires);
            event_chronicle_add(chron, ts->year, ts->month, 3, line);
        }
    }

    // Strategic P-Code historical event check
    if (fired_events) {
        int rel_gp = turn_relation(ts, 0, 1);
        uint16_t ev = event_check_strategic_pcode(sc, scenario_idx,
                                                  ts->year, ts->month,
                                                  rel_gp, fired_events);
        if (out_evt) *out_evt = ev;
        if (ev != 0 && chron) {
            char eline[64];
            snprintf(eline, sizeof(eline), "Historical Event 0x%04X", (unsigned)ev);
            event_chronicle_add(chron, ts->year, ts->month, 0, eline);
        }
    }
    /* V45: Live V40-V44 monthly cycle hooks (mod14, mod16, mod22, mod26) */
    s_turn_live_cycles++;
    s_turn_live_quota += (uint32_t)turn_clan_quota_28fd_180e(true, 10, 64);
    for (int cid = 0; cid < sc->num_castles; cid++) {
        if (sc->castles[cid].faction_id == ts->player_faction) {
            s_turn_live_eleg += (uint32_t)turn_collect_elegance100_28fd_149e(sc, cid, false, NULL, 0);
            break;
        }
    }
    {
        char ybuf[8];
        if (turn_fmt_u16_dec_3b1a_6814((uint16_t)ts->year, ybuf, sizeof(ybuf)) > 0) {
            s_turn_live_fmt++;
        }
    }
    s_turn_live_dma += (uint32_t)turn_dma_blocks_544f_0d34(true, 256);
    return true;
}

// ---------------------------------------------------------------------------
// V40: Bit-exact Main.exe mod07/mod10 P-Code diplomacy & raid attrition
// ---------------------------------------------------------------------------

// fn_2078_15F6 @ 0x21D76 (mod07_seg2078.c):
//   For each active clan f != actor_faction:
//     penalty = ((100 - clan_hostility[f]) / 10) + 2;
//     43B3_1B26(f, actor_faction, penalty);
int turn_diplomacy_war_penalty_2078_15f6(TurnState *ts, const Scenario *sc,
                                         int actor_faction,
                                         const int *clan_hostility_16) {
    if (!ts || !sc || actor_faction < 0 || actor_faction >= MAX_FACTIONS) return 0;
    int affected = 0;
    for (int f = 0; f < MAX_FACTIONS; f++) {
        if (f == actor_faction) continue;
        if (scenario_faction_leader(sc, f) < 0) continue;
        int host = clan_hostility_16 ? clan_hostility_16[f] : 50;
        if (host < 0) host = 0;
        if (host > 100) host = 100;
        int penalty = ((100 - host) / 10) + 2;
        int cur = turn_relation(ts, f, actor_faction);
        turn_set_relation(ts, f, actor_faction, cur - penalty);
        affected++;
    }
    return affected;
}

// fn_2078_1798 @ 0x21F18 (mod10_seg2078.c):
//   Clone old_faction diplomacy row to new_faction; set (new_faction, new_faction) = 100.
int turn_clan_inherit_diplomacy_2078_1798(TurnState *ts, int old_faction,
                                          int new_faction) {
    if (!ts || old_faction < 0 || old_faction >= MAX_FACTIONS ||
        new_faction < 0 || new_faction >= MAX_FACTIONS) {
        return 0;
    }
    int copied = 0;
    for (int f = 0; f < MAX_FACTIONS; f++) {
        if (f == new_faction) {
            turn_set_relation(ts, new_faction, new_faction, 100);
        } else {
            int rel = turn_relation(ts, old_faction, f);
            turn_set_relation(ts, new_faction, f, rel);
            copied++;
        }
    }
    return copied;
}

// fn_2078_656A @ 0x26CEA (mod10_seg2078.c):
//   gold/rice retained at (rand(16) + 70)%;
//   troops -= troops * (((100 - def_morale) >> 1) + 2) / 100;
//   def_morale -= ((100 - def_morale) >> 2) + 2;
//   atk_morale += rand(8) + 3;
//   diplomacy(def_faction, atk_faction) -= 10.
void turn_army_raid_attrition_2078_656a(TurnState *ts, int atk_faction, int def_faction,
                                        int *def_gold, int *def_rice,
                                        int *def_troops, int *def_morale,
                                        int *atk_morale, uint32_t *rng) {
    uint32_t local_rng = rng ? *rng : 0x2078656Au;
    int keep_pct = (int)(turn_rng(&local_rng) % 16u) + 70;
    if (def_gold && *def_gold > 0) *def_gold = (*def_gold * keep_pct) / 100;
    if (def_rice && *def_rice > 0) *def_rice = (*def_rice * keep_pct) / 100;

    int dm = def_morale ? *def_morale : 50;
    if (dm < 0) dm = 0;
    if (dm > 100) dm = 100;
    int inv = 100 - dm;
    int trp_loss_pct = (inv >> 1) + 2;
    int mor_loss = (inv >> 2) + 2;

    if (def_troops && *def_troops > 0) {
        int loss = (*def_troops * trp_loss_pct) / 100;
        if (loss < 1) loss = 1;
        *def_troops = (*def_troops > loss) ? (*def_troops - loss) : 0;
    }
    if (def_morale) {
        *def_morale = (dm > mor_loss) ? (dm - mor_loss) : 0;
    }
    if (atk_morale) {
        int gain = (int)(turn_rng(&local_rng) % 8u) + 3;
        int nxt = *atk_morale + gain;
        *atk_morale = (nxt > 100) ? 100 : nxt;
    }
    if (ts && atk_faction >= 0 && atk_faction < MAX_FACTIONS &&
        def_faction >= 0 && def_faction < MAX_FACTIONS && atk_faction != def_faction) {
        int cur = turn_relation(ts, def_faction, atk_faction);
        turn_set_relation(ts, def_faction, atk_faction, cur - 10);
    }
    if (rng) *rng = local_rng;
}

// fn_28FD_149E @ 0x2A46E (mod14_seg28FD.c):
//   Walk castle officer roster (skipping lord if 3B1A:7F9A flag is set),
//   collect all officers with elegance == 100 (43B3:0B08), terminate with -1.
int turn_collect_elegance100_28fd_149e(const Scenario *sc, int castle_id,
                                       bool skip_lord, int *out_ids, int max_out) {
    if (!sc || castle_id < 0 || castle_id >= sc->num_castles) {
        if (out_ids && max_out > 0) out_ids[0] = -1;
        return 0;
    }
    int lord_id = sc->castles[castle_id].lord_officer_id;
    int n = 0;
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (!o->is_active || o->castle_id != castle_id) continue;
        if (skip_lord && o->id == lord_id) continue;
        if (o->elegance == 100) {
            if (out_ids && n < max_out - 1) {
                out_ids[n] = o->id;
            }
            n++;
        }
    }
    if (out_ids && max_out > 0) {
        int term_idx = (n < max_out - 1) ? n : (max_out - 1);
        out_ids[term_idx] = -1;
    }
    return n;
}

// ---------------------------------------------------------------------------
// V43: Bit-exact Main.exe mod16/mod17/mod18/mod20 P-Code domestic & economy
// ---------------------------------------------------------------------------

// fn_28FD_180E @ 0x2A7DE (mod16_seg28FD.c):
//   if (!43B3:1EB6(clan_active)) return 0;
//   return 3B1A:596E_min(base_limit, 43B3:1B90(clan_stat) >> 3).
int turn_clan_quota_28fd_180e(bool clan_active, int base_limit, int clan_stat) {
    if (!clan_active) return 0;
    if (base_limit < 0) base_limit = 0;
    if (clan_stat < 0) clan_stat = 0;
    int cap = clan_stat >> 3;
    return (base_limit < cap) ? base_limit : cap;
}

// fn_31CA_0068 @ 0x31D08 (mod17_seg31CA.c):
//   gained_rice = 3B1A:5A0E(gold_spent, 3, 5) = (gold_spent * 3) / 5;
//   43B3:2746(c, gold_spent); 43B3:27B4(c, gained_rice).
int turn_castle_gold_to_rice_31ca_0068(ScenarioCastle *c, int gold_spent) {
    if (!c || gold_spent <= 0) return 0;
    if (gold_spent > c->gold) gold_spent = c->gold;
    int gained = (int)(((uint32_t)gold_spent * 3u) / 5u);
    c->gold -= gold_spent;
    c->rice += gained;
    return gained;
}

// fn_31CA_0046 @ 0x31CE6 (mod18_seg31CA.c):
//   gained_gold = 3B1A:5A0E(rice_spent, 3, 5) = (rice_spent * 3) / 5;
//   43B3:27E6(c, rice_spent); 43B3:2714(c, gained_gold).
int turn_castle_rice_to_gold_31ca_0046(ScenarioCastle *c, int rice_spent) {
    if (!c || rice_spent <= 0) return 0;
    if (rice_spent > c->rice) rice_spent = c->rice;
    int gained = (int)(((uint32_t)rice_spent * 3u) / 5u);
    c->rice -= rice_spent;
    c->gold += gained;
    return gained;
}

// fn_31CA_05A8 @ 0x32248 (mod20_seg31CA.c):
//   gain = 3B1A:5A38(gold_spent / 100, 43B3:0A6C(officer_fame)) + 1;
//   43B3:25BC(c, gain); 43B3:2746(c, gold_spent).
int turn_castle_dev_gain_31ca_05a8(ScenarioCastle *c, const ScenarioOfficer *o, int gold_spent) {
    if (!c || !o || gold_spent <= 0) return 0;
    if (gold_spent > c->gold) gold_spent = c->gold;
    int fame = (o->fame > 0) ? o->fame : 0;
    int units = gold_spent / 100;
    int gain = (int)(((uint32_t)units * (uint32_t)fame) / 100u) + 1;
    c->gold -= gold_spent;
    c->defense += gain;
    if (c->defense > 1000) c->defense = 1000;
    return gain;
}

// ---------------------------------------------------------------------------
// V44: Bit-exact Main.exe mod22/mod26 P-Code formatter & DMA helpers
// ---------------------------------------------------------------------------

// fn_3B1A_6814 @ 0x419B4 (mod22_seg3B1A.c):
//   Base-10 unsigned formatter via /10 and %10 loop; zero outputs "0".
int turn_fmt_u16_dec_3b1a_6814(uint16_t val, char *out, size_t out_sz) {
    if (!out || out_sz < 2) return 0;
    if (val == 0u) {
        out[0] = '0';
        out[1] = '\0';
        return 1;
    }
    char rev[8];
    int n = 0;
    while (val > 0u && n < (int)sizeof(rev)) {
        rev[n++] = (char)('0' + (val % 10u));
        val = (uint16_t)(val / 10u);
    }
    int len = 0;
    while (n > 0 && (size_t)(len + 1) < out_sz) {
        out[len++] = rev[--n];
    }
    out[len] = '\0';
    return len;
}

// fn_544F_0D34 @ 0x55224 (mod26_seg544F.c):
//   if (active && byte_len > 0) return byte_len / 16; else return 0.
int turn_dma_blocks_544f_0d34(bool active, int byte_len) {
    if (!active || byte_len <= 0) return 0;
    return byte_len / 16;
}
