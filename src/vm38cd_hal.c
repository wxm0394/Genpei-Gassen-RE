#include "vm38cd.h"
#include "hal_video.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * 1. Sndata.gp & Scenario <-> Real-Mode RAM / DGROUP Mapping
 * ============================================================================ */

static int clamp_i(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

bool vm38cd_map_sndata_file(Vm38cd *vm, const char *sndata_path, int scenario_idx) {
    if (!vm || !vm->ram || !sndata_path || scenario_idx < 0 || scenario_idx >= MAX_SCENARIOS) {
        return false;
    }

    FILE *f = fopen(sndata_path, "rb");
    if (!f) return false;
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return false;
    }
    long fsize = ftell(f);
    if (fsize < 41266 * 4) {
        fclose(f);
        return false;
    }
    rewind(f);

    uint8_t *raw = (uint8_t *)malloc((size_t)fsize);
    if (!raw) {
        fclose(f);
        return false;
    }
    if (fread(raw, 1, (size_t)fsize, f) != (size_t)fsize) {
        free(raw);
        fclose(f);
        return false;
    }
    fclose(f);

    size_t step = (size_t)fsize / 4u;
    size_t base = (size_t)scenario_idx * step;
    if (base + 0x7BEA > (size_t)fsize) {
        free(raw);
        return false;
    }

    /* 1. Officers[400] (71B each) -> 0x556F:0000 (0x556F0) */
    memcpy(vm->ram + ((uint32_t)VM38CD_OFFICER_SEG << 4),
           raw + base + 0x0024u,
           (size_t)VM38CD_MAX_OFFICERS * VM38CD_OFFICER_STRIDE);

    /* 2. Clans[16] (20B each) -> 0x5C5E:0000 (0x5C5E0) */
    memcpy(vm->ram + ((uint32_t)VM38CD_CLAN_SEG << 4),
           raw + base + 0x6F16u,
           (size_t)VM38CD_MAX_CLANS * VM38CD_CLAN_STRIDE);

    /* 3. Castles[39] (76B each) -> 0x5C72:0000 (0x5C720) */
    memcpy(vm->ram + ((uint32_t)VM38CD_CASTLE_SEG << 4),
           raw + base + 0x7056u,
           (size_t)VM38CD_MAX_CASTLES * VM38CD_CASTLE_STRIDE);

    /* 4. Zero-initialize live battle Units[81] at 0x5F81:0000 */
    memset(vm->ram + ((uint32_t)VM38CD_UNIT_SEG << 4),
           0,
           (size_t)VM38CD_MAX_UNITS * VM38CD_UNIT_STRIDE);

    /* 5. Map date & scenario header into DGROUP (DS = 0x619F) */
    uint16_t year = (uint16_t)raw[base] | ((uint16_t)raw[base + 1] << 8);
    uint8_t month = raw[base + 2];
    vm38cd_wr8(vm, vm->ds, VM38CD_DS_MONTH, month);
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_YEAR, year);
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_EVT_FLAGS, vm->event_flags);

    free(raw);
    vm->sndata_mapped = true;
    return true;
}

bool vm38cd_map_scenario(Vm38cd *vm, const Scenario *sc) {
    if (!vm || !vm->ram || !sc) return false;

    int noff = sc->num_officers;
    if (noff > VM38CD_MAX_OFFICERS) noff = VM38CD_MAX_OFFICERS;
    for (int i = 0; i < noff; i++) {
        const ScenarioOfficer *o = &sc->officers[i];
        uint16_t off = (uint16_t)((uint32_t)i * VM38CD_OFFICER_STRIDE);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 32u), (uint8_t)clamp_i(o->age, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 49u), (uint8_t)clamp_i(o->lead, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 51u), (uint8_t)clamp_i(o->war, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 52u), (uint8_t)clamp_i(o->intel, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 53u), (uint8_t)clamp_i(o->fame, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 54u), (uint8_t)clamp_i(o->elegance, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 55u), (uint8_t)clamp_i(o->merit, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 56u), (uint8_t)clamp_i(o->loyalty, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 59u), (uint8_t)clamp_i(o->charm, 0, 255));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 60u), o->skill_bits);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 62u),
                    (o->faction_id >= 0) ? (uint16_t)o->faction_id : 0xFFFFu);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 64u),
                   (o->castle_id >= 0) ? (uint8_t)o->castle_id : 0xFFu);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 66u), (uint16_t)clamp_i(o->troops, 0, 65534));
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 68u), (uint8_t)clamp_i(o->stamina, 0, 100));
    }

    int ncas = sc->num_castles;
    if (ncas > VM38CD_MAX_CASTLES) ncas = VM38CD_MAX_CASTLES;
    for (int i = 0; i < ncas; i++) {
        const ScenarioCastle *c = &sc->castles[i];
        uint16_t off = (uint16_t)((uint32_t)i * VM38CD_CASTLE_STRIDE);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 32u), (uint16_t)c->lord_officer_id);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 38u), (uint16_t)c->circuit_id);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 40u),
                    (c->faction_id >= 0) ? (uint16_t)c->faction_id : 0xFFFFu);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 42u), (uint16_t)clamp_i(c->rice, 0, 65535));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 44u), (uint16_t)clamp_i(c->gold, 0, 65535));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 46u), (uint16_t)clamp_i(c->troops, 0, 999));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 48u), (uint16_t)clamp_i(c->training, 0, 100));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 50u), (uint16_t)clamp_i(c->defense, 0, 1000));
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 52u), (uint16_t)clamp_i(c->morale, 0, MAX_CASTLE_MORALE));
    }

    vm38cd_wr8(vm, vm->ds, VM38CD_DS_MONTH, (uint8_t)clamp_i(sc->month, 1, 12));
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_YEAR, (uint16_t)sc->year);
    vm->sndata_mapped = true;
    return true;
}

bool vm38cd_sync_scenario_from_ram(const Vm38cd *vm, Scenario *sc) {
    if (!vm || !vm->ram || !sc) return false;

    int noff = sc->num_officers;
    if (noff > VM38CD_MAX_OFFICERS) noff = VM38CD_MAX_OFFICERS;
    for (int i = 0; i < noff; i++) {
        ScenarioOfficer *o = &sc->officers[i];
        uint16_t off = (uint16_t)((uint32_t)i * VM38CD_OFFICER_STRIDE);
        o->age        = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 32u));
        o->lead       = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 49u));
        o->war        = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 51u));
        o->intel      = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 52u));
        o->fame       = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 53u));
        o->elegance   = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 54u));
        o->politics   = o->elegance;
        o->merit      = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 55u));
        o->loyalty    = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 56u));
        o->charm      = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 59u));
        o->skill_bits = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 60u));
        uint16_t fid  = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 62u));
        o->faction_id = (fid < 15u) ? (int)fid : -1;
        uint8_t cid   = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 64u));
        o->castle_id  = (cid < MAX_CASTLES) ? (int)cid : -1;
        uint16_t trp  = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 66u));
        o->troops     = (trp == 0xFFFFu) ? 0 : (int)trp;
        o->stamina    = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 68u));
    }

    int ncas = sc->num_castles;
    if (ncas > VM38CD_MAX_CASTLES) ncas = VM38CD_MAX_CASTLES;
    for (int i = 0; i < ncas; i++) {
        ScenarioCastle *c = &sc->castles[i];
        uint16_t off = (uint16_t)((uint32_t)i * VM38CD_CASTLE_STRIDE);
        c->lord_officer_id = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 32u));
        c->circuit_id      = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 38u));
        uint16_t fid       = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 40u));
        c->faction_id      = (fid < 15u) ? (int)fid : -1;
        c->rice            = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 42u));
        c->gold            = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 44u));
        c->troops          = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 46u));
        c->training        = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 48u));
        c->defense         = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 50u));
        c->morale          = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 52u));
    }

    uint16_t yr = vm38cd_rd16(vm, vm->ds, VM38CD_DS_YEAR);
    uint8_t mo  = vm38cd_rd8(vm, vm->ds, VM38CD_DS_MONTH);
    if (yr >= 1100u && yr <= 1300u) sc->year = (int)yr;
    if (mo >= 1u && mo <= 12u) sc->month = (int)mo;
    return true;
}

bool vm38cd_set_unit(Vm38cd *vm,
                     int unit_id,
                     uint16_t officer_id,
                     uint16_t faction_id,
                     uint16_t troops,
                     uint16_t morale,
                     uint16_t flags) {
    if (!vm || !vm->ram || unit_id < 0 || unit_id >= VM38CD_MAX_UNITS) return false;
    uint16_t off = (uint16_t)((uint32_t)unit_id * VM38CD_UNIT_STRIDE);
    vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x00u), flags);
    vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x04u), faction_id);
    vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x08u), officer_id);
    vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x0Eu), troops);
    vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x10u), morale);
    return true;
}

void vm38cd_castle_set_gold(Vm38cd *vm, int castle_id, int value) {
    if (!vm || !vm->ram || castle_id < 0 || castle_id >= VM38CD_MAX_CASTLES) return;
    uint16_t off = (uint16_t)((uint32_t)castle_id * VM38CD_CASTLE_STRIDE);
    int rice = (int)vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 42u));
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 44u), (uint16_t)clamp_i(value, 0, rice));
}

void vm38cd_castle_set_troops(Vm38cd *vm, int castle_id, int value) {
    if (!vm || !vm->ram || castle_id < 0 || castle_id >= VM38CD_MAX_CASTLES) return;
    uint16_t off = (uint16_t)((uint32_t)castle_id * VM38CD_CASTLE_STRIDE);
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 46u), (uint16_t)clamp_i(value, 0, 999));
}

void vm38cd_castle_set_training(Vm38cd *vm, int castle_id, int value) {
    if (!vm || !vm->ram || castle_id < 0 || castle_id >= VM38CD_MAX_CASTLES) return;
    uint16_t off = (uint16_t)((uint32_t)castle_id * VM38CD_CASTLE_STRIDE);
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 48u), (uint16_t)clamp_i(value, 0, 100));
}

void vm38cd_castle_set_morale(Vm38cd *vm, int castle_id, int value) {
    if (!vm || !vm->ram || castle_id < 0 || castle_id >= VM38CD_MAX_CASTLES) return;
    uint16_t off = (uint16_t)((uint32_t)castle_id * VM38CD_CASTLE_STRIDE);
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 52u), (uint16_t)clamp_i(value, 0, MAX_CASTLE_MORALE));
}

/* ============================================================================
 * 2. Verified 43B3:* & 3B1A:* Real-Mode RAM Data & Math Thunks
 * ============================================================================ */

static uint16_t vm_rand15(Vm38cd *vm) {
    if (vm->rng_state == 0u) vm->rng_state = 0x11800901u;
    vm->rng_state = vm->rng_state * 214013u + 2531011u;
    return (uint16_t)((vm->rng_state >> 16) & 0x7FFFu);
}

static inline uint16_t officer_off(uint16_t id) {
    uint16_t idx = (id < (uint16_t)VM38CD_MAX_OFFICERS) ? id : 3u;
    return (uint16_t)(idx * VM38CD_OFFICER_STRIDE);
}

static inline uint16_t clan_off(uint16_t id) {
    uint16_t idx = (id < (uint16_t)VM38CD_MAX_CLANS) ? id : 0u;
    return (uint16_t)(idx * VM38CD_CLAN_STRIDE);
}

static inline uint16_t castle_off(uint16_t id) {
    uint16_t idx = (id < (uint16_t)VM38CD_MAX_CASTLES) ? id : 0u;
    return (uint16_t)(idx * VM38CD_CASTLE_STRIDE);
}

static inline uint16_t unit_off(uint16_t id) {
    uint16_t idx = (id < (uint16_t)VM38CD_MAX_UNITS) ? id : 0u;
    return (uint16_t)(idx * VM38CD_UNIT_STRIDE);
}

/* --- Officer getters (0x556F:0000) --- */
static Vm38cdStatus th_3b1a_703a_off_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    *r = ((uint32_t)VM38CD_OFFICER_SEG << 16) | off;
    return VM38CD_OK;
}

static Vm38cdStatus th_off_byte_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    *r = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + fld));
    return VM38CD_OK;
}

static Vm38cdStatus th_off_word_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    *r = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + fld));
    return VM38CD_OK;
}

/* --- Clan getters (0x5C5E:0000) --- */
static Vm38cdStatus th_43b3_16aa_clan_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    *r = ((uint32_t)VM38CD_CLAN_SEG << 16) | off;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_170e_clan_w0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0xFFFFu; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, clan_off(id));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_19d6_diplomacy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t c0 = (n > 0 && a[0] < 16u) ? a[0] : 0u;
    uint16_t c1 = (n > 1 && a[1] < 16u) ? a[1] : 0u;
    *r = (c0 == c1) ? 100u : 50u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1c2a_clan_flag(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    *r = vm38cd_rd8(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x10u)) & 1u;
    return VM38CD_OK;
}

/* --- Castle getters & setters (0x5C72:0000) --- */
static Vm38cdStatus th_43b3_1f4a_cas_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t off = castle_off(n ? a[0] : 0u);
    *r = ((uint32_t)VM38CD_CASTLE_SEG << 16) | off;
    return VM38CD_OK;
}

static Vm38cdStatus th_cas_word_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0xFFFFu; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(id) + fld));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_20c6_cas_conn(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id   = (n > 0) ? a[0] : 0xFFFFu;
    uint16_t slot = (n > 1) ? a[1] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_CASTLES || slot >= 7u) { *r = 0xFFFFu; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(id) + 18u + slot * 2u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_20f0_cas_adj(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t c0 = (n > 0) ? a[0] : 0xFFFFu;
    uint16_t c1 = (n > 1) ? a[1] : 0xFFFFu;
    if (c0 >= (uint16_t)VM38CD_MAX_CASTLES || c1 >= (uint16_t)VM38CD_MAX_CASTLES || c0 == c1) {
        *r = 0u;
        return VM38CD_OK;
    }
    uint16_t off = castle_off(c0);
    for (uint16_t s = 0; s < 7u; s++) {
        if (vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 18u + s * 2u)) == c1) {
            *r = 1u;
            return VM38CD_OK;
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_221e_cas_empty(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 1u; return VM38CD_OK; }
    uint16_t fid = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(id) + 0x28u));
    *r = (fid == 0xFFFFu) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_5362_set_gold(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_castle_set_gold(vm, (int)a[0], (int)a[1]);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_53e0_set_troops(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_castle_set_troops(vm, (int)a[0], (int)(int16_t)a[1]);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_5410_set_train(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_castle_set_training(vm, (int)a[0], (int)(int16_t)a[1]);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_5440_set_morale(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_castle_set_morale(vm, (int)a[0], (int)(int16_t)a[1]);
    *r = 0u;
    return VM38CD_OK;
}

/* --- Unit getters (0x5F81:0000) --- */
static Vm38cdStatus th_43b3_31fc_unit_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t off = unit_off(n ? a[0] : 0u);
    *r = ((uint32_t)VM38CD_UNIT_SEG << 16) | off;
    return VM38CD_OK;
}

static Vm38cdStatus th_unit_word_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    uint16_t off = unit_off(n ? a[0] : 0u);
    *r = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + fld));
    return VM38CD_OK;
}

/* --- 3B1A math, RNG & event flags --- */
static Vm38cdStatus th_3b1a_596e_min_u16(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t x = (n > 0) ? a[0] : 0u;
    uint16_t y = (n > 1) ? a[1] : 0u;
    *r = (y <= x) ? y : x;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5a4a_wavg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint32_t v1 = (n > 0) ? a[0] : 0u;
    uint32_t w1 = (n > 1) ? a[1] : 0u;
    uint32_t v2 = (n > 2) ? a[2] : 0u;
    uint32_t w2 = (n > 3) ? a[3] : 0u;
    uint32_t ws = w1 + w2;
    *r = (ws == 0u) ? 0u : (((v1 * w1 + v2 * w2) / ws) & 0xFFFFu);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5af8_sat_add(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint32_t x = (n > 0) ? a[0] : 0u;
    uint32_t y = (n > 1) ? a[1] : 0u;
    uint32_t cap = (n > 2) ? a[2] : 0xFFFFu;
    uint32_t s = x + y;
    *r = (s > cap) ? cap : s;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5b0c_sat_sub(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t x = (n > 0) ? a[0] : 0u;
    uint16_t y = (n > 1) ? a[1] : 0u;
    *r = (x > y) ? (uint32_t)(x - y) : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5bc8_ratio(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint32_t my = (n > 0) ? a[0] : 0u;
    uint32_t en = (n > 1) ? a[1] : 0u;
    if (my == 0u && en == 0u) { *r = 50u; return VM38CD_OK; }
    uint32_t tot = my + en;
    if (tot > 0xFFFFu) tot = 0xFFFFu;
    *r = ((my * 100u) / tot) & 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5c1c_rand_tri(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t mod = (n > 0) ? a[0] : 0u;
    if (mod == 0u) { *r = 0u; return VM38CD_OK; }
    uint32_t sum = (uint32_t)vm_rand15(vm) + (uint32_t)vm_rand15(vm);
    *r = sum % mod;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5c02_roll_pct(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pct = (n > 0) ? a[0] : 0u;
    uint32_t roll = ((uint32_t)vm_rand15(vm) + (uint32_t)vm_rand15(vm)) % 100u;
    *r = (roll < pct) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5cac_evt_flag(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t mask = (n > 0) ? a[0] : 0u;
    uint16_t cur = vm38cd_rd16(vm, vm->ds, VM38CD_DS_EVT_FLAGS) | vm->event_flags;
    *r = ((cur & mask) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_0072_id(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 0) ? a[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_007c_pair(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t ptr = (n > 0) ? a[0] : 0u;
    uint16_t v2  = (n > 1) ? a[1] : 0u;
    uint16_t v1  = (n > 2) ? a[2] : 0u;
    vm38cd_wr16(vm, vm->ds, ptr, v1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + 2u), v2);
    *r = ptr;
    return VM38CD_OK;
}

void vm38cd_register_data_thunks(Vm38cd *vm) {
    if (!vm) return;
    vm38cd_register_default_natives(vm);

    /* Officer accessors (0x556F) */
    vm38cd_register_native(vm, 0x3B1Au, 0x703Au, th_3b1a_703a_off_ptr, 1, VM38CD_RET_L32, "off_ptr", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x729Au, th_off_word_fld,      1, VM38CD_RET_W16, "off_1a", (void *)(uintptr_t)0x1Au);
    vm38cd_register_native(vm, 0x3B1Au, 0x72B0u, th_off_word_fld,      1, VM38CD_RET_W16, "off_1c", (void *)(uintptr_t)0x1Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x07D8u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_lead", (void *)(uintptr_t)0x31u);
    vm38cd_register_native(vm, 0x43B3u, 0x0886u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_cmd",  (void *)(uintptr_t)0x32u);
    vm38cd_register_native(vm, 0x43B3u, 0x09D0u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_intel",(void *)(uintptr_t)0x34u);
    vm38cd_register_native(vm, 0x43B3u, 0x0B08u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_eleg", (void *)(uintptr_t)0x36u);
    vm38cd_register_native(vm, 0x43B3u, 0x0BB6u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_merit",(void *)(uintptr_t)0x37u);
    vm38cd_register_native(vm, 0x43B3u, 0x0D12u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_tact", (void *)(uintptr_t)0x39u);
    vm38cd_register_native(vm, 0x43B3u, 0x1092u, th_off_word_fld,      1, VM38CD_RET_W16, "off_skl",  (void *)(uintptr_t)0x3Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x10D2u, th_off_word_fld,      1, VM38CD_RET_W16, "off_fac",  (void *)(uintptr_t)0x3Eu);

    /* Clan accessors (0x5C5E) */
    vm38cd_register_native(vm, 0x43B3u, 0x16AAu, th_43b3_16aa_clan_ptr,  1, VM38CD_RET_L32, "clan_ptr", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x170Eu, th_43b3_170e_clan_w0,   1, VM38CD_RET_W16, "clan_w0",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x19D6u, th_43b3_19d6_diplomacy, 2, VM38CD_RET_W16, "clan_dip", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1C2Au, th_43b3_1c2a_clan_flag, 1, VM38CD_RET_W16, "clan_flg", NULL);

    /* Castle accessors & setters (0x5C72) */
    vm38cd_register_native(vm, 0x43B3u, 0x1F4Au, th_43b3_1f4a_cas_ptr,  1, VM38CD_RET_L32, "cas_ptr",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x20C6u, th_43b3_20c6_cas_conn, 2, VM38CD_RET_W16, "cas_conn", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x20F0u, th_43b3_20f0_cas_adj,  2, VM38CD_RET_W16, "cas_adj",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2192u, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_circ", (void *)(uintptr_t)0x26u);
    vm38cd_register_native(vm, 0x43B3u, 0x21A8u, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_fac",  (void *)(uintptr_t)0x28u);
    vm38cd_register_native(vm, 0x43B3u, 0x221Eu, th_43b3_221e_cas_empty,1, VM38CD_RET_W16, "cas_emp",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2238u, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_fac2", (void *)(uintptr_t)0x28u);
    vm38cd_register_native(vm, 0x43B3u, 0x238Au, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_22",   (void *)(uintptr_t)0x22u);
    vm38cd_register_native(vm, 0x43B3u, 0x23CCu, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_24",   (void *)(uintptr_t)0x24u);
    vm38cd_register_native(vm, 0x43B3u, 0x2814u, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_3a",   (void *)(uintptr_t)0x3Au);
    vm38cd_register_native(vm, 0x43B3u, 0x2B2Cu, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_42",   (void *)(uintptr_t)0x42u);
    vm38cd_register_native(vm, 0x43B3u, 0x5362u, th_43b3_5362_set_gold,  2, VM38CD_RET_VOID, "cas_set_gold", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x53E0u, th_43b3_53e0_set_troops,2, VM38CD_RET_VOID, "cas_set_trp",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5410u, th_43b3_5410_set_train, 2, VM38CD_RET_VOID, "cas_set_trn",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5440u, th_43b3_5440_set_morale,2, VM38CD_RET_VOID, "cas_set_mor",  NULL);

    /* Unit accessors (0x5F81) */
    vm38cd_register_native(vm, 0x43B3u, 0x31FCu, th_43b3_31fc_unit_ptr, 1, VM38CD_RET_L32, "unit_ptr", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x34ECu, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_flg", (void *)(uintptr_t)0x00u);
    vm38cd_register_native(vm, 0x43B3u, 0x3572u, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_fac", (void *)(uintptr_t)0x04u);
    vm38cd_register_native(vm, 0x43B3u, 0x35E4u, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_off", (void *)(uintptr_t)0x08u);
    vm38cd_register_native(vm, 0x43B3u, 0x35FAu, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_oid", (void *)(uintptr_t)0x08u);
    vm38cd_register_native(vm, 0x43B3u, 0x3840u, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_trp", (void *)(uintptr_t)0x0Eu);
    vm38cd_register_native(vm, 0x43B3u, 0x397Eu, th_unit_word_fld,      1, VM38CD_RET_W16, "unit_mor", (void *)(uintptr_t)0x10u);

    /* 3B1A math, RNG & event flags */
    vm38cd_register_native(vm, 0x3B1Au, 0x596Eu, th_3b1a_596e_min_u16,  2, VM38CD_RET_W16, "min_u16",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5A4Au, th_3b1a_5a4a_wavg,     4, VM38CD_RET_W16, "wavg_u16", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5AF8u, th_3b1a_5af8_sat_add,  3, VM38CD_RET_W16, "sat_add",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5B0Cu, th_3b1a_5b0c_sat_sub,  2, VM38CD_RET_W16, "sat_sub",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5BC8u, th_3b1a_5bc8_ratio,    2, VM38CD_RET_W16, "ai_ratio", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5C02u, th_3b1a_5c02_roll_pct, 1, VM38CD_RET_W16, "roll_pct", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5C1Cu, th_3b1a_5c1c_rand_tri, 1, VM38CD_RET_W16, "rand_tri", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5CACu, th_3b1a_5cac_evt_flag, 1, VM38CD_RET_W16, "evt_flag", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x0072u, th_3b1a_0072_id,       1, VM38CD_RET_W16, "id_u16",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x007Cu, th_3b1a_007c_pair,     3, VM38CD_RET_W16, "wr_pair",  NULL);
}

/* ============================================================================
 * 3. PC-98 Host HAL Thunk Bridge (hal_video / input / fmdrv)
 * ============================================================================ */

void vm38cd_attach_hal(Vm38cd *vm, const Vm38cdHal *hal) {
    if (!vm) return;
    if (hal) {
        vm->hal = *hal;
    } else {
        memset(&vm->hal, 0, sizeof(vm->hal));
    }
}

bool vm38cd_hal_push_key(Vm38cd *vm, uint16_t key_code) {
    if (!vm) return false;
    int next_tail = (vm->key_tail + 1) % VM38CD_KEY_QUEUE_CAP;
    if (next_tail == vm->key_head) return false;
    vm->key_queue[vm->key_tail] = key_code;
    vm->key_tail = next_tail;
    return true;
}

static uint16_t vm38cd_hal_pop_key(Vm38cd *vm) {
    if (vm->key_head != vm->key_tail) {
        uint16_t k = vm->key_queue[vm->key_head];
        vm->key_head = (vm->key_head + 1) % VM38CD_KEY_QUEUE_CAP;
        return k;
    }
    if (vm->hal.input) {
        input_poll(vm->hal.input);
        if (vm->hal.input->quit) return 0x001Bu; /* ESC */
        if (vm->hal.input->lbutton_pressed) return 0x000Du; /* CR */
        if (vm->hal.input->rbutton_pressed) return 0x001Bu; /* ESC */
    }
    return 0u;
}

/* 1055:0E06 -> PC-98 display flush / present */
static Vm38cdStatus th_hal_video_present(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled) {
        hal_video_present();
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 3B1A:71C2 -> PC-98 text / dialog draw */
static Vm38cdStatus th_hal_video_text(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled && n > 0 && a[0] >= 0x0100u && a[0] < 0xF800u) {
        char buf[64];
        size_t len = 0;
        while (len + 1u < sizeof(buf)) {
            uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + len));
            if (ch == 0u) break;
            buf[len++] = (char)ch;
        }
        buf[len] = '\0';
        if (len > 0u) {
            hal_video_draw_text_sjis(32, 300, buf, 7);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 3B1A:7F9A -> PC-98 UI frame/clear */
static Vm38cdStatus th_hal_video_ui(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled) {
        uint8_t col = (n > 0) ? (uint8_t)(a[0] & 0x0Fu) : 0u;
        hal_video_fill_rect(24, 272, 592, 104, col);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 1055:0E28 -> PC-98 key / wait-tick input poll */
static Vm38cdStatus th_hal_input_poll(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_input_ops++;
    *r = vm38cd_hal_pop_key(vm);
    return VM38CD_OK;
}

/* 3B1A:1690 -> FMDRV status / OPL2 SE trigger */
static Vm38cdStatus th_hal_fmdrv_se(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_audio_ops++;
    uint16_t se_code = (n > 0) ? a[0] : 0u;
    vm->last_se_id = se_code;
    if (vm->hal.fmdrv && vm->hal.se_enabled) {
        Opl2SeId se = (Opl2SeId)(se_code % OPL2_SE_COUNT);
        fmdrv_play_se(vm->hal.fmdrv, se, true);
    }
    *r = 1u;
    return VM38CD_OK;
}

/* 3B1A:16B0 -> FMDRV BGM track command */
static Vm38cdStatus th_hal_fmdrv_bgm(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_audio_ops++;
    uint16_t trk = (n > 0) ? a[0] : 0u;
    vm->last_bgm_track = trk;
    if (vm->hal.fmdrv && vm->hal.se_enabled && trk > 0u) {
        fmdrv_play_se(vm->hal.fmdrv, OPL2_SE_FANFARE, true);
    }
    *r = 0u;
    return VM38CD_OK;
}

void vm38cd_register_hal_thunks(Vm38cd *vm) {
    if (!vm) return;
    vm38cd_register_native(vm, 0x1055u, 0x0E06u, th_hal_video_present, 1, VM38CD_RET_W16, "hal_video_present", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x71C2u, th_hal_video_text,    1, VM38CD_RET_W16, "hal_video_text",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7F9Au, th_hal_video_ui,      1, VM38CD_RET_W16, "hal_video_ui",      NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0E28u, th_hal_input_poll,    1, VM38CD_RET_W16, "hal_input_poll",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1690u, th_hal_fmdrv_se,      1, VM38CD_RET_W16, "hal_fmdrv_se",      NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x16B0u, th_hal_fmdrv_bgm,     1, VM38CD_RET_W16, "hal_fmdrv_bgm",     NULL);
}
