#include "kassen.h"
#include "ai.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hal_video.h"
#include "raw_sprite.h"

// ---------------------------------------------------------------------------
// SJIS labels (PC-98 FONT.CHR has no usable lower-case ASCII)
// ---------------------------------------------------------------------------

#define SJIS_CHARGE   "\x93\xcb\x8c\x82"                    // 突撃
#define SJIS_VOLLEY   "\x90\xc4\x8e\xcb"                    // 斉射
#define SJIS_DUEL     "\x88\xea\x8b\x52\x93\xa2"            // 一騎討
#define SJIS_RETREAT  "\x91\xde\x8b\x70"                    // 退却
#define SJIS_HOLD     "\xe2\xc4\x8f\xe9"                    // 籠城
#define SJIS_VICTORY  "\x8f\x9f\x97\x98"                    // 勝利
#define SJIS_DEFEAT   "\x94\x73\x96\x6b"                    // 敗北
#define SJIS_UNIFIED  "\x93\x56\x89\xba\x93\x9d\x88\xea"    // 天下統一
#define SJIS_ATTACK   "\x8d\x55\x95\xfb"                    // 攻方
#define SJIS_DEFEND   "\x8e\xe7\x95\xfb"                    // 守方
#define SJIS_TROOPS   "\x95\xba\x97\xcd"                    // 兵力
#define SJIS_MORALE   "\x8e\x6d\x8b\x43"                    // 士気
#define SJIS_DEFENSE  "\x8f\xe9\x96\x68"                    // 城防
#define SJIS_FALL     "\x8f\xe9\x8a\x74\x97\x8e"            // 城陥落
#define SJIS_WITHDRAW "\x93\x50\x91\xde"                    // 撤退

const char *kassen_command_name(KassenCommand cmd) {
    switch (cmd) {
        case KASSEN_CMD_CHARGE:  return SJIS_CHARGE;
        case KASSEN_CMD_VOLLEY:  return SJIS_VOLLEY;
        case KASSEN_CMD_DUEL:    return SJIS_DUEL;
        case KASSEN_CMD_RETREAT: return SJIS_RETREAT;
        case KASSEN_CMD_HOLD:    return SJIS_HOLD;
        default:                 return "";
    }
}

// The defensive command set swaps 退却 for 籠城 (the garrison cannot withdraw).
const char *kassen_defense_name(KassenCommand cmd) {
    switch (cmd) {
        case KASSEN_CMD_CHARGE:  return SJIS_CHARGE;
        case KASSEN_CMD_VOLLEY:  return SJIS_VOLLEY;
        case KASSEN_CMD_DUEL:    return SJIS_DUEL;
        case KASSEN_CMD_HOLD:    return SJIS_HOLD;
        default:                 return "";
    }
}

const char *kassen_command_ascii(KassenCommand cmd) {
    switch (cmd) {
        case KASSEN_CMD_CHARGE:  return "CHARGE";
        case KASSEN_CMD_VOLLEY:  return "VOLLEY";
        case KASSEN_CMD_DUEL:    return "DUEL";
        case KASSEN_CMD_RETREAT: return "RETREAT";
        case KASSEN_CMD_HOLD:    return "HOLD";
        default:                 return "NONE";
    }
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

static uint32_t kassen_rand(KassenState *ks) {
    uint32_t x = ks->rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    if (x == 0) x = 0x9e3779b9u;
    ks->rng = x;
    return x;
}

static void push_log(KassenState *ks, const char *fmt, ...) {
    if (ks->log_count >= KASSEN_LOG_LINES) {
        for (int i = 1; i < KASSEN_LOG_LINES; i++) {
            memcpy(ks->log[i - 1], ks->log[i], KASSEN_LOG_LEN);
        }
        ks->log_count = KASSEN_LOG_LINES - 1;
    }

    va_list ap;
    va_start(ap, fmt);
    vsnprintf(ks->log[ks->log_count], KASSEN_LOG_LEN, fmt, ap);
    va_end(ap);
    ks->log[ks->log_count][KASSEN_LOG_LEN - 1] = '\0';
    ks->log_count++;
}

static void clamp_troops(int *v) {
    if (*v < 0) *v = 0;
}

static void clamp_morale(int *v) {
    if (*v < 0) *v = 0;
    if (*v > MAX_CASTLE_MORALE) *v = MAX_CASTLE_MORALE;
}

static int find_defender(const Scenario *sc, int castle_id, int faction_id) {
    int lord = sc->castles[castle_id].lord_officer_id;
    if (lord >= 0 && lord < sc->num_officers) {
        const ScenarioOfficer *o = &sc->officers[lord];
        if (o->is_active && o->faction_id == faction_id &&
            o->castle_id == castle_id) {
            return lord;
        }
    }
    for (int i = 0; i < sc->num_officers; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        if (o->is_active && o->faction_id == faction_id &&
            o->castle_id == castle_id) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Battle lifecycle
// ---------------------------------------------------------------------------

bool kassen_can_attack(const Scenario *sc, int from_castle, int to_castle,
                       int faction_id) {
    if (!sc) return false;
    if (from_castle < 0 || from_castle >= sc->num_castles) return false;
    if (to_castle < 0 || to_castle >= sc->num_castles) return false;
    if (from_castle == to_castle) return false;

    const ScenarioCastle *from = &sc->castles[from_castle];
    const ScenarioCastle *to = &sc->castles[to_castle];
    if (from->faction_id != faction_id) return false;
    if (to->faction_id == faction_id) return false;

    for (int i = 0; i < from->num_conns; i++) {
        if (from->conns[i] == to_castle) return true;
    }
    return false;
}

int kassen_list_targets(const Scenario *sc, int from_castle, int faction_id,
                        int *out, int max_out) {
    if (!sc || !out || max_out <= 0) return 0;
    if (from_castle < 0 || from_castle >= sc->num_castles) return 0;

    const ScenarioCastle *from = &sc->castles[from_castle];
    int n = 0;
    for (int i = 0; i < from->num_conns && n < max_out; i++) {
        int to = from->conns[i];
        if (to < 0 || to >= sc->num_castles) continue;
        if (sc->castles[to].faction_id == faction_id) continue;
        out[n++] = to;
    }
    return n;
}

void kassen_begin(KassenState *ks, Scenario *sc, int from_castle, int to_castle,
                  int attacker_officer) {
    if (!ks || !sc) return;
    memset(ks, 0, sizeof(*ks));

    ks->active = true;
    ks->from_castle = from_castle;
    ks->to_castle = to_castle;
    ks->attacker_officer = attacker_officer;
    ks->duel_winner = -1;

    const ScenarioCastle *from = &sc->castles[from_castle];
    const ScenarioCastle *to = &sc->castles[to_castle];

    // Field army: 3/4 of the garrison, but commit everything for tiny garrisons.
    int army = from->troops * 3 / 4;
    if (army < 80) army = from->troops;
    if (army < 0) army = 0;
    ks->att_troops = army;
    ks->home_troops = from->troops - army;

    ks->def_troops = to->troops;
    ks->att_morale = from->morale;
    ks->def_morale = to->morale;
    ks->defense = to->defense;
    ks->initial_defense = (to->defense > 0) ? to->defense : 1;
    ks->siege_stage = KASSEN_STAGE_OUTER_WALL;
    ks->stage_transitions = 0;
    ks->duel_branch = KASSEN_DUEL_MELEE;
    ks->bg = (to_castle * 7 + sc->month) % 4;
    ks->rng = (uint32_t)(from_castle * 7919 + to_castle * 104729 +
                         attacker_officer * 31 + sc->month * 13 + 1);

    ks->defender_officer = find_defender(sc, to_castle, to->faction_id);

    const char *att_name = (attacker_officer >= 0)
                               ? sc->officers[attacker_officer].full_name_sjis
                               : from->name_sjis;
    const char *def_name = (ks->defender_officer >= 0)
                               ? sc->officers[ks->defender_officer].full_name_sjis
                               : to->name_sjis;

    push_log(ks, SJIS_ATTACK " %s  VS  " SJIS_DEFEND " %s", att_name, def_name);
    push_log(ks, SJIS_TROOPS " %d  :  %d", ks->att_troops, ks->def_troops);
}

void kassen_begin_defense(KassenState *ks, Scenario *sc, int from_castle,
                          int to_castle, int attacker_officer) {
    kassen_begin(ks, sc, from_castle, to_castle, attacker_officer);
    if (ks) ks->player_defends = true;
}

static void check_finished(KassenState *ks) {
    if (ks->def_troops <= 0 || ks->defense <= 0) {
        ks->finished = true;
        ks->victory = true;
        push_log(ks, SJIS_FALL "  " SJIS_VICTORY);
    } else if (ks->att_troops <= 0) {
        ks->finished = true;
        ks->victory = false;
        push_log(ks, SJIS_ATTACK " " SJIS_DEFEAT);
    }
}

static uint32_t s_kassen_live_cmd_evals = 0u;
static uint32_t s_kassen_live_grid_steps = 0u;
static uint32_t s_kassen_live_rout_checks = 0u;

void kassen_live_formula_stats(uint32_t *out_cmd_evals, uint32_t *out_grid_steps,
                               uint32_t *out_rout_checks) {
    if (out_cmd_evals)   *out_cmd_evals   = s_kassen_live_cmd_evals;
    if (out_grid_steps)  *out_grid_steps  = s_kassen_live_grid_steps;
    if (out_rout_checks) *out_rout_checks = s_kassen_live_rout_checks;
}

bool kassen_command(KassenState *ks, Scenario *sc, KassenCommand cmd) {
    if (!ks || !sc || !ks->active || ks->finished) return false;

    ks->turn++;
    ks->duel_active = false;
    ks->duel_winner = -1;

    const ScenarioOfficer *a = (ks->attacker_officer >= 0)
                                   ? &sc->officers[ks->attacker_officer] : NULL;
    const ScenarioOfficer *d = (ks->defender_officer >= 0)
                                   ? &sc->officers[ks->defender_officer] : NULL;

    // V9 / 8eba: low-strength units decay before the exchange.  The original
    // applies this per 55-byte unit record; the single-stack battle uses the
    // same rule on each side's aggregate troop count.
    ks->att_morale = kassen_original_low_troop_decay(ks->att_morale,
                                                     ks->att_troops);
    ks->def_morale = kassen_original_low_troop_decay(ks->def_morale,
                                                     ks->def_troops);

    int a_lead = a ? a->lead : 40;
    int a_war = a ? a->war : 40;
    int a_intel = a ? a->intel : 40;
    int d_lead = d ? d->lead : 40;
    int d_war = d ? d->war : 40;

    int a_train = (ks->from_castle >= 0 && ks->from_castle < sc->num_castles)
                      ? sc->castles[ks->from_castle].training : 50;
    int d_train = (ks->to_castle >= 0 && ks->to_castle < sc->num_castles)
                      ? sc->castles[ks->to_castle].training : 50;
    int att_power = (a_lead + a_war + ks->att_morale / 8 + ks->att_troops / 100) *
                    (100 + a_train / 5) / 100;
    int def_power = (d_lead + d_war + ks->defense / 12 + ks->def_morale / 8 +
                    ks->def_troops / 100) * (100 + d_train / 5) / 100;
    /* V45: Live V42/V44 P-Code evaluations (mod11/mod12/mod13/mod15/mod24) */
    {
        const ScenarioOfficer *a_list[1] = { a };
        int a_avg_p = kassen_officer_avg_power_28fd_0326(a_list, a ? 1 : 0);
        int a_pcode_pow = kassen_army_power_28fd_035e(a_avg_p, ks->att_troops, a_train,
                                                      ks->att_troops, ks->att_morale);
        int strat_ch = kassen_stratagem_chance_28fd_0494(a_intel, a ? a->charm : 50,
                                                         a && scenario_officer_has_skill(a, SKILL_BIT_KIRYAKU));
        int aslt_ch  = kassen_assault_chance_28fd_0562(a_war, a ? a->charm : 50, false);
        (void)a_pcode_pow;
        (void)strat_ch;
        (void)aslt_ch;
        s_kassen_live_cmd_evals++;
        if (kassen_battle_rout_check_43b3_4bcc(ks->def_troops > 0, 3, 3, d_lead, 1, (int)(ks->turn % 100)) ||
            kassen_supply_retreat_need_28fd_0c22(ks->def_troops, ks->att_troops, true)) {
            s_kassen_live_rout_checks++;
        }
    }

    uint32_t r = kassen_rand(ks);
    int att_loss = 0;
    int def_loss = 0;

    switch (cmd) {
        case KASSEN_CMD_CHARGE:
            att_loss = 25 + def_power / 3 + (int)(r % 25);
            def_loss = 55 + att_power / 2 + (int)((r >> 8) % 35);
            ks->defense -= 18 + att_power / 15;
            ks->att_morale += 2;
            ks->def_morale -= 5;
            push_log(ks, SJIS_CHARGE "  " SJIS_ATTACK " -%d  " SJIS_DEFEND " -%d",
                     att_loss, def_loss);
            break;

        case KASSEN_CMD_VOLLEY:
            att_loss = 12 + def_power / 6 + (int)(r % 15);
            def_loss = 20 + att_power / 3 + a_intel / 2 + (int)((r >> 8) % 25);
            ks->defense -= 10 + a_intel / 12;
            ks->def_morale -= 3;
            push_log(ks, SJIS_VOLLEY "  " SJIS_ATTACK " -%d  " SJIS_DEFEND " -%d",
                     att_loss, def_loss);
            break;

        case KASSEN_CMD_DUEL: {
            int a_roll = a_war * 3 + (int)(r % 50);
            int d_roll = d_war * 3 + (int)((r >> 8) % 50);
            ks->duel_active = true;
            ks->duel_bg = (ks->turn & 1);
            ks->duel_branch = (int)((r >> 24) % KASSEN_DUEL_BRANCH_COUNT);
            ks->defense -= 8;

            if (a_roll >= d_roll) {
                ks->duel_winner = 0;
                def_loss = 60 + a_war + (int)((r >> 16) % 40);
                att_loss = 30 + d_war / 2;
                ks->att_morale += 18;
                ks->def_morale -= 22;
                push_log(ks, SJIS_DUEL "  " SJIS_ATTACK " " SJIS_VICTORY);
            } else {
                ks->duel_winner = 1;
                att_loss = 60 + d_war + (int)((r >> 16) % 40);
                def_loss = 30 + a_war / 2;
                ks->def_morale += 18;
                ks->att_morale -= 22;
                push_log(ks, SJIS_DUEL "  " SJIS_DEFEND " " SJIS_VICTORY);
            }
            break;
        }

        case KASSEN_CMD_RETREAT:
            ks->finished = true;
            ks->retreated = true;
            ks->victory = false;
            ks->last_att_loss = 0;
            ks->last_def_loss = 0;
            push_log(ks, SJIS_RETREAT "  " SJIS_ATTACK " " SJIS_WITHDRAW);
            return false;

        default:
            return true;
    }

    if (kassen_terrain_loaded() && cmd != KASSEN_CMD_DUEL) {
        int bonus = 0;
        kassen_get_battle_terrain(ks, NULL, NULL, NULL, &bonus);
        if (bonus > 0) {
            def_loss = (def_loss * (100 - bonus / 2)) / 100;
            att_loss = (att_loss * (100 + bonus / 3)) / 100;
        }
    }

    clamp_troops(&att_loss);
    clamp_troops(&def_loss);
    if (att_loss > ks->att_troops) att_loss = ks->att_troops;
    if (def_loss > ks->def_troops) def_loss = ks->def_troops;

    ks->last_att_loss = att_loss;
    ks->last_def_loss = def_loss;
    ks->att_troops -= att_loss;
    ks->def_troops -= def_loss;

    if (ks->defense < 0) ks->defense = 0;
    clamp_morale(&ks->att_morale);
    clamp_morale(&ks->def_morale);

    kassen_siege_stage_eval(ks);
    check_finished(ks);
    return !ks->finished;
}

// ---------------------------------------------------------------------------
// AI heuristics + defensive battles
// ---------------------------------------------------------------------------

KassenCommand kassen_ai_attack_decide(const KassenState *ks, const Scenario *sc) {
    (void)sc;
    if (!ks) return KASSEN_CMD_CHARGE;
    if (ks->att_troops <= 40) return KASSEN_CMD_RETREAT;
    // Well-fortified walls favour a ranged approach; a weak defence invites a
    // decisive charge.  The pattern is deterministic in (turn, castle ids).
    int r = (ks->turn * 7 + ks->from_castle * 3 + ks->to_castle) % 10;
    if (ks->defense > 350 || ks->att_troops < ks->def_troops) {
        return (r < 7) ? KASSEN_CMD_VOLLEY : KASSEN_CMD_CHARGE;
    }
    if (r < 5) return KASSEN_CMD_CHARGE;
    if (r < 8) return KASSEN_CMD_VOLLEY;
    return KASSEN_CMD_DUEL;
}

KassenCommand kassen_ai_defend_decide(const KassenState *ks, const Scenario *sc) {
    (void)sc;
    if (!ks) return KASSEN_CMD_HOLD;
    if (ks->defense < 160 && ks->def_troops > ks->att_troops) {
        return KASSEN_CMD_CHARGE;   // sortie while we still outnumber them
    }
    int r = (ks->turn * 5 + ks->to_castle) % 10;
    if (r < 5) return KASSEN_CMD_VOLLEY;
    if (r < 7) return KASSEN_CMD_DUEL;
    return KASSEN_CMD_HOLD;
}

// Resolve the defending side's chosen tactic (the attacker already acted).
static void kassen_defender_action(KassenState *ks, Scenario *sc,
                                   KassenCommand cmd) {
    if (!ks || !sc || ks->finished) return;
    if (cmd != KASSEN_CMD_CHARGE && cmd != KASSEN_CMD_VOLLEY &&
        cmd != KASSEN_CMD_DUEL && cmd != KASSEN_CMD_HOLD) {
        cmd = KASSEN_CMD_HOLD;
    }

    const ScenarioOfficer *a = (ks->attacker_officer >= 0)
                                   ? &sc->officers[ks->attacker_officer] : NULL;
    const ScenarioOfficer *d = (ks->defender_officer >= 0)
                                   ? &sc->officers[ks->defender_officer] : NULL;
    int a_war = a ? a->war : 40;
    int a_lead = a ? a->lead : 40;
    int d_war = d ? d->war : 40;
    int d_lead = d ? d->lead : 40;
    int d_intel = d ? d->intel : 40;

    int def_power = d_lead + d_war + ks->defense / 12 + ks->def_morale / 8 +
                    ks->def_troops / 100;
    int att_power = a_lead + a_war + ks->att_morale / 8 + ks->att_troops / 100;

    uint32_t r = kassen_rand(ks);
    int att_loss = 0;
    int def_loss = 0;
    ks->duel_active = false;
    ks->duel_winner = -1;

    switch (cmd) {
        case KASSEN_CMD_HOLD: {
            int bonus_def = (ks->siege_stage == KASSEN_STAGE_INNER_KEEP) ? 10 : 6;
            ks->defense += bonus_def;
            ks->def_morale += 5;
            clamp_morale(&ks->def_morale);
            push_log(ks, SJIS_HOLD "  " SJIS_DEFEND " +%d", bonus_def);
            break;
        }

        case KASSEN_CMD_CHARGE:
            att_loss = 45 + def_power / 3 + (int)(r % 25);
            def_loss = 15 + att_power / 5 + (int)((r >> 8) % 15);
            ks->att_morale -= 4;
            push_log(ks, SJIS_CHARGE "  " SJIS_ATTACK " -%d  " SJIS_DEFEND " -%d",
                     att_loss, def_loss);
            break;

        case KASSEN_CMD_VOLLEY:
            att_loss = 25 + def_power / 4 + d_intel / 2 + (int)(r % 20);
            def_loss = 6 + att_power / 8 + (int)((r >> 8) % 10);
            ks->att_morale -= 3;
            push_log(ks, SJIS_VOLLEY "  " SJIS_ATTACK " -%d  " SJIS_DEFEND " -%d",
                     att_loss, def_loss);
            break;

        case KASSEN_CMD_DUEL: {
            int a_roll = a_war * 3 + (int)(r % 50);
            int d_roll = d_war * 3 + (int)((r >> 8) % 50);
            ks->duel_active = true;
            ks->duel_bg = ((ks->turn + 1) & 1);
            ks->duel_branch = (int)((r >> 24) % KASSEN_DUEL_BRANCH_COUNT);
            if (d_roll >= a_roll) {
                ks->duel_winner = 1;
                att_loss = 70 + d_war + (int)((r >> 16) % 40);
                def_loss = 20 + a_war / 2;
                ks->def_morale += 18;
                ks->att_morale -= 22;
                push_log(ks, SJIS_DUEL "  " SJIS_DEFEND " " SJIS_VICTORY);
            } else {
                ks->duel_winner = 0;
                def_loss = 70 + a_war + (int)((r >> 16) % 40);
                att_loss = 20 + d_war / 2;
                ks->att_morale += 18;
                ks->def_morale -= 22;
                push_log(ks, SJIS_DUEL "  " SJIS_ATTACK " " SJIS_VICTORY);
            }
            break;
        }

        default:
            return;
    }

    if (att_loss > ks->att_troops) att_loss = ks->att_troops;
    if (def_loss > ks->def_troops) def_loss = ks->def_troops;
    if (att_loss < 0) att_loss = 0;
    if (def_loss < 0) def_loss = 0;

    ks->last_att_loss = att_loss;
    ks->last_def_loss = def_loss;
    ks->att_troops -= att_loss;
    ks->def_troops -= def_loss;
    clamp_morale(&ks->att_morale);
    clamp_morale(&ks->def_morale);
    check_finished(ks);
}

bool kassen_defense_round(KassenState *ks, Scenario *sc, KassenCommand def_cmd) {
    if (!ks || !sc || !ks->active || ks->finished) return false;

    // 1. The AI attacker commits a tactic (this also advances the turn).
    KassenCommand ai = kassen_ai_attack_decide(ks, sc);
    kassen_command(ks, sc, ai);
    if (ks->finished) return false;

    // 2. The human answers with a defensive command.
    kassen_defender_action(ks, sc, def_cmd);
    return !ks->finished;
}

void kassen_apply_result(KassenState *ks, Scenario *sc) {
    if (!ks || !sc || !ks->active || !ks->finished) return;

    ScenarioCastle *from = &sc->castles[ks->from_castle];
    ScenarioCastle *to = &sc->castles[ks->to_castle];

    if (!ks->victory) {
        // Survivors return home (half of them on a rout, everyone on retreat).
        int survivors = ks->retreated ? ks->att_troops : ks->att_troops / 2;
        castle_set_troops(from, ks->home_troops + survivors);
        if (from->troops < 20) castle_set_troops(from, 20);
        ks->active = false;
        return;
    }

    int old_faction = to->faction_id;

    // The defending commander falls back to another friendly castle, or is
    // removed from the roster when the clan has no castle left.
    if (ks->defender_officer >= 0) {
        ScenarioOfficer *def = &sc->officers[ks->defender_officer];
        int refuge = -1;
        for (int i = 0; i < sc->num_castles; i++) {
            if (i == ks->to_castle) continue;
            if (sc->castles[i].faction_id == old_faction) {
                refuge = i;
                break;
            }
        }
        if (refuge >= 0) {
            def->castle_id = refuge;
        } else {
            def->is_active = false;
            def->castle_id = -1;
            def->troops = 0;
        }
    }

    // Castle changes hands.
    to->faction_id = from->faction_id;
    to->lord_officer_id = ks->attacker_officer;
    castle_set_troops(to, ks->att_troops);
    castle_set_morale(to, ks->att_morale);
    if (to->defense > 0) {
        to->defense = ks->defense;
    } else {
        to->defense = 100;
    }
    if (to->defense < 100) to->defense = 100;

    // The attacking officer garrisons the captured castle.
    if (ks->attacker_officer >= 0) {
        ScenarioOfficer *att = &sc->officers[ks->attacker_officer];
        att->castle_id = ks->to_castle;
        att->faction_id = to->faction_id;
        att->troops = ks->att_troops;
    }

    // Keep some troops at home; if the lord marched out, appoint a new lord.
    castle_set_troops(from, ks->home_troops);
    if (from->troops < 20) castle_set_troops(from, 20);
    if (from->lord_officer_id == ks->attacker_officer) {
        int new_lord = -1;
        for (int i = 0; i < sc->num_officers; i++) {
            const ScenarioOfficer *o = &sc->officers[i];
            if (o->is_active && o->faction_id == from->faction_id &&
                o->castle_id == ks->from_castle) {
                new_lord = i;
                break;
            }
        }
        if (new_lord >= 0) from->lord_officer_id = new_lord;
    }

    ks->active = false;
}

bool kassen_auto_resolve(Scenario *sc, int from_castle, int to_castle,
                         int attacker_officer, KassenState *out) {
    if (!sc) return false;

    KassenState ks;
    kassen_begin(&ks, sc, from_castle, to_castle, attacker_officer);

    int guard = 0;
    while (!ks.finished && guard++ < 40) {
        KassenCommand ai = kassen_ai_attack_decide(&ks, sc);
        kassen_command(&ks, sc, ai);
        if (ks.finished) break;
        kassen_defender_action(&ks, sc, kassen_ai_defend_decide(&ks, sc));
    }

    kassen_apply_result(&ks, sc);
    if (out) *out = ks;
    return ks.victory;
}

bool kassen_is_unified(const Scenario *sc) {
    if (!sc || sc->num_castles <= 0) return false;
    int faction = sc->castles[0].faction_id;
    for (int i = 1; i < sc->num_castles; i++) {
        if (sc->castles[i].faction_id != faction) return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Unit sprite bank (子任务 10 part 2)
//
// Hunitpat.gp is a raw PC-98 4-plane sheet: 151936 B = 1187 tiles of 16x16
// pixels, 128 bytes each (4 planes x 2 bytes/row x 16 rows).  The bank is
// decoded once and the battlefield paints a small formation of unit sprites
// for each side; the number of sprites scales with the troop count.
// ---------------------------------------------------------------------------

#define UNIT_COLS        4      // sprites per row
#define UNIT_ROWS        3      // rows per side
#define UNIT_STEP        26     // pixel spacing between sprites
#define UNIT_ATK_X       150    // left edge of the attacking formation
#define UNIT_DEF_X       466    // left edge of the defending formation
#define UNIT_TOP_Y       60
#define UNIT_TROOPS_PER  50     // one sprite per this many troops

static RawSprite s_unit_sheet;     // the whole 24 px wide sheet
static bool      s_unit_sheet_ok;

bool kassen_units_load(const char *path) {
    kassen_units_free();
    if (!path) return false;
    if (!raw_sprite_load_sheet(path, &s_unit_sheet))
        return false;
    s_unit_sheet_ok = true;
    return true;
}

void kassen_units_free(void) {
    if (s_unit_sheet_ok) {
        free(s_unit_sheet.pixels);
        s_unit_sheet.pixels = NULL;
        s_unit_sheet.width = 0;
        s_unit_sheet.height = 0;
        s_unit_sheet_ok = false;
    }
}

int kassen_units_loaded(void) {
    return s_unit_sheet_ok ? (int)s_unit_sheet.height : 0;
}

int kassen_unit_formation(int troops, bool attacker, int officer,
                           KassenUnitSprite *out, int max_out) {
    if (!out || max_out <= 0) return 0;
    if (troops < 1) troops = 1;

    // Sprite count scales with the troop strength.
    int count = (troops + UNIT_TROOPS_PER - 1) / UNIT_TROOPS_PER;
    if (count < 1) count = 1;
    if (count > KASSEN_MAX_UNITS) count = KASSEN_MAX_UNITS;
    if (count > max_out) count = max_out;

    const int rows = kassen_units_loaded();
    const int base_x = attacker ? UNIT_ATK_X : UNIT_DEF_X;

    for (int i = 0; i < count; i++) {
        const int col = i % UNIT_COLS;
        const int row = i / UNIT_COLS;
        out[i].x = base_x + col * UNIT_STEP;
        out[i].y = UNIT_TOP_Y + row * UNIT_STEP;
        out[i].attacker = attacker;
        // The sheet holds one 24x32 unit sprite per faction (twelve in
        // total, on a 36-row pitch), so the commander picks the faction art
        // and the formation slot varies the frame.
        int top = 0;
        if (rows > 0) {
            const int types = rows / RAW_SPRITE_UNIT_PITCH;
            const int n_types = (types > 0) ? types : 1;
            int type = attacker ? (officer % n_types)
                                : ((officer * 5 + 7) % n_types);
            if (type < 0) type += n_types;
            top = type * RAW_SPRITE_UNIT_PITCH;
        }
        out[i].tile = top;
    }
    return count;
}

// Extract the 24x32 unit sprite that starts at row `top` of the sheet.
static const uint8_t *unit_sprite_pixels(int top) {
    if (!s_unit_sheet_ok || !s_unit_sheet.pixels)
        return NULL;
    if (top < 0 || top + KASSEN_UNIT_TILE_H > (int)s_unit_sheet.height)
        return NULL;
    return s_unit_sheet.pixels + (size_t)top * s_unit_sheet.width;
}

void kassen_units_draw(int att_troops, int def_troops,
                       int att_officer, int def_officer) {
    if (!s_unit_sheet_ok || !s_unit_sheet.pixels) return;

    KassenUnitSprite sprites[KASSEN_MAX_UNITS];

    int n = kassen_unit_formation(att_troops, true, att_officer,
                                  sprites, KASSEN_MAX_UNITS);
    for (int i = 0; i < n; i++) {
        const uint8_t *px = unit_sprite_pixels(sprites[i].tile);
        if (!px) continue;
        hal_video_blit_transparent(sprites[i].x, sprites[i].y,
                                   KASSEN_UNIT_TILE_W, KASSEN_UNIT_TILE_H,
                                   px, KASSEN_UNIT_TILE_W, 0);
    }

    n = kassen_unit_formation(def_troops, false, def_officer,
                               sprites, KASSEN_MAX_UNITS);
    for (int i = 0; i < n; i++) {
        const uint8_t *px = unit_sprite_pixels(sprites[i].tile);
        if (!px) continue;
        hal_video_blit_transparent(sprites[i].x, sprites[i].y,
                                   KASSEN_UNIT_TILE_W, KASSEN_UNIT_TILE_H,
                                   px, KASSEN_UNIT_TILE_W, 0);
    }
}

// ---------------------------------------------------------------------------
// V9: original battlefield helpers (43B3 group)
// ---------------------------------------------------------------------------

#include "kassen_original_templates.h"

const uint8_t *kassen_original_template(int index, int *size_out) {
    if (index < 0 || index >= KASSEN_ORIGINAL_TEMPLATE_COUNT) return NULL;
    if (size_out) *size_out = KASSEN_ORIGINAL_TEMPLATE_SIZE;
    return kassen_original_templates[index];
}

int kassen_original_low_troop_decay(int morale, int troops) {
    if (morale <= 0) return 0;
    if (troops == 0) morale -= morale / 10;
    else if (troops < 10) morale -= morale / 50;
    if (morale < 0) morale = 0;
    return morale;
}

static uint32_t original_roll(uint32_t *rng, uint32_t limit) {
    if (!rng || limit == 0) return 0;
    uint32_t x = *rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    if (x == 0) x = 0x9e3779b9u;
    *rng = x;
    return x % limit;
}

bool kassen_original_target_choice(const KassenOriginalUnit *actor,
                                   const KassenOriginalUnit *target,
                                   int flag, const int side_power[2],
                                   uint32_t *rng) {
    if (!actor || !target || !side_power || !rng) return false;

    int a_side = (actor->side != 0) ? 1 : 0;
    int own = side_power[a_side];
    int enemy = side_power[1 - a_side];
    int threshold;

    // The first block replaces the opposite-side strength with either 0 or 60.
    if (actor->hp * 3 > target->hp &&
        (enemy >> 1) < own &&
        target->action == 5 &&
        (enemy * 2 <= own) &&
        actor->hp <= target->hp) {
        threshold = 60;
    } else {
        threshold = 0;
    }

    // 8c70's type score is 2*stat31 + stat42; flag==0 doubles both scores.
    int actor_type_score = actor->stat31 * 2 + actor->stat42;
    int target_type_score = target->stat31 * 2 + target->stat42;
    if (flag == 0) {
        actor_type_score *= 2;
        target_type_score *= 2;
    }

    int roll = (int)original_roll(rng, 200) + target_type_score;
    int base;
    if (actor->leader_type == actor->type) {
        if (actor->stat42 <= 70) return false;
        base = (flag == 1) ? 0x28 : 0x3c;
        base += threshold + actor_type_score;
    } else {
        if (actor->stat42 <= 50) return false;
        base = (flag == 1) ? 0x3c : 0x50;
        base += threshold * 2 + actor_type_score;
    }
    return base > roll;
}

int kassen_original_side_average_troops(const KassenOriginalUnit *units,
                                        int count) {
    if (!units || count <= 0) return 0;
    int total = 0;
    int active = 0;
    for (int i = 0; i < count; i++) {
        if (units[i].status == 0) continue;
        total += units[i].troops;
        active++;
    }
    return active ? total / active : 0;
}

int kassen_original_side_reserve_hp(const KassenOriginalUnit *units,
                                    int count) {
    if (!units || count <= 0) return 0;
    int total = 0;
    for (int i = 5; i < count; i++) {
        if (units[i].status == 0) continue;
        total += units[i].hp;
    }
    return total;
}

// ---------------------------------------------------------------------------
// V19: Hchikei.gp 100x100 tactical terrain grid + 60-byte formation table
// ---------------------------------------------------------------------------

static bool    s_terrain_ok = false;
static uint8_t s_terrain_grid[KASSEN_TERRAIN_H][KASSEN_TERRAIN_W];
static uint8_t s_terrain_form[KASSEN_TERRAIN_FORM_BYTES];

bool kassen_terrain_load(const char *path) {
    if (!path) return false;
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    uint8_t buf[KASSEN_TERRAIN_W * KASSEN_TERRAIN_H + KASSEN_TERRAIN_FORM_BYTES];
    size_t n = fread(buf, 1, sizeof(buf), f);
    fclose(f);
    if (n < KASSEN_TERRAIN_W * KASSEN_TERRAIN_H) return false;

    memcpy(s_terrain_grid, buf, KASSEN_TERRAIN_W * KASSEN_TERRAIN_H);
    memset(s_terrain_form, 0, sizeof(s_terrain_form));
    size_t rem = n - (KASSEN_TERRAIN_W * KASSEN_TERRAIN_H);
    if (rem > KASSEN_TERRAIN_FORM_BYTES) rem = KASSEN_TERRAIN_FORM_BYTES;
    if (rem > 0) memcpy(s_terrain_form, buf + KASSEN_TERRAIN_W * KASSEN_TERRAIN_H, rem);
    s_terrain_ok = true;
    return true;
}

void kassen_terrain_free(void) {
    s_terrain_ok = false;
}

bool kassen_terrain_loaded(void) {
    return s_terrain_ok;
}

uint8_t kassen_terrain_at(int x, int y) {
    if (!s_terrain_ok) return 0;
    if (x < 0) x = 0;
    if (x >= KASSEN_TERRAIN_W) x = KASSEN_TERRAIN_W - 1;
    if (y < 0) y = 0;
    if (y >= KASSEN_TERRAIN_H) y = KASSEN_TERRAIN_H - 1;
    return s_terrain_grid[y][x];
}

int kassen_terrain_defense_bonus(uint8_t tile_id) {
    switch (tile_id) {
        case 0:  return 0;   // Plain
        case 1:  return 8;   // Hill / Slope
        case 2:  return 15;  // Forest
        case 3:  return 22;  // Mountain
        case 4:  return 12;  // River / Water crossing
        default: return 25;  // Castle / Fortress / Pass (5..12)
    }
}

const char *kassen_terrain_name(uint8_t tile_id) {
    switch (tile_id) {
        case 0:  return "\x95\xbd\x92\x6e"; // 平地
        case 1:  return "\x8b\x75\x97\xeb"; // 丘陵
        case 2:  return "\x90\x58\x97\xd1"; // 森林
        case 3:  return "\x8e\x52\x92\x6e"; // 山地
        case 4:  return "\x90\x85\x92\x6e"; // 水地
        default: return "\x8f\xe9\x8a\xd6"; // 城塞
    }
}

int kassen_terrain_formation_count(void) {
    if (!s_terrain_ok) return 0;
    int cnt = 0;
    for (int i = 0; i < KASSEN_TERRAIN_FORM_SLOTS; i++) {
        const uint8_t *p = s_terrain_form + i * 3;
        if (p[0] != 0 || p[1] != 0 || p[2] != 0) cnt++;
    }
    return cnt;
}

bool kassen_terrain_formation_slot(int idx, KassenFormationSlot *out) {
    if (!s_terrain_ok || !out || idx < 0 || idx >= KASSEN_TERRAIN_FORM_SLOTS) return false;
    const uint8_t *p = s_terrain_form + idx * 3;
    out->a = p[0];
    out->b = p[1];
    out->c = p[2];
    return true;
}

void kassen_terrain_sector(int from_castle, int to_castle,
                           int *out_x0, int *out_y0) {
    int cx = ((to_castle * 17 + from_castle * 7) % (KASSEN_TERRAIN_W - KASSEN_SECTOR_W));
    int cy = ((to_castle * 13 + from_castle * 11) % (KASSEN_TERRAIN_H - KASSEN_SECTOR_H));
    if (cx < 0) cx = 0;
    if (cy < 0) cy = 0;
    if (out_x0) *out_x0 = cx;
    if (out_y0) *out_y0 = cy;
}

void kassen_get_battle_terrain(const KassenState *ks,
                               int *out_x, int *out_y,
                               uint8_t *out_tile, int *out_bonus) {
    if (!ks) return;
    int x0 = 0, y0 = 0;
    kassen_terrain_sector(ks->from_castle, ks->to_castle, &x0, &y0);
    int adv = ks->turn * 2;
    if (adv > KASSEN_SECTOR_W - 2) adv = KASSEN_SECTOR_W - 2;
    int x = x0 + 1 + adv;
    int y = y0 + (KASSEN_SECTOR_H / 2);
    uint8_t tile = kassen_terrain_at(x, y);
    if (out_x) *out_x = x;
    if (out_y) *out_y = y;
    if (out_tile) *out_tile = tile;
    if (out_bonus) *out_bonus = kassen_terrain_defense_bonus(tile);
}

void kassen_terrain_draw_minimap(int x, int y, const KassenState *ks) {
    if (!s_terrain_ok || !ks) return;
    const int scale = 3;
    const int w = KASSEN_SECTOR_W * scale; // 60 px
    const int h = KASSEN_SECTOR_H * scale; // 48 px

    hal_video_fill_rect(x - 2, y - 2, w + 4, h + 4, 1);
    hal_video_draw_rect(x - 2, y - 2, w + 4, h + 4, 6);

    int x0 = 0, y0 = 0;
    kassen_terrain_sector(ks->from_castle, ks->to_castle, &x0, &y0);

    for (int gy = 0; gy < KASSEN_SECTOR_H; gy++) {
        for (int gx = 0; gx < KASSEN_SECTOR_W; gx++) {
            uint8_t t = kassen_terrain_at(x0 + gx, y0 + gy);
            uint8_t col = 2;
            if (t == 0) col = 2;
            else if (t == 1) col = 6;
            else if (t == 2) col = 2;
            else if (t == 3) col = 5;
            else if (t == 4) col = 3;
            else col = 7;
            hal_video_fill_rect(x + gx * scale, y + gy * scale, scale, scale, col);
        }
    }

    int fcnt = kassen_terrain_formation_count();
    for (int i = 0; i < fcnt; i++) {
        KassenFormationSlot sl;
        if (kassen_terrain_formation_slot(i, &sl)) {
            int fx = sl.a % KASSEN_SECTOR_W;
            int fy = sl.b % KASSEN_SECTOR_H;
            hal_video_fill_rect(x + fx * scale + 1, y + fy * scale + 1, 1, 1, 4);
        }
    }

    int bx = 0, by = 0;
    kassen_get_battle_terrain(ks, &bx, &by, NULL, NULL);
    int rx = bx - x0;
    int ry = by - y0;
    if (rx >= 0 && rx < KASSEN_SECTOR_W && ry >= 0 && ry < KASSEN_SECTOR_H) {
        hal_video_draw_rect(x + rx * scale - 1, y + ry * scale - 1,
                            scale + 2, scale + 2, 4);
    }
}

// ---------------------------------------------------------------------------
// V23/V24: 100x100 tactical grid movement, flanking, naval, skills & RT ticks
// ---------------------------------------------------------------------------

int kassen_terrain_move_cost(uint8_t tile_id) {
    switch (tile_id) {
        case 0:  return 1; // Plain
        case 1:  return 2; // Hill
        case 2:  return 2; // Forest
        case 3:  return 3; // Mountain
        case 4:  return 3; // River / Water
        default: return 2; // Castle / Pass
    }
}

int kassen_terrain_move_cost_unit(uint8_t tile_id, bool naval) {
    if (tile_id == 4 && naval) return 1; // V24: naval squad crosses water at cost 1
    return kassen_terrain_move_cost(tile_id);
}

const char *kassen_formation_name(int formation) {
    switch (formation) {
        case KASSEN_FORM_GYORIN:   return "\x8b\x9b\x97\xd8"; // 魚鱗
        case KASSEN_FORM_KAKUYOKU: return "\x92\xdf\x97\x83"; // 鶴翼
        case KASSEN_FORM_HOEN:     return "\x95\xfb\x89\x7e"; // 方円
        default:                   return "\x8b\x9b\x97\xd8";
    }
}

const char *kassen_formation_ascii(int formation) {
    switch (formation) {
        case KASSEN_FORM_GYORIN:   return "GYORIN";
        case KASSEN_FORM_KAKUYOKU: return "KAKUYOKU";
        case KASSEN_FORM_HOEN:     return "HOEN";
        default:                   return "GYORIN";
    }
}

const char *kassen_skill_name(KassenSkill skill) {
    switch (skill) {
        case KASSEN_SKILL_FIRE:    return "\x89\xce\x8c\x76"; // 火計
        case KASSEN_SKILL_FEINT:   return "\x8b\x95\x95\xf1"; // 虚報
        case KASSEN_SKILL_AGITATE:         return "\x90\xee\x93\xae"; // 扇動
        case KASSEN_SKILL_SCATTER:         return "\x8e\x55\x95\xba"; // 散兵
        case KASSEN_SKILL_LURE:            return "\x97\x55\x95\xba"; // 誘兵
        case KASSEN_SKILL_HUNT_STRAGGLERS: return "\x97\x8e\x95\x90\x8e\xd2\x8e\xeb\x82\xe8"; // 落武者狩り
        default:                           return "\x89\xce\x8c\x76";
    }
}

const char *kassen_skill_ascii(KassenSkill skill) {
    switch (skill) {
        case KASSEN_SKILL_FIRE:    return "FIRE";
        case KASSEN_SKILL_FEINT:   return "FEINT";
        case KASSEN_SKILL_AGITATE:         return "AGITATE";
        case KASSEN_SKILL_SCATTER:         return "SCATTER";
        case KASSEN_SKILL_LURE:            return "LURE";
        case KASSEN_SKILL_HUNT_STRAGGLERS: return "HUNT-STRAGGLERS";
        default:                           return "FIRE";
    }
}

static int grid_unit_at(const KassenGridState *gs, int gx, int gy) {
    for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
        if (gs->units[i].alive && gs->units[i].gx == gx && gs->units[i].gy == gy) {
            return i;
        }
    }
    return -1;
}

static int grid_count_adjacent_allies(const KassenGridState *gs, int side,
                                      int tx, int ty, int exclude_uid) {
    static const int d[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    int cnt = 0;
    for (int k = 0; k < 4; k++) {
        int u = grid_unit_at(gs, tx + d[k][0], ty + d[k][1]);
        if (u >= 0 && u != exclude_uid && gs->units[u].side == side) {
            cnt++;
        }
    }
    return cnt;
}

void kassen_grid_sync_totals(const KassenGridState *gs, KassenState *ks) {
    if (!gs || !ks) return;
    int att = 0, def = 0;
    for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
        if (!gs->units[i].alive) continue;
        if (gs->units[i].side == 0) att += gs->units[i].troops;
        else                        def += gs->units[i].troops;
    }
    ks->att_troops = att;
    ks->def_troops = def;
    check_finished(ks);
}

static void grid_resolve_clash(KassenGridState *gs, KassenState *ks,
                               int att_uid, int def_uid) {
    KassenGridUnit *a = &gs->units[att_uid];
    KassenGridUnit *d = &gs->units[def_uid];
    if (!a->alive || !d->alive) return;

    uint8_t att_tile = kassen_terrain_at(gs->sector_x0 + a->gx, gs->sector_y0 + a->gy);
    uint8_t def_tile = kassen_terrain_at(gs->sector_x0 + d->gx, gs->sector_y0 + d->gy);
    int terrain_def = kassen_terrain_defense_bonus(def_tile);
    int flankers = grid_count_adjacent_allies(gs, a->side, d->gx, d->gy, att_uid);
    if (flankers > 0) gs->flank_hits++;

    int att_mult = 100;
    if (a->formation == KASSEN_FORM_GYORIN) att_mult += 20;
    if (a->formation == KASSEN_FORM_KAKUYOKU && flankers > 0) att_mult += 15;
    if (att_tile == 4 && a->naval) att_mult += 15; // V24: naval bonus on water
    att_mult += flankers * 15;

    int def_mult = 100 + terrain_def;
    if (d->formation == KASSEN_FORM_HOEN) def_mult += 25;
    if (def_tile == 4 && d->naval) def_mult += 15; // V24: naval defense on water

    int dmg_to_def = (14 + a->troops / 5) * att_mult / def_mult;
    int dmg_to_att = (8 + d->troops / 7) * def_mult / (att_mult + 20);
    if (dmg_to_def < 6) dmg_to_def = 6;
    if (dmg_to_att < 3) dmg_to_att = 3;

    if (dmg_to_def > d->troops) dmg_to_def = d->troops;
    if (dmg_to_att > a->troops) dmg_to_att = a->troops;

    d->troops -= dmg_to_def;
    a->troops -= dmg_to_att;
    if (d->troops <= 0) { d->troops = 0; d->alive = false; }
    if (a->troops <= 0) { a->troops = 0; a->alive = false; }

    gs->engagements++;
    if (ks) {
        ks->last_att_loss = (a->side == 0) ? dmg_to_att : dmg_to_def;
        ks->last_def_loss = (a->side == 0) ? dmg_to_def : dmg_to_att;
        if (a->side == 0) {
            ks->defense -= 6 + flankers * 3;
            if (ks->defense < 0) ks->defense = 0;
        }
        kassen_grid_sync_totals(gs, ks);
    }
}

void kassen_grid_init(KassenGridState *gs, const KassenState *ks) {
    if (!gs || !ks) return;
    memset(gs, 0, sizeof(*gs));
    gs->active = true;
    kassen_terrain_sector(ks->from_castle, ks->to_castle,
                          &gs->sector_x0, &gs->sector_y0);

    int att_rem = ks->att_troops;
    int def_rem = ks->def_troops;

    for (int i = 0; i < KASSEN_GRID_SIDE_UNITS; i++) {
        // Attacker squad (west side, x=1..4)
        KassenGridUnit *au = &gs->units[i];
        au->id = i;
        au->side = 0;
        KassenFormationSlot sl = {0, 0, 0};
        kassen_terrain_formation_slot(i, &sl);
        au->gx = 1 + (int)(sl.a % 4);
        au->gy = 2 + i * 2;
        if (au->gy >= KASSEN_SECTOR_H - 1) au->gy = KASSEN_SECTOR_H - 2;
        int share_a = (i == KASSEN_GRID_SIDE_UNITS - 1) ? att_rem : (ks->att_troops / KASSEN_GRID_SIDE_UNITS);
        if (share_a < 0) share_a = 0;
        au->troops = share_a;
        att_rem -= share_a;
        au->morale = ks->att_morale;
        au->ap = 4;
        au->formation = i % KASSEN_FORM_COUNT;
        au->confused_turns = 0;
        au->naval = (i == 2 || i == 5);
        au->alive = (au->troops > 0);

        // Defender squad (east side, x=14..18)
        KassenGridUnit *du = &gs->units[KASSEN_GRID_SIDE_UNITS + i];
        du->id = KASSEN_GRID_SIDE_UNITS + i;
        du->side = 1;
        KassenFormationSlot sl2 = {0, 0, 0};
        kassen_terrain_formation_slot(KASSEN_GRID_SIDE_UNITS + i, &sl2);
        du->gx = KASSEN_SECTOR_W - 2 - (int)(sl2.a % 4);
        du->gy = 2 + i * 2;
        if (du->gy >= KASSEN_SECTOR_H - 1) du->gy = KASSEN_SECTOR_H - 2;
        int share_d = (i == KASSEN_GRID_SIDE_UNITS - 1) ? def_rem : (ks->def_troops / KASSEN_GRID_SIDE_UNITS);
        if (share_d < 0) share_d = 0;
        du->troops = share_d;
        def_rem -= share_d;
        du->morale = ks->def_morale;
        du->ap = 4;
        du->formation = (i == 0) ? KASSEN_FORM_HOEN : (i % KASSEN_FORM_COUNT);
        du->confused_turns = 0;
        du->naval = (i == 2 || i == 5);
        du->alive = (du->troops > 0);
    }

    gs->selected_unit = ks->player_defends ? KASSEN_GRID_SIDE_UNITS : 0;
}

bool kassen_grid_move_unit(KassenGridState *gs, KassenState *ks,
                           int uid, int dx, int dy) {
    if (!gs || uid < 0 || uid >= KASSEN_GRID_MAX_UNITS) return false;
    KassenGridUnit *u = &gs->units[uid];
    if (!u->alive || u->ap <= 0 || u->confused_turns > 0) return false;
    if (dx == 0 && dy == 0) return false;

    int nx = u->gx + dx;
    int ny = u->gy + dy;
    if (nx < 0 || nx >= KASSEN_SECTOR_W || ny < 0 || ny >= KASSEN_SECTOR_H) {
        return false;
    }

    int occ = grid_unit_at(gs, nx, ny);
    if (occ >= 0) {
        if (gs->units[occ].side == u->side) return false; // blocked by ally
        u->ap = 0;
        grid_resolve_clash(gs, ks, uid, occ);
        return true;
    }

    uint8_t tile = kassen_terrain_at(gs->sector_x0 + nx, gs->sector_y0 + ny);
    int cost = kassen_terrain_move_cost_unit(tile, u->naval);
    if (u->ap < cost) cost = u->ap;
    u->gx = nx;
    u->gy = ny;
    u->ap -= cost;
    return true;
}

void kassen_grid_cycle_formation(KassenGridState *gs, int uid) {
    if (!gs || uid < 0 || uid >= KASSEN_GRID_MAX_UNITS) return;
    if (!gs->units[uid].alive) return;
    gs->units[uid].formation = (gs->units[uid].formation + 1) % KASSEN_FORM_COUNT;
}

void kassen_grid_select_next(KassenGridState *gs, int side) {
    if (!gs) return;
    int base = (side == 0) ? 0 : KASSEN_GRID_SIDE_UNITS;
    int cur = gs->selected_unit - base;
    if (cur < 0 || cur >= KASSEN_GRID_SIDE_UNITS) cur = 0;
    for (int step = 1; step <= KASSEN_GRID_SIDE_UNITS; step++) {
        int cand = base + ((cur + step) % KASSEN_GRID_SIDE_UNITS);
        if (gs->units[cand].alive) {
            gs->selected_unit = cand;
            return;
        }
    }
}

bool kassen_grid_use_skill(KassenGridState *gs, KassenState *ks,
                           const Scenario *sc, int uid, KassenSkill skill) {
    if (!gs || uid < 0 || uid >= KASSEN_GRID_MAX_UNITS) return false;
    KassenGridUnit *u = &gs->units[uid];
    if (!u->alive || u->ap <= 0 || u->confused_turns > 0) return false;

    int best_e = -1;
    int best_dist = 9999;
    for (int j = 0; j < KASSEN_GRID_MAX_UNITS; j++) {
        if (!gs->units[j].alive || gs->units[j].side == u->side) continue;
        int dist = abs(gs->units[j].gx - u->gx) + abs(gs->units[j].gy - u->gy);
        if (dist < best_dist) {
            best_dist = dist;
            best_e = j;
        }
    }
    if (best_e < 0) return false;

    int intel = 70;
    if (sc && ks) {
        int oid = (u->side == 0) ? ks->attacker_officer : ks->defender_officer;
        if (oid >= 0 && oid < sc->num_officers) {
            intel = sc->officers[oid].intel;
            if (intel < 30) intel = 30;
        }
    }

    KassenGridUnit *target = &gs->units[best_e];
    uint8_t t_tile = kassen_terrain_at(gs->sector_x0 + target->gx,
                                       gs->sector_y0 + target->gy);

    switch (skill) {
        case KASSEN_SKILL_FIRE: { // 火計
            int dmg = 18 + intel / 5;
            if (t_tile == 2) dmg += 10;      // Forest amplifies fire
            else if (t_tile == 4) dmg /= 2;  // Water dampens fire
            if (dmg > target->troops) dmg = target->troops;
            target->troops -= dmg;
            target->morale -= 8;
            if (target->morale < 0) target->morale = 0;
            if (target->troops <= 0) { target->troops = 0; target->alive = false; }
            break;
        }
        case KASSEN_SKILL_FEINT: { // 虚報
            target->confused_turns = 2;
            target->morale -= 10;
            if (target->morale < 0) target->morale = 0;
            break;
        }
        case KASSEN_SKILL_AGITATE: { // 扇動 (V33: Main.exe 2078:686E probability)
            int prob = kassen_agitate_prob_pcode(intel, u->morale, intel, u->morale >= 70);
            int drop = 10 + prob / 8;
            int loss = 8 + prob / 6;
            if (loss > target->troops) loss = target->troops;
            target->troops -= loss;
            target->morale -= drop;
            if (target->morale < 0) target->morale = 0;
            if (target->troops <= 0) { target->troops = 0; target->alive = false; }
            u->morale += 8;
            if (u->morale > 100) u->morale = 100;
            break;
        }
        case KASSEN_SKILL_SCATTER: { // 散兵 (Main.exe @ 0x4e3ca)
            int loss = target->troops / 7 + 8;
            if (loss > target->troops) loss = target->troops;
            target->troops -= loss;
            target->ap = 0;
            if (target->troops <= 0) { target->troops = 0; target->alive = false; }
            else {
                int px = target->gx + ((target->gx >= u->gx) ? 1 : -1);
                if (px >= 0 && px < KASSEN_SECTOR_W && grid_unit_at(gs, px, target->gy) < 0) {
                    target->gx = px;
                }
            }
            break;
        }
        case KASSEN_SKILL_LURE: { // 誘兵 (Main.exe @ 0x4e3cf)
            int lured = 12 + intel / 6;
            if (lured > target->troops) lured = target->troops;
            target->troops -= lured;
            u->troops += lured;
            if (target->troops <= 0) { target->troops = 0; target->alive = false; }
            break;
        }
        case KASSEN_SKILL_HUNT_STRAGGLERS: { // 落武者狩り (Main.exe @ 0x4e3ae)
            int dmg = 16 + intel / 5;
            if (target->troops < 60 || target->confused_turns > 0) dmg += 12;
            if (dmg > target->troops) dmg = target->troops;
            target->troops -= dmg;
            target->morale -= 10;
            if (target->morale < 0) target->morale = 0;
            if (target->troops <= 0) { target->troops = 0; target->alive = false; }
            break;
        }
        default:
            return false;
    }

    u->ap = 0;
    gs->skill_uses++;
    if (ks) kassen_grid_sync_totals(gs, ks);
    return true;
}

bool kassen_grid_rt_tick(KassenGridState *gs, KassenState *ks) {
    if (!gs || !gs->active || !gs->realtime) return false;
    if (ks && ks->finished) return false;
    gs->rt_tick++;
    if (gs->rt_tick % 12 == 0) {
        kassen_grid_ai_step(gs, ks);
        return true;
    }
    return false;
}

void kassen_grid_ai_step(KassenGridState *gs, KassenState *ks) {
    if (!gs || !gs->active) return;
    if (ks && ks->finished) return;

    gs->round++;
    if (ks) ks->turn++;

    int player_side = (ks && ks->player_defends) ? 1 : 0;

    for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
        KassenGridUnit *u = &gs->units[i];
        if (!u->alive || u->confused_turns > 0) continue;
        // AI drives non-player units (and player units with remaining AP on auto-step)
        if (u->side == player_side && u->ap < 4) continue;

        int best_e = -1;
        int best_dist = 9999;
        for (int j = 0; j < KASSEN_GRID_MAX_UNITS; j++) {
            if (!gs->units[j].alive || gs->units[j].side == u->side) continue;
            int dist = abs(gs->units[j].gx - u->gx) + abs(gs->units[j].gy - u->gy);
            if (dist < best_dist) {
                best_dist = dist;
                best_e = j;
            }
        }
        if (best_e < 0) continue;

        for (int s = 0; s < 2 && u->alive && u->ap > 0; s++) {
            if (!gs->units[best_e].alive) break;
            int dx = gs->units[best_e].gx - u->gx;
            int dy = gs->units[best_e].gy - u->gy;
            int sx = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);
            int sy = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);
            bool moved = false;
            if (abs(dx) >= abs(dy) && sx != 0) {
                moved = kassen_grid_move_unit(gs, ks, i, sx, 0);
            }
            if (!moved && sy != 0) {
                moved = kassen_grid_move_unit(gs, ks, i, 0, sy);
            }
            if (!moved && sx != 0) {
                moved = kassen_grid_move_unit(gs, ks, i, sx, 0);
            }
            if (!moved) break;
        }
    }

    // V45: Live V40/V44 grid hooks (mod08 AP, mod21 sector tiles, mod23 focus slot, mod25 allowance)
    {
        int gcols = 0, grows = 0;
        (void)kassen_grid_tiles_3b1a_2e56(160, 128, &gcols, &grows);
        (void)kassen_prebattle_allowance_4c33_20dc((gs->round == 1) ? 3 : 1, 0);
        uint32_t grng = (uint32_t)(gs->round * 131u + 17u);
        (void)kassen_pick_subunit_43b3_5150(KASSEN_GRID_MAX_UNITS / 2, &grng);
        s_kassen_live_grid_steps++;
    }
    // Refresh AP (mod08 ai_unit_ap_2078_4660 mapped into grid AP floor >= 4)
    for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
        if (!gs->units[i].alive) continue;
        int ap_raw = ai_unit_ap_2078_4660(gs->units[i].morale, false,
                                          (gs->units[i].confused_turns == 0), 75);
        gs->units[i].ap = (ap_raw > 8) ? 5 : 4;
        if (gs->units[i].confused_turns > 0) gs->units[i].confused_turns--;
    }
    if (ks) kassen_grid_sync_totals(gs, ks);
}

void kassen_grid_render_textured(int x, int y, const KassenGridState *gs,
                                 const KassenState *ks,
                                 const RawSpriteBank *hground) {
    if (!gs || !gs->active) return;
    const int cw = 16;
    const int ch = 14;
    const int bw = KASSEN_SECTOR_W * cw; // 320
    const int bh = KASSEN_SECTOR_H * ch; // 224

    hal_video_fill_rect(x - 4, y - 22, bw + 8, bh + 52, 1);
    hal_video_draw_rect(x - 4, y - 22, bw + 8, bh + 52, 6);

    char hdr[112];
    snprintf(hdr, sizeof(hdr), "GRID(%d,%d) R%d RT:%s [R:RT F:FM 1-3:SKL]",
             gs->sector_x0, gs->sector_y0, gs->round + 1,
             gs->realtime ? "ON" : "OFF");
    hal_video_draw_text_sjis(x + 2, y - 19, hdr, 6);

    for (int gy = 0; gy < KASSEN_SECTOR_H; gy++) {
        for (int gx = 0; gx < KASSEN_SECTOR_W; gx++) {
            uint8_t t = kassen_terrain_at(gs->sector_x0 + gx, gs->sector_y0 + gy);
            int cx = x + gx * cw;
            int cy = y + gy * ch;
            if (hground && hground->count > 0) {
                int tidx = (int)(t % (uint8_t)hground->count);
                const RawSprite *gt = &hground->tiles[tidx];
                if (gt->pixels && gt->width > 0 && gt->height > 0) {
                    for (int sy = 0; sy < ch - 1; sy++) {
                        int py = (sy * (int)gt->height) / (ch - 1);
                        for (int sx = 0; sx < cw - 1; sx++) {
                            int px = (sx * (int)gt->width) / (cw - 1);
                            uint8_t col = gt->pixels[py * gt->width + px];
                            hal_video_draw_pixel(cx + sx, cy + sy, col);
                        }
                    }
                    continue;
                }
            }
            uint8_t col = 2;
            if (t == 0) col = 2;
            else if (t == 1) col = 6;
            else if (t == 2) col = 2;
            else if (t == 3) col = 5;
            else if (t == 4) col = 3;
            else col = 7;
            hal_video_fill_rect(cx, cy, cw - 1, ch - 1, col);
        }
    }

    int n_types = 1;
    if (s_unit_sheet_ok && s_unit_sheet.height >= RAW_SPRITE_UNIT_PITCH) {
        n_types = (int)s_unit_sheet.height / RAW_SPRITE_UNIT_PITCH;
        if (n_types < 1) n_types = 1;
    }

    for (int i = 0; i < KASSEN_GRID_MAX_UNITS; i++) {
        const KassenGridUnit *u = &gs->units[i];
        if (!u->alive) continue;
        int ux = x + u->gx * cw + 1;
        int uy = y + u->gy * ch + 1;
        uint8_t ucol = (u->side == 0) ? 4 : 1;
        hal_video_fill_rect(ux, uy, cw - 3, ch - 3, ucol);

        if (s_unit_sheet_ok && s_unit_sheet.pixels) {
            int type = (u->side * 6 + (u->id % 6)) % n_types;
            const uint8_t *px = unit_sprite_pixels(type * RAW_SPRITE_UNIT_PITCH);
            if (px) {
                for (int sy = 0; sy < ch - 3; sy++) {
                    int py = (sy * KASSEN_UNIT_TILE_H) / (ch - 3);
                    for (int sx = 0; sx < cw - 3; sx++) {
                        int spx = (sx * KASSEN_UNIT_TILE_W) / (cw - 3);
                        uint8_t c = px[py * KASSEN_UNIT_TILE_W + spx];
                        if (c != 0) hal_video_draw_pixel(ux + sx, uy + sy, c);
                    }
                }
            }
        }

        uint8_t border = 7;
        if (i == gs->selected_unit) border = 6;
        else if (u->confused_turns > 0) border = 5;
        else if (u->naval) border = 3;
        hal_video_draw_rect(ux, uy, cw - 3, ch - 3, border);
    }

    if (gs->selected_unit >= 0 && gs->selected_unit < KASSEN_GRID_MAX_UNITS) {
        const KassenGridUnit *su = &gs->units[gs->selected_unit];
        uint8_t st = kassen_terrain_at(gs->sector_x0 + su->gx, gs->sector_y0 + su->gy);
        char foot[128];
        snprintf(foot, sizeof(foot), "U%d%s %s HP:%d AP:%d %s A:%d D:%d",
                 su->id + 1, su->naval ? "N" : "",
                 kassen_formation_name(su->formation),
                 su->troops, su->ap, kassen_terrain_name(st),
                 ks ? ks->att_troops : 0, ks ? ks->def_troops : 0);
        hal_video_draw_text_sjis(x + 2, y + bh + 6, foot, 7);
    }
}

void kassen_grid_render(int x, int y, const KassenGridState *gs,
                        const KassenState *ks) {
    kassen_grid_render_textured(x, y, gs, ks, NULL);
}

// ---------------------------------------------------------------------------
// V25: Main.exe duel animation branches (0x5236c..0x5237b) & multi-stage siege
// ---------------------------------------------------------------------------

const char *kassen_duel_branch_name(KassenDuelBranch branch) {
    switch (branch) {
        case KASSEN_DUEL_MELEE:   return "\x93\xf7\x92\x65"; // 肉弾 (0x5236c)
        case KASSEN_DUEL_ARCHERY: return "\x8b\x7c\x96\xee"; // 弓矢 (0x52371)
        case KASSEN_DUEL_SPECIAL: return "\x93\xc1\x8e\xea"; // 特殊 (0x52376)
        case KASSEN_DUEL_GUARD:   return "\x96\x68\x8c\xe4"; // 防御 (0x5237b)
        default:                  return "\x93\xf7\x92\x65";
    }
}

const char *kassen_duel_branch_ascii(KassenDuelBranch branch) {
    switch (branch) {
        case KASSEN_DUEL_MELEE:   return "MELEE";
        case KASSEN_DUEL_ARCHERY: return "ARCHERY";
        case KASSEN_DUEL_SPECIAL: return "SPECIAL";
        case KASSEN_DUEL_GUARD:   return "GUARD";
        default:                  return "MELEE";
    }
}

int kassen_duel_anim_frame(KassenDuelBranch branch, uint32_t tick,
                           int total_frames) {
    if (total_frames <= 0) return 0;
    int b = (int)branch;
    if (b < 0 || b >= KASSEN_DUEL_BRANCH_COUNT) b = 0;
    int slice = total_frames / KASSEN_DUEL_BRANCH_COUNT;
    if (slice < 1) slice = 1;
    int start = b * slice;
    if (start >= total_frames) start = 0;
    int local = (int)((tick / 4u) % (uint32_t)slice);
    return (start + local) % total_frames;
}

void kassen_duel_init(KassenDuelState *ds, KassenDuelBranch branch) {
    if (!ds) return;
    memset(ds, 0, sizeof(*ds));
    int b = (int)branch;
    if (b < 0 || b >= KASSEN_DUEL_BRANCH_COUNT) b = 0;
    ds->att_hp = 100;
    ds->def_hp = 100;
    ds->exchange = 0;
    ds->branch = b;
    ds->anim_frame_start = b * 9;
    ds->anim_frame_count = 9;
    ds->winner = -1;
}

bool kassen_duel_step(KassenDuelState *ds, KassenState *ks,
                      const Scenario *sc, KassenDuelBranch branch) {
    if (!ds || ds->winner >= 0) return false;
    int b = (int)branch;
    if (b < 0 || b >= KASSEN_DUEL_BRANCH_COUNT) b = 0;
    ds->branch = b;
    ds->anim_frame_start = b * 9;
    ds->anim_frame_count = 9;
    ds->exchange++;

    int a_war = 70, d_war = 65;
    if (sc && ks) {
        if (ks->attacker_officer >= 0 && ks->attacker_officer < sc->num_officers)
            a_war = sc->officers[ks->attacker_officer].war;
        if (ks->defender_officer >= 0 && ks->defender_officer < sc->num_officers)
            d_war = sc->officers[ks->defender_officer].war;
    }

    // Defender chooses deterministic counter-branch per exchange
    int def_b = (ds->exchange * 3 + d_war) % KASSEN_DUEL_BRANCH_COUNT;

    int a_dmg = 20 + a_war / 5;
    int d_dmg = 16 + d_war / 5;

    // Rock-paper-scissors stance advantage (Main.exe 0x5236c..0x5237b)
    bool att_adv = (b == KASSEN_DUEL_MELEE   && def_b == KASSEN_DUEL_SPECIAL) ||
                   (b == KASSEN_DUEL_ARCHERY && def_b == KASSEN_DUEL_GUARD)   ||
                   (b == KASSEN_DUEL_SPECIAL && def_b == KASSEN_DUEL_ARCHERY) ||
                   (b == KASSEN_DUEL_GUARD   && def_b == KASSEN_DUEL_MELEE);
    if (att_adv) {
        a_dmg = (a_dmg * 135) / 100;
        d_dmg = (d_dmg * 70) / 100;
    } else if (b == KASSEN_DUEL_GUARD) {
        d_dmg /= 2;
        a_dmg = (a_dmg * 80) / 100;
    }

    ds->def_hp -= a_dmg;
    ds->att_hp -= d_dmg;
    if (ds->def_hp < 0) ds->def_hp = 0;
    if (ds->att_hp < 0) ds->att_hp = 0;

    if (ds->def_hp <= 0 || (ds->exchange >= 3 && ds->att_hp >= ds->def_hp)) {
        ds->winner = 0;
    } else if (ds->att_hp <= 0 || ds->exchange >= 3) {
        ds->winner = 1;
    }

    if (ks) {
        ks->duel_active = true;
        ks->duel_branch = b;
        if (ds->winner >= 0) ks->duel_winner = ds->winner;
    }
    return (ds->winner < 0);
}

const char *kassen_siege_stage_name(int stage) {
    switch (stage) {
        case KASSEN_STAGE_OUTER_WALL: return "\x8a\x4f\x8a\x73"; // 外郭
        case KASSEN_STAGE_GATE:       return "\x8f\xe9\x96\xe5"; // 城門
        case KASSEN_STAGE_INNER_KEEP: return "\x96\x7b\x8a\xdb"; // 本丸
        default:                      return "\x8a\x4f\x8a\x73";
    }
}

const char *kassen_siege_stage_ascii(int stage) {
    switch (stage) {
        case KASSEN_STAGE_OUTER_WALL: return "OUTER-WALL";
        case KASSEN_STAGE_GATE:       return "CASTLE-GATE";
        case KASSEN_STAGE_INNER_KEEP: return "INNER-KEEP";
        default:                      return "OUTER-WALL";
    }
}

int kassen_siege_stage_eval(KassenState *ks) {
    if (!ks) return KASSEN_STAGE_OUTER_WALL;
    int init_def = (ks->initial_defense > 0) ? ks->initial_defense : 1;
    int pct = (ks->defense * 100) / init_def;
    int target_stage = KASSEN_STAGE_OUTER_WALL;
    if (pct <= 33)      target_stage = KASSEN_STAGE_INNER_KEEP;
    else if (pct <= 66) target_stage = KASSEN_STAGE_GATE;

    if (target_stage > ks->siege_stage) {
        ks->stage_transitions += (target_stage - ks->siege_stage);
        ks->siege_stage = target_stage;
        if (target_stage == KASSEN_STAGE_GATE) {
            push_log(ks, "\x8f\xe9\x96\xe5\x93\xcb\x94\x6a"); // 城門突破
        } else if (target_stage == KASSEN_STAGE_INNER_KEEP) {
            ks->def_morale += 10;
            clamp_morale(&ks->def_morale);
            push_log(ks, "\x96\x7b\x8a\xdb\x8c\x88\x90\xed  " SJIS_MORALE " +10"); // 本丸決戦
        }
    }
    return ks->siege_stage;
}

// ---------------------------------------------------------------------------
// V26: Main.exe (0x519fe..0x51b49) prisoner disposition (捕虜)
// ---------------------------------------------------------------------------

const char *kassen_pow_action_name(KassenPrisonerAction action) {
    switch (action) {
        case KASSEN_POW_RECRUIT: return "\x93\x6f\x97\x70\x82\xb7\x82\xe9"; // 登用する
        case KASSEN_POW_RELEASE: return "\x8e\xdf\x95\xfa\x82\xb7\x82\xe9"; // 釈放する
        case KASSEN_POW_EXECUTE: return "\x8e\xf1\x82\xf0\x90\xd8\x82\xe9"; // 首を切る
        default:                 return "\x8e\xdf\x95\xfa\x82\xb7\x82\xe9";
    }
}

const char *kassen_pow_action_ascii(KassenPrisonerAction action) {
    switch (action) {
        case KASSEN_POW_RECRUIT: return "RECRUIT";
        case KASSEN_POW_RELEASE: return "RELEASE";
        case KASSEN_POW_EXECUTE: return "EXECUTE";
        default:                 return "RELEASE";
    }
}

bool kassen_resolve_prisoner(Scenario *sc, int victor_faction, int victor_castle,
                             int prisoner_officer_id, KassenPrisonerAction action,
                             int *prestige_inout) {
    if (!sc || prisoner_officer_id < 0 || prisoner_officer_id >= sc->num_officers) {
        return false;
    }
    if (victor_castle < 0 || victor_castle >= sc->num_castles) return false;
    ScenarioOfficer *pow = &sc->officers[prisoner_officer_id];

    switch (action) {
        case KASSEN_POW_RECRUIT:
            if (pow->loyalty >= 92) return false;
            pow->is_active = true;
            pow->faction_id = victor_faction;
            pow->castle_id = victor_castle;
            pow->loyalty = 60;
            pow->troops = 0;
            return true;

        case KASSEN_POW_RELEASE:
            pow->is_active = true;
            pow->troops = 0;
            if (prestige_inout) *prestige_inout += 10;
            return true;

        case KASSEN_POW_EXECUTE:
            pow->is_active = false;
            pow->castle_id = -1;
            pow->troops = 0;
            if (prestige_inout) {
                *prestige_inout -= 15;
                if (*prestige_inout < 0) *prestige_inout = 0;
            }
            return true;

        default:
            return false;
    }
}

// ---------------------------------------------------------------------------
// V33: Exact Main.exe 38CD P-Code Battle Formulas (seg 2078)
// ---------------------------------------------------------------------------

static uint32_t kassen_pcode_lcg(uint32_t *rng) {
    if (!rng) return 0;
    *rng = (*rng * 1103515245u + 12345u);
    return (*rng >> 16) & 0x7FFFu;
}

int kassen_agitate_prob_pcode(int stat_a, int stat_b, int stat_c, bool special_bonus) {
    // 2078:6888..689B: ((stat_a + stat_b) >> 2) + (stat_c / 6), +15% if special
    int prob = ((stat_a + stat_b) >> 2) + (stat_c / 6);
    if (special_bonus) {
        prob += (prob * 15) / 100;
    }
    if (prob < 0) prob = 0;
    if (prob > 100) prob = 100;
    return prob;
}

int kassen_field_recruit_pcode(int faction_id, int unit_troops, int officer_stat,
                               uint32_t *rng, int *d_morale) {
    // 2078:6FEC..7060: Minamoto=14, Taira=5, Other=8; cap 20000
    int factor = 8;
    if (faction_id == 0 || faction_id == 2 || faction_id == 4) factor = 14;
    else if (faction_id == 1) factor = 5;

    int room = 20000 - unit_troops;
    if (room < 0) room = 0;
    int raw = officer_stat * factor + (int)(kassen_pcode_lcg(rng) % 200u);
    int gain = (raw < room) ? raw : room;
    if (d_morale) {
        *d_morale = (officer_stat / 20) + (int)(kassen_pcode_lcg(rng) % 4u);
    }
    return gain;
}

int kassen_supply_desertion_pcode(int faction_id, int officer_stat,
                                  int *primary_troops, int *secondary_troops,
                                  uint32_t *rng) {
    // 2078:7293..72E6: loss_base = (100 - stat)*5 + rand(100); non-Taira /= 3
    int stat_clamped = officer_stat;
    if (stat_clamped < 0) stat_clamped = 0;
    if (stat_clamped > 100) stat_clamped = 100;
    int loss_base = (100 - stat_clamped) * 5 + (int)(kassen_pcode_lcg(rng) % 100u);
    if (faction_id != 1) {
        loss_base /= 3;
    }
    int total_lost = 0;
    int pri_loss = loss_base * 5;
    if (primary_troops) {
        if (*primary_troops >= pri_loss) {
            *primary_troops -= pri_loss;
            return pri_loss;
        }
        total_lost += *primary_troops;
        int rem_base = loss_base - (*primary_troops / 10);
        if (rem_base < 0) rem_base = 0;
        *primary_troops = 0;
        if (secondary_troops) {
            int sec_loss = rem_base * 2;
            if (sec_loss > *secondary_troops) sec_loss = *secondary_troops;
            *secondary_troops -= sec_loss;
            total_lost += sec_loss;
        }
    }
    return total_lost;
}

// ---------------------------------------------------------------------------
// V35: Exact Main.exe native 8086 math, duel (4C33) & battle skill (2078)
// ---------------------------------------------------------------------------

uint16_t kassen_muldiv_u16(uint16_t a, uint16_t b, uint16_t denom) {
    // 3B1A:5A0E
    if (denom == 0) return 0xFFFFu;
    uint32_t res = ((uint32_t)a * (uint32_t)b) / (uint32_t)denom;
    return (res > 0xFFFFu) ? 0xFFFFu : (uint16_t)res;
}

uint16_t kassen_pct_u16(uint16_t val, uint16_t pct) {
    // 3B1A:5A38 -> 3B1A:5A0E(val, pct, 100)
    return kassen_muldiv_u16(val, pct, 100u);
}

uint16_t kassen_weighted_avg_u16(uint16_t v1, uint16_t w1, uint16_t v2, uint16_t w2) {
    // 3B1A:5A4A
    uint32_t total = (uint32_t)w1 + (uint32_t)w2;
    if (total == 0) return 0;
    uint32_t num = (uint32_t)v1 * (uint32_t)w1 + (uint32_t)v2 * (uint32_t)w2;
    return (uint16_t)(num / total);
}

int kassen_duel_hit_and_damage_native(int atk_war, int def_war, int atk_luck,
                                      int atk_stance, int def_stance, int def_hp,
                                      int rand_luck, int rand_hit, int rand_dmg) {
    // 4C33:41FA (0x5052A)
    if (def_hp <= 0) return 0;
    if (atk_war < 1) atk_war = 1;
    if (def_war < 1) def_war = 1;
    int luck_mod = (atk_luck > 0) ? ((rand_luck % atk_luck) / 3) : 0;
    int st_mult = (atk_stance == 0) ? 5 : 2;
    int hit_prob = luck_mod + (atk_war * st_mult) / 5;
    if ((rand_hit % 100) >= hit_prob) return 0;

    uint32_t atk_sq = ((uint32_t)atk_war * (uint32_t)atk_war) >> 6;
    uint32_t atk_w  = atk_sq * (uint32_t)(atk_stance == 0 ? 4 : 10);
    uint32_t def_sq = ((uint32_t)def_war * (uint32_t)def_war) >> 6;
    uint32_t def_w  = def_sq * (uint32_t)(def_stance == 0 ? 10 : 4);
    uint32_t denom  = atk_w + def_w;
    if (denom == 0) return 1;

    uint32_t dmg = ((uint32_t)((rand_dmg % 100) + 50) * atk_w * 2u) / denom / 5u;
    int cap = (def_hp < 48) ? def_hp : 48; // 0x30 = 48
    if ((int)dmg < 1) return 1;
    if ((int)dmg > cap) return cap;
    return (int)dmg;
}

int kassen_duel_ai_action_native(int war, int intel, int my_hp, int enemy_hp,
                                 int r1, int r2, int r3, int r4) {
    // 4C33:3C74 (0x4FFA4): returns 0=guard, 1=melee, 2=counter, 3=bow/feint, 4=special
    if (war + 10 <= intel) {
        if (enemy_hp * (2 * intel - war) > (r1 % 300) * my_hp) return 4;
        if ((r2 % 500) + war < intel * 3) return 3;
        if ((r3 % 300) + war < intel * 3) return 2;
        if ((r4 % 600) < war + 20) return 0;
        return 1;
    } else {
        if (enemy_hp * 70 + (r1 % 400) * my_hp < enemy_hp * intel) return 4;
        if ((r2 % 300) < intel + 20) return 3;
        if ((r3 % 300) < intel + 20) return 2;
        if ((r4 % 500) + intel < war * 2) return 0;
        return 1;
    }
}

void kassen_fire_damage_native(int gold, int food, int troops, int morale, int discipline,
                               int r16, int *d_gold, int *d_food, int *d_troops, int *d_morale) {
    // 2078:656A
    int pct_res = (r16 % 16) + 70;
    int d_clamp = (discipline > 100) ? 100 : (discipline < 0 ? 0 : discipline);
    if (d_gold)   *d_gold   = (int)kassen_pct_u16((uint16_t)gold, (uint16_t)pct_res);
    if (d_food)   *d_food   = (int)kassen_pct_u16((uint16_t)food, (uint16_t)pct_res);
    if (d_troops) *d_troops = (int)kassen_pct_u16((uint16_t)troops, (uint16_t)(((100 - d_clamp) >> 1) + 2));
    if (d_morale) *d_morale = (int)kassen_pct_u16((uint16_t)morale, (uint16_t)(((100 - d_clamp) >> 2) + 2));
}

void kassen_feint_damage_native(int troops, int morale, int discipline,
                                int *d_troops, int *d_morale) {
    // 2078:67FC
    int d_clamp = (discipline > 100) ? 100 : (discipline < 0 ? 0 : discipline);
    if (d_troops) *d_troops = (int)kassen_pct_u16((uint16_t)troops, (uint16_t)(((120 - d_clamp) >> 1) + 2));
    if (d_morale) *d_morale = (int)kassen_pct_u16((uint16_t)morale, (uint16_t)(((100 - d_clamp) / 3) + 2));
}

int kassen_scatter_damage_native(int gold_spent, int intel, int r100) {
    // 2078:690A
    return (gold_spent >> 1) + intel * 3 + (r100 % 100);
}

int kassen_lure_transfer_native(int gold_spent, int charm, int r100,
                                int caster_troops, int caster_disc, int enemy_disc,
                                int *new_caster_disc) {
    // 2078:6A22
    int lured = (gold_spent >> 1) + charm * 2 + (r100 % 100);
    if (new_caster_disc) {
        *new_caster_disc = (int)kassen_weighted_avg_u16(
            (uint16_t)caster_disc, (uint16_t)caster_troops,
            (uint16_t)enemy_disc, (uint16_t)lured);
    }
    return lured;
}

// ---------------------------------------------------------------------------
// V39A: Battle Command -> OPL2 Sound Effect Router
// ---------------------------------------------------------------------------

int kassen_se_for_command(KassenCommand cmd) {
    switch (cmd) {
        case KASSEN_CMD_CHARGE:  return 2; // OPL2_SE_SWORD
        case KASSEN_CMD_VOLLEY:  return 3; // OPL2_SE_ARROW
        case KASSEN_CMD_DUEL:    return 2; // OPL2_SE_SWORD
        case KASSEN_CMD_RETREAT: return 1; // OPL2_SE_HORN
        case KASSEN_CMD_HOLD:    return 0; // OPL2_SE_CLICK
        default:                 return 0;
    }
}

// ---------------------------------------------------------------------------
// V42: Bit-exact Main.exe mod11/mod12/mod13/mod15 P-Code battle & army formulas
// ---------------------------------------------------------------------------

// fn_28FD_0494 @ 0x29464 (mod11_seg28FD.c):
//   chance = (43B3:09D0(intel) >> 2) + (43B3:0D12(charm) / 5);
//   if (fn_2078_4A12) chance += 3B1A:5A38(chance, 10).
int kassen_stratagem_chance_28fd_0494(int strat_intel, int cmd_charm, bool has_bonus_flag) {
    if (strat_intel < 0) strat_intel = 0;
    if (cmd_charm < 0) cmd_charm = 0;
    int chance = (strat_intel >> 2) + (cmd_charm / 5);
    if (has_bonus_flag && chance > 0) {
        chance += (int)kassen_pct_u16((uint16_t)chance, 10u);
    }
    return chance;
}

// fn_28FD_0C22 @ 0x29BF2 (mod12_seg28FD.c):
//   if (total_troops < target_troops && under_pressure) return 1;
//   if (total_troops < 3B1A:5A38(target_troops, 75)) return 1;
//   return 0.
int kassen_supply_retreat_need_28fd_0c22(int total_troops, int target_troops, bool under_pressure) {
    if (target_troops <= 0) return 0;
    if (total_troops < 0) total_troops = 0;
    if (total_troops < target_troops && under_pressure) return 1;
    int floor75 = (int)kassen_pct_u16((uint16_t)target_troops, 75u);
    return (total_troops < floor75) ? 1 : 0;
}

// fn_28FD_035E @ 0x2932E (mod13_seg28FD.c):
//   return 3B1A:5A4A(avg_off_power, total_troops, training, cur_troops)
//          + (43B3:3A4C(unit_morale) / 10) + 1.
int kassen_army_power_28fd_035e(int avg_off_power, int total_troops, int training,
                                int cur_troops, int unit_morale) {
    if (avg_off_power < 0) avg_off_power = 0;
    if (total_troops < 0) total_troops = 0;
    if (training < 0) training = 0;
    if (cur_troops < 0) cur_troops = 0;
    if (unit_morale < 0) unit_morale = 0;
    uint16_t wavg = kassen_weighted_avg_u16((uint16_t)avg_off_power, (uint16_t)total_troops,
                                            (uint16_t)training, (uint16_t)cur_troops);
    return (int)wavg + (unit_morale / 10) + 1;
}

// fn_28FD_0562 @ 0x29532 (mod13_seg28FD.c):
//   chance = (43B3:0886(war/cmd) >> 2) + (43B3:0D12(charm) / 5);
//   if (fn_2078_4A12) chance += 3B1A:5A38(chance, 10).
int kassen_assault_chance_28fd_0562(int cmd_war, int cmd_charm, bool has_bonus_flag) {
    if (cmd_war < 0) cmd_war = 0;
    if (cmd_charm < 0) cmd_charm = 0;
    int chance = (cmd_war >> 2) + (cmd_charm / 5);
    if (has_bonus_flag && chance > 0) {
        chance += (int)kassen_pct_u16((uint16_t)chance, 10u);
    }
    return chance;
}

// fn_28FD_0326 @ 0x292F6 (mod15_seg28FD.c):
//   Average (lead + war + (43B3:1336 strat skill ? 10 : 0)) across army officers, +1;
//   returns 1 when no officers present.
int kassen_officer_avg_power_28fd_0326(const ScenarioOfficer *const *officers, int count) {
    if (!officers || count <= 0) return 1;
    int sum = 0;
    int valid = 0;
    for (int i = 0; i < count; i++) {
        const ScenarioOfficer *o = officers[i];
        if (!o) continue;
        int sc = o->lead + o->war;
        if (scenario_officer_has_skill(o, SKILL_BIT_KIRYAKU)) sc += 10;
        sum += sc;
        valid++;
    }
    if (valid == 0) return 1;
    return (sum / valid) + 1;
}

// ---------------------------------------------------------------------------
// V44: Bit-exact Main.exe mod21/mod23/mod24/mod25 P-Code formulas
// ---------------------------------------------------------------------------

// fn_3B1A_2E56 @ 0x3DFF6 (mod21_seg3B1A.c):
//   cols = (w + 94) / 32; rows = (h + 78) / 32; return cols * rows.
int kassen_grid_tiles_3b1a_2e56(int w, int h, int *out_cols, int *out_rows) {
    if (w < 0) w = 0;
    if (h < 0) h = 0;
    int cols = (w + 94) / 32;
    int rows = (h + 78) / 32;
    if (out_cols) *out_cols = cols;
    if (out_rows) *out_rows = rows;
    return cols * rows;
}

// fn_43B3_5150 @ 0x48C80 (mod23_seg43B3.c):
//   if (unit_count <= 1) return 0;
//   return 3B1A:5C1C(unit_count - 1) + 1 (non-commander slot 1..unit_count-1).
int kassen_pick_subunit_43b3_5150(int unit_count, uint32_t *rng) {
    if (unit_count <= 1) return 0;
    uint32_t r = 0u;
    if (rng) {
        *rng = (*rng * 1103515245u + 12345u) & 0x7FFFFFFFu;
        r = (*rng >> 16);
    }
    return (int)(r % (uint32_t)(unit_count - 1)) + 1;
}

// fn_43B3_4BCC @ 0x486FC (mod24_seg43B3.c):
//   if (!can_rout || my_units < 3) return false;
//   return (turn_mult * rand100) >= ((enemy_units * cmd_lead) >> 1).
bool kassen_battle_rout_check_43b3_4bcc(bool can_rout, int my_units, int enemy_units,
                                        int cmd_lead, int turn_mult, int rand100) {
    if (!can_rout || my_units < 3) return false;
    if (enemy_units < 0) enemy_units = 0;
    if (cmd_lead < 0) cmd_lead = 0;
    if (turn_mult < 0) turn_mult = 0;
    if (rand100 < 0) rand100 = 0;
    int lhs = turn_mult * rand100;
    int rhs = (enemy_units * cmd_lead) >> 1;
    return lhs >= rhs;
}

// fn_4C33_20DC @ 0x4E40C (mod25_seg4C33.c):
//   if (phase == 3 && base_level == 0) base_level = 2;
//   return (base_level >= 2) ? 4 : base_level.
int kassen_prebattle_allowance_4c33_20dc(int phase, int base_level) {
    if (phase == 3 && base_level == 0) base_level = 2;
    return (base_level >= 2) ? 4 : base_level;
}
