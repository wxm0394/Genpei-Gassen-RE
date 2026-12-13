#include "event.h"

#include <stddef.h>
#include <string.h>
#include <stdio.h>

// ---------------------------------------------------------------------------
// SJIS labels (PC-98 FONT.CHR has no usable lower-case ASCII)
// ---------------------------------------------------------------------------

#define SJIS_MINAMOTO_FLAG "\x8c\xb9\x8e\x81\x8b\x93\x95\xba"          // 源氏挙兵
#define SJIS_FUJIKAWA      "\x95\x78\x8e\x6d\x90\xec"            // 富士川
#define SJIS_KURIKARA      "\x8b\xe4\x97\x98\x89\xbe\x97\x85\x93\xbb"        // 倶利伽羅峠
#define SJIS_ICHINOTANI    "\x88\xea\x83\x6d\x92\x4a"            // 一ノ谷
#define SJIS_YASHIMA       "\x89\xae\x93\x87"              // 屋島
#define SJIS_DANNNOURA     "\x92\x64\x83\x6d\x89\x59"            // 壇ノ浦
#define SJIS_HIRAIZUMI     "\x95\xbd\x90\xf2"              // 平泉
#define SJIS_HEISHI_END    "\x95\xbd\x8e\x81\x96\xc5\x96\x53"          // 平氏滅亡

// V25: Main.exe @ 0x4a8d2..0x4a939 & 0x4ee57..0x4ee88 historical NPC/war events
#define SJIS_GOSHIRAKAWA   "\x8c\xe3\x94\x92\x89\xcd\x96\x40\x8d\x63"        // 後白河法皇
#define SJIS_KIYOMORI_END  "\x95\xbd\x90\xb4\x90\xb7\xe5\x49\x8b\x8e"        // 平清盛薨去
#define SJIS_KICHIIJI      "\x94\x92\x94\x8f\x8e\x71\x8b\x67\x8e\x9f"        // 白拍子吉次
#define SJIS_BIWAHOSHI     "\x94\xfa\x94\x69\x96\x40\x8e\x74"          // 琵琶法師

#define SJIS_KW_FLAG       "\x8b\x93\x95\xba"              // 挙兵
#define SJIS_KW_FUJIKAWA   SJIS_FUJIKAWA
#define SJIS_KW_KURIKARA   SJIS_KURIKARA
#define SJIS_KW_ICHINOTANI SJIS_ICHINOTANI
#define SJIS_KW_YASHIMA    SJIS_YASHIMA
#define SJIS_KW_DANNNOURA  SJIS_DANNNOURA
#define SJIS_KW_HIRAIZUMI  SJIS_HIRAIZUMI
#define SJIS_KW_HEISHI     SJIS_HEISHI_END
#define SJIS_KW_HOUO       "\x96\x40\x8d\x63"              // 法皇
#define SJIS_KW_KIYOMORI   "\x90\xb4\x90\xb7"              // 清盛
#define SJIS_KW_SHIRABYOSHI "\x94\x92\x94\x8f\x8e\x71"           // 白拍子
#define SJIS_KW_MUJOU      "\x96\xb3\x8f\xed"              // 無常

static const HistoricalEvent s_events[] = {
    // 1180/9  以仁王の令旨 -> 源頼朝挙兵 (伊豆)
    { 1180,  9,  0, -1, SJIS_MINAMOTO_FLAG, "MINAMOTO-UPRISING",   SJIS_KW_FLAG },
    // 1180/10 富士川の戦い (平維盛 vs 源頼朝)
    { 1180, 10,  1, -1, SJIS_FUJIKAWA,      "FUJIKAWA",            SJIS_KW_FUJIKAWA },
    // 1183/5  倶利伽羅峠の戦い (源義仲 vs 平維盛)
    { 1183,  5,  2, -1, SJIS_KURIKARA,      "KURIKARA",            SJIS_KW_KURIKARA },
    // 1184/2  一ノ谷の戦い (源義経の鵯越)
    { 1184,  2,  3, -1, SJIS_ICHINOTANI,    "ICHINOTANI",          SJIS_KW_ICHINOTANI },
    // 1185/2  屋島の戦い (那須与一の扇)
    { 1185,  2,  4, -1, SJIS_YASHIMA,       "YASHIMA",             SJIS_KW_YASHIMA },
    // 1185/3  壇ノ浦の戦い (平氏滅亡)
    { 1185,  3,  5, -1, SJIS_DANNNOURA,     "DANNNOURA",           SJIS_KW_DANNNOURA },
    // 奥州平泉 (castle 38) 陥落 -> 奥州藤原氏滅亡
    {    0,  0,  6, 38, SJIS_HIRAIZUMI,     "HIRAIZUMI-FALLS",     SJIS_KW_HIRAIZUMI },
    // 屋島 (castle 6) 陥落 -> 平氏滅亡
    {    0,  0,  7,  6, SJIS_HEISHI_END,    "HEIKE-DESTROYED",     SJIS_KW_HEISHI },
    // V25: Main.exe historical NPC/court events (Mainevt.gp blocks 8..11)
    { 1181,  2,  8, -1, SJIS_GOSHIRAKAWA,   "GO-SHIRAKAWA-EDICT",  SJIS_KW_HOUO },
    { 1181,  3,  9, -1, SJIS_KIYOMORI_END,  "KIYOMORI-DEATH",      SJIS_KW_KIYOMORI },
    { 1182,  6, 10, -1, SJIS_KICHIIJI,      "KICHIIJI-SHIRABYOSHI",SJIS_KW_SHIRABYOSHI },
    { 1183,  7, 11, -1, SJIS_BIWAHOSHI,     "BIWA-HOSHI",          SJIS_KW_MUJOU },
};

#define EVENT_COUNT ((int)(sizeof(s_events) / sizeof(s_events[0])))

int event_count(void) { return EVENT_COUNT; }

const HistoricalEvent *event_at(int index) {
    if (index < 0 || index >= EVENT_COUNT) return NULL;
    return &s_events[index];
}

int event_match_date(int year, int month) {
    for (int i = 0; i < EVENT_COUNT; i++) {
        const HistoricalEvent *e = &s_events[i];
        if (e->trigger_castle >= 0) continue;
        if (e->year == year && e->month == month) return i;
    }
    return -1;
}

int event_match_castle_fall(int castle_id) {
    if (castle_id < 0) return -1;
    for (int i = 0; i < EVENT_COUNT; i++) {
        if (s_events[i].trigger_castle == castle_id) return i;
    }
    return -1;
}

bool event_apply_effect(int event_index, Scenario *sc, int player_faction,
                        int *prestige_inout, EventEffectResult *out) {
    if (event_index < 0 || event_index >= EVENT_COUNT || !sc) return false;
    EventEffectResult res;
    memset(&res, 0, sizeof(res));

    switch (event_index) {
        case 0: // MINAMOTO-UPRISING
            res.d_morale = 6;
            res.d_prestige = 20;
            break;
        case 8: // GO-SHIRAKAWA-EDICT (Main.exe @ 0x4a924)
            res.d_morale = 8;
            res.d_prestige = 35;
            break;
        case 9: // KIYOMORI-DEATH
            res.d_morale = -8;
            break;
        case 10: // KICHIIJI-SHIRABYOSHI (Main.exe @ 0x4a8eb, 0x4ee65)
            res.d_gold = 400;
            res.d_morale = 5;
            break;
        case 11: // BIWA-HOSHI (Main.exe @ 0x4a907, 0x4ee7e)
            res.d_morale = 4;
            res.d_prestige = 25;
            break;
        default:
            res.d_morale = 4;
            res.d_prestige = 15;
            break;
    }

    if (prestige_inout && res.d_prestige != 0) {
        *prestige_inout += res.d_prestige;
        if (*prestige_inout < 0) *prestige_inout = 0;
    }

    for (int i = 0; i < sc->num_castles; i++) {
        ScenarioCastle *cs = &sc->castles[i];
        bool target_match = (event_index == 9)
            ? (cs->faction_id != player_faction)
            : (cs->faction_id == player_faction);
        if (!target_match) continue;

        int m = (int)cs->morale + res.d_morale;
        if (m < 0) m = 0;
        if (m > 100) m = 100;
        cs->morale = (uint16_t)m;

        if (res.d_gold > 0 && res.affected_castles == 0) {
            int g = (int)cs->gold + res.d_gold;
            if (g > 30000) g = 30000;
            cs->gold = (uint16_t)g;
        }
        res.affected_castles++;
    }

    if (out) *out = res;
    return true;
}


// ---------------------------------------------------------------------------
// V33: Exact Main.exe 38CD P-Code 9-bit Historical Event Triggers
//      (decompiled from 18A6:4478..18A6:4E49 via tools/vm38cd_disasm.py)
// ---------------------------------------------------------------------------

static bool evt_date_in_range(int y, int m, int y1, int m1, int y2, int m2) {
    int cur = y * 12 + m;
    return cur >= (y1 * 12 + m1) && cur <= (y2 * 12 + m2);
}

static uint32_t evt_lcg(uint32_t *rng) {
    if (!rng) return 0;
    *rng = (*rng * 1103515245u + 12345u);
    return (*rng >> 16) & 0x7FFFu;
}

uint16_t event_check_strategic_pcode(const Scenario *sc, int scenario_idx,
                                     int year, int month, int rel_genpei,
                                     uint16_t *fired_mask) {
    if (!sc || !fired_mask) return 0;
    uint16_t mask = *fired_mask;

    // Bit 0x0001 (18A6:4478): Scenario 0, 1180/11..1181/06, #78 Hidehira & #0 Yoritomo alive
    if (!(mask & EVT_BIT_KISEGAWA) && scenario_idx == 0 &&
        evt_date_in_range(year, month, 1180, 11, 1181, 6) &&
        sc->num_officers > 78 &&
        sc->officers[78].is_active && sc->officers[0].is_active) {
        *fired_mask |= EVT_BIT_KISEGAWA;
        return EVT_BIT_KISEGAWA;
    }

    // Bit 0x0002 (18A6:45EC): Scenario 0, 1180/12..1300/12, #45 Kiyomori@16 & #0 Yoritomo@30, #17<50
    if (!(mask & EVT_BIT_RETURN_KYOTO) && scenario_idx == 0 &&
        evt_date_in_range(year, month, 1180, 12, 1300, 12) &&
        sc->num_officers > 45 && sc->num_castles > 30 &&
        sc->officers[45].is_active && sc->officers[0].is_active &&
        sc->officers[45].castle_id == 16 && sc->officers[0].castle_id == 30 &&
        sc->castles[16].faction_id == sc->officers[45].faction_id &&
        sc->castles[17].faction_id == sc->officers[45].faction_id &&
        sc->castles[17].defense < 50) {
        *fired_mask |= EVT_BIT_RETURN_KYOTO;
        return EVT_BIT_RETURN_KYOTO;
    }

    // Bit 0x0004 (18A6:46F0): Scenario 0, 1181/02..1300/12, #45 Kiyomori & #0 Yoritomo alive, rel<60
    if (!(mask & EVT_BIT_KIYOMORI_DEATH) && scenario_idx == 0 &&
        evt_date_in_range(year, month, 1181, 2, 1300, 12) &&
        sc->num_officers > 45 &&
        sc->officers[45].is_active && sc->officers[0].is_active &&
        rel_genpei < 60) {
        *fired_mask |= EVT_BIT_KIYOMORI_DEATH;
        return EVT_BIT_KIYOMORI_DEATH;
    }

    // Bit 0x0008 (18A6:4906): Scenario 1, 1183/08..1183/12, #20 Yoshinaka alive
    if (!(mask & EVT_BIT_YOSHINAKA_KYOTO) && scenario_idx == 1 &&
        evt_date_in_range(year, month, 1183, 8, 1183, 12) &&
        sc->num_officers > 20 && sc->officers[20].is_active) {
        *fired_mask |= EVT_BIT_YOSHINAKA_KYOTO;
        return EVT_BIT_YOSHINAKA_KYOTO;
    }

    return 0;
}

uint16_t event_check_battle_pcode(int atk_faction, int atk_officer_id,
                                  int atk_morale, int def_faction,
                                  int def_officer_stat, int def_morale,
                                  bool has_nasu_yoichi, bool has_asari_yoichi,
                                  uint16_t *fired_mask,
                                  int *d_atk_morale, int *d_def_morale,
                                  uint32_t *rng) {
    if (!fired_mask) return 0;
    if (d_atk_morale) *d_atk_morale = 0;
    if (d_def_morale) *d_def_morale = 0;
    uint16_t mask = *fired_mask;
    bool is_taira_def = (def_faction == 1);
    bool is_minamoto_atk = (atk_faction == 0 || atk_faction == 2 || atk_faction == 4);

    // Bit 0x0100 (18A6:4CF2): Yashima Fan (Yoshitsune #1 + Nasu Yoichi #40 vs Taira)
    if (!(mask & EVT_BIT_YASHIMA_FAN) && is_taira_def &&
        atk_officer_id == 1 && has_nasu_yoichi &&
        def_officer_stat >= 60 && atk_morale >= 50) {
        *fired_mask |= EVT_BIT_YASHIMA_FAN;
        if (d_atk_morale) *d_atk_morale = 100 - atk_morale; // sets morale to 100
        return EVT_BIT_YASHIMA_FAN;
    }

    // Bit 0x0200 (18A6:4DD2): Asari Yoichi Arrow (#98 + #10 present, #40 absent vs Taira)
    if (!(mask & EVT_BIT_ASARI_ARROW) && is_taira_def &&
        atk_officer_id == 98 && has_asari_yoichi && !has_nasu_yoichi &&
        def_officer_stat >= 60 && atk_morale >= 50) {
        *fired_mask |= EVT_BIT_ASARI_ARROW;
        bool ok = (evt_lcg(rng) % 100) < 70;
        if (d_atk_morale) *d_atk_morale = ok ? (100 - atk_morale) : -10;
        return EVT_BIT_ASARI_ARROW;
    }

    // Bit 0x0080 (18A6:4BBC): Ichinotani Hiyodorigoe (#1 Yoshitsune vs Taira)
    if (!(mask & EVT_BIT_ICHINOTANI) && is_taira_def &&
        atk_officer_id == 1 && def_morale < 60 && atk_morale >= 50) {
        *fired_mask |= EVT_BIT_ICHINOTANI;
        int drop = 40 + (int)(evt_lcg(rng) % 11u); // exact 40 + rand(11)
        if (d_def_morale) *d_def_morale = -drop;
        return EVT_BIT_ICHINOTANI;
    }

    // Bit 0x0040 (18A6:4B2C): Kurikara Fire Oxen (#20 Yoshinaka vs Taira)
    if (!(mask & EVT_BIT_KURIKARA) && is_taira_def &&
        atk_officer_id == 20 && def_morale < 60 && def_officer_stat < 70 &&
        atk_morale >= 50) {
        *fired_mask |= EVT_BIT_KURIKARA;
        if (d_def_morale) *d_def_morale = -30;
        return EVT_BIT_KURIKARA;
    }

    // Bit 0x0020 (18A6:4A8E): Fujikawa Waterbirds (Minamoto vs Taira)
    if (!(mask & EVT_BIT_FUJIKAWA) && is_minamoto_atk && is_taira_def &&
        def_morale < 60 && def_officer_stat < 70 && atk_morale >= 50) {
        *fired_mask |= EVT_BIT_FUJIKAWA;
        if (d_def_morale) *d_def_morale = -25;
        return EVT_BIT_FUJIKAWA;
    }

    return 0;
}

// ---------------------------------------------------------------------------
// V37C: Multi-Faction Historical Endings & Campaign Chronicle
// ---------------------------------------------------------------------------

void event_eval_ending_variant(const Scenario *sc, int winner_faction,
                               int start_year, int start_month,
                               int end_year, int end_month,
                               EndingEvaluation *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));

    switch (winner_faction) {
        case 0:  out->variant = ENDING_KAMAKURA_SHOGUNATE; break;
        case 1:  out->variant = ENDING_HEIKE_DYNASTY;      break;
        case 2:  out->variant = ENDING_ASAHI_SHOGUN;       break;
        case 3:  out->variant = ENDING_OSHU_GOLDEN;        break;
        default: out->variant = ENDING_UNIFIED_REALM;      break;
    }

    int months = (end_year - start_year) * 12 + (end_month - start_month);
    if (months < 1) months = 1;
    out->months_elapsed = months;

    int castles = 0;
    int alive_offs = 0;
    if (sc) {
        for (int i = 0; i < sc->num_castles; i++) {
            if (sc->castles[i].faction_id == winner_faction) castles++;
        }
        for (int i = 0; i < sc->num_officers; i++) {
            if (sc->officers[i].is_active &&
                sc->officers[i].status != OFFICER_STATUS_DEAD &&
                sc->officers[i].faction_id == winner_faction) {
                alive_offs++;
            }
        }
    }
    out->castles_held = castles;

    int speed_bonus = (months <= 24) ? 300
                    : (months <= 48) ? 200
                    : (months <= 72) ? 100 : 30;
    int off_bonus = alive_offs * 5;
    if (off_bonus > 150) off_bonus = 150;

    int score = 400 + castles * 8 + speed_bonus + off_bonus;
    if (score > 1000) score = 1000;
    if (score < 0) score = 0;
    out->score = score;

    if (score >= 850)      out->grade = 'S';
    else if (score >= 700) out->grade = 'A';
    else if (score >= 550) out->grade = 'B';
    else                   out->grade = 'C';
}

const char *event_ending_name(EndingVariant v) {
    switch (v) {
        case ENDING_KAMAKURA_SHOGUNATE: return "Kamakura";
        case ENDING_HEIKE_DYNASTY:      return "Heike";
        case ENDING_ASAHI_SHOGUN:       return "Asahi";
        case ENDING_OSHU_GOLDEN:        return "Oshu";
        default:                        return "Unified";
    }
}

const char *event_ending_sjis(EndingVariant v) {
    switch (v) {
        case ENDING_KAMAKURA_SHOGUNATE: return "\x8a\x99\x91\x71\x96\x8b\x95\x7b\x8a\x4a\x91\x6e"; // 鎌倉幕府開創
        case ENDING_HEIKE_DYNASTY:      return "\x95\xbd\x89\xc6\x89\x68\x89\xd8\x8d\xc4\x8b\xbb"; // 平家栄華再興
        case ENDING_ASAHI_SHOGUN:       return "\x92\xa9\x93\xfa\x8f\xab\x8c\x52\x93\xfc\x97\x8d"; // 朝日将軍入洛
        case ENDING_OSHU_GOLDEN:        return "\x89\x9c\x8f\x42\x89\xa9\x8b\xe0\x89\xa4\x8d\x91"; // 奥州黄金王国
        default:                        return "\x93\x56\x89\xba\x91\xd7\x95\xbd";                 // 天下泰平
    }
}

void event_chronicle_init(CampaignChronicle *c) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
}

bool event_chronicle_add(CampaignChronicle *c, int year, int month,
                         uint8_t kind, const char *text) {
    if (!c || !text || c->count >= CHRONICLE_MAX_ENTRIES) return false;
    ChronicleEntry *e = &c->entries[c->count++];
    e->year  = year;
    e->month = month;
    e->kind  = kind;
    snprintf(e->text, sizeof(e->text), "%s", text);
    return true;
}

// ---------------------------------------------------------------------------
// V39B: Campaign Chronicle Persistence
// ---------------------------------------------------------------------------

bool event_chronicle_save(const CampaignChronicle *c, const char *path) {
    if (!c || !path) return false;
    FILE *fp = fopen(path, "w");
    if (!fp) return false;
    for (int i = 0; i < c->count && i < CHRONICLE_MAX_ENTRIES; i++) {
        const ChronicleEntry *e = &c->entries[i];
        fprintf(fp, "%d %d %u %s\n", e->year, e->month, (unsigned)e->kind, e->text);
    }
    fclose(fp);
    return true;
}

bool event_chronicle_load(CampaignChronicle *c, const char *path) {
    if (!c || !path) return false;
    FILE *fp = fopen(path, "r");
    if (!fp) return false;
    event_chronicle_init(c);
    char line[160];
    while (fgets(line, sizeof(line), fp) && c->count < CHRONICLE_MAX_ENTRIES) {
        int y = 0, m = 0;
        unsigned k = 0;
        int n = 0;
        if (sscanf(line, "%d %d %u %n", &y, &m, &k, &n) >= 3 && n > 0) {
            char *txt = line + n;
            size_t len = strlen(txt);
            while (len > 0 && (txt[len - 1] == '\n' || txt[len - 1] == '\r')) {
                txt[--len] = '\0';
            }
            event_chronicle_add(c, y, m, (uint8_t)k, txt);
        }
    }
    fclose(fp);
    return true;
}

// ---------------------------------------------------------------------------
// V40B: Complete Message.gp Entry 4 Story Scene Table & Multi-Page Player
// ---------------------------------------------------------------------------

static const StorySceneDef k_story_scenes[STORY_SCENE_COUNT] = {
    { STORY_OPENING_S1_MINAMOTO,   0, 0,  0,   0,   4, -1,  0,  0,  0,  0, "S1 Opening: Minamoto Yoritomo" },
    { STORY_OPENING_S1_TAIRA,      0, 0, 45,   5,   9, -1,  0,  0,  0,  0, "S1 Opening: Taira Kiyomori" },
    { STORY_OPENING_S1_KISO,       0, 0, 20,  10,  14, -1,  0,  0,  0,  0, "S1 Opening: Kiso Yoshinaka" },
    { STORY_OPENING_S1_OSHU,       0, 0, 78,  15,  19, -1,  0,  0,  0,  0, "S1 Opening: Fujiwara Hidehira" },
    { STORY_OPENING_S2_MINAMOTO,   0, 1,  0,  20,  24, -1,  0,  0,  0,  0, "S2 Opening: Minamoto Yoritomo" },
    { STORY_OPENING_S2_TAIRA,      0, 1, 46,  25,  29, -1,  0,  0,  0,  0, "S2 Opening: Taira Munemori" },
    { STORY_OPENING_S2_KISO,       0, 1, 20,  30,  34, -1,  0,  0,  0,  0, "S2 Opening: Kiso Yoshinaka" },
    { STORY_OPENING_S2_OSHU,       0, 1, 78,  35,  39, -1,  0,  0,  0,  0, "S2 Opening: Fujiwara Hidehira" },
    { STORY_OPENING_S3_MINAMOTO,   0, 2,  0,  40,  44, -1,  0,  0,  0,  0, "S3 Opening: Minamoto Yoritomo" },
    { STORY_OPENING_S3_TAIRA,      0, 2, 46,  45,  49, -1,  0,  0,  0,  0, "S3 Opening: Taira Munemori" },
    { STORY_OPENING_S3_OSHU,       0, 2, 78,  50,  54, -1,  0,  0,  0,  0, "S3 Opening: Fujiwara Hidehira" },
    { STORY_OPENING_S4_MINAMOTO,   0, 3,  0,  55,  59, -1,  0,  0,  0,  0, "S4 Opening: Minamoto Yoritomo" },
    { STORY_OPENING_S4_YOSHITSUNE, 0, 3,  1,  60,  64, -1,  0,  0,  0,  0, "S4 Opening: Minamoto Yoshitsune" },
    { STORY_OPENING_S4_OSHU,       0, 3, 78,  65,  69, -1,  0,  0,  0,  0, "S4 Opening: Fujiwara Hidehira" },

    { STORY_EVT_KISEGAWA,        EVT_BIT_KISEGAWA,        1,  1,  70,  82,  -1,   0,   0,   0,   0, "Kisegawa Reunion" },
    { STORY_EVT_RETURN_KYOTO,    EVT_BIT_RETURN_KYOTO,    2, 45,  83,  87,  84,  85,  86,  87,  87, "Return Capital to Kyoto" },
    { STORY_EVT_KIYOMORI_DEATH,  EVT_BIT_KIYOMORI_DEATH,  4, 45,  88,  93,  -1,   0,   0,   0,   0, "Death of Taira Kiyomori" },
    { STORY_EVT_FUJIKAWA,        EVT_BIT_FUJIKAWA,        5,  0,  94,  98,  -1,   0,   0,   0,   0, "Battle of Fujikawa" },
    { STORY_EVT_KURIKARA,        EVT_BIT_KURIKARA,        6, 20,  99, 102,  -1,   0,   0,   0,   0, "Kurikara Fire Oxen" },
    { STORY_EVT_ICHINOTANI,      EVT_BIT_ICHINOTANI,      7,  1, 103, 105,  -1,   0,   0,   0,   0, "Ichinotani Hiyodorigoe" },
    { STORY_EVT_YASHIMA_FAN,     EVT_BIT_YASHIMA_FAN,     3, 40, 106, 114,  -1,   0,   0,   0,   0, "Yashima Fan (Nasu Yoichi)" },
    { STORY_EVT_ASARI_ARROW,     EVT_BIT_ASARI_ARROW,     3, 10, 115, 121,  -1,   0,   0,   0,   0, "Asari Yoichi Arrow" },
    { STORY_EVT_YOSHINAKA_KYOTO, EVT_BIT_YOSHINAKA_KYOTO, 2, 20, 122, 137, 130, 131, 134, 135, 137, "Yoshinaka Enters Kyoto" }
};

const StorySceneDef *story_scene_def(StorySceneId id) {
    if ((int)id < 0 || (int)id >= STORY_SCENE_COUNT) return NULL;
    return &k_story_scenes[id];
}

static void story_load_line(StoryPlayer *sp, const MessageFile *msgs) {
    if (!sp) return;
    char raw[512];
    size_t n = message_get_clean_text(msgs, 4, sp->cur_idx, raw, sizeof(raw));
    if (n == 0) {
        const StorySceneDef *def = story_scene_def(sp->scene_id);
        snprintf(sp->cur_text, sizeof(sp->cur_text), "%s", def ? def->title_ascii : "...");
    } else {
        message_format_tokens(raw, "", "", 4u, sp->cur_text, sizeof(sp->cur_text));
    }
    sp->total_chars  = (int)strlen(sp->cur_text);
    sp->reveal_chars = 0;
    const StorySceneDef *def = story_scene_def(sp->scene_id);
    sp->waiting_choice = (def && def->choice_idx >= 0 && sp->cur_idx == def->choice_idx);
}

bool story_player_start(StoryPlayer *sp, StorySceneId id, const MessageFile *msgs) {
    const StorySceneDef *def = story_scene_def(id);
    if (!sp || !def) return false;
    memset(sp, 0, sizeof(*sp));
    sp->active          = true;
    sp->scene_id        = id;
    sp->cur_idx         = def->start_idx;
    sp->end_idx         = def->end_idx;
    sp->page_num        = 1;
    sp->cg_block        = def->cg_block;
    sp->speaker_officer = def->speaker_officer;
    story_load_line(sp, msgs);
    return true;
}

bool story_player_start_for_event_bit(StoryPlayer *sp, uint16_t evt_bit, const MessageFile *msgs) {
    if (!sp || evt_bit == 0) return false;
    for (int i = 0; i < STORY_SCENE_COUNT; i++) {
        if (k_story_scenes[i].evt_bit == evt_bit) {
            return story_player_start(sp, (StorySceneId)i, msgs);
        }
    }
    return false;
}

bool story_player_start_opening(StoryPlayer *sp, int scenario_idx, int faction_id, const MessageFile *msgs) {
    StorySceneId id = STORY_OPENING_S1_MINAMOTO;
    if (scenario_idx == 0) {
        if (faction_id == 1) id = STORY_OPENING_S1_TAIRA;
        else if (faction_id == 2) id = STORY_OPENING_S1_KISO;
        else if (faction_id == 3) id = STORY_OPENING_S1_OSHU;
        else id = STORY_OPENING_S1_MINAMOTO;
    } else if (scenario_idx == 1) {
        if (faction_id == 1) id = STORY_OPENING_S2_TAIRA;
        else if (faction_id == 2) id = STORY_OPENING_S2_KISO;
        else if (faction_id == 3) id = STORY_OPENING_S2_OSHU;
        else id = STORY_OPENING_S2_MINAMOTO;
    } else if (scenario_idx == 2) {
        if (faction_id == 1) id = STORY_OPENING_S3_TAIRA;
        else if (faction_id == 3) id = STORY_OPENING_S3_OSHU;
        else id = STORY_OPENING_S3_MINAMOTO;
    } else {
        if (faction_id == 3) id = STORY_OPENING_S4_OSHU;
        else if (faction_id == 4) id = STORY_OPENING_S4_YOSHITSUNE;
        else id = STORY_OPENING_S4_MINAMOTO;
    }
    return story_player_start(sp, id, msgs);
}

void story_player_tick(StoryPlayer *sp, int msg_speed) {
    if (!sp || !sp->active) return;
    int step = (msg_speed == 0) ? 4 : (msg_speed == 2 ? 1 : 2);
    if (sp->reveal_chars < sp->total_chars) {
        sp->reveal_chars += step;
        // Keep Shift-JIS 2-byte lead/trail pairs intact
        if (sp->reveal_chars < sp->total_chars) {
            uint8_t prev = (uint8_t)sp->cur_text[sp->reveal_chars - 1];
            if ((prev >= 0x81 && prev <= 0x9F) || (prev >= 0xE0 && prev <= 0xFC)) {
                sp->reveal_chars++;
            }
        }
        if (sp->reveal_chars > sp->total_chars) sp->reveal_chars = sp->total_chars;
    }
}

bool story_player_advance(StoryPlayer *sp, const MessageFile *msgs, bool choice_yes) {
    if (!sp || !sp->active) return false;
    // First click while typewriter is still printing completes the current line
    if (sp->reveal_chars < sp->total_chars) {
        sp->reveal_chars = sp->total_chars;
        return true;
    }
    const StorySceneDef *def = story_scene_def(sp->scene_id);
    if (sp->waiting_choice && def) {
        sp->last_choice_yes = choice_yes;
        sp->waiting_choice  = false;
        if (choice_yes) {
            sp->cur_idx = def->yes_start;
            sp->end_idx = def->yes_end;
        } else {
            sp->cur_idx = def->no_start;
            sp->end_idx = def->no_end;
        }
        sp->page_num++;
        story_load_line(sp, msgs);
        return true;
    }
    if (sp->cur_idx >= sp->end_idx) {
        sp->active = false;
        return false;
    }
    sp->cur_idx++;
    sp->page_num++;
    story_load_line(sp, msgs);
    return true;
}

bool story_player_is_waiting_choice(const StoryPlayer *sp) {
    return (sp && sp->active && sp->waiting_choice && sp->reveal_chars >= sp->total_chars);
}
