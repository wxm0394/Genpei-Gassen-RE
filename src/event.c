#include "event.h"

#include <stddef.h>
#include <string.h>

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
