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
    if (officer_id < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t ooff = (uint16_t)((uint32_t)officer_id * VM38CD_OFFICER_STRIDE);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x23u), 0xFFFFu);
    }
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

/* --- Additional verified 43B3:* & 28FD:* thunks (Wave 2) --- */
static Vm38cdStatus th_43b3_0a6c_off_fame(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    uint16_t v = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x35u));
    *r = (v > 100u) ? 100u : v;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_12ca_off_skill_chk(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    uint8_t flags = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x20u));
    *r = ((flags & 0x02u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1874_clan_ctrl(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_18a4_clan_is_player(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    uint16_t ctrl = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u));
    *r = (ctrl == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_18ba_clan_is_ai(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    uint16_t ctrl = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u));
    *r = (ctrl == 1u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1b90_clan_w0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x0Eu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2746_cas_sub36(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = castle_off(a[0]);
        uint16_t cur = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x36u));
        uint16_t sub = a[1];
        uint16_t nxt = (cur > sub) ? (uint16_t)(cur - sub) : 0u;
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x36u), nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3856_unit_set_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t off = unit_off(a[0]);
        uint16_t trp = (a[1] > 0x4E20u) ? 0x4E20u : a[1];
        if (trp == 0u) {
            vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x10u), 0u);
        }
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(off + 0x0Eu), trp);
    }
    *r = 0u;
    return VM38CD_OK;
}

static uint16_t vm38cd_unit_total_off_trp(const Vm38cd *vm, uint16_t uid) {
    uint16_t si = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x08u));
    uint32_t total = 0u;
    for (int guard = 0; guard < 16 && si < (uint16_t)VM38CD_MAX_OFFICERS; guard++) {
        uint16_t ooff = officer_off(si);
        uint16_t trp = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x2Bu));
        total += trp;
        if (total > 0xFFFFu) total = 0xFFFFu;
        uint16_t nxt = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x23u));
        if (nxt == si || nxt >= (uint16_t)VM38CD_MAX_OFFICERS) break;
        si = nxt;
    }
    if (total == 0u) {
        total = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x0Eu));
    }
    return (uint16_t)total;
}

static Vm38cdStatus th_43b3_38ea_unit_tot_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    *r = vm38cd_unit_total_off_trp(vm, n ? a[0] : 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_392e_unit_sub_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t uid = a[0];
        uint16_t loss = a[1];
        uint16_t total = vm38cd_unit_total_off_trp(vm, uid);
        if (total > 0u) {
            uint16_t si = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x08u));
            for (int guard = 0; guard < 16 && si < (uint16_t)VM38CD_MAX_OFFICERS; guard++) {
                uint16_t ooff = officer_off(si);
                uint16_t trp = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x2Bu));
                uint16_t share = (uint16_t)(((uint32_t)trp * (uint32_t)loss) / (uint32_t)total);
                uint16_t nxt_trp = (trp > share) ? (uint16_t)(trp - share) : 0u;
                vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x2Bu), nxt_trp);
                uint16_t nxt = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x23u));
                if (nxt == si || nxt >= (uint16_t)VM38CD_MAX_OFFICERS) break;
                si = nxt;
            }
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_6122_msg_fmt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_6178_msg_ds(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled && n >= 2 && a[1] >= 0x0100u && a[1] < 0xF800u) {
        char buf[64];
        size_t len = 0;
        while (len + 1u < sizeof(buf)) {
            uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[1] + len));
            if (ch == 0u) break;
            buf[len++] = (char)ch;
        }
        buf[len] = '\0';
        if (len > 0u) hal_video_draw_text_sjis(32, 300, buf, 7);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_6cfa_off_train_boost(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t ooff = officer_off(a[0]);
        uint8_t cur = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x42u));
        uint16_t add_stat = (uint16_t)((((uint32_t)vm_rand15(vm) + (uint32_t)vm_rand15(vm)) % 0x0Bu) + 0x0Au);
        uint16_t nxt = (uint16_t)cur + add_stat;
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x42u), (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave 3: remaining 43B3 / 3B1A / 544F / 18A6 / 28FD native thunks --- */
static Vm38cdStatus th_3b1a_750a_off_next(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0xFFFFu; return VM38CD_OK; }
    uint16_t nxt = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x23u));
    if (nxt == id || nxt >= (uint16_t)VM38CD_MAX_OFFICERS) nxt = 0xFFFFu;
    *r = nxt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1336_off_strat_chk(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    uint8_t flags = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x20u));
    *r = ((flags & 0x04u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0264_off_w29(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    *r = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x29u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1bea_clan_sub0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CLANS) {
        uint16_t off = clan_off(a[0]);
        uint16_t cur = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x0Eu));
        uint16_t nxt = (cur > a[1]) ? (uint16_t)(cur - a[1]) : 0u;
        vm38cd_wr16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x0Eu), nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_31ac_find_capital(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    for (uint16_t cid = 0; cid < (uint16_t)VM38CD_MAX_CASTLES; cid++) {
        uint8_t flg = vm38cd_rd8(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x48u));
        if ((flg & 0x02u) != 0u) {
            *r = cid;
            return VM38CD_OK;
        }
    }
    *r = 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus th_544f_0290_fmemmove(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 5 && vm->ram) {
        uint32_t src_lin = ((uint32_t)a[1] << 4) + (uint32_t)a[0];
        uint32_t dst_lin = ((uint32_t)a[3] << 4) + (uint32_t)a[2];
        uint32_t cnt = (uint32_t)a[4];
        if (src_lin + cnt <= VM38CD_RAM_SIZE && dst_lin + cnt <= VM38CD_RAM_SIZE && cnt > 0u) {
            memmove(vm->ram + dst_lin, vm->ram + src_lin, cnt);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_2850_tile_sum(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    *r = (id < 0x100u) ? 0u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_6560_filter_officers(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    /* Headless castle officer filter: returns 0 candidates when UI picker is inactive */
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave 4: 3B1A:5586/4DA8, 1055:4312, 43B3:3D68 --- */
static Vm38cdStatus th_3b1a_5586_strbuf_set(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x18u), a[1]);
        if (a[1] != 0u) {
            vm38cd_wr8(vm, vm->ds, a[1], 0u);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_4da8_vsprintf(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_4312_in_bounds(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    int16_t x = (n > 0) ? (int16_t)a[0] : 0;
    *r = (x >= 0x10 && x < 0x21F) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3d68_unit_pos(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t out_ptr = (n > 0) ? a[0] : 0u;
    if (out_ptr != 0u) {
        vm38cd_wr16(vm, vm->ds, out_ptr, 0x00A0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(out_ptr + 2u), 0x0080u);
    }
    *r = out_ptr;
    return VM38CD_OK;
}

/* --- Wave 5: 3B1A:* C++ UI CRect/CWindow constructors --- */
static Vm38cdStatus th_3b1a_ret_this(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 0) ? a[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1a1a_win_init(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n > 0 && a[0] != 0u) {
        uint16_t b = a[0];
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x11u), 0u);
        vm38cd_wr8(vm,  vm->ds, (uint16_t)(b + 0x13u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x14u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x16u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x18u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x1Au), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x30u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(b + 0x32u), 0u);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2782_box_ctor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    if (self != 0u) {
        vm38cd_wr16(vm, vm->ds, self, 0x5E4Eu);
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_43a4_scr_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 1) ? a[1] : ((n > 0) ? a[0] : 0u);
    return VM38CD_OK;
}

/* --- Wave 6: 3B1A:* / 28FD:3752 UI/CRect/VRAM thunks --- */
static Vm38cdStatus th_3b1a_12b2_pt_set(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    uint16_t val  = (n > 1) ? a[1] : 0u;
    if (self != 0u) {
        vm38cd_wr16(vm, vm->ds, self, val);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 2u), val);
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_131e_pt_eq(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n >= 4 && a[0] == a[2] && a[1] == a[3]) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_598e_measure_str(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t lines_ptr = (n > 0) ? a[0] : 0u;
    uint16_t str_ptr   = (n > 1) ? a[1] : 0u;
    uint16_t lines = 1u, cur = 0u, maxc = 0u;
    if (str_ptr != 0u) {
        for (uint16_t i = 0; i < 256u; i++) {
            uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(str_ptr + i));
            if (ch == 0u) break;
            if (ch == 0x0Au) { lines++; cur = 0u; }
            else { cur++; if (cur > maxc) maxc = cur; }
        }
    }
    if (lines_ptr != 0u) vm38cd_wr16(vm, vm->ds, lines_ptr, lines);
    *r = maxc;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_0efc_event_poll(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_input_ops++;
    uint16_t key = 0x000Du;
    if (vm->key_head != vm->key_tail) {
        key = vm->key_queue[vm->key_head];
        vm->key_head = (vm->key_head + 1) % VM38CD_KEY_QUEUE_CAP;
    }
    vm38cd_wr16(vm, vm->ds, 0x08A8u, 1u);
    vm38cd_wr16(vm, vm->ds, 0x08AAu, key);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_ui_noop_void(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave 7: 43B3:072A/07C6 & 3B1A/28FD UI helpers --- */
static Vm38cdStatus th_43b3_072a_off_s42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    uint16_t v = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u));
    *r = (v > 100u) ? 100u : v;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_07c6_off_add42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = officer_off(a[0]);
        uint16_t cur = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u));
        uint16_t nxt = cur + a[1];
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u), (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0f0c_off_add_exp7(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = officer_off(a[0]);
        uint16_t cur = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x38u));
        uint16_t nxt = cur + a[1];
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x38u), (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_18b2_pt_div(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t out_ptr = (n > 0) ? a[0] : 0u;
    if (n >= 5 && out_ptr != 0u) {
        int16_t x = (int16_t)a[1], y = (int16_t)a[2];
        int16_t dx = (int16_t)a[3], dy = (int16_t)a[4];
        int16_t rx = (dx != 0) ? (int16_t)(x / dx) : 0;
        int16_t ry = (dy != 0) ? (int16_t)(y / dy) : 0;
        vm38cd_wr16(vm, vm->ds, out_ptr, (uint16_t)rx);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(out_ptr + 2u), (uint16_t)ry);
    }
    *r = out_ptr;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2876_box_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 0) ? (uint16_t)(a[0] + 8u) : 0u;
    return VM38CD_OK;
}


/* --- Wave 8: strategic/AI/domestic/menu loop thunks --- */
static Vm38cdStatus th_43b3_2c14_cas_flag48_test(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid  = (n > 0) ? a[0] : 0u;
    uint16_t mask = (n > 1) ? a[1] : 0u;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0u; return VM38CD_OK; }
    uint16_t val = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x48u));
    *r = ((val & mask) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1eb6_clan_is_active(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    for (uint16_t i = 0; i < (uint16_t)VM38CD_MAX_CLANS; i++) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A30u + i * 2u)) == cid) {
            *r = 1u;
            return VM38CD_OK;
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1b60_clan_w0c(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0u;
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(clan_off(cid) + 0x0Cu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2278_cas_active_lord(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0xFFFFu; return VM38CD_OK; }
    uint16_t oid = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x28u));
    if (oid < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t st = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x27u));
        if (st > 7u) st = 0u;
        if (st == 1u || st == 2u) {
            *r = oid;
            return VM38CD_OK;
        }
    }
    *r = 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0ff2_off_flg43_b2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0) ? a[0] : 0xFFFFu;
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    uint8_t flg = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x43u));
    *r = ((flg & 0x04u) != 0u) ? 1u : 0u;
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

    /* Wave 2: 43B3:* & 28FD:* native thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x0A6Cu, th_43b3_0a6c_off_fame,       1, VM38CD_RET_W16,  "off_fame",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x12CAu, th_43b3_12ca_off_skill_chk,  1, VM38CD_RET_W16,  "off_skl_chk",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1874u, th_43b3_1874_clan_ctrl,      1, VM38CD_RET_W16,  "clan_ctrl",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x18A4u, th_43b3_18a4_clan_is_player, 1, VM38CD_RET_W16,  "clan_is_plyr",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x18BAu, th_43b3_18ba_clan_is_ai,     1, VM38CD_RET_W16,  "clan_is_ai",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1B90u, th_43b3_1b90_clan_w0e,       1, VM38CD_RET_W16,  "clan_w0e",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2746u, th_43b3_2746_cas_sub36,      2, VM38CD_RET_VOID, "cas_sub36",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3856u, th_43b3_3856_unit_set_trp,   2, VM38CD_RET_VOID, "unit_set_trp",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x38EAu, th_43b3_38ea_unit_tot_trp,   1, VM38CD_RET_W16,  "unit_tot_trp",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x392Eu, th_43b3_392e_unit_sub_trp,   2, VM38CD_RET_VOID, "unit_sub_trp",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6122u, th_28fd_6122_msg_fmt,        2, VM38CD_RET_VOID, "ui_msg_fmt",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6178u, th_28fd_6178_msg_ds,         2, VM38CD_RET_VOID, "ui_msg_ds",     NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6CFAu, th_28fd_6cfa_off_train_boost,1, VM38CD_RET_VOID, "off_trn_boost", NULL);

    /* Wave 3: 3B1A / 43B3 / 544F / 18A6 / 28FD native thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x750Au, th_3b1a_750a_off_next,        1, VM38CD_RET_W16,  "off_next",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1336u, th_43b3_1336_off_strat_chk,   1, VM38CD_RET_W16,  "off_strat_chk", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0264u, th_43b3_0264_off_w29,         1, VM38CD_RET_W16,  "off_w29",       NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1BEAu, th_43b3_1bea_clan_sub0e,      2, VM38CD_RET_VOID, "clan_sub0e",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x31ACu, th_43b3_31ac_find_capital,    0, VM38CD_RET_W16,  "find_capital",  NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x0290u, th_544f_0290_fmemmove,        5, VM38CD_RET_VOID, "fmemmove",      NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2850u, th_18a6_2850_tile_sum,        1, VM38CD_RET_W16,  "tile_sum",      NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6560u, th_28fd_6560_filter_officers, 5, VM38CD_RET_W16,  "flt_officers",  NULL);

    /* Wave 4: 3B1A / 1055 / 43B3 native thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x5586u, th_3b1a_5586_strbuf_set,      2, VM38CD_RET_VOID, "strbuf_set",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x4DA8u, th_3b1a_4da8_vsprintf,        3, VM38CD_RET_W16,  "koei_vsprintf", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x4312u, th_1055_4312_in_bounds,       2, VM38CD_RET_W16,  "in_map_bounds", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3D68u, th_43b3_3d68_unit_pos,        2, VM38CD_RET_W16,  "unit_scr_pos",  NULL);

    /* Wave 5: 3B1A:* C++ UI CRect/CWindow constructors */
    vm38cd_register_native(vm, 0x3B1Au, 0x133Au, th_3b1a_ret_this,            1, VM38CD_RET_W16,  "crect_ctor",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1A1Au, th_3b1a_1a1a_win_init,       1, VM38CD_RET_VOID, "cwin_init",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x254Au, th_3b1a_ret_this,            1, VM38CD_RET_W16,  "crect2_ctor",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2568u, th_3b1a_ret_this,            2, VM38CD_RET_W16,  "crect2_copy",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2782u, th_3b1a_2782_box_ctor,       3, VM38CD_RET_W16,  "cbox_ctor",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x43A4u, th_3b1a_43a4_scr_rect,       2, VM38CD_RET_W16,  "cscr_rect",     NULL);

    /* Wave 6: 3B1A:* / 28FD:3752 / 2078:4792 UI/CRect/VRAM/VSYNC thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x001Au, th_3b1a_ret_this,            5, VM38CD_RET_W16,  "crect_4arg",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x0EFCu, th_3b1a_0efc_event_poll,     2, VM38CD_RET_VOID, "ui_event_poll", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x12B2u, th_3b1a_12b2_pt_set,         2, VM38CD_RET_W16,  "cpoint_set",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x131Eu, th_3b1a_131e_pt_eq,          4, VM38CD_RET_W16,  "cpoint_eq",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x17A8u, th_3b1a_ret_this,            1, VM38CD_RET_W16,  "crect_zero",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1C1Eu, th_ui_noop_void,             2, VM38CD_RET_VOID, "cwin_show",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2766u, th_ui_noop_void,             5, VM38CD_RET_VOID, "cbox_draw",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x294Eu, th_ui_noop_void,             2, VM38CD_RET_VOID, "cbox_attr",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x598Eu, th_3b1a_598e_measure_str,    2, VM38CD_RET_W16,  "str_measure",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3752u, th_ui_noop_void,             0, VM38CD_RET_VOID, "ui_sync_wait",  NULL);
    vm38cd_register_native(vm, 0x2078u, 0x4792u, th_ui_noop_void,             1, VM38CD_RET_VOID, "bat_wait_tick", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x291Eu, th_ui_noop_void,             1, VM38CD_RET_VOID, "cbox_paint",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x5912u, th_ui_noop_void,             2, VM38CD_RET_VOID, "bat_fx_anim",   NULL);

    /* Wave 7: 43B3:072A/07C6 & 3B1A/28FD UI helpers */
    vm38cd_register_native(vm, 0x43B3u, 0x072Au, th_43b3_072a_off_s42,        1, VM38CD_RET_W16,  "off_stat42",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x07C6u, th_43b3_07c6_off_add42,      2, VM38CD_RET_VOID, "off_add42",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F0Cu, th_43b3_0f0c_off_add_exp7,   2, VM38CD_RET_VOID, "off_add_exp7",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x18B2u, th_3b1a_18b2_pt_div,         5, VM38CD_RET_W16,  "cpoint_div",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x19E8u, th_ui_noop_void,             1, VM38CD_RET_VOID, "cwin_dtor",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1CCEu, th_ui_noop_void,             2, VM38CD_RET_VOID, "cwin_close",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2876u, th_3b1a_2876_box_rect,       1, VM38CD_RET_W16,  "cbox_rect",     NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x37C4u, th_ui_noop_void,             1, VM38CD_RET_VOID, "ui_wait_ticks", NULL);

    /* Wave 8: strategic/AI/domestic/menu loop thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x2C14u, th_43b3_2c14_cas_flag48_test, 2, VM38CD_RET_W16,  "cas_flg48_tst", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1EB6u, th_43b3_1eb6_clan_is_active,  1, VM38CD_RET_W16,  "clan_active",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x379Eu, th_ui_noop_void,             0, VM38CD_RET_VOID, "ui_clr_banner", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x26D4u, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w36",       (void *)(uintptr_t)0x36u);
    vm38cd_register_native(vm, 0x43B3u, 0x1B60u, th_43b3_1b60_clan_w0c,         1, VM38CD_RET_W16,  "clan_w0c",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2278u, th_43b3_2278_cas_active_lord, 1, VM38CD_RET_W16,  "cas_act_lord",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0FF2u, th_43b3_0ff2_off_flg43_b2,    1, VM38CD_RET_W16,  "off_flg43_b2",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x257Cu, th_cas_word_fld,              1, VM38CD_RET_W16,  "cas_w30",       (void *)(uintptr_t)0x30u);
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
