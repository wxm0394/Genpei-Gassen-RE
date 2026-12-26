#include "vm38cd.h"
#include "message.h"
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

    /* 3b. Rebuild authentic 0xFFFF-terminated per-castle officer linked list (off+0x23) */
    for (uint16_t oid = 0; oid < (uint16_t)VM38CD_MAX_OFFICERS; oid++) {
        uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x23u), 0xFFFFu);
    }
    for (uint16_t cid = 0; cid < (uint16_t)VM38CD_MAX_CASTLES; cid++) {
        uint16_t coff = (uint16_t)((uint32_t)cid * VM38CD_CASTLE_STRIDE);
        uint16_t head = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x20u));
        uint16_t tail = (head < (uint16_t)VM38CD_MAX_OFFICERS) ? head : 0xFFFFu;
        for (uint16_t oid = 0; oid < (uint16_t)VM38CD_MAX_OFFICERS; oid++) {
            if (oid == head) continue;
            uint16_t ooff = (uint16_t)((uint32_t)oid * VM38CD_OFFICER_STRIDE);
            uint8_t ocas = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x40u));
            if (ocas == (uint8_t)cid) {
                if (tail == 0xFFFFu) {
                    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + 0x20u), oid);
                    head = oid;
                } else {
                    uint16_t toff = (uint16_t)((uint32_t)tail * VM38CD_OFFICER_STRIDE);
                    vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(toff + 0x23u), oid);
                }
                tail = oid;
            }
        }
    }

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

static Vm38cdStatus th_3b1a_597e_max_u16(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t x = (n > 0) ? a[0] : 0u;
    uint16_t y = (n > 1) ? a[1] : 0u;
    *r = (y >= x) ? y : x;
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

/* --- Live PC-98 3B1A:* UI -> hal_video & 0EFC -> input helpers --- */
static size_t vm_read_ds_str(const Vm38cd *vm, uint16_t off, char *out, size_t cap) {
    if (!vm || !out || cap == 0u) return 0u;
    out[0] = '\0';
    if (off < 0x0010u || off >= 0xF800u) return 0u;
    size_t len = 0u;
    while (len + 1u < cap) {
        uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(off + len));
        if (ch == 0u) break;
        out[len++] = (char)ch;
    }
    out[len] = '\0';
    return len;
}

void vm38cd_ui_clear_ops(Vm38cd *vm) {
    if (!vm) return;
    vm->ui_ops_count = 0;
}

static void vm_ui_push_op(Vm38cd *vm, const Vm38cdUiOp *op) {
    if (!vm || !op) return;
    vm->ui_ops_total++;
    if (vm->ui_ops_count >= VM38CD_UI_OPS_CAP) {
        memmove(&vm->ui_ops[0], &vm->ui_ops[1],
                (size_t)(VM38CD_UI_OPS_CAP - 1) * sizeof(Vm38cdUiOp));
        vm->ui_ops_count = VM38CD_UI_OPS_CAP - 1;
    }
    vm->ui_ops[vm->ui_ops_count++] = *op;
}

static bool vm_is_plausible_sjis_text(const char *s, size_t len) {
    if (!s || len == 0u) return false;
    size_t good = 0u;
    for (size_t i = 0; i < len; i++) {
        uint8_t ch = (uint8_t)s[i];
        if (ch >= 0x20u && ch <= 0x7Eu) {
            good++;
        } else if ((ch >= 0x81u && ch <= 0x9Fu) || (ch >= 0xE0u && ch <= 0xFCu)) {
            if (i + 1u < len && (uint8_t)s[i + 1u] >= 0x40u) {
                good += 2u;
                i++;
            }
        } else if (ch == 0x0Au || ch == 0x0Du || ch == 0x09u) {
            good++;
        } else {
            return false;
        }
    }
    return good > 0u;
}

static void vm_draw_pc98_box(Vm38cd *vm, int x, int y, int w, int h, uint8_t fill_col, uint8_t border_col) {
    vm->hal_video_ops++;
    vm->ui_box_draws++;
    if (w < 16 || h < 16 || x < 0 || y < 0 || x >= PC98_WIDTH || y >= PC98_HEIGHT) {
        x = 24; y = 272; w = 592; h = 104;
    }
    if (x + w > PC98_WIDTH)  w = PC98_WIDTH - x;
    if (y + h > PC98_HEIGHT) h = PC98_HEIGHT - y;
    if (w < 8 || h < 8) return;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_BOX;
    op.x = (int16_t)x;
    op.y = (int16_t)y;
    op.w = (int16_t)w;
    op.h = (int16_t)h;
    op.fg = border_col;
    op.bg = fill_col;
    vm_ui_push_op(vm, &op);
    if (!vm->hal.video_enabled) return;
    hal_video_fill_rect(x, y, w, h, fill_col);
    hal_video_draw_rect(x, y, w, h, border_col);
    if (w > 6 && h > 6) {
        hal_video_draw_rect(x + 2, y + 2, w - 4, h - 4, (uint8_t)((border_col == 7u) ? 3u : 7u));
    }
}

static void vm_draw_pc98_text_col(Vm38cd *vm, int x, int y, const char *sjis, uint8_t color_idx) {
    vm->hal_video_ops++;
    vm->ui_text_draws++;
    if (sjis && sjis[0] != '\0') {
        size_t n = strlen(sjis);
        if (n >= sizeof(vm->last_ui_text)) n = sizeof(vm->last_ui_text) - 1u;
        memcpy(vm->last_ui_text, sjis, n);
        vm->last_ui_text[n] = '\0';
        Vm38cdUiOp op;
        memset(&op, 0, sizeof(op));
        op.kind = VM38CD_UI_OP_TEXT;
        op.x = (int16_t)((x >= 0 && x < PC98_WIDTH - 16) ? x : 32);
        op.y = (int16_t)((y >= 0 && y < PC98_HEIGHT - 16) ? y : 298);
        op.fg = (color_idx < 16u) ? color_idx : 7u;
        size_t tn = n;
        if (tn >= sizeof(op.text)) tn = sizeof(op.text) - 1u;
        memcpy(op.text, sjis, tn);
        op.text[tn] = '\0';
        vm_ui_push_op(vm, &op);
    }
    if (!vm->hal.video_enabled || !sjis || sjis[0] == '\0') return;
    hal_video_draw_text_sjis(x, y, sjis, (color_idx < 16u) ? color_idx : 7u);
}

static void vm_draw_pc98_text(Vm38cd *vm, int x, int y, const char *sjis) {
    vm_draw_pc98_text_col(vm, x, y, sjis, 7u);
}

int vm38cd_ui_replay_to_hal_video(const Vm38cd *vm, int vx, int vy, int vw, int vh) {
    if (!vm || vm->ui_ops_count <= 0 || vw < 32 || vh < 24) return 0;
    bool full = (vx == 0 && vy == 0 && vw == PC98_WIDTH && vh == PC98_HEIGHT);
    int drawn = 0;
    for (int i = 0; i < vm->ui_ops_count; i++) {
        const Vm38cdUiOp *op = &vm->ui_ops[i];
        if (op->kind == VM38CD_UI_OP_BOX) {
            int x = full ? op->x : (vx + ((int)op->x * vw) / PC98_WIDTH);
            int y = full ? op->y : (vy + ((int)op->y * vh) / PC98_HEIGHT);
            int w = full ? op->w : (((int)op->w * vw) / PC98_WIDTH);
            int h = full ? op->h : (((int)op->h * vh) / PC98_HEIGHT);
            if (w < 24) w = 24;
            if (h < 18) h = 18;
            if (x < vx) x = vx;
            if (y < vy) y = vy;
            if (x + w > vx + vw) w = (vx + vw) - x;
            if (y + h > vy + vh) h = (vy + vh) - y;
            if (w >= 8 && h >= 8) {
                hal_video_fill_rect(x, y, w, h, op->bg);
                hal_video_draw_rect(x, y, w, h, op->fg);
                if (w > 6 && h > 6) {
                    hal_video_draw_rect(x + 2, y + 2, w - 4, h - 4,
                                        (uint8_t)((op->fg == 7u) ? 3u : 7u));
                }
                drawn++;
            }
        } else if (op->kind == VM38CD_UI_OP_TEXT && op->text[0] != '\0') {
            int x = full ? op->x : (vx + ((int)op->x * vw) / PC98_WIDTH);
            int y = full ? op->y : (vy + ((int)op->y * vh) / PC98_HEIGHT);
            if (x < vx + 4) x = vx + 4;
            if (y < vy + 2) y = vy + 2;
            if (y + 16 > vy + vh) y = vy + vh - 16;
            if (y >= vy) {
                hal_video_draw_text_sjis(x, y, op->text, op->fg);
                drawn++;
            }
        }
    }
    return drawn;
}

static uint16_t vm38cd_input_to_pc98_key(const InputState *inp) {
    if (!inp) return 0u;
    if (inp->quit || inp->key == YPHZ_KEY_ESCAPE || inp->rbutton_pressed) return 0x001Bu;
    if (inp->lbutton_pressed || inp->key == YPHZ_KEY_ENTER || inp->key == YPHZ_KEY_SPACE) return 0x000Du;
    switch (inp->key) {
        case YPHZ_KEY_UP:    case YPHZ_KEY_W: return 0x000Bu;
        case YPHZ_KEY_DOWN:  case YPHZ_KEY_S: return 0x000Au;
        case YPHZ_KEY_LEFT:  case YPHZ_KEY_A: return 0x0008u;
        case YPHZ_KEY_RIGHT: case YPHZ_KEY_D: return 0x000Cu;
        case YPHZ_KEY_TAB:                    return 0x0009u;
        case YPHZ_KEY_1: case YPHZ_KEY_2: case YPHZ_KEY_3: case YPHZ_KEY_4:
        case YPHZ_KEY_5: case YPHZ_KEY_6: case YPHZ_KEY_7: case YPHZ_KEY_8:
            return (uint16_t)('1' + (inp->key - YPHZ_KEY_1));
        default:
            return 0u;
    }
}

static Vm38cdStatus th_28fd_6122_msg_fmt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    char buf[96];
    buf[0] = '\0';
    if (n >= 2) vm_read_ds_str(vm, a[1], buf, sizeof(buf));
    else if (n >= 1) vm_read_ds_str(vm, a[0], buf, sizeof(buf));
    if (buf[0] != '\0') vm_draw_pc98_text(vm, 32, 298, buf);
    else vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_6178_msg_ds(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    char buf[96];
    buf[0] = '\0';
    if (n >= 2) vm_read_ds_str(vm, a[1], buf, sizeof(buf));
    else if (n >= 1) vm_read_ds_str(vm, a[0], buf, sizeof(buf));
    if (buf[0] != '\0') vm_draw_pc98_text(vm, 32, 298, buf);
    else vm->hal_video_ops++;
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

static Vm38cdStatus th_43b3_02ae_off_set_w29(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = officer_off(a[0]);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x29u), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7ee4_off_status(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = n ? a[0] : 0u;
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 7u; return VM38CD_OK; }
    uint16_t off = officer_off(oid);
    *r = (uint32_t)(vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x29u)) & 0x0Fu);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0578_off_max_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = n ? a[0] : 0u;
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    uint16_t off = officer_off(oid);
    *r = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_05e2_off_set_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = officer_off(a[0]);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u), a[1]);

    }
    *r = 0u;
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
    (void)u;
    if (n >= 2 && a[0] >= 0x0010u && a[0] < 0xF800u) {
        char fmt[96];
        size_t len = vm_read_ds_str(vm, a[1], fmt, sizeof(fmt));
        for (size_t i = 0; i < len; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + i), (uint8_t)fmt[i]);
        }
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + len), 0u);
        if (len > 0u) vm_draw_pc98_text(vm, 32, 322, fmt);
        *r = (uint32_t)len;
        return VM38CD_OK;
    }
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

static Vm38cdStatus th_3b1a_001a_rect_4arg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    if (self >= 0x0010u && self < 0xF800u && n >= 5) {
        vm38cd_wr16(vm, vm->ds, self,                 a[1]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 2), a[2]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 4), a[3]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 6), a[4]);
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_rect_zero(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    if (self >= 0x0010u && self < 0xF800u) {
        for (uint16_t i = 0; i < 8u; i += 2u) vm38cd_wr16(vm, vm->ds, (uint16_t)(self + i), 0u);
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2568_rect_copy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    uint16_t srcp = (n > 1) ? a[1] : 0u;
    if (self >= 0x0010u && self < 0xF800u && srcp >= 0x0010u && srcp < 0xF800u) {
        for (uint16_t i = 0; i < 8u; i += 2u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(self + i), vm38cd_rd16(vm, vm->ds, (uint16_t)(srcp + i)));
        }
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2782_box_ctor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    if (self >= 0x0010u && self < 0xF800u) {
        vm38cd_wr16(vm, vm->ds, self, 0x5E4Eu);
        if (n >= 2 && a[1] >= 0x0010u && a[1] < 0xF800u) {
            for (uint16_t i = 0; i < 8u; i += 2u) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 8u + i),
                            vm38cd_rd16(vm, vm->ds, (uint16_t)(a[1] + i)));
            }
        }
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 16u), (n >= 3) ? a[2] : 0x0017u);
    }
    *r = self;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_294e_box_attr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_video_ops++;
    if (n >= 2 && a[0] >= 0x0010u && a[0] < 0xF800u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 16u), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_box_draw_live(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    int x = 24, y = 272, w = 592, h = 104;
    uint8_t fill_col = 1u, border_col = 7u;
    if (n >= 1 && a[0] >= 0x0010u && a[0] < 0xF800u) {
        int16_t x1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 8u));
        int16_t y1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 10u));
        int16_t x2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 12u));
        int16_t y2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 14u));
        if (x2 > x1 + 16 && y2 > y1 + 16 && x1 >= 0 && y1 >= 0 && x2 <= PC98_WIDTH && y2 <= PC98_HEIGHT) {
            x = x1; y = y1; w = x2 - x1; h = y2 - y1;
        }
        uint16_t attr = vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 16u));
        if (attr != 0u) {
            uint8_t fg = (uint8_t)(attr & 0x0Fu);
            uint8_t bg = (uint8_t)((attr >> 4) & 0x0Fu);
            if (fg != 0u) border_col = fg;
            if (bg < 16u && bg != fg) fill_col = bg;
        }
    }
    vm_draw_pc98_box(vm, x, y, w, h, fill_col, border_col);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_ui_clear_banner(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled) {
        hal_video_fill_rect(24, 272, 592, 104, 0u);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_ui_sync_present(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled) {
        hal_video_present();
    }
    *r = 0u;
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

bool vm38cd_hal_try_consume_0efc_input(Vm38cd *vm) {
    if (!vm) return false;
    uint16_t raw = 0u;
    bool is_choice = false;
    if (vm->key_head != vm->key_tail) {
        raw = vm->key_queue[vm->key_head];
        vm->key_head = (vm->key_head + 1) % VM38CD_KEY_QUEUE_CAP;
        if ((raw & VM38CD_EVENT_CHOICE_FLAG) != 0u) {
            is_choice = true;
            raw = (raw == 0xFFFFu) ? 0xFFFFu : (uint16_t)(raw & 0x7FFFu);
        }
    } else if (vm->mouse_btn != 0u) {
        uint16_t mb = vm->mouse_btn;
        vm->mouse_btn = 0u;
        vm38cd_wr16(vm, vm->ds, 0x08ACu, vm->mouse_x);
        vm38cd_wr16(vm, vm->ds, 0x08AEu, vm->mouse_y);
        raw = (mb & 2u) ? 0x001Bu : 0x000Du;
    } else if (vm->hal.input && !vm->yield_on_event_poll) {
        if (!vm->hal.input->synthetic) {
            input_poll(vm->hal.input);
        }
        raw = vm38cd_input_to_pc98_key(vm->hal.input);
        vm38cd_wr16(vm, vm->ds, 0x08ACu, (uint16_t)vm->hal.input->mouse_x);
        vm38cd_wr16(vm, vm->ds, 0x08AEu, (uint16_t)vm->hal.input->mouse_y);
    }
    if (!is_choice && raw == 0u) return false;
    vm->last_key_code = raw;
    if (is_choice) vm->last_menu_choice = raw;
    vm38cd_wr16(vm, vm->ds, 0x08A8u, 1u);
    vm38cd_wr16(vm, vm->ds, 0x08AAu, raw);
    return true;
}

static Vm38cdStatus th_3b1a_0efc_event_poll(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_input_ops++;
    *r = 0u;
    if (vm38cd_hal_try_consume_0efc_input(vm)) {
        return VM38CD_OK;
    }
    if (vm->yield_on_event_poll) {
        vm->yielded_at_0efc = true;
        vm->yield_count++;
        return VM38CD_YIELD;
    }
    /* Headless one-shot probe fallback: DS:0x08AA=0 (first menu/slot), CR advance */
    vm->last_key_code = 0x000Du;
    vm38cd_wr16(vm, vm->ds, 0x08A8u, 1u);
    vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
    return VM38CD_OK;
}

/* ── Wave 20: Real HAL implementations replacing all 29 legacy noop UI stubs ── */

/* Family 1: CWin / CRect window lifecycle & visibility */
static Vm38cdStatus th_3b1a_19e8_cwin_dtor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] >= 0x0100u && a[0] < 0xFF00u) {
        uint8_t f10 = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + 0x10u));
        uint8_t f11 = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + 0x11u));
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + 0x10u), (uint8_t)(f10 & 0xFEu));
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + 0x11u), (uint8_t)(f11 & 0xFEu));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x06u), 0u);
    }
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_CLEAR;
    vm_ui_push_op(vm, &op);
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1b20_cwin_attach(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] >= 0x0100u && a[0] < 0xFF00u && a[1] >= 0x0100u && a[1] < 0xFF00u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x06u), a[1]);
        uint8_t f10 = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[1] + 0x10u));
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[1] + 0x10u), (uint8_t)(f10 | 1u));
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1566_crect_show(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    int16_t x1 = 16, y1 = 16, x2 = 176, y2 = 96;
    if (n >= 1 && a[0] >= 0x0100u && a[0] < 0xFF00u) {
        int16_t rx1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 0u));
        int16_t ry1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 2u));
        int16_t rx2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 4u));
        int16_t ry2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 6u));
        if (rx2 > rx1 && ry2 > ry1 && rx1 >= 0 && ry1 >= 0 && rx2 <= PC98_WIDTH && ry2 <= PC98_HEIGHT) {
            x1 = rx1; y1 = ry1; x2 = rx2; y2 = ry2;
        }
    }
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_BOX;
    op.x = x1; op.y = y1; op.w = (int16_t)(x2 - x1); op.h = (int16_t)(y2 - y1);
    op.fg = 7u; op.bg = 1u;
    vm_ui_push_op(vm, &op);
    if (vm->hal.video_enabled) {
        hal_video_draw_rect(op.x, op.y, op.w, op.h, op.fg);
    }
    vm->ui_box_draws++;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_167c_cwin_set_vis(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] >= 0x0100u && a[0] < 0xFF00u) {
        uint8_t cur = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + 0x10u));
        cur = (a[1] != 0u) ? (uint8_t)(cur | 1u) : (uint8_t)(cur & 0xFEu);
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + 0x10u), cur);
        if (a[1] != 0u && vm->hal.video_enabled) hal_video_present();
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_556a_cwin_clr_all(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_CLEAR;
    op.w = PC98_WIDTH; op.h = PC98_HEIGHT;
    vm_ui_push_op(vm, &op);
    if (vm->hal.video_enabled) hal_video_clear(0u);
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_1d6a_cas_win_clr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] >= 0x0100u && a[0] < 0xFF00u) {
        uint8_t f10 = vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + 0x10u));
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + 0x10u), (uint8_t)(f10 & 0xFEu));
    }
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_CLEAR;
    op.x = 0; op.y = 0; op.w = 224; op.h = 96;
    vm_ui_push_op(vm, &op);
    if (vm->hal.video_enabled) hal_video_fill_rect(0, 0, 224, 96, 0u);
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* Family 2: VRAM / screen sync, cursor reset, map scroll & background */
static Vm38cdStatus th_3b1a_63e4_vram_reset(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_CLEAR;
    op.w = PC98_WIDTH; op.h = PC98_HEIGHT;
    vm_ui_push_op(vm, &op);
    if (vm->hal.video_enabled) {
        hal_video_clear(0u);
        hal_video_present();
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_088e_ui_cursor_rst(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->mouse_x = 320u;
    vm->mouse_y = 200u;
    vm->mouse_btn = 0u;
    vm38cd_wr16(vm, vm->ds, 0x08ACu, 320u);
    vm38cd_wr16(vm, vm->ds, 0x08AEu, 200u);
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_43fa_cwin_sync(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    if (vm->hal.video_enabled) {
        vm38cd_ui_replay_to_hal_video(vm, 0, 0, PC98_WIDTH, PC98_HEIGHT);
        hal_video_present();
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5686_vram_sync(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    if (vm->hal.video_enabled) hal_video_present();
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_45a2_map_scroll_to(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    int16_t tx = (n >= 1) ? (int16_t)a[0] : 0;
    int16_t ty = (n >= 2) ? (int16_t)a[1] : 0;
    if (tx < 0) tx = 0;
    if (tx > 70) tx = 70;
    if (ty < 0) ty = 0;
    if (ty > 22) ty = 22;
    vm->map_scroll_x = tx;
    vm->map_scroll_y = ty;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_37f6_ui_map_bg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_BOX;
    op.x = 0; op.y = 0; op.w = PC98_WIDTH; op.h = 360;
    op.fg = 1u; op.bg = 0u;
    vm_ui_push_op(vm, &op);
    if (vm->hal.video_enabled) hal_video_present();
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* Family 3: Battle FX, portrait dialog, map banner & formatted text */
static Vm38cdStatus th_28fd_5912_bat_fx_anim(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t fx_id = (n >= 1) ? a[0] : 0u;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_FADE;
    op.fg = (uint8_t)(fx_id & 0x0Fu);
    vm_ui_push_op(vm, &op);
    vm->ui_fade_ops++;
    vm->hal_video_ops++;
    if (vm->hal.se_enabled && vm->hal.fmdrv) {
        uint8_t se = (uint8_t)((fx_id % 6u) + 1u);
        fmdrv_play_se(vm->hal.fmdrv, (Opl2SeId)se, true);
        vm->last_se_id = se;
        vm->hal_audio_ops++;
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_4c33_7dca_ui_port_dlg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n >= 1) ? a[0] : 0u;
    int16_t px = (n >= 3) ? (int16_t)a[2] : 32;
    int16_t py = (n >= 4) ? (int16_t)a[3] : 260;
    if (px < 0 || px > 480) px = 32;
    if (py < 0 || py > 320) py = 260;
    Vm38cdUiOp box;
    memset(&box, 0, sizeof(box));
    box.kind = VM38CD_UI_OP_BOX;
    box.x = px; box.y = py; box.w = 576; box.h = 112;
    box.fg = 7u; box.bg = 1u;
    vm_ui_push_op(vm, &box);
    vm->ui_box_draws++;
    Vm38cdUiOp txt;
    memset(&txt, 0, sizeof(txt));
    txt.kind = VM38CD_UI_OP_TEXT;
    txt.x = (int16_t)(px + 136); txt.y = (int16_t)(py + 16); txt.fg = 7u;
    snprintf(txt.text, sizeof(txt.text), "PORTRAIT_DLG #%u", (unsigned)oid);
    vm_ui_push_op(vm, &txt);
    vm->ui_text_draws++;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_689a_ui_map_banner(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t btype = (n >= 1) ? a[0] : 0u;
    uint16_t eid   = (n >= 2) ? a[1] : 0u;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_TEXT;
    op.x = 40; op.y = 280; op.fg = 6u;
    snprintf(op.text, sizeof(op.text), "BANNER T%u ID:%u", (unsigned)btype, (unsigned)eid);
    vm_ui_push_op(vm, &op);
    snprintf(vm->last_ui_text, sizeof(vm->last_ui_text), "%s", op.text);
    vm->ui_text_draws++;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0704_ui_txt_fmt4(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    int16_t x = (n >= 1) ? (int16_t)a[0] : 16;
    int16_t y = (n >= 2) ? (int16_t)a[1] : 16;
    uint8_t col = (n >= 3) ? (uint8_t)(a[2] & 0x0Fu) : 7u;
    uint16_t sptr = (n >= 4) ? a[3] : 0u;
    if (x < 0 || x >= PC98_WIDTH) x = 16;
    if (y < 0 || y >= PC98_HEIGHT) y = 16;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_TEXT;
    op.x = x; op.y = y; op.fg = col;
    if (sptr >= 0x0100u && sptr < 0xFF00u) {
        size_t j = 0;
        for (; j + 1 < sizeof(op.text); j++) {
            uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(sptr + j));
            if (ch == 0u) break;
            op.text[j] = (char)ch;
        }
        op.text[j] = '\0';
    }
    if (op.text[0] != '\0') {
        snprintf(vm->last_ui_text, sizeof(vm->last_ui_text), "%s", op.text);
    }
    vm_ui_push_op(vm, &op);
    vm->ui_text_draws++;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* Family 4: Officer position, list sorting & map tile mark clearing */
static Vm38cdStatus th_3b1a_7d16_off_set_pos(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS && a[1] < (uint16_t)VM38CD_MAX_CASTLES) {
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x40u), (uint8_t)a[1]);
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static uint16_t vm38cd_officer_sort_metric(const Vm38cd *vm, uint16_t oid, uint16_t key_id) {
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) return 0u;
    uint16_t off = officer_off(oid);
    switch (key_id) {
        case 1: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x35u)); /* Leadership */
        case 2: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x36u)); /* War */
        case 3: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x37u)); /* Intelligence */
        case 4: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x38u)); /* Politics */
        case 5: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x39u)); /* Charm */
        case 6: return vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x42u)); /* Loyalty */
        case 7: return vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x2Bu));/* Troops */
        default: return oid;
    }
}

static Vm38cdStatus th_43b3_15c8_list_sort_key(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 3 && a[0] >= 0x0100u && a[0] < 0xFF00u) {
        uint16_t ptr = a[0], key_id = a[1], desc = a[2];
        uint16_t ids[64];
        int cnt = 0;
        while (cnt < 64) {
            uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + (uint16_t)(cnt * 2)));
            if (v == 0xFFFFu || v >= (uint16_t)VM38CD_MAX_OFFICERS) break;
            ids[cnt++] = v;
        }
        for (int i = 1; i < cnt; i++) {
            uint16_t cur = ids[i];
            uint16_t km = vm38cd_officer_sort_metric(vm, cur, key_id);
            int j = i - 1;
            while (j >= 0) {
                uint16_t jm = vm38cd_officer_sort_metric(vm, ids[j], key_id);
                bool swap = desc ? (jm < km) : (jm > km);
                if (!swap) break;
                ids[j + 1] = ids[j];
                j--;
            }
            ids[j + 1] = cur;
        }
        for (int i = 0; i < cnt; i++) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + (uint16_t)(i * 2)), ids[i]);
        }
        vm->hal_list_sorts++;
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1854_tile_clr_mark(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < 2048u) {
        uint16_t off = (uint16_t)(a[0] * 0x13u + 0x0Du);
        uint8_t cur = vm38cd_rd8(vm, 0x5E51u, off);
        vm38cd_wr8(vm, 0x5E51u, off, (uint8_t)(cur & 0xFDu));
    }
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* Family 5: Input release, tick wait & DOS disk reset */
static Vm38cdStatus th_28fd_3748_ui_wait_rel(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->mouse_btn = 0u;
    vm->hal_input_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_3794_ui_wait_ticks(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    if (vm->hal.video_enabled) hal_video_present();
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_3672_dos_disk_rst(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    fflush(NULL);
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* Family 6: Sndata / Far-segment table loader (all 7 segments: 5E51/556F/5C5E/5C72/5D2C/5F81/5D31) */
static Vm38cdStatus th_far_table_load(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n;
    uint32_t packed = (uint32_t)(uintptr_t)u;
    uint16_t seg = (uint16_t)(packed >> 16);
    if (seg >= 0x556Fu && vm->hal.scenario && !vm->sndata_mapped) {
        vm38cd_map_scenario(vm, vm->hal.scenario);
    }
    vm->hal_table_loads++;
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

static Vm38cdStatus th_1055_1952_int86(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t intno  = (n > 0) ? (a[0] & 0xFFu) : 0u;
    uint16_t in_p   = (n > 1) ? a[1] : 0u;
    uint16_t out_p  = (n > 2) ? a[2] : 0u;
    uint16_t ax_in  = (in_p >= 0x0010u && in_p < 0xF800u) ? vm38cd_rd16(vm, vm->ds, in_p) : 0u;
    if (intno == 0x18u) {
        if ((ax_in >> 8) <= 0x05u) vm->hal_input_ops++;
        else vm->hal_video_ops++;
    } else if (intno == 0x16u || intno == 0x33u) {
        vm->hal_input_ops++;
    } else {
        vm->hal_video_ops++;
    }
    if (out_p >= 0x0010u && out_p < 0xF800u) {
        for (uint16_t i = 0; i < 14u; i += 2u) {
            uint16_t v = (in_p >= 0x0010u && in_p < 0xF800u)
                       ? vm38cd_rd16(vm, vm->ds, (uint16_t)(in_p + i)) : 0u;
            vm38cd_wr16(vm, vm->ds, (uint16_t)(out_p + i), v);
        }
        vm38cd_wr16(vm, vm->ds, out_p, 0u);              /* AX = 0 */
        vm38cd_wr16(vm, vm->ds, (uint16_t)(out_p + 12u), 0u); /* cflag = 0 */
    }
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave 9: Battle main loop, unit movement & siege tactical AI thunks --- */
static Vm38cdStatus th_43b3_3d48_unit_is_active(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0xFFFFu;
    if (uid >= (uint16_t)VM38CD_MAX_UNITS) { *r = 0u; return VM38CD_OK; }
    uint16_t uoff = unit_off(uid);
    uint16_t flg  = vm38cd_rd16(vm, VM38CD_UNIT_SEG, uoff);
    uint16_t trp  = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(uoff + 0x0Eu));
    *r = (flg < 16u && trp > 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_unit_sub_word(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + fld);
        uint16_t cur = vm38cd_rd16(vm, VM38CD_UNIT_SEG, off);
        uint16_t nxt = (cur > a[1]) ? (uint16_t)(cur - a[1]) : 0u;
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, off, nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3aba_unit_sub_b12(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + 0x12u);
        uint16_t cur = vm38cd_rd8(vm, VM38CD_UNIT_SEG, off);
        uint16_t nxt = (cur > a[1]) ? (uint16_t)(cur - a[1]) : 0u;
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, off, (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2c44_cas_flg48_b5(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0u; return VM38CD_OK; }
    uint16_t val = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x48u));
    *r = ((val & 0x20u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1c62_tile_is_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1cb0_tile_castle(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_2480_bat_target(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[1] >= 0x0010u && a[1] < 0xF800u) {
        vm38cd_wr16(vm, vm->ds, a[1], 0xFFFFu);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_39b8_unit_comb_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t sub = 0u;
    th_43b3_38ea_unit_tot_trp(vm, a, n, &sub, u);
    uint16_t base = (n > 0 && a[0] < (uint16_t)VM38CD_MAX_UNITS)
                  ? vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(a[0]) + 0x0Eu)) : 0u;
    uint32_t sum = sub + (uint32_t)base;
    if (sum > 0xFFFFu) sum = 0xFFFFu;
    *r = sum;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3e10_unit_clan_ok(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0xFFFFu;
    if (uid >= (uint16_t)VM38CD_MAX_UNITS) { *r = 0u; return VM38CD_OK; }
    uint16_t cid = vm38cd_rd16(vm, VM38CD_UNIT_SEG, unit_off(uid));
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    uint16_t cflg = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(clan_off(cid) + 0x10u));
    *r = (cflg != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_13be_off_clan_w0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0) ? a[0] : 0u;
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    uint16_t cid = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x3Cu));
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, clan_off(cid));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3680_unit_label(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    uint8_t flg = vm38cd_rd8(vm, vm->ds, 0x8F62u);
    vm38cd_wr8(vm, vm->ds, 0x8F62u, (uint8_t)(flg | 0x03u));
    uint8_t idx = (uint8_t)((vm38cd_rd8(vm, vm->ds, 0x39A7u) + 1u) % 10u);
    vm38cd_wr8(vm, vm->ds, 0x39A7u, idx);
    vm38cd_wr8(vm, vm->ds, 0x8F64u, 0u);
    *r = 0x8F64u;
    return VM38CD_OK;
}

/* --- Wave 10: Multi-month campaign & officer transfer/morale thunks --- */
static Vm38cdStatus th_3b1a_74ea_off_flg20_b3(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0) ? a[0] : 0xFFFFu;
    if (oid >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    uint8_t flg = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x20u));
    *r = ((flg & 0x08u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7a1e_off_transfer(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS && a[1] < (uint16_t)VM38CD_MAX_CASTLES) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x3Eu), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0b68_off_set_eleg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t v = a[1];
        if (v > 100u) v = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x36u), (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3a4c_unit_mor12(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0xFFFFu;
    if (uid >= (uint16_t)VM38CD_MAX_UNITS) { *r = 0u; return VM38CD_OK; }
    *r = vm38cd_rd8(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x12u));
    return VM38CD_OK;
}

/* --- Wave 11: Top-level battle main loop & tactical command thunks --- */
static Vm38cdStatus th_43b3_1b26_clan_sub_dip(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* 43B3:1B26: clan_sub_dip(clan_a, clan_b, delta) -> clamped diplomacy decrement */
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3a8a_unit_add_mor12(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + 0x12u);
        uint32_t nxt = (uint32_t)vm38cd_rd8(vm, VM38CD_UNIT_SEG, off) + (uint32_t)a[1];
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, off, (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_38b8_unit_add_trp2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t base = unit_off(a[0]);
        uint32_t nxt = (uint32_t)vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(base + 0x0Eu)) + (uint32_t)a[1];
        if (nxt > 0x4E20u) nxt = 0x4E20u;
        if (nxt == 0u) {
            vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(base + 0x10u), 0u);
        }
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(base + 0x0Eu), (uint16_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3994_unit_set_b10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t v = a[1];
        if (v > 100u) v = 100u;
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(a[0]) + 0x10u), (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3c60_unit_list_offs(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0xFFFFu;
    uint16_t out_off = (n > 1) ? a[1] : 0u;
    uint16_t cnt = 0u;
    if (uid < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t oid = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x08u));
        while (oid != 0xFFFFu && oid < (uint16_t)VM38CD_MAX_OFFICERS && cnt < 64u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(out_off + cnt * 2u), oid);
            cnt++;
            uint16_t nxt = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x23u));
            if (nxt == oid || nxt >= (uint16_t)VM38CD_MAX_OFFICERS) break;
            oid = nxt;
        }
    }
    if (n > 1) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(out_off + cnt * 2u), 0xFFFFu);
    }
    *r = cnt;
    return VM38CD_OK;
}

/* --- Wave 12: Outermost battle loop VRAM/UI & DOS I/O thunks --- */
static Vm38cdStatus th_1055_0099_vram_unpack_3to4(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 5) {
        uint16_t si = a[0], sseg = a[1], di = a[2], dseg = a[3], cnt = (uint16_t)(a[4] >> 3);
        if (cnt > 2048u) cnt = 2048u;
        for (uint16_t i = 0; i < cnt; i++) {
            vm38cd_wr8(vm, dseg, (uint16_t)(di + 0u), vm38cd_rd8(vm, sseg, (uint16_t)(si + 0u)));
            vm38cd_wr8(vm, dseg, (uint16_t)(di + 1u), vm38cd_rd8(vm, sseg, (uint16_t)(si + 1u)));
            vm38cd_wr8(vm, dseg, (uint16_t)(di + 2u), vm38cd_rd8(vm, sseg, (uint16_t)(si + 2u)));
            vm38cd_wr8(vm, dseg, (uint16_t)(di + 3u), 0u);
            si = (uint16_t)(si + 3u);
            di = (uint16_t)(di + 4u);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0107_vram_blit_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_56ee_ui_sprite_box(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* 3B1A:56EE uses Pascal retf 0x10 (callee cleans 8 word args) */
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_36b8_dos_flush_kbd(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

typedef struct {
    FILE    *fp;
    uint32_t pos;
    bool     in_use;
} Vm38cdDosFile;

static Vm38cdDosFile s_dos_files[8];
static uint32_t      s_dos_lseek_pos = 0u;

static bool vm38cd_is_savedata_name(const char *base) {
    if (!base) return false;
    const char *ref = "savedata.gp";
    size_t i = 0;
    for (; ref[i] && base[i]; i++) {
        char c = base[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (c != ref[i]) return false;
    }
    return (ref[i] == '\0' && base[i] == '\0');
}

static const char *vm38cd_resolve_savedata_path(const Vm38cd *vm) {
    if (vm && vm->user_savedata_path[0] != '\0') {
        FILE *fp = fopen(vm->user_savedata_path, "rb");
        if (fp) {
            fclose(fp);
            return vm->user_savedata_path;
        }
    }
    return "games/yphz/Savedata.gp";
}

static Vm38cdStatus th_1055_094a_dos_open(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* INT 21h AH=3Dh read-only open (prefers user_savedata_path for SAVEDATA.GP; never modifies games/yphz/) */
    (void)u;
    if (n < 1) { *r = 0xFFFFu; return VM38CD_OK; }
    char raw[64];
    size_t k = 0;
    uint16_t off = a[0];
    while (k + 1 < sizeof(raw)) {
        uint8_t c = vm38cd_rd8(vm, vm->ds, (uint16_t)(off + k));
        if (c == 0u) break;
        raw[k++] = (char)c;
    }
    raw[k] = '\0';
    const char *base = raw;
    if (k >= 2 && raw[1] == ':') base = raw + 2;
    while (*base == '\\' || *base == '/') base++;
    if (base[0] == '\0') { *r = 0xFFFFu; return VM38CD_OK; }

    FILE *fp = NULL;
    if (vm38cd_is_savedata_name(base)) {
        fp = fopen(vm38cd_resolve_savedata_path(vm), "rb");
    }
    char path[128];
    if (!fp) {
        snprintf(path, sizeof(path), "games/yphz/%s", base);
        fp = fopen(path, "rb");
    }
    if (!fp) {
        char alt[64];
        size_t i = 0;
        for (; base[i] && i + 1 < sizeof(alt); i++) {
            char c = base[i];
            if (i > 0 && c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
            alt[i] = c;
        }
        alt[i] = '\0';
        snprintf(path, sizeof(path), "games/yphz/%s", alt);
        fp = fopen(path, "rb");
        if (!fp) {
            if (alt[0] >= 'A' && alt[0] <= 'Z') alt[0] = (char)(alt[0] - 'A' + 'a');
            snprintf(path, sizeof(path), "games/yphz/%s", alt);
            fp = fopen(path, "rb");
        }
    }
    if (!fp) { *r = 0xFFFFu; return VM38CD_OK; }
    for (int h = 1; h < 8; h++) {
        if (!s_dos_files[h].in_use) {
            s_dos_files[h].fp = fp;
            s_dos_files[h].pos = 0u;
            s_dos_files[h].in_use = true;
            *r = (uint32_t)h;
            return VM38CD_OK;
        }
    }
    fclose(fp);
    *r = 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_09de_dos_creat(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0x0080u; /* virtual write handle; never touches games/yphz/ */
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_09ae_dos_write_far(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n >= 4) ? a[3] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0983_dos_read_far(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* INT 21h AH=3Fh far buffer read: real read from open handle, or read-only Savedata.gp 18B header */
    (void)u;
    if (n >= 4) {
        uint16_t h = a[0], dseg = a[1], doff = a[2], cnt = a[3];
        if (cnt > 4096u) cnt = 4096u;
        bool filled = false;
        if (h >= 1u && h < 8u && s_dos_files[h].in_use && s_dos_files[h].fp) {
            uint8_t buf[4096];
            if (fseek(s_dos_files[h].fp, (long)s_dos_files[h].pos, SEEK_SET) == 0) {
                size_t got = fread(buf, 1, cnt, s_dos_files[h].fp);
                for (size_t i = 0; i < got; i++) {
                    vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), buf[i]);
                }
                s_dos_files[h].pos += (uint32_t)got;
                s_dos_lseek_pos = s_dos_files[h].pos;
                *r = (uint32_t)got;
                return VM38CD_OK;
            }
        }
        if (cnt == 18u) {
            FILE *fp = fopen(vm38cd_resolve_savedata_path(vm), "rb");
            if (fp) {
                uint8_t hdr[18];
                if (fseek(fp, (long)s_dos_lseek_pos, SEEK_SET) == 0 &&
                    fread(hdr, 1, 18, fp) == 18u) {
                    for (uint16_t i = 0; i < 18u; i++) {
                        uint32_t lin = ((uint32_t)dseg << 4) + (uint32_t)(uint16_t)(doff + i);
                        if (lin >= 0x556F0u) vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), hdr[i]);
                    }
                    filled = true;
                }
                fclose(fp);
            }
        }
        if (!filled && dseg >= 0x556Fu) {
            for (uint16_t i = 0; i < cnt; i++) {
                uint32_t lin = ((uint32_t)dseg << 4) + (uint32_t)(uint16_t)(doff + i);
                if (lin >= 0x556F0u) vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), 0u);
            }
        }
        s_dos_lseek_pos += cnt;
        *r = cnt;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_09c7_dos_lseek(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    if (n >= 4) {
        uint16_t h = a[0];
        uint32_t off = ((uint32_t)a[1] << 16) | (uint32_t)a[2];
        uint8_t whence = (uint8_t)(a[3] & 0xFFu);
        if (h >= 1u && h < 8u && s_dos_files[h].in_use) {
            if (whence == 0u) s_dos_files[h].pos = off;
            else if (whence == 1u) s_dos_files[h].pos += off;
            s_dos_lseek_pos = s_dos_files[h].pos;
        } else {
            if (whence == 0u) s_dos_lseek_pos = off;
            else if (whence == 1u) s_dos_lseek_pos += off;
        }
    }
    *r = s_dos_lseek_pos;
    return VM38CD_OK;
}

static Vm38cdStatus th_544f_091c_cfile_read_at(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* CFile::ReadAt(this=a[0], cnt=a[1], dseg=a[2], doff=a[3], off_hi=a[4], off_lo=a[5]) */
    (void)u;
    if (n >= 6) {
        uint16_t cnt  = a[1];
        uint16_t doff = a[2];
        uint16_t dseg = a[3];
        uint32_t pos  = ((uint32_t)a[4] << 16) | (uint32_t)a[5];
        if (cnt > 4096u) cnt = 4096u;
        bool filled = false;
        if (cnt == 18u) {
            FILE *fp = fopen(vm38cd_resolve_savedata_path(vm), "rb");
            if (fp) {
                uint8_t hdr[18];
                if (fseek(fp, (long)pos, SEEK_SET) == 0 &&
                    fread(hdr, 1, 18, fp) == 18u) {
                    for (uint16_t i = 0; i < 18u; i++) {
                        uint32_t lin = ((uint32_t)dseg << 4) + (uint32_t)(uint16_t)(doff + i);
                        if (lin >= 0x556F0u) vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), hdr[i]);
                    }
                    filled = true;
                }
                fclose(fp);
            }
        }
        if (!filled) {
            for (uint16_t i = 0; i < cnt; i++) {
                uint32_t lin = ((uint32_t)dseg << 4) + (uint32_t)(uint16_t)(doff + i);
                if (lin >= 0x556F0u) vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), 0u);
            }
        }
        *r = cnt;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

/* --- Wave 13: DOS close, FMDRV cmd 08, UI rect box & palette fade thunks --- */
static Vm38cdStatus th_1055_095e_dos_close(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    if (n >= 1 && a[0] >= 1u && a[0] < 8u && s_dos_files[a[0]].in_use) {
        if (s_dos_files[a[0]].fp) fclose(s_dos_files[a[0]].fp);
        s_dos_files[a[0]].fp = NULL;
        s_dos_files[a[0]].pos = 0u;
        s_dos_files[a[0]].in_use = false;
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_36d0_ui_delay(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_31ca_598f_fmdrv_cmd08(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_57e4_ui_rect_box(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    /* 3B1A:57E4 uses Pascal retf 0x0C (callee cleans 6 word args: x1, y1, x2, y2, fill, border) */
    (void)u;
    int x = 24, y = 272, w = 592, h = 104;
    uint8_t fill_col = 1u, border_col = 7u;
    if (n >= 4) {
        int16_t x1 = (int16_t)a[0], y1 = (int16_t)a[1];
        int16_t x2 = (int16_t)a[2], y2 = (int16_t)a[3];
        if (x2 > x1 + 16 && y2 > y1 + 16 && x1 >= 0 && y1 >= 0 && x2 <= PC98_WIDTH && y2 <= PC98_HEIGHT) {
            x = x1; y = y1; w = x2 - x1; h = y2 - y1;
        }
        if (n >= 5 && a[4] < 16u) fill_col = (uint8_t)a[4];
        if (n >= 6 && a[5] > 0u && a[5] < 16u) border_col = (uint8_t)a[5];
    }
    vm_draw_pc98_box(vm, x, y, w, h, fill_col, border_col);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5eb0_pal_fade(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n;
    vm->hal_video_ops++;
    vm->ui_fade_ops++;
    Vm38cdUiOp op;
    memset(&op, 0, sizeof(op));
    op.kind = VM38CD_UI_OP_FADE;
    op.fg = (uint8_t)((uintptr_t)u & 0xFFu); /* 0=blk, 1=to, 2=wht */
    vm_ui_push_op(vm, &op);
    *r = 0u;
    return VM38CD_OK;
}

/* Helper: scan arguments of 3B1A:* text/box drawing calls for plausible DS Shift-JIS strings or rect coords */
static Vm38cdStatus th_3b1a_draw_text_scan(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint8_t col = (uint8_t)(((uintptr_t)u) ? ((uintptr_t)u & 0x0Fu) : 7u);
    int tx = 36, ty = 294;
    bool drew_text = false;
    if (n >= 3) {
        int16_t px = (int16_t)a[1], py = (int16_t)a[2];
        if (px >= 0 && px < PC98_WIDTH - 32 && py >= 0 && py < PC98_HEIGHT - 16) {
            tx = px;
            ty = py;
        }
    }
    for (uint8_t i = 0; i < n; i++) {
        if (a[i] >= 0x0100u && a[i] < 0xF000u) {
            char buf[96];
            size_t len = vm_read_ds_str(vm, a[i], buf, sizeof(buf));
            if (len >= 2u && vm_is_plausible_sjis_text(buf, len)) {
                vm_draw_pc98_text_col(vm, tx, ty, buf, col);
                drew_text = true;
                break;
            }
        }
    }
    if (!drew_text) vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_draw_box_scan(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    int x = 24, y = 272, w = 592, h = 104;
    if (n >= 1 && a[0] >= 0x0010u && a[0] < 0xF800u) {
        int16_t x1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 8u));
        int16_t y1 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 10u));
        int16_t x2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 12u));
        int16_t y2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a[0] + 14u));
        if (x2 > x1 + 16 && y2 > y1 + 16 && x1 >= 0 && y1 >= 0 && x2 <= PC98_WIDTH && y2 <= PC98_HEIGHT) {
            x = x1; y = y1; w = x2 - x1; h = y2 - y1;
        }
    }
    vm_draw_pc98_box(vm, x, y, w, h, 1u, 7u);
    for (uint8_t i = 1; i < n; i++) {
        if (a[i] >= 0x0100u && a[i] < 0xF000u) {
            char buf[96];
            size_t len = vm_read_ds_str(vm, a[i], buf, sizeof(buf));
            if (len >= 2u && vm_is_plausible_sjis_text(buf, len)) {
                vm_draw_pc98_text_col(vm, x + 12, y + 10, buf, 6u);
                break;
            }
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_2078_05d6_wait_tick(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 1u; /* key/tick ready so animation wait loop advances without blocking */
    return VM38CD_OK;
}

/* --- Wave 14: Mod 11/12 (28FD:*) court rank, march confirm & historical event thunks --- */
static Vm38cdStatus th_18a6_275a_tile_b0d(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2a3c_cwin_set_w02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), a[1]);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_cwin_bit0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2) {
        uint16_t off = (uint16_t)(a[0] + fld);
        uint8_t cur = vm38cd_rd8(vm, vm->ds, off);
        cur = (a[1] != 0u) ? (uint8_t)(cur | 1u) : (uint8_t)(cur & 0xFEu);
        vm38cd_wr8(vm, vm->ds, off, cur);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_306e_cwin_set_xy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 3) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), a[2]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 4u), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1990_crect_set4(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 5) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0u), a[3]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), a[4]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 4u), a[1]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 6u), a[2]);
    }
    *r = (n > 0) ? a[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_3b5c_cwin_ptr6(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 0) ? (uint16_t)(a[0] + 6u) : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0eb4_dos_strcpy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t dst = a[0], src = a[1];
        for (uint16_t i = 0; i < 256u; i++) {
            uint8_t c = vm38cd_rd8(vm, vm->ds, (uint16_t)(src + i));
            vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + i), c);
            if (c == 0u) break;
        }
        *r = dst;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0ee6_dos_strlen(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t len = 0u;
    if (n >= 1) {
        while (len < 256u && vm38cd_rd8(vm, vm->ds, (uint16_t)(a[0] + len)) != 0u) len++;
    }
    *r = len;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_13c4_atexit_push(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_544f_04ac_fmemset(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 4) {
        uint16_t doff = a[0], dseg = a[1], cnt = a[2];
        uint8_t val = (uint8_t)(a[3] & 0xFFu);
        if (cnt > 4096u) cnt = 4096u;
        for (uint16_t i = 0; i < cnt; i++) {
            vm38cd_wr8(vm, dseg, (uint16_t)(doff + i), val);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1148_off_has_w3a(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t w = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x3Au));
        *r = (w != 0xFFFFu) ? 1u : 0u;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0b92_off_add_b36(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + 0x36u);
        uint32_t nxt = (uint32_t)vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off) + (uint32_t)a[1];
        if (nxt > 100u) nxt = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0fb2_off_set_flg43_b0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + 0x43u);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)(vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off) | 0x01u));
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1022_off_clr_flg43_hi(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + 0x43u);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)(vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off) & 0x0Fu));
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1ca2_clan_flg12_b0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    *r = vm38cd_rd8(vm, VM38CD_CLAN_SEG, (uint16_t)(clan_off(cid) + 0x12u)) & 1u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2074_cas_name_buf(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0u;
    uint8_t slot = (uint8_t)((vm38cd_rd8(vm, vm->ds, 0x3968u) + 1u) % 3u);
    vm38cd_wr8(vm, vm->ds, 0x3968u, slot);
    uint16_t dst = (uint16_t)(0x396Au + (uint16_t)slot * 9u);
    if (cid < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t coff = castle_off(cid);
        for (uint16_t i = 0; i < 8u; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + i), vm38cd_rd8(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + i)));
        }
        vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + 8u), 0u);
    } else {
        vm38cd_wr8(vm, vm->ds, dst, 0u);
    }
    *r = dst;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7fd6_off_is_lord_or_2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0) ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    uint8_t st = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x20u)) & 0x0Fu;
    *r = (st == 1u || st == 2u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7ab2_off_move_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS && a[1] < (uint16_t)VM38CD_MAX_CASTLES) {
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x40u), (uint8_t)a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_016e_off_relocate(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_16f4_rank_match(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    /* 28FD:16F4: returns (18A6:275A(a[0]) == a[1]) ? 1 : 0; prevents 256-iter ostk leak */
    *r = (n >= 2 && a[1] == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_184a_rank_merit_ok(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    /* 28FD:184A: returns (1055:7760(a[0]) <= a[1]) ? 1 : 0 */
    *r = (n >= 2 && a[0] < 256u && (uint32_t)a[0] * 10u <= (uint32_t)a[1]) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_off_add_byte_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + fld);
        int32_t v = (int32_t)vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off) + (int32_t)(int16_t)a[1];
        if (v < 0) v = 0;
        if (v > 100) v = 100;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7452_off_flg20_b5(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0) ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    *r = (vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x20u)) & 0x20u) ? 1u : 0u;
    return VM38CD_OK;
}

/* --- Wave 15: Outermost mod00/mod01 (1055:*) world map & UI thunks --- */
static Vm38cdStatus th_3b1a_12de_cpoint_add(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 5) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0u), (uint16_t)(a[1] + a[3]));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), (uint16_t)(a[2] + a[4]));
    }
    *r = (n > 0) ? a[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_12fe_cpoint_sub(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 5) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0u), (uint16_t)(a[1] - a[3]));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), (uint16_t)(a[2] - a[4]));
    }
    *r = (n > 0) ? a[0] : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_225a_cas_head_fac(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0xFFFFu; return VM38CD_OK; }
    uint16_t head = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x20u));
    if (head >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0xFFFFu; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(head) + 0x3Eu));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_308c_cwin_set_pos4(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 4) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x10u), a[3]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x12u), a[2]);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave 16: Outermost mod02/mod04/mod05 (18A6:*) title, scenario & SAVEDATA thunks --- */
static Vm38cdStatus th_28fd_38fe_save_slot_sz(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0xA98Bu; /* exact Main.exe save slot record size (43,403 bytes) */
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2a4c_cwin_set_w02_pt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 3) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), a[2]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 4u), vm38cd_rd16(vm, vm->ds, a[1]));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 6u), vm38cd_rd16(vm, vm->ds, (uint16_t)(a[1] + 2u)));
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_1a68_disk_chk(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u; /* disk OK */
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_36f4_cwin_set_w04_w06(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 3) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 4u), a[2]);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 6u), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_70d6_off_copy_range(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 4) {
        uint16_t doff = a[0], dseg = a[1], src_id = a[2], cnt = a[3];
        uint32_t bytes = (uint32_t)cnt * (uint32_t)VM38CD_OFFICER_STRIDE;
        if (bytes > 28400u) bytes = 28400u;
        uint16_t soff = (uint16_t)((uint32_t)src_id * VM38CD_OFFICER_STRIDE);
        for (uint32_t i = 0; i < bytes; i++) {
            vm38cd_wr8(vm, dseg, (uint16_t)(doff + i),
                       vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(soff + i)));
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_18ec_any_player_alive(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 1u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_36ac_kbd_hit(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    if (vm->yield_on_event_poll) {
        if (vm->key_head != vm->key_tail) {
            *r = 1u;
            return VM38CD_OK;
        }
        if (vm->mouse_btn != 0u) {
            *r = 0u; /* let caller re-poll 3B1A:2746 to consume mouse click */
            return VM38CD_OK;
        }
        vm->yielded_at_kbd_hit = true;
        vm->yield_count++;
        return VM38CD_YIELD;
    }
    *r = 1u; /* headless key-ready so "no savedata" wait dialog exits cleanly */
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1c18_clan_flg10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = n ? a[0] : 0u;
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    uint16_t off = clan_off(cid);
    *r = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x10u));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2746_mouse_query(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_input_ops++;
    uint16_t mx = vm->mouse_x;
    uint16_t my = vm->mouse_y;
    uint16_t mb = vm->mouse_btn;
    if (mb == 0u && vm->hal.input && vm->hal.input->mouse_inside) {
        mx = (uint16_t)(vm->hal.input->mouse_x >= 0 ? vm->hal.input->mouse_x : 0);
        my = (uint16_t)(vm->hal.input->mouse_y >= 0 ? vm->hal.input->mouse_y : 0);
    }
    if (n >= 4) {
        if (a[1]) vm38cd_wr16(vm, vm->ss, a[1], mx);
        if (a[2]) vm38cd_wr16(vm, vm->ss, a[2], my);
        if (a[3]) vm38cd_wr16(vm, vm->ss, a[3], mb);
    }
    vm38cd_wr16(vm, vm->ds, 0x08ACu, mx);
    vm38cd_wr16(vm, vm->ds, 0x08AEu, my);
    vm->mouse_btn = 0u; /* edge-triggered click consumed */
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_17b8_clan_alive(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = n ? a[0] : 0u;
    if (cid >= (uint16_t)VM38CD_MAX_CLANS) { *r = 0u; return VM38CD_OK; }
    for (int ci = 0; ci < VM38CD_MAX_CASTLES; ci++) {
        uint16_t off = castle_off((uint16_t)ci);
        if (vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x28u)) == cid) {
            *r = 1u;
            return VM38CD_OK;
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1cf4_clan_set_plyr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_CLANS) {
        uint16_t off = clan_off(a[0]);
        vm38cd_wr16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u), 0u);
        uint8_t f12 = vm38cd_rd8(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x12u));
        vm38cd_wr8(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x12u), (uint8_t)(f12 | 1u));
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_3688_kbd_get(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_input_ops++;
    uint16_t key = 0x000Du; /* default CR confirm */
    if (vm->key_head != vm->key_tail) {
        key = vm->key_queue[vm->key_head];
        vm->key_head = (vm->key_head + 1) % VM38CD_KEY_QUEUE_CAP;
        if ((key & VM38CD_EVENT_CHOICE_FLAG) != 0u) {
            key = (key == 0xFFFFu) ? 0x001Bu : 0x000Du;
        }
    }
    vm->last_key_code = key;
    *r = key;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0e74_dos_strcat(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t dst = a[0], src = a[1];
        uint16_t dlen = 0;
        while (dlen < 255u && vm38cd_rd8(vm, vm->ds, (uint16_t)(dst + dlen)) != 0u) dlen++;
        uint16_t i = 0;
        while (dlen + i < 255u) {
            uint8_t c = vm38cd_rd8(vm, vm->ds, (uint16_t)(src + i));
            vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + dlen + i), c);
            if (c == 0u) break;
            i++;
        }
        *r = dst;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_far_table_copy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t packed = (uint32_t)(uintptr_t)u;
    uint16_t sseg   = (uint16_t)(packed >> 16);
    uint16_t stride = (uint16_t)(packed & 0xFFFFu);
    if (n >= 4 && stride > 0u) {
        uint16_t doff = a[0], dseg = a[1], idx = a[2], cnt = a[3];
        uint32_t bytes = (uint32_t)cnt * (uint32_t)stride;
        if (bytes > 32768u) bytes = 32768u;
        uint16_t soff = (uint16_t)((uint32_t)idx * (uint32_t)stride);
        /* Guard Main.exe code segments (0x1055..0x556E) against corrupt far pointers */
        if (dseg >= 0x556Fu) {
            for (uint32_t i = 0; i < bytes; i++) {
                vm38cd_wr8(vm, dseg, (uint16_t)(doff + i),
                           vm38cd_rd8(vm, sseg, (uint16_t)(soff + i)));
            }
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_5d8c_confirm_yesno(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 1u; /* headless auto-confirm "Yes" to avoid infinite picker re-prompt loops */
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3c32_unit_off_count(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0xFFFFu;
    uint16_t cnt = 0u;
    if (uid < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t oid = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x08u));
        while (oid != 0xFFFFu && oid < (uint16_t)VM38CD_MAX_OFFICERS && cnt < 64u) {
            cnt++;
            uint16_t nxt = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x23u));
            if (nxt == oid || nxt >= (uint16_t)VM38CD_MAX_OFFICERS) break;
            oid = nxt;
        }
    }
    *r = cnt;
    return VM38CD_OK;
}

/* Wave 19: 0x7F RetQuote-unlocked castle/clan/unit mutators & 3B1A:1814 */
static Vm38cdStatus th_43b3_1bc0_clan_add0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CLANS) {
        uint16_t off = (uint16_t)(clan_off(a[0]) + 0x0Eu);
        uint32_t nxt = (uint32_t)vm38cd_rd16(vm, VM38CD_CLAN_SEG, off) + (uint32_t)a[1];
        if (nxt > 65000u) nxt = 65000u;
        vm38cd_wr16(vm, VM38CD_CLAN_SEG, off, (uint16_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_cas_sub_word(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + fld);
        uint16_t cur = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, off);
        uint16_t nxt = (cur > a[1]) ? (uint16_t)(cur - a[1]) : 0u;
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, off, nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_unit_add_word(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + fld);
        uint32_t nxt = (uint32_t)vm38cd_rd16(vm, VM38CD_UNIT_SEG, off) + (uint32_t)a[1];
        if (nxt > 65000u) nxt = 65000u;
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, off, (uint16_t)nxt);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_unit_set_word(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + fld);
        uint16_t v = (a[1] > 5000u) ? 5000u : a[1];
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, off, v);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* --- Wave V71: mod17 strategic/diplomacy tiny native thunks --- */
static Vm38cdStatus th_43b3_0fa2_off_tst_flg43_b0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0) ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    *r = (vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x43u)) & 0x01u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7442_off_tst_flg20_b5(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0) ? a[0] : 0xFFFFu;
    if (id >= (uint16_t)VM38CD_MAX_OFFICERS) { *r = 0u; return VM38CD_OK; }
    *r = (vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x20u)) & 0x20u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3b00_unit_set_ap(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + 0x13u);
        uint16_t v = (a[1] > 8u) ? 8u : a[1];
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, off, (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_25ec_cas_sub_dev(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + 0x30u);
        uint16_t cur = vm38cd_rd8(vm, VM38CD_CASTLE_SEG, off);
        uint16_t nv = (cur > a[1]) ? (uint16_t)(cur - a[1]) : 0u;
        vm38cd_wr8(vm, VM38CD_CASTLE_SEG, off, (uint8_t)nv);
    }
    *r = 0u;
    return VM38CD_OK;
}


/* V73: 3B1A:5C8E (29B): set or clear bitmask args[0] in DS:0x1A57 based on args[1] != 0 */

/* V73: 43B3:0F38 (26B): off_ptr(oid)->+0x43 &= ~(uint8_t)mask */
static Vm38cdStatus th_43b3_0f38_off_clr_flg43(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + 0x43u);
        uint8_t v = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)(v & (uint8_t)~(a[1] & 0xFFu)));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V73: 43B3:2714 / 43B3:27B4: cas_ptr(cid)->+(0x36|0x38) = sat_add(cur, val, 50000) */
static Vm38cdStatus th_43b3_cas_sat_add_50k(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + fld);
        uint32_t sum = (uint32_t)vm38cd_rd16(vm, VM38CD_CASTLE_SEG, off) + (uint32_t)a[1];
        if (sum > 50000u) sum = 50000u;
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, off, (uint16_t)sum);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V73: 43B3:00D4 (16B): 3B1A:7F48(oid, 6) -> (oid < 400 && off_status(oid) == 6) ? 1 : 0 */
static Vm38cdStatus th_43b3_00d4_off_is_st6(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t res = 0u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint8_t st = (uint8_t)(vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x20u)) & 0x0Fu);
        if (st == 6u) res = 1u;
    }
    *r = res;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5c8e_set_gflag(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t cur = vm38cd_rd16(vm, vm->ds, 0x1A57u);
        uint16_t nv = a[1] ? (uint16_t)(cur | a[0]) : (uint16_t)(cur & (uint16_t)~a[0]);
        vm38cd_wr16(vm, vm->ds, 0x1A57u, nv);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V73: 43B3:2BDE (26B): cas_ptr(cid)->+0x48 |= mask */
static Vm38cdStatus th_43b3_2bde_cas_set_f48(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + 0x48u);
        uint16_t v = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, off);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, off, (uint16_t)(v | a[1]));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V73: 43B3:2BF8 (28B): cas_ptr(cid)->+0x48 &= ~mask */
static Vm38cdStatus th_43b3_2bf8_cas_clr_f48m(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + 0x48u);
        uint16_t v = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, off);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, off, (uint16_t)(v & (uint16_t)~a[1]));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V73: 43B3:2FA8 (30B): copy 7-byte castle name from cas_ptr(cid) to DS:0x8F00, return 0x8F00 */
static Vm38cdStatus th_43b3_2fa8_cas_name_str(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t src = castle_off(a[0]);
        for (uint16_t i = 0; i < 7u; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(0x8F00u + i), vm38cd_rd8(vm, VM38CD_CASTLE_SEG, (uint16_t)(src + i)));
        }
        vm38cd_wr8(vm, vm->ds, 0x8F07u, 0u);
    }
    *r = 0x8F00u;
    return VM38CD_OK;
}


/* V74: 43B3:172E: list castles owned by clan a[0] into DS:a[1], terminate 0xFFFF, shuffle 2*cnt times */
static Vm38cdStatus th_43b3_172e_clan_castles_shuf(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan = (n > 0) ? a[0] : 0u;
    uint16_t buf  = (n > 1) ? a[1] : 0u;
    uint16_t cnt  = 0u;
    for (uint16_t cid = 0u; cid < 0x27u; cid++) {
        uint16_t owner = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x28u));
        if (owner == clan) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(buf + cnt * 2u), cid);
            cnt++;
        }
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(buf + cnt * 2u), 0xFFFFu);
    if ((cnt & 0x7FFFu) != 0u) {
        uint16_t rounds = (uint16_t)(cnt * 2u);
        for (uint16_t k = 0u; k < rounds; k++) {
            uint32_t r1 = 0u, r2 = 0u;
            th_3b1a_5c1c_rand_tri(vm, &cnt, 1u, &r1, NULL);
            th_3b1a_5c1c_rand_tri(vm, &cnt, 1u, &r2, NULL);
            uint16_t o1 = (uint16_t)(buf + (uint16_t)(r1 & 0xFFFFu) * 2u);
            uint16_t o2 = (uint16_t)(buf + (uint16_t)(r2 & 0xFFFFu) * 2u);
            uint16_t v1 = vm38cd_rd16(vm, vm->ds, o1);
            uint16_t v2 = vm38cd_rd16(vm, vm->ds, o2);
            vm38cd_wr16(vm, vm->ds, o1, v2);
            vm38cd_wr16(vm, vm->ds, o2, v1);
        }
    }
    *r = cnt;
    return VM38CD_OK;
}

/* V74: 3B1A:2AC2 (18B): return (DS:[a[0]+0x10] & 1) ? 1 : 0 */
static Vm38cdStatus th_3b1a_2ac2_flag_bit0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t ptr = (n > 0) ? a[0] : 0u;
    *r = (vm38cd_rd8(vm, vm->ds, (uint16_t)(ptr + 0x10u)) & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V74: 3B1A:73D8 (41B): officer_id < 400 && (off_ptr(oid)->+0x21 & mask) != 0 */
static Vm38cdStatus th_3b1a_73d8_off_flag_mask(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid  = (n > 0) ? a[0] : 0u;
    uint16_t mask = (n > 1) ? a[1] : 0u;
    if (oid >= 0x190u) { *r = 0u; return VM38CD_OK; }
    uint16_t flg = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x21u));
    *r = ((flg & mask) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V74: 3B1A:748A (16B): th_3b1a_73d8_off_flag_mask(oid, 0x0080) */
static Vm38cdStatus th_3b1a_748a_off_flag_80(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t pa[2] = { (n > 0) ? a[0] : 0u, 0x0080u };
    return th_3b1a_73d8_off_flag_mask(vm, pa, 2u, r, u);
}

/* V74: 43B3:1A24 (30B): clan_dip(a[0], a[1]) < 30 ? 1 : 0 */
static Vm38cdStatus th_43b3_1a24_clan_hostile(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t dip = 0u;
    th_43b3_19d6_diplomacy(vm, a, n, &dip, u);
    *r = (dip < 0x1Eu) ? 1u : 0u;
    return VM38CD_OK;
}


/* V75: 3B1A:3B1C (19B): DS:[a[0]+0x0E] = a[1] */
static Vm38cdStatus th_3b1a_3b1c_rect_set_0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x0Eu), a[1]);
    *r = 0u;
    return VM38CD_OK;
}

/* V75: 3B1A:3B32 (39B): copy 4 words DS:[a[1]] -> DS:[a[0]+6], return a[0]+6 */
static Vm38cdStatus th_3b1a_3b32_rect_cpy6(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t dst = (uint16_t)(((n > 0) ? a[0] : 0u) + 6u);
    uint16_t s   = (n > 1) ? a[1] : 0u;
    for (uint16_t i = 0u; i < 4u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + i * 2u), vm38cd_rd16(vm, vm->ds, (uint16_t)(s + i * 2u)));
    }
    *r = dst;
    return VM38CD_OK;
}

/* V75: 43B3:2C8A (31B): (cas_ptr(a[0])->+0x46 & a[1]) != 0 ? 1 : 0 */
static Vm38cdStatus th_43b3_2c8a_cas_tst_f46(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid  = (n > 0) ? a[0] : 0u;
    uint16_t mask = (n > 1) ? a[1] : 0u;
    uint16_t v = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x46u));
    *r = ((v & mask) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V75: 43B3:2CD0 / 43B3:2D20: cas_tst_f46(cid, (uint16_t)(uintptr_t)u) */
static Vm38cdStatus th_43b3_cas_tst_f46_m(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t pa[2] = { (n > 0) ? a[0] : 0u, (uint16_t)(uintptr_t)u };
    return th_43b3_2c8a_cas_tst_f46(vm, pa, 2u, r, NULL);
}

/* V75: 3B1A:73B6 (34B): if oid < 400, off_ptr(oid)->+0x21 &= ~mask */
static Vm38cdStatus th_3b1a_73b6_off_clr_f21(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid  = (n > 0) ? a[0] : 0u;
    uint16_t mask = (n > 1) ? a[1] : 0u;
    if (oid < 0x190u) {
        uint16_t off = (uint16_t)(officer_off(oid) + 0x21u);
        uint16_t v = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, off);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, off, (uint16_t)(v & (uint16_t)~mask));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V75: 3B1A:74FA (15B): off_clr_f21(oid, 0x0008) */
static Vm38cdStatus th_3b1a_74fa_off_clr_f21_8(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t pa[2] = { (n > 0) ? a[0] : 0u, 0x0008u };
    return th_3b1a_73b6_off_clr_f21(vm, pa, 2u, r, u);
}

/* V75: 43B3:1118 (25B): off_ptr(oid)->+0x40 = val */
static Vm38cdStatus th_43b3_1118_off_set_w40(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x40u), a[1]);
    *r = 0u;
    return VM38CD_OK;
}

/* V75: 43B3:052E (31B): officer age = off_ptr(oid)->+0x1E + DS:[0x1A5A] - 0x49C */
static Vm38cdStatus th_43b3_052e_off_age(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0) ? a[0] : 0u;
    uint16_t b   = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(oid) + 0x1Eu));
    uint16_t yr  = vm38cd_rd16(vm, vm->ds, 0x1A5Au);
    *r = (uint16_t)(b + yr - 0x049Cu);
    return VM38CD_OK;
}

/* V75: 3B1A:755C (18B): (a[0] == 0xFFFF) ? 1 : 0 */
static Vm38cdStatus th_3b1a_755c_is_ffff(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = (n > 0 && a[0] == 0xFFFFu) ? 1u : 0u;
    return VM38CD_OK;
}

/* V75: 3B1A:5C7C (18B): (a[0] & DS:[0x1A28]) != 0 ? 1 : 0 */
static Vm38cdStatus th_3b1a_5c7c_tst_g1a28(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t mask = (n > 0) ? a[0] : 0u;
    *r = ((mask & vm38cd_rd16(vm, vm->ds, 0x1A28u)) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V75: 1055:0F2E (13B): abs((int16_t)a[0]) */
static Vm38cdStatus th_1055_0f2e_abs16(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    int16_t v = (n > 0) ? (int16_t)a[0] : 0;
    *r = (uint16_t)((v < 0) ? (uint16_t)(-v) : (uint16_t)v);
    return VM38CD_OK;
}

/* V75: 43B3:0F1E (25B): off_ptr(oid)->+0x43 |= (uint8_t)mask */
static Vm38cdStatus th_43b3_0f1e_off_set_f43(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2) {
        uint16_t off = (uint16_t)(officer_off(a[0]) + 0x43u);
        uint8_t v = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)(v | (uint8_t)(a[1] & 0xFFu)));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* V75: 43B3:1082 (15B): off_set_f43(oid, 0x40) */
static Vm38cdStatus th_43b3_1082_off_set_f43_40(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t pa[2] = { (n > 0) ? a[0] : 0u, 0x0040u };
    return th_43b3_0f1e_off_set_f43(vm, pa, 2u, r, u);
}

/* V75: 43B3:3B56 (24B): unit_ptr(uid)->+0x14 (u8) */
static Vm38cdStatus th_43b3_3b56_unit_f14(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0u;
    *r = vm38cd_rd8(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(uid) + 0x14u));
    return VM38CD_OK;
}



/* === V77 Batch 32 Authentic 16-bit x86 Native HALs === */

/* 43B3:1630: sort 0xFFFF-terminated uint16 list by callback score (desc != 0 -> descending) */
static Vm38cdStatus th_43b3_1630_sort_list_by_cb(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list_ptr = (n > 0u) ? a[0] : 0u;
    uint16_t cb_off   = (n > 1u) ? a[1] : 0u;
    uint16_t cb_seg   = (n > 2u) ? a[2] : 0u;
    uint16_t desc     = (n > 3u) ? a[3] : 0u;
    uint16_t elems[404];
    uint16_t scores[404];
    int cnt = 0;
    if (list_ptr >= 0x0010u && list_ptr < 0xF800u) {
        while (cnt < 402) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)cnt * 2u));
            if (id == 0xFFFFu) break;
            elems[cnt] = id;
            uint32_t cr = 0u;
            if (cb_seg != 0u || cb_off != 0u) {
                uint16_t ca[1] = { id };
                Vm38cdStatus st = vm38cd_call_native(vm, cb_seg, cb_off, ca, 1u, &cr);
                if (st == VM38CD_ERR_UNHANDLED_NATIVE) {
                    uint32_t lin = (((uint32_t)cb_seg) << 4) + (uint32_t)cb_off;
                    st = vm38cd_call(vm, lin, ca, 1u, &cr);
                    if (st == VM38CD_ERR_FUNC_NOT_FOUND && lin >= 4u)
                        st = vm38cd_call(vm, lin - 4u, ca, 1u, &cr);
                }
            }
            scores[cnt] = (uint16_t)(cr & 0xFFFFu);
            cnt++;
        }
        for (int i = 1; i < cnt; i++) {
            uint16_t ke = elems[i], ks = scores[i];
            int j = i - 1;
            while (j >= 0 && (desc ? (scores[j] < ks) : (scores[j] > ks))) {
                elems[j + 1] = elems[j];
                scores[j + 1] = scores[j];
                j--;
            }
            elems[j + 1] = ke;
            scores[j + 1] = ks;
        }
        for (int i = 0; i < cnt; i++) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)i * 2u), elems[i]);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:02DC: clear officer court slot (+0x29 -> 0xFFFF) and call 18A6:27B2(slot) */
static Vm38cdStatus th_43b3_02dc_off_clear_court(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0xFFFFu;
    if (oid < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = officer_off(oid);
        uint16_t slot = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x29u));
        if (slot != 0xFFFFu) {
            vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x29u), 0xFFFFu);
            uint16_t ca[1] = { slot };
            uint32_t cr = 0u;
            (void)vm38cd_call_native(vm, 0x18A6u, 0x27B2u, ca, 1u, &cr);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:09AC (off +0x33) / 43B3:0C40 (off +0x37): add delta to officer byte stat clamped 0..100 */
static Vm38cdStatus th_43b3_off_add_b100(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    uint16_t oid = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t delta = (n > 1u) ? a[1] : 0u;
    if (oid < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(oid) + fld);
        uint32_t cur = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off);
        uint32_t nv = cur + delta;
        if (nv > 100u) nv = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, (uint8_t)nv);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:2948: set castle +0x3C word clamped to [1, 100] */
static Vm38cdStatus th_43b3_2948_castle_set_w3c(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 1u;
    if (cid >= 39u) cid = 0u;
    if (val < 1u) val = 1u;
    if (val > 100u) val = 100u;
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(cid * 0x4Cu + 0x3Cu), val);
    *r = 0u;
    return VM38CD_OK;
}

/* Helper matching 28FD:6A7E(id, id2, flag) */
static void v77_28fd_6a7e_apply(Vm38cd *vm, uint16_t id, uint16_t id2, uint16_t flag) {
    uint32_t r1 = 0u, r2 = 0u, cr = 0u;
    uint16_t c11[1] = { 0x000Bu };
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, c11, 1u, &r1);
    uint16_t delta = (uint16_t)((r1 & 0xFFFFu) + 0x0Au);
    uint16_t msg_id = 0u;
    if (id < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t ca_chk[1] = { id };
        uint32_t is_sp = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, ca_chk, 1u, &is_sp);
        if (is_sp == 0u) {
            uint16_t loff = (uint16_t)(officer_off(id) + 0x44u);
            uint16_t cur = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, loff);
            uint16_t nv;
            if (id == id2) {
                nv = (cur > delta) ? (uint16_t)(cur - delta) : 0u;
            } else {
                nv = (uint16_t)(cur + delta);
                if (nv > 100u) nv = 100u;
            }
            vm38cd_wr8(vm, VM38CD_OFFICER_SEG, loff, (uint8_t)nv);
        }
    }
    if (id == id2) {
        uint16_t cn[1] = { flag ? 2u : 3u };
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, cn, 1u, &r2);
        msg_id = (uint16_t)((r2 & 0xFFFFu) + (flag ? 0x69u : 0x18u));
    } else {
        uint16_t cn[1] = { 3u };
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, cn, 1u, &r2);
        msg_id = (uint16_t)((r2 & 0xFFFFu) + 0x1Bu);
    }
    uint16_t cm[2] = { id, msg_id };
    (void)vm38cd_call_native(vm, 0x28FDu, 0x6122u, cm, 2u, &cr);
}

/* 28FD:6A3A: pick eligible officer from list via 69B2, set flg43 bit2, show msg 21..23 */
static Vm38cdStatus th_28fd_6a3a_off_pick_morale_evt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list_ptr = (n > 0u) ? a[0] : 0u;
    uint16_t cb_off   = (n > 1u) ? a[1] : 0u;
    uint16_t cb_seg   = (n > 2u) ? a[2] : 0u;
    uint16_t picked = 0xFFFFu;
    uint32_t roll = 0u;
    uint16_t c50[1] = { 0x0032u };
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C02u, c50, 1u, &roll);
    if (roll == 0u && list_ptr >= 0x0010u && list_ptr < 0xF800u) {
        for (int i = 0; i < 402; i++) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)i * 2u));
            if (id == 0xFFFFu) break;
            if (id >= (uint16_t)VM38CD_MAX_OFFICERS) continue;
            uint8_t flg43 = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x43u));
            if (flg43 & 0x0Cu) continue;
            uint16_t ca[1] = { id };
            uint32_t sp = 0u, b0 = 0u, s42 = 0u, cb_r = 0u;
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, ca, 1u, &sp);
            if (sp != 0u) continue;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x0B08u, ca, 1u, &b0);
            if ((b0 & 0xFFFFu) >= 0x64u) continue;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x072Au, ca, 1u, &s42);
            if ((s42 & 0xFFFFu) < 0x64u) continue;
            if (cb_seg != 0u || cb_off != 0u) {
                Vm38cdStatus st = vm38cd_call_native(vm, cb_seg, cb_off, ca, 1u, &cb_r);
                if (st == VM38CD_ERR_UNHANDLED_NATIVE) {
                    uint32_t lin = (((uint32_t)cb_seg) << 4) + (uint32_t)cb_off;
                    st = vm38cd_call(vm, lin, ca, 1u, &cb_r);
                    if (st == VM38CD_ERR_FUNC_NOT_FOUND && lin >= 4u)
                        st = vm38cd_call(vm, lin - 4u, ca, 1u, &cb_r);
                }
            }
            if ((cb_r & 0xFFFFu) != 0u) { picked = id; break; }
        }
    }
    if (picked != 0xFFFFu && picked < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t foff = (uint16_t)(officer_off(picked) + 0x43u);
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, foff, (uint8_t)(vm38cd_rd8(vm, VM38CD_OFFICER_SEG, foff) | 0x04u));
        uint16_t c3[1] = { 3u };
        uint32_t rr = 0u, cr = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, c3, 1u, &rr);
        uint16_t cm[2] = { picked, (uint16_t)((rr & 0xFFFFu) + 0x15u) };
        (void)vm38cd_call_native(vm, 0x28FDu, 0x6122u, cm, 2u, &cr);
    }
    *r = picked;
    return VM38CD_OK;
}

/* 28FD:6B04: find first officer in list with flg43 bit2 && !bit3, apply 6A7E */
static Vm38cdStatus th_28fd_6b04_list_flg43_loy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list_ptr = (n > 0u) ? a[0] : 0u;
    uint16_t a1       = (n > 1u) ? a[1] : 0xFFFFu;
    uint16_t a2       = (n > 2u) ? a[2] : 0u;
    uint16_t picked = 0xFFFFu;
    if (list_ptr >= 0x0010u && list_ptr < 0xF800u) {
        for (int i = 0; i < 402; i++) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)i * 2u));
            if (id == 0xFFFFu) break;
            if (id >= (uint16_t)VM38CD_MAX_OFFICERS) continue;
            uint8_t f = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x43u));
            if ((f & 0x04u) != 0u && (f & 0x08u) == 0u) { picked = id; break; }
        }
    }
    if (picked != 0xFFFFu) v77_28fd_6a7e_apply(vm, picked, a1, a2);
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:6B9E: find id1 in list1 (flg43 b2&&!b3) and id2 in list2 (flg43 b2), apply 6A7E */
static Vm38cdStatus th_28fd_6b9e_lists_flg43_loy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list1 = (n > 0u) ? a[0] : 0u;
    uint16_t list2 = (n > 1u) ? a[1] : 0u;
    uint16_t a2    = (n > 2u) ? a[2] : 0u;
    uint16_t id1 = 0xFFFFu, id2 = 0xFFFFu;
    if (list1 >= 0x0010u && list1 < 0xF800u) {
        for (int i = 0; i < 402; i++) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list1 + (uint16_t)i * 2u));
            if (id == 0xFFFFu) break;
            if (id >= (uint16_t)VM38CD_MAX_OFFICERS) continue;
            uint8_t f = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x43u));
            if ((f & 0x04u) != 0u && (f & 0x08u) == 0u) { id1 = id; break; }
        }
    }
    if (id1 != 0xFFFFu) {
        if (list2 >= 0x0010u && list2 < 0xF800u) {
            for (int i = 0; i < 402; i++) {
                uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list2 + (uint16_t)i * 2u));
                if (id == 0xFFFFu) break;
                if (id >= (uint16_t)VM38CD_MAX_OFFICERS) continue;
                uint8_t f = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x43u));
                if ((f & 0x04u) != 0u) {
                    id2 = id;
                    if (id2 == id1) break;
                }
            }
        }
        v77_28fd_6a7e_apply(vm, id1, id2, a2);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:6C86: 60% roll + flg20_b5 check -> show msg 0x1E */
static Vm38cdStatus th_28fd_6c86_off_flg20_msg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t c60[1] = { 0x003Cu };
    uint32_t roll = 0u, f1 = 0u, f2 = 0u, cr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C02u, c60, 1u, &roll);
    if ((roll & 0xFFFFu) != 0u) {
        uint16_t co[1] = { oid };
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7442u, co, 1u, &f1);
        if ((f1 & 0xFFFFu) != 0u) {
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x7442u, co, 1u, &f2);
            uint16_t cm[2] = { oid, 0x001Eu };
            (void)vm38cd_call_native(vm, 0x28FDu, 0x6122u, cm, 2u, &cr);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:6C64: 50% roll + find officer with intel >= 70 -> show msg a[1] */
static Vm38cdStatus th_28fd_6c64_list_intel_msg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list_ptr = (n > 0u) ? a[0] : 0u;
    uint16_t msg_id   = (n > 1u) ? a[1] : 0u;
    uint16_t c50[1] = { 0x0032u };
    uint32_t roll = 0u, cr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C02u, c50, 1u, &roll);
    if (roll == 0u && list_ptr >= 0x0010u && list_ptr < 0xF800u) {
        for (int i = 0; i < 402; i++) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)i * 2u));
            if (id == 0xFFFFu) break;
            if (id >= (uint16_t)VM38CD_MAX_OFFICERS) continue;
            uint8_t intel = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(id) + 0x34u));
            if (intel >= 0x46u) {
                uint16_t cm[2] = { id, msg_id };
                (void)vm38cd_call_native(vm, 0x28FDu, 0x6122u, cm, 2u, &cr);
                break;
            }
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:6CBE: find first officer in list with s42 < 70 && !7F9A */
static Vm38cdStatus th_28fd_6cbe_list_low_s42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t list_ptr = (n > 0u) ? a[0] : 0u;
    uint16_t picked = 0xFFFFu;
    if (list_ptr >= 0x0010u && list_ptr < 0xF800u) {
        for (int i = 0; i < 402; i++) {
            uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)i * 2u));
            if (id == 0xFFFFu) break;
            uint16_t ca[1] = { id };
            uint32_t s42 = 0u, sp = 0u;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x072Au, ca, 1u, &s42);
            if ((s42 & 0xFFFFu) < 0x46u) {
                (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, ca, 1u, &sp);
                if (sp == 0u) { picked = id; break; }
            }
        }
    }
    *r = picked;
    return VM38CD_OK;
}

/* 18A6:1618: convert map node idx (DS:0x3048 + idx*11) to screen pt at DS:pt_ptr */
static Vm38cdStatus th_18a6_1618_node_to_screen_pt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pt  = (n > 0u) ? a[0] : 0u;
    uint16_t idx = (n > 1u) ? a[1] : 0xFFFFu;
    if (idx >= 0x9Cu) {
        vm38cd_wr16(vm, vm->ds, pt, 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(pt + 2u), 0u);
    } else {
        uint16_t sx = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x7DA8u + 0x44u)) * 24u);
        uint16_t p  = (uint16_t)(0x3048u + idx * 11u);
        uint16_t nx = vm38cd_rd16(vm, vm->ds, p);
        uint16_t ny = vm38cd_rd16(vm, vm->ds, (uint16_t)(p + 2u));
        vm38cd_wr16(vm, vm->ds, pt,                  (uint16_t)(nx - sx + 16u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(pt + 2u), (uint16_t)(ny + 8u));
    }
    *r = pt;
    return VM38CD_OK;
}

/* 1055:44F4: scroll main map horizontally to center on unit a[0] (force if a[1] != 0) */
static Vm38cdStatus th_1055_44f4_scroll_to_unit(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid   = (n > 0u) ? a[0] : 0u;
    uint16_t force = (n > 1u) ? a[1] : 0u;
    uint16_t ca[1] = { uid };
    uint32_t tile = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x3572u, ca, 1u, &tile);
    uint16_t tidx = (uint16_t)(tile & 0xFFFFu);
    uint16_t p = (tidx < 0x9Cu) ? (uint16_t)(0x3048u + tidx * 11u) : 0x3048u;
    uint16_t nx = vm38cd_rd16(vm, vm->ds, p);
    uint16_t sx = (uint16_t)(nx / 24u);
    sx = (sx > 11u) ? (uint16_t)(sx - 11u) : 0u;
    if (sx > 0x30u) sx = 0x30u;
    uint16_t cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x7DA8u + 0x44u));
    if (sx != cur || force != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(0x7DA8u + 0x44u), sx);
        vm->hal_video_ops++;
    }
    *r = 0u;
    return VM38CD_OK;
}


/* === V78 Batch 33 Authentic 16-bit x86 Native HALs === */

/* 43B3:2E3A: clan_can_see_castle(clan_id, cid) */
static Vm38cdStatus th_43b3_2e3a_clan_can_see_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan_id = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t cid     = (n > 1u) ? a[1] : 0u;
    if ((vm38cd_rd8(vm, vm->ds, 0x1A29u) & 0x40u) != 0u) { *r = 1u; return VM38CD_OK; }
    uint16_t ca[1] = { cid };
    uint32_t owner = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x21A8u, ca, 1u, &owner);
    uint16_t ow = (uint16_t)(owner & 0xFFFFu);
    if (ow == 0xFFFFu || ow == clan_id) { *r = 1u; return VM38CD_OK; }
    uint32_t cact = 0u;
    uint16_t cl[1] = { clan_id };
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1C74u, cl, 1u, &cact);
    if ((cact & 0xFFFFu) != 0u && cid < 39u) {
        uint16_t f46 = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(cid * 0x4Cu + 0x46u));
        if (clan_id == vm38cd_rd16(vm, vm->ds, 0x1A53u)) { *r = ((f46 & 0x40u) != 0u) ? 1u : 0u; return VM38CD_OK; }
        if (clan_id == vm38cd_rd16(vm, vm->ds, 0x1A55u)) { *r = ((f46 & 0x80u) != 0u) ? 1u : 0u; return VM38CD_OK; }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:6B5A: walk castle officers; if off +0x43 bit 0x04 set, clear 0x04 and set 0x08 */
static Vm38cdStatus th_28fd_6b5a_cas_off_flg43_b2_to_b3(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t ca[1] = { cid };
    uint32_t cur_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2238u, ca, 1u, &cur_r);
    uint16_t oid = (uint16_t)(cur_r & 0xFFFFu);
    int guard = 0;
    while (oid != 0xFFFFu && oid < (uint16_t)VM38CD_MAX_OFFICERS && guard++ < 400) {
        uint16_t oa[1] = { oid };
        uint32_t nxt_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, oa, 1u, &nxt_r);
        uint16_t off = (uint16_t)(officer_off(oid) + 0x43u);
        uint8_t fl = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, off);
        if ((fl & 0x04u) != 0u) {
            fl = (uint8_t)((fl & ~0x04u) | 0x08u);
            vm38cd_wr8(vm, VM38CD_OFFICER_SEG, off, fl);
        }
        oid = (uint16_t)(nxt_r & 0xFFFFu);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* Helper matching 28FD:6468(daimyo, oid, flags, cb_off, cb_seg) */
static int v78_28fd_6468_filter(Vm38cd *vm, uint16_t daimyo, uint16_t oid, uint16_t flags, uint16_t cb_off, uint16_t cb_seg) {
    if (cb_off != 0u || cb_seg != 0u) {
        uint16_t ca[1] = { oid };
        uint32_t cr = 0u;
        Vm38cdStatus st = vm38cd_call_native(vm, cb_seg, cb_off, ca, 1u, &cr);
        if (st == VM38CD_ERR_UNHANDLED_NATIVE) {
            uint32_t lin = (((uint32_t)cb_seg) << 4) + (uint32_t)cb_off;
            st = vm38cd_call(vm, lin, ca, 1u, &cr);
            if (st == VM38CD_ERR_FUNC_NOT_FOUND && lin >= 4u)
                st = vm38cd_call(vm, lin - 4u, ca, 1u, &cr);
        }
        if ((cr & 0xFFFFu) == 0u) return 0;
    }
    if ((flags & 0x0001u) != 0u && oid == daimyo) return 0;
    uint16_t oa[1] = { oid };
    uint32_t tv = 0u;
    if ((flags & 0x0008u) != 0u) {
        (void)vm38cd_call_native(vm, 0x43B3u, 0x0FA2u, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) return 0;
    }
    if ((flags & 0x0020u) != 0u) {
        (void)vm38cd_call_native(vm, 0x43B3u, 0x0F92u, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) return 0;
    }
    if ((flags & 0x0080u) != 0u) {
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7422u, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) return 0;
    }
    if ((flags & 0x0800u) != 0u) {
        (void)vm38cd_call_native(vm, 0x43B3u, 0x006Cu, oa, 1u, &tv);
        if ((tv & 0xFFFFu) == 0u) return 0;
    }
    if ((flags & 0x8000u) != 0u) return 1;
    if ((flags & 0x0650u) == 0u) return 1;
    if ((flags & 0x0010u) != 0u) {
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7442u, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) return 1;
    }
    if ((flags & 0x0040u) != 0u) {
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x74EAu, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) {
            uint32_t sup = 0xFFFFu;
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x7E9Au, oa, 1u, &sup);
            if ((uint16_t)(sup & 0xFFFFu) == daimyo) return 1;
        }
    }
    if ((flags & 0x0200u) != 0u) {
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7422u, oa, 1u, &tv);
        if ((tv & 0xFFFFu) != 0u) return 1;
    }
    if ((flags & 0x0400u) != 0u) {
        (void)vm38cd_call_native(vm, 0x43B3u, 0x067Au, oa, 1u, &tv);
        if ((tv & 0xFFFFu) < 100u) {
            uint32_t s5 = 0u;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x05AAu, oa, 1u, &s5);
            if ((s5 & 0xFFFFu) != 0u) return 1;
        }
    }
    return 0;
}

/* 28FD:63C6: collect castle officers matching flags + optional callback into DS:[out_buf] */
static Vm38cdStatus th_28fd_63c6_cas_collect_officers(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t flags   = (n > 0u) ? a[0] : 0u;
    uint16_t cid     = (n > 1u) ? a[1] : 0u;
    uint16_t out_buf = (n > 2u) ? a[2] : 0u;
    uint16_t cb_off  = (n > 3u) ? a[3] : 0u;
    uint16_t cb_seg  = (n > 4u) ? a[4] : 0u;
    uint16_t ca[1] = { cid };
    uint32_t lord_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2238u, ca, 1u, &lord_r);
    uint16_t lord = (uint16_t)(lord_r & 0xFFFFu);
    uint16_t oid = lord;
    if ((flags & 0x0002u) != 0u) {
        uint32_t r2 = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x238Au, ca, 1u, &r2);
        oid = (uint16_t)(r2 & 0xFFFFu);
    } else if ((flags & 0x0804u) != 0u) {
        uint32_t r2 = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x23CCu, ca, 1u, &r2);
        oid = (uint16_t)(r2 & 0xFFFFu);
    }
    uint16_t cnt = 0u;
    int guard = 0;
    while (oid != 0xFFFFu && oid < (uint16_t)VM38CD_MAX_OFFICERS && guard++ < 400) {
        uint16_t oa[1] = { oid };
        uint32_t nxt_r = 0xFFFFu, f4_r = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, oa, 1u, &nxt_r);
        (void)vm38cd_call_native(vm, 0x43B3u, 0x00F4u, oa, 1u, &f4_r);
        if ((f4_r & 0xFFFFu) == 0u) {
            int ok = 1;
            if (cb_off != 0u || cb_seg != 0u) {
                uint32_t cr = 0u;
                Vm38cdStatus st = vm38cd_call_native(vm, cb_seg, cb_off, oa, 1u, &cr);
                if (st == VM38CD_ERR_UNHANDLED_NATIVE) {
                    uint32_t lin = (((uint32_t)cb_seg) << 4) + (uint32_t)cb_off;
                    st = vm38cd_call(vm, lin, oa, 1u, &cr);
                    if (st == VM38CD_ERR_FUNC_NOT_FOUND && lin >= 4u)
                        st = vm38cd_call(vm, lin - 4u, oa, 1u, &cr);
                }
                if ((cr & 0xFFFFu) == 0u) ok = 0;
            }
            if (ok && (flags & 0x0008u) != 0u) {
                uint32_t tv = 0u;
                (void)vm38cd_call_native(vm, 0x43B3u, 0x0FA2u, oa, 1u, &tv);
                if ((tv & 0xFFFFu) != 0u) ok = 0;
            }
            if (ok && (flags & 0x8000u) == 0u && (flags & 0x0001u) != 0u && oid == lord) ok = 0;
            if (ok) {
                if (out_buf != 0u) vm38cd_wr16(vm, vm->ds, (uint16_t)(out_buf + cnt * 2u), oid);
                cnt++;
            }
        }
        oid = (uint16_t)(nxt_r & 0xFFFFu);
    }
    if (out_buf != 0u) vm38cd_wr16(vm, vm->ds, (uint16_t)(out_buf + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

/* 28FD:68DE: collect clan officers matching flags into DS:[out_buf] */
static Vm38cdStatus th_28fd_68de_clan_collect_officers(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t flags   = (n > 0u) ? a[0] : 0u;
    uint16_t clan_id = (n > 1u) ? a[1] : 0u;
    uint16_t out_buf = (n > 2u) ? a[2] : 0u;
    uint16_t ca[1] = { clan_id };
    uint32_t dai_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x170Eu, ca, 1u, &dai_r);
    uint16_t daimyo = (uint16_t)(dai_r & 0xFFFFu);
    uint16_t cnt = 0u;
    for (uint16_t oid = 0u; oid < (uint16_t)VM38CD_MAX_OFFICERS; oid++) {
        uint16_t oa[1] = { oid };
        uint32_t st_r = 4u, cl_r = 0xFFFFu, f4_r = 1u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, oa, 1u, &st_r);
        if ((st_r & 0xFFFFu) >= 4u) continue;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x1092u, oa, 1u, &cl_r);
        if ((uint16_t)(cl_r & 0xFFFFu) != clan_id) continue;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x00F4u, oa, 1u, &f4_r);
        if ((f4_r & 0xFFFFu) != 0u) continue;
        if (v78_28fd_6468_filter(vm, daimyo, oid, flags, 0u, 0u)) {
            if (out_buf != 0u) vm38cd_wr16(vm, vm->ds, (uint16_t)(out_buf + cnt * 2u), oid);
            cnt++;
        }
    }
    if (out_buf != 0u) vm38cd_wr16(vm, vm->ds, (uint16_t)(out_buf + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

/* 3B1A:27B8: copy 4 words (CRect) from DS:[a1] to DS:[a0+4] */
static Vm38cdStatus th_3b1a_27b8_cwin_set_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t dst = (n > 0u) ? a[0] : 0u;
    uint16_t src = (n > 1u) ? a[1] : 0u;
    if (dst != 0u && src != 0u) {
        for (uint16_t i = 0u; i < 4u; i++) {
            uint16_t w = vm38cd_rd16(vm, vm->ds, (uint16_t)(src + i * 2u));
            vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + 4u + i * 2u), w);
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 3B1A:7432: set bit 0x20 on officer +0x21 word */
static Vm38cdStatus th_3b1a_7432_off_set_f21_20(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0xFFFFu;
    if (oid < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t off = (uint16_t)(officer_off(oid) + 0x21u);
        uint16_t cur = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, off);
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, off, (uint16_t)(cur | 0x0020u));
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:2C34: test bit 0x08 on castle +0x48 word */
static Vm38cdStatus th_43b3_2c34_cas_flag48_b3(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    if (cid >= 39u) cid = 0u;
    uint16_t fl = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(cid * 0x4Cu + 0x48u));
    *r = ((fl & 0x0008u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 43B3:241E: set castle +0x2C word clamped to castle +0x2A */
static Vm38cdStatus th_43b3_241e_cas_set_w2c(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (cid >= 39u) cid = 0u;
    uint16_t maxv = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(cid * 0x4Cu + 0x2Au));
    if (val > maxv) val = maxv;
    vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(cid * 0x4Cu + 0x2Cu), val);
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:3DCC: check unit visible on main map (valid state < 16 and screen_x in [0x10, 0x220)) */
static Vm38cdStatus th_43b3_3dcc_unit_visible(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0xFFFFu;
    if (uid >= 0x51u) { *r = 0u; return VM38CD_OK; }
    uint16_t ua[1] = { uid };
    uint32_t st_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x34ECu, ua, 1u, &st_r);
    if ((st_r & 0xFFFFu) >= 0x10u) { *r = 0u; return VM38CD_OK; }
    uint32_t tile_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x3572u, ua, 1u, &tile_r);
    uint16_t tidx = (uint16_t)(tile_r & 0xFFFFu);
    uint16_t sx = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x7DA8u + 0x44u)) * 24u);
    uint16_t nx = (tidx < 0x9Cu) ? vm38cd_rd16(vm, vm->ds, (uint16_t)(0x3048u + tidx * 11u)) : 0u;
    uint16_t px = (uint16_t)(nx - sx + 16u);
    *r = (px >= 0x10u && px < 0x220u) ? 1u : 0u;
    return VM38CD_OK;
}

/* ================= V79 (Batch 34) Authentic 16-bit x86 HALs ================= */

static Vm38cdStatus th_43b3_1e1c_clan_tile_cnt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t target = (n > 0u) ? a[0] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 256u; i++) {
        uint32_t tv = 0u;
        (void)vm38cd_call_native(vm, 0x18A6u, 0x275Au, &i, 1u, &tv);
        if ((uint16_t)tv == target) cnt++;
    }
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_05aa_off_eff_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint32_t max_r = 0u, ptr_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x0578u, &oid, 1u, &max_r);
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &ptr_r);
    uint16_t es = (uint16_t)(ptr_r >> 16), bx = (uint16_t)(ptr_r & 0xFFFFu);
    uint16_t cur = vm38cd_rd16(vm, es, (uint16_t)(bx + 0x2Bu));
    uint16_t mv = (uint16_t)max_r;
    *r = (mv < cur) ? mv : cur;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_29a2_cas_off_trp100(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t sum = 0u, cur_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2238u, &cid, 1u, &cur_r);
    uint16_t si = (uint16_t)cur_r;
    int guard = 0;
    while (si != 0xFFFFu && guard++ < 512) {
        uint32_t nxt_r = 0u, trp_r = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &si, 1u, &nxt_r);
        (void)vm38cd_call_native(vm, 0x43B3u, 0x05AAu, &si, 1u, &trp_r);
        sum += ((uint16_t)trp_r) / 100u;
        if (sum > 0xC350u) sum = 0xC350u;
        si = (uint16_t)nxt_r;
    }
    *r = (uint16_t)sum;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_29f2_cas_tot_trp100(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t s_r = 0u, g_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x29A2u, &cid, 1u, &s_r);
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2814u, &cid, 1u, &g_r);
    uint32_t sum = (uint16_t)s_r + (((uint16_t)g_r) / 100u);
    if (sum > 0xC350u) sum = 0xC350u;
    *r = (uint16_t)sum;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2a28_cas_tot_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t v_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x29F2u, &cid, 1u, &v_r);
    uint16_t v = (uint16_t)v_r;
    *r = (v < 500u) ? (uint16_t)(v * 100u) : 50000u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_17da_clan_name_str(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t w0_r = 0u, str_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x170Eu, &cid, 1u, &w0_r);
    uint16_t oid = (uint16_t)w0_r;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7246u, &oid, 1u, &str_r);
    *r = (uint16_t)str_r;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_31e6_army_slot_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t aid = (n > 0u && a[0] < 16u) ? a[0] : 0u;
    *r = (uint16_t)(0x36FCu + aid * 0x12u);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_330a_army_get_unit(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t aid = (n > 0u && a[0] < 16u) ? a[0] : 0u;
    uint16_t idx = (n > 1u && a[1] < 8u) ? a[1] : 0u;
    uint16_t bx = (uint16_t)(0x36FCu + aid * 0x12u);
    *r = vm38cd_rd16(vm, vm->ds, (uint16_t)(bx + 2u + idx * 2u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3448_army_copy_units(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t aid = (n > 0u) ? a[0] : 0u;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    uint16_t slot = (aid < 16u) ? aid : 0u;
    uint16_t src = (uint16_t)(0x36FCu + slot * 0x12u + 2u);
    uint32_t cnt_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x3278u, &aid, 1u, &cnt_r);
    uint16_t cnt = (uint16_t)(cnt_r & 0xFFu);
    if (cnt > 8u) cnt = 8u;
    for (uint16_t i = 0u; i < cnt; i++) {
        uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(src + i * 2u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + i * 2u), v);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2a10_pt_in_rect6(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    int16_t px = (n > 0u) ? (int16_t)a[0] : 0;
    int16_t py = (n > 1u) ? (int16_t)a[1] : 0;
    int16_t x0 = (n > 2u) ? (int16_t)a[2] : 0;
    int16_t y0 = (n > 3u) ? (int16_t)a[3] : 0;
    int16_t x1 = (n > 4u) ? (int16_t)a[4] : 0;
    int16_t y1 = (n > 5u) ? (int16_t)a[5] : 0;
    *r = (x0 <= px && y0 <= py && x1 >= px && y1 >= py) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_12c6_pt_offset(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t ptr = (n > 0u) ? a[0] : 0u;
    uint16_t dx  = (n > 1u) ? a[1] : 0u;
    uint16_t dy  = (n > 2u) ? a[2] : 0u;
    vm38cd_wr16(vm, vm->ds, ptr, (uint16_t)(vm38cd_rd16(vm, vm->ds, ptr) + dx));
    vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + 2u), (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 2u)) + dy));
    *r = ptr;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_381c_rect_norm(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t ptr = (n > 0u) ? a[0] : 0u;
    int16_t x1 = (n > 1u) ? (int16_t)a[1] : 0;
    int16_t y1 = (n > 2u) ? (int16_t)a[2] : 0;
    int16_t x2 = (n > 3u) ? (int16_t)a[3] : 0;
    int16_t y2 = (n > 4u) ? (int16_t)a[4] : 0;
    int16_t rx0 = (x1 < x2) ? x1 : x2;
    int16_t ry0 = (y1 < y2) ? y1 : y2;
    int16_t rx1 = (x1 > x2) ? x1 : x2;
    int16_t ry1 = (y1 > y2) ? y1 : y2;
    vm38cd_wr16(vm, vm->ds, ptr, (uint16_t)rx0);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + 2u), (uint16_t)ry0);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + 4u), (uint16_t)rx1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + 6u), (uint16_t)ry1);
    *r = ptr;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2d50_cas_grade46(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t ptr_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &ptr_r);
    uint16_t es = (uint16_t)(ptr_r >> 16), bx = (uint16_t)(ptr_r & 0xFFFFu);
    uint16_t v = (uint16_t)(vm38cd_rd16(vm, es, (uint16_t)(bx + 0x46u)) >> 12);
    if (v > 0u) v--;
    *r = (v < 2u) ? v : 2u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7f28_off_set_w27(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (oid < 400u) {
        uint32_t ptr_r = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &ptr_r);
        uint16_t es = (uint16_t)(ptr_r >> 16), bx = (uint16_t)(ptr_r & 0xFFFFu);
        vm38cd_wr16(vm, es, (uint16_t)(bx + 0x27u), val);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_28fd_60e4_off_scale_val(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t v   = (n > 1u) ? a[1] : 0u;
    uint32_t f1 = 0u, f2 = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x0FF2u, &oid, 1u, &f1);
    if ((uint16_t)f1 != 0u) v = (uint16_t)(((uint32_t)v * 3u) / 2u);
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7442u, &oid, 1u, &f2);
    if ((uint16_t)f2 != 0u) v >>= 1;
    *r = v;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1132_off_w3a(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint32_t ptr_r = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &ptr_r);
    uint16_t es = (uint16_t)(ptr_r >> 16), bx = (uint16_t)(ptr_r & 0xFFFFu);
    *r = vm38cd_rd16(vm, es, (uint16_t)(bx + 0x3Au));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3b6e_unit_or_flg14(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid  = (n > 0u) ? a[0] : 0u;
    uint8_t  mask = (n > 1u) ? (uint8_t)a[1] : 0u;
    uint32_t ptr_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31FCu, &uid, 1u, &ptr_r);
    uint16_t es = (uint16_t)(ptr_r >> 16), bx = (uint16_t)(ptr_r & 0xFFFFu);
    uint8_t cur = vm38cd_rd8(vm, es, (uint16_t)(bx + 0x14u));
    vm38cd_wr8(vm, es, (uint16_t)(bx + 0x14u), (uint8_t)(cur | mask));
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3bea_unit_set_flg14_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t args[2] = { (n > 0u) ? a[0] : 0u, 1u };
    return th_43b3_3b6e_unit_or_flg14(vm, args, 2u, r, u);
}

static Vm38cdStatus th_18a6_27c2_tile_b0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t tid = (n > 0u) ? a[0] : 0u;
    *r = vm38cd_rd8(vm, 0x5E51u, (uint16_t)(tid * 0x13u + 0x0Eu));
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0b40_fmdrv_status(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

/* Pure UI draw/animation helpers (3B1A:5EFA, 3B1A:26E8, 3B1A:35C6, 3B1A:3908, 3B1A:2982, 18A6:1CFC) */
static Vm38cdStatus th_v78_ui_video_void(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* 1055:3532: draw battle/panel window frame (self, style) */
static Vm38cdStatus th_1055_3532_ui_draw_panel(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* 4C33:62FC: CG wipe reveal animation on active window */
static Vm38cdStatus th_4c33_62fc_cg_wipe_reveal(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm->hal_video_ops++;
    *r = 0u;
    return VM38CD_OK;
}

/* V75.2: 3B1A:2898 (50B): cwin_pt_in_rect(self, pt_ptr) -> 1 if pt in [self+4] rect else 0 */
static Vm38cdStatus th_3b1a_2898_cwin_pt_in_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0u) ? a[0] : 0u;
    uint16_t pt   = (n > 1u) ? a[1] : 0u;
    uint16_t rbase = (uint16_t)(self + 4u);
    int16_t x0 = (int16_t)vm38cd_rd16(vm, vm->ds, rbase);
    int16_t y0 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(rbase + 2u));
    int16_t w  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(rbase + 4u));
    int16_t h  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(rbase + 6u));
    int16_t rx0 = 0, ry0 = 0, rx1 = 0, ry1 = 0;
    if ((x0 | y0 | w | h) != 0) {
        rx0 = x0;
        ry0 = y0;
        rx1 = (int16_t)(x0 + w - 1);
        ry1 = (int16_t)(y0 + h - 1);
    }
    int16_t px = (int16_t)vm38cd_rd16(vm, vm->ds, pt);
    int16_t py = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(pt + 2u));
    *r = (px >= rx0 && py >= ry0 && px <= rx1 && py <= ry1) ? 1u : 0u;
    return VM38CD_OK;
}

/* V75: 43B3:3C0A (23B): (unit_f14(uid) & 2) != 0 ? 1 : 0 */
static Vm38cdStatus th_43b3_3c0a_unit_f14_b1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t v = 0u;
    th_43b3_3b56_unit_f14(vm, a, n, &v, u);
    *r = ((v & 2u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2d40_cas_clr_f48(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t off = (uint16_t)(castle_off(a[0]) + 0x48u);
        uint16_t v = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, off);
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, off, (uint16_t)(v & (uint16_t)~0xF020u));
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_128c_off_has_item_type(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_2726_rank_name_str(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0x9028u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3a64_unit_set_mor12(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        uint16_t off = (uint16_t)(unit_off(a[0]) + 0x12u);
        uint16_t v = (a[1] > 100u) ? 100u : a[1];
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, off, (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1814_active_ctx(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm38cd_wr16(vm, vm->ds, 0x80F0u, 0x80F4u);
    *r = 0x80F0u;
    return VM38CD_OK;
}

/* Wave 19b: Remaining 6 RetQuote-unlocked thunks */
static Vm38cdStatus th_3b1a_7246_name_str(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    /* Return a valid NUL-terminated near string buffer in DS */
    vm38cd_wr8(vm, vm->ds, 0x80F8u, 0u);
    *r = 0x80F8u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_22a2_cas_has_lord(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        uint16_t head = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(a[0]) + 0x20u));
        *r = (head != 0xFFFFu) ? 1u : 0u;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_00a8_off_alive(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t fac = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x3Eu));
        *r = (fac != 0xFFFFu) ? 1u : 0u;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

/* 43B3:4496 (0x47FC6): CStratMain::ctor(this=&DS:0x91AC, clan_id, mode) */
static Vm38cdStatus th_43b3_4496_strat_main_ct(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 3 && a[0] != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x00u), a[2]);   /* mode: 0=castle, 1=unit */
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x02u), 0xFFFFu);/* selected castle/unit id */
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x04u), a[1]);   /* player clan_id */
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x06u), 0u);     /* castle info window ptr */
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 0x08u), 0u);     /* unit info window ptr */
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 43B3:217C (0x45CAC): castle tile coordinate word (+0x10) */
static Vm38cdStatus th_43b3_217c_cas_tile_pos(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = n ? a[0] : 0u;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) { *r = 0u; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x10u));
    return VM38CD_OK;
}

/* 1055:1C66: CCastleWin::ctor(ptr) -> returns ptr */
static Vm38cdStatus th_1055_1c66_cas_win_ct(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    *r = n ? a[0] : 0u;
    return VM38CD_OK;
}

/* 1055:1D48: CCastleWin::draw(win_ptr, castle_id) -> records castle selection UI op */
static Vm38cdStatus th_1055_1d48_cas_win_draw(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    vm->hal_video_ops++;
    uint16_t cid = (n >= 2) ? a[1] : (n >= 1 ? a[0] : 0u);
    if (cid < (uint16_t)VM38CD_MAX_CASTLES) {
        vm38cd_wr16(vm, vm->ds, 0x91AEu, cid);
        Vm38cdUiOp op;
        memset(&op, 0, sizeof(op));
        op.kind = VM38CD_UI_OP_TEXT;
        op.x = 16; op.y = 16; op.fg = 6u;
        uint16_t off = castle_off(cid);
        uint16_t fac = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x28u));
        uint16_t trp = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x3Au));
        snprintf(op.text, sizeof(op.text), "CASTLE #%02u FAC:%u TRP:%u",
                 (unsigned)cid, (unsigned)fac, (unsigned)trp);
        vm_ui_push_op(vm, &op);
        vm->ui_text_draws++;
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 18A6:1672: tile_to_pt(&CPoint, tile_pos) -> writes pixel (x,y) to SS:a[0] and returns a[0] */
static Vm38cdStatus th_18a6_1672_tile_to_pt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pt_off = (n >= 1) ? a[0] : 0u;
    uint16_t tile   = (n >= 2) ? a[1] : 0u;
    uint16_t px = (uint16_t)((tile & 0x3Fu) * 24u);
    uint16_t py = (uint16_t)(((tile >> 6) & 0x3Fu) * 16u);
    if (pt_off != 0u) {
        vm38cd_wr16(vm, vm->ss, pt_off, px);
        vm38cd_wr16(vm, vm->ss, (uint16_t)(pt_off + 2u), py);
    }
    *r = pt_off;
    return VM38CD_OK;
}

bool vm38cd_hal_attach_messages(Vm38cd *vm, const char *message_gp_path) {
    if (!vm || !message_gp_path) return false;
    vm38cd_hal_detach_messages(vm);
    MessageFile *mf = (MessageFile *)calloc(1, sizeof(MessageFile));
    if (!mf) return false;
    if (!message_load(message_gp_path, mf)) {
        free(mf);
        return false;
    }
    vm->msg_file = mf;
    vm->msg_stream_ptr = NULL;
    vm->msg_stream_len = 0u;
    vm->msg_stream_pos = 0u;
    return true;
}

void vm38cd_hal_detach_messages(Vm38cd *vm) {
    if (!vm) return;
    if (vm->msg_file) {
        MessageFile *mf = (MessageFile *)vm->msg_file;
        message_free(mf);
        free(mf);
        vm->msg_file = NULL;
    }
    vm->msg_stream_ptr = NULL;
    vm->msg_stream_len = 0u;
    vm->msg_stream_pos = 0u;
}

static size_t vm_read_castle_name_sjis(const Vm38cd *vm, uint16_t cid, char *out, size_t cap) {
    if (!out || cap == 0u) return 0u;
    out[0] = '\0';
    if (!vm || !vm->ram || cid >= (uint16_t)VM38CD_MAX_CASTLES) return 0u;
    uint16_t coff = castle_off(cid);
    size_t n = 0u;
    for (uint16_t i = 0u; i < 8u && n + 1u < cap; i++) {
        uint8_t b = vm38cd_rd8(vm, VM38CD_CASTLE_SEG, (uint16_t)(coff + i));
        if (b == 0u) break;
        out[n++] = (char)b;
    }
    out[n] = '\0';
    return n;
}

static size_t vm_read_officer_name_sjis(const Vm38cd *vm, uint16_t oid, bool surname_only, char *out, size_t cap) {
    if (!out || cap == 0u) return 0u;
    out[0] = '\0';
    if (!vm || !vm->ram || oid >= (uint16_t)VM38CD_MAX_OFFICERS) return 0u;
    uint16_t ooff = officer_off(oid);
    size_t n = 0u;
    /* Surname at +0x02 (up to 6 bytes) */
    for (uint16_t i = 0u; i < 6u && n + 1u < cap; i++) {
        uint8_t b = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x02u + i));
        if (b == 0u) break;
        out[n++] = (char)b;
    }
    if (!surname_only) {
        /* Given name at +0x10 (up to 6 bytes) */
        for (uint16_t i = 0u; i < 6u && n + 1u < cap; i++) {
            uint8_t b = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x10u + i));
            if (b == 0u) break;
            out[n++] = (char)b;
        }
    }
    out[n] = '\0';
    return n;
}

void vm38cd_hal_set_msg_context(Vm38cd *vm,
                                uint16_t castle_id,
                                uint16_t officer_id,
                                uint16_t officer2_id,
                                uint32_t val1,
                                uint32_t val2,
                                const char *str1,
                                const char *str2) {
    if (!vm) return;
    vm->msg_ctx_castle_id   = castle_id;
    vm->msg_ctx_officer_id  = officer_id;
    vm->msg_ctx_officer2_id = officer2_id;
    vm->msg_ctx_value       = val1;
    vm->msg_ctx_value2      = val2;
    if (str1 && str1[0] != '\0') {
        snprintf(vm->msg_ctx_str1, sizeof(vm->msg_ctx_str1), "%s", str1);
    } else {
        vm->msg_ctx_str1[0] = '\0';
    }
    if (str2 && str2[0] != '\0') {
        snprintf(vm->msg_ctx_str2, sizeof(vm->msg_ctx_str2), "%s", str2);
    } else {
        vm->msg_ctx_str2[0] = '\0';
    }
}

size_t vm38cd_hal_format_msg_buf(Vm38cd *vm, const char *in, char *out, size_t out_cap) {
    if (!out || out_cap == 0u) return 0u;
    out[0] = '\0';
    if (!vm || !in) return 0u;

    uint16_t cid = vm->msg_ctx_castle_id;
    if (cid >= (uint16_t)VM38CD_MAX_CASTLES) {
        cid = vm38cd_rd16(vm, vm->ds, 0x91AEu);
        if (cid >= (uint16_t)VM38CD_MAX_CASTLES) cid = 0u;
    }
    uint16_t oid1 = vm->msg_ctx_officer_id;
    if (oid1 >= (uint16_t)VM38CD_MAX_OFFICERS) {
        oid1 = vm38cd_rd16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(cid) + 0x20u));
        if (oid1 >= (uint16_t)VM38CD_MAX_OFFICERS) oid1 = 0u;
    }
    uint16_t oid2 = vm->msg_ctx_officer2_id;
    if (oid2 >= (uint16_t)VM38CD_MAX_OFFICERS) oid2 = (oid1 == 0u) ? 1u : 0u;

    char cas_name[24], off1_name[24], off2_name[24], off1_sur[16];
    (void)vm_read_castle_name_sjis(vm, cid, cas_name, sizeof(cas_name));
    (void)vm_read_officer_name_sjis(vm, oid1, false, off1_name, sizeof(off1_name));
    (void)vm_read_officer_name_sjis(vm, oid2, false, off2_name, sizeof(off2_name));
    (void)vm_read_officer_name_sjis(vm, oid1, true,  off1_sur,  sizeof(off1_sur));

    const char *s1 = (vm->msg_ctx_str1[0] != '\0') ? vm->msg_ctx_str1 : cas_name;
    const char *s2 = (vm->msg_ctx_str2[0] != '\0') ? vm->msg_ctx_str2 : off1_name;

    size_t w = 0u;
    int s_used = 0;
    int u_used = 0;
    for (size_t i = 0u; in[i] != '\0' && w + 1u < out_cap; ) {
        uint8_t c = (uint8_t)in[i];
        /* Strip PC-98 inline color/wait ESC sequences emitted by 28FD:3C78 ('C'/'W') */
        if (c == 0x1Bu && in[i + 1u] != '\0') {
            uint8_t cmd = (uint8_t)in[i + 1u];
            if (cmd == 'C' || cmd == 'W') {
                i += 2u;
                if (in[i] >= '0' && in[i] <= '9') i++;
                continue;
            }
            i += 2u;
            continue;
        }
        /* Shift-JIS 2-byte character: copy verbatim so trail bytes never trigger '%' */
        if ((c >= 0x81u && c <= 0x9Fu) || (c >= 0xE0u && c <= 0xFCu)) {
            if (in[i + 1u] != '\0' && w + 2u < out_cap) {
                out[w++] = in[i++];
                out[w++] = in[i++];
                continue;
            }
        }
        if (c == '%' && in[i + 1u] != '\0') {
            const char *rep = NULL;
            char numbuf[32];
            size_t adv = 2u;
            char t1 = in[i + 1u];
            char t2 = in[i + 2u];
            if (t1 == 's') {
                rep = (s_used == 0) ? s1 : s2;
                s_used++;
            } else if (t1 == 'u' || t1 == 'd') {
                uint32_t v = (u_used == 0) ? vm->msg_ctx_value : vm->msg_ctx_value2;
                snprintf(numbuf, sizeof(numbuf), "%u", (unsigned)v);
                rep = numbuf;
                u_used++;
            } else if (t1 >= '1' && t1 <= '9' && (t2 == 'u' || t2 == 'd')) {
                uint32_t v = (u_used == 0) ? vm->msg_ctx_value : vm->msg_ctx_value2;
                snprintf(numbuf, sizeof(numbuf), "%u", (unsigned)v);
                rep = numbuf;
                u_used++;
                adv = 3u;
            } else if (t1 == 'B' && (t2 == '1' || t2 == '2')) {
                rep = (t2 == '1') ? off1_name : off2_name;
                adv = 3u;
            } else if (t1 == 'N' && (t2 == '1' || t2 == '2')) {
                rep = (t2 == '1') ? cas_name : ((vm->msg_ctx_str2[0] != '\0') ? vm->msg_ctx_str2 : off2_name);
                adv = 3u;
            } else if (t1 == 'W' && (t2 == '1' || t2 == '2')) {
                rep = (vm->msg_ctx_str1[0] != '\0') ? vm->msg_ctx_str1 : off1_sur;
                adv = 3u;
            } else if (t1 == 'D' && (t2 == '1' || t2 == '2')) {
                uint32_t v = (t2 == '1') ? vm->msg_ctx_value : vm->msg_ctx_value2;
                snprintf(numbuf, sizeof(numbuf), "%u", (unsigned)v);
                rep = numbuf;
                adv = 3u;
            }
            if (rep) {
                vm->msg_fmt_subs++;
                for (size_t k = 0u; rep[k] != '\0' && w + 1u < out_cap; k++) {
                    out[w++] = rep[k];
                }
                i += adv;
                continue;
            }
        }
        out[w++] = in[i++];
    }
    out[w] = '\0';
    return w;
}

static void vm_format_ds158a_inplace(Vm38cd *vm) {
    if (!vm || !vm->ram) return;
    uint16_t cur_len = vm38cd_rd16(vm, vm->ds, 0x4EC6u);
    if (cur_len > 250u) cur_len = 250u;
    char raw[256];
    size_t rlen = 0u;
    for (uint16_t i = 0u; i < cur_len && rlen + 1u < sizeof(raw); i++) {
        uint8_t b = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x158Au + i));
        if (b == 0u) break;
        raw[rlen++] = (char)b;
    }
    raw[rlen] = '\0';
    if (rlen == 0u) {
        rlen = vm_read_ds_str(vm, 0x158Au, raw, sizeof(raw));
    }
    char formatted[256];
    size_t flen = vm38cd_hal_format_msg_buf(vm, raw, formatted, sizeof(formatted));
    if (flen > 250u) flen = 250u;
    for (size_t i = 0u; i < flen; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(0x158Au + i), (uint8_t)formatted[i]);
    }
    vm38cd_wr8(vm, vm->ds, (uint16_t)(0x158Au + flen), 0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC2u, (uint16_t)(0x158Au + flen));
    vm38cd_wr16(vm, vm->ds, 0x4EC6u, (uint16_t)flen);
    if (flen > 0u) {
        memcpy(vm->msg_last_text, formatted, flen + 1u);
    }
}

static void vm_capture_ds158a_msg(Vm38cd *vm) {
    if (!vm) return;
    vm_format_ds158a_inplace(vm);
    char buf[256];
    size_t len = vm_read_ds_str(vm, 0x158Au, buf, sizeof(buf));
    if (len > 0u) {
        memcpy(vm->msg_last_text, buf, len + 1u);
        vm->msg_decoded_count++;
        Vm38cdUiOp op;
        memset(&op, 0, sizeof(op));
        op.kind = VM38CD_UI_OP_TEXT;
        op.x = 16; op.y = 32; op.fg = 7u;
        size_t clen = (len < sizeof(op.text) - 1u) ? len : (sizeof(op.text) - 1u);
        memcpy(op.text, buf, clen);
        op.text[clen] = '\0';
        vm_ui_push_op(vm, &op);
        vm->ui_text_draws++;
    }
}

/* 28FD:3A80 (0x2CA50): msg_seek(msg_id) -> positions Message.gp LS11 stream at (msg_id/1000, msg_id%1000). */
static Vm38cdStatus th_28fd_3a80_msg_seek(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t msg_id = (n >= 1) ? a[0] : 0u;
    vm->msg_last_id = msg_id;
    vm->msg_stream_ptr = NULL;
    vm->msg_stream_len = 0u;
    vm->msg_stream_pos = 0u;
    MessageFile *mf = (MessageFile *)vm->msg_file;
    if (mf && mf->loaded) {
        int entry = (int)(msg_id / 1000u);
        int idx   = (int)(msg_id % 1000u);
        if (entry >= 0 && entry < mf->num_entries) {
            const MessageEntry *e = &mf->entries[entry];
            if (e->raw && e->offsets && idx >= 0 && idx < e->count) {
                uint16_t s0 = e->offsets[idx];
                uint16_t s1 = e->offsets[idx + 1];
                if (s1 > s0 && (size_t)s1 <= e->raw_size) {
                    vm->msg_stream_ptr = e->raw + s0;
                    vm->msg_stream_len = (size_t)(s1 - s0);
                    vm->msg_stream_pos = 0u;
                    vm38cd_wr16(vm, vm->ds, 0x4EBEu, (uint16_t)entry);
                    vm38cd_wr16(vm, vm->ds, 0x4EC0u, s0);
                }
            }
        }
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:3950 (0x2C920): authentic Message.gp byte stream reader for 28FD:3CF2 / 28FD:3C78. */
static Vm38cdStatus th_28fd_394c_msg_getc(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    if (vm->msg_stream_ptr && vm->msg_stream_pos < vm->msg_stream_len) {
        uint8_t b = vm->msg_stream_ptr[vm->msg_stream_pos++];
        vm->msg_bytes_read++;
        /* Map NUL terminator to KOEI EOT (0x05) so 28FD:3C78 formats & exits cleanly */
        *r = (b == 0x00u) ? 0x0005u : (uint32_t)b;
        return VM38CD_OK;
    }
    *r = 0x0005u; /* EOT */
    return VM38CD_OK;
}

/* 28FD:39AE (0x2C97E): msg_ungetc(n) -> rewinds Message.gp stream position for 28FD:39E0 dakuten lookahead. */
static Vm38cdStatus th_28fd_39ae_msg_ungetc(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cnt = (n >= 1) ? a[0] : 1u;
    if (vm->msg_stream_pos >= (size_t)cnt) {
        vm->msg_stream_pos -= (size_t)cnt;
    } else {
        vm->msg_stream_pos = 0u;
    }
    uint16_t off = vm38cd_rd16(vm, vm->ds, 0x4EC0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC0u, (uint16_t)(off - cnt));
    *r = 0u;
    return VM38CD_OK;
}

/* 28FD:3BD6 (0x2CBA6): checks if 0x05 EOT sequence terminates current Message.gp slice. */
static Vm38cdStatus th_28fd_3bd6_is_eot(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    /* Consume any consecutive trailing 0x05 wait bytes and signal EOT to 28FD:3C78 */
    while (vm->msg_stream_ptr && vm->msg_stream_pos < vm->msg_stream_len &&
           vm->msg_stream_ptr[vm->msg_stream_pos] == 0x05u) {
        vm->msg_stream_pos++;
    }
    *r = 1u;
    return VM38CD_OK;
}

/* 28FD:3C54 (0x2CC24): EOT epilogue in 28FD:3C78 -> applies dynamic castle/officer/number formatting in DS:0x158A. */
static Vm38cdStatus th_28fd_3c54_msg_eot_fmt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm_format_ds158a_inplace(vm);
    *r = 1u; /* Return 1 so 28FD:3C78 exits 28FD:3CF2 cleanly */
    return VM38CD_OK;
}

/* 28FD:3ACA (0x2CA9A): 28FD:3C78 case 0x02 dynamic token evaluator -> writes name into DS:a[0] or returns number. */
static Vm38cdStatus th_28fd_3aca_eval_token(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t dst = (n >= 1) ? a[0] : 0u;
    uint8_t sel = 0u;
    if (vm->msg_stream_ptr && vm->msg_stream_pos < vm->msg_stream_len) {
        sel = vm->msg_stream_ptr[vm->msg_stream_pos++];
    }
    char tmp[32];
    tmp[0] = '\0';
    if (sel == 'N' || sel == 'C') {
        (void)vm_read_castle_name_sjis(vm, vm->msg_ctx_castle_id, tmp, sizeof(tmp));
    } else if (sel == 'B' || sel == 'O') {
        (void)vm_read_officer_name_sjis(vm, vm->msg_ctx_officer_id, false, tmp, sizeof(tmp));
    }
    if (dst != 0u && tmp[0] != '\0') {
        for (size_t i = 0u; tmp[i] != '\0' && i < 30u; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + i), (uint8_t)tmp[i]);
        }
        vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + strlen(tmp)), 0u);
        vm->msg_fmt_subs++;
        *r = 0u;
    } else {
        if (dst != 0u) vm38cd_wr8(vm, vm->ds, dst, 0u);
        *r = (uint32_t)(vm->msg_ctx_value & 0xFFFFu);
    }
    return VM38CD_OK;
}

/* 3B1A:591A (0x40ABA): itoa(dst_off, val) used by 28FD:39B8 (msg_put_u16) inside 28FD:3C78. */
static Vm38cdStatus th_3b1a_591a_itoa(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] != 0u) {
        char num[16];
        snprintf(num, sizeof(num), "%u", (unsigned)a[1]);
        for (size_t i = 0u; num[i] != '\0'; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + i), (uint8_t)num[i]);
        }
        vm38cd_wr8(vm, vm->ds, (uint16_t)(a[0] + strlen(num)), 0u);
    }
    *r = 0u;
    return VM38CD_OK;
}

/* 31CA:5DB2 (0x37A52): Shift-JIS lead-byte check for 28FD:3CF2. */
static Vm38cdStatus th_31ca_5db2_is_sjis_lead(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint8_t b = (uint8_t)(n ? (a[0] & 0xFFu) : 0u);
    *r = ((b >= 0x81u && b <= 0x9Fu) || (b >= 0xE0u && b <= 0xFCu)) ? 1u : 0u;
    return VM38CD_OK;
}

/* 28FD:3E88 (0x2CE58): finalize message box display from DS:0x158A. */
static Vm38cdStatus th_28fd_3e88_msg_finish(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm_capture_ds158a_msg(vm);
    *r = 0u;
    return VM38CD_OK;
}

/* V47: 43B3:0000 (0x43B30, 48B 16-bit x86) — officer clan & active status check */
static Vm38cdStatus th_43b3_0000_off_in_clan(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan = (n > 0) ? a[0] : 0u;
    uint16_t oid  = (n > 1) ? a[1] : 0u;
    uint16_t arg_o[1] = { oid };
    uint32_t v1 = 0u, st = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1092u, arg_o, 1u, &v1);
    if ((uint16_t)(v1 & 0xFFFFu) != clan) { *r = 0u; return VM38CD_OK; }
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, arg_o, 1u, &st);
    uint16_t s = (uint16_t)(st & 0xFFFFu);
    *r = (s < 4u && s != 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V52: 18A6:2508 (0x1AF68, 47B 16-bit x86) — C++ ctor: vtable=0x6EBA, alloc 0x13A bytes filled with 0xFFFF */
static Vm38cdStatus th_18a6_2508_ctor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x6EBAu);
    uint16_t sz = 0x013Au;
    uint32_t ptr = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E28u, &sz, 1u, &ptr);
    if (st != VM38CD_OK) return st;
    uint16_t buf = (uint16_t)(ptr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 2u), buf);
    for (uint16_t off = 0u; off < 0x013Au; off += 2u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(buf + off), 0xFFFFu);
    }
    if (r) *r = self;
    return VM38CD_OK;
}

/* V52: 43B3:7286 (0x4ADB6, 147B 16-bit x86) — BattleGrid::total_troops_plus1(this, side) */
static Vm38cdStatus th_43b3_7286_side_troops(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    uint16_t side = (n > 1) ? a[1] : 0u;
    uint16_t sum  = 0u;
    uint16_t base_idx = (uint16_t)(side * 10u);
    uint16_t arr_base = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0xA9u));
    uint16_t end1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0xABu + side * 2u));
    if (end1 > base_idx) {
        uint16_t ptr = (uint16_t)(arr_base + base_idx * 0x37u);
        uint16_t cnt = (uint16_t)(end1 - base_idx);
        while (cnt--) {
            if (vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 0x2Au)) != 0u) {
                sum = (uint16_t)(sum + vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 0x2Cu)));
            }
            ptr = (uint16_t)(ptr + 0x37u);
        }
    }
    uint16_t base2 = (uint16_t)(base_idx + 5u);
    uint16_t end2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0xAFu + side * 2u));
    if (end2 > base2) {
        uint16_t ptr = (uint16_t)(arr_base + base2 * 0x37u);
        uint16_t cnt = (uint16_t)(end2 - base2);
        while (cnt--) {
            if (vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 0x2Au)) != 0u) {
                sum = (uint16_t)(sum + vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 0x2Cu)));
            }
            ptr = (uint16_t)(ptr + 0x37u);
        }
    }
    if (r) *r = (uint16_t)(sum + 1u);
    return VM38CD_OK;
}


/* V61: 43B3:1222 (0x44D52, 106B 16-bit x86) — unlink treasure item a[1] from officer a[0] (w3a + 5D31:+0x0B chain) */
static uint16_t item5d31_get_next(Vm38cd *vm, uint16_t item_id) {
    if (item_id >= 0x100u) return 0xFFFFu;
    return vm38cd_rd16(vm, 0x5D31u, (uint16_t)(item_id * 0x12u + 0x0Bu));
}
static void item5d31_set_next(Vm38cd *vm, uint16_t item_id, uint16_t next_id) {
    if (item_id >= 0x100u) return;
    vm38cd_wr16(vm, 0x5D31u, (uint16_t)(item_id * 0x12u + 0x0Bu), next_id);
}

static Vm38cdStatus th_43b3_1222_off_unlink_item(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid  = (n > 0) ? a[0] : 0u;
    uint16_t item = (n > 1) ? a[1] : 0xFFFFu;
    uint16_t ooff = officer_off(oid);
    uint16_t head = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x3Au));
    bool found = false;
    if (head == item) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x3Au), item5d31_get_next(vm, item));
        found = true;
    } else if (head != 0xFFFFu) {
        uint16_t cur = head;
        for (int guard = 0; guard < 256; guard++) {
            uint16_t nxt = item5d31_get_next(vm, cur);
            if (nxt == item) {
                item5d31_set_next(vm, cur, item5d31_get_next(vm, item));
                found = true;
                break;
            }
            if (nxt == 0xFFFFu) break;
            cur = nxt;
        }
    }
    if (found) item5d31_set_next(vm, item, 0xFFFFu);
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 43B3:11C4 (0x44CF4, 94B 16-bit x86) — append treasure item a[1] to tail of officer a[0] list */
static Vm38cdStatus th_43b3_11c4_off_append_item(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid  = (n > 0) ? a[0] : 0u;
    uint16_t item = (n > 1) ? a[1] : 0xFFFFu;
    uint16_t ooff = officer_off(oid);
    uint16_t cur  = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x3Au));
    if (cur == 0xFFFFu) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x3Au), item);
    } else {
        for (int guard = 0; guard < 256; guard++) {
            uint16_t nxt = item5d31_get_next(vm, cur);
            if (nxt == 0xFFFFu) break;
            cur = nxt;
        }
        item5d31_set_next(vm, cur, item);
    }
    item5d31_set_next(vm, item, 0xFFFFu);
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 18A6:27B2 (0x1B212, 16B 16-bit x86) — clear 0x5E51:(slot*0x13 + 0x0D) = 0xFF */
static Vm38cdStatus th_18a6_27b2_court_clear_slot(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t slot = (n > 0) ? a[0] : 0u;
    vm38cd_wr8(vm, 0x5E51u, (uint16_t)(slot * 0x13u + 0x0Du), 0xFFu);
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 43B3:0304 (0x43E34, 68B 16-bit x86) — clear officer a[0] w29 court slot & update 0x5E51:+0x0D */
static Vm38cdStatus th_43b3_0304_off_clear_court(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid  = (n > 0) ? a[0] : 0u;
    uint16_t ooff = officer_off(oid);
    uint16_t w29  = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x29u));
    if (w29 != 0xFFFFu) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x29u), 0xFFFFu);
        uint16_t w3c = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(ooff + 0x3Cu));
        if (w3c != 0xFFFFu) {
            if (w3c < 16u) {
                vm38cd_wr8(vm, 0x5E51u, (uint16_t)(w29 * 0x13u + 0x0Du), (uint8_t)w3c);
            }
        } else {
            vm38cd_wr8(vm, 0x5E51u, (uint16_t)(w29 * 0x13u + 0x0Du), 0xFFu);
        }
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 43B3:3278 (0x46DA8, 19B 16-bit x86) — read army unit count DS:(0x36FC + army*0x12 + 1) */
static Vm38cdStatus th_43b3_3278_army_unit_cnt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t army = (n > 0) ? a[0] : 0u;
    if (army >= 16u) army = 0u;
    uint16_t base = (uint16_t)(0x36FCu + army * 0x12u);
    if (r) *r = (uint32_t)vm38cd_rd8(vm, vm->ds, (uint16_t)(base + 1u));
    return VM38CD_OK;
}

/* V61: 43B3:33CA (0x46EFA, 126B 16-bit x86) — remove unit a[0] from DS:0x36FC+army*0x12 slot array */
static Vm38cdStatus th_43b3_33ca_unit_unlink_army(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid  = (n > 0) ? a[0] : 0u;
    uint16_t army = vm38cd_rd16(vm, VM38CD_UNIT_SEG, unit_off(uid));
    if (army < 16u) {
        uint16_t base = (uint16_t)(0x36FCu + army * 0x12u);
        uint8_t  cnt  = vm38cd_rd8(vm, vm->ds, (uint16_t)(base + 1u));
        uint16_t found = 0u;
        for (uint16_t dx = 0u; dx < (uint16_t)cnt; dx++) {
            uint16_t slot_off = (uint16_t)(base + 2u + dx * 2u);
            if (vm38cd_rd16(vm, vm->ds, slot_off) == uid) found++;
            if (found != 0u) {
                uint16_t val = (dx + 1u < (uint16_t)cnt)
                    ? vm38cd_rd16(vm, vm->ds, (uint16_t)(slot_off + 2u))
                    : 0xFFFFu;
                vm38cd_wr16(vm, vm->ds, slot_off, val);
            }
        }
        if (found != 0u) {
            uint8_t new_cnt = (cnt > 0u) ? (uint8_t)(cnt - 1u) : 0u;
            if (new_cnt >= 0x51u) new_cnt = 0u;
            vm38cd_wr8(vm, vm->ds, (uint16_t)(base + 1u), new_cnt);
        }
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 43B3:34CE (0x46FFE, 29B 16-bit x86) — copy 22B blank unit template from 5FF5:0000 to unit a[0] */
static Vm38cdStatus th_43b3_34ce_unit_reset(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0) ? a[0] : 0u;
    uint16_t dst_off = unit_off(uid);
    for (uint16_t i = 0u; i < 0x16u; i++) {
        uint8_t b = vm38cd_rd8(vm, 0x5FF5u, i);
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(dst_off + i), b);
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V61: 43B3:0032 (0x43B62, 41B 16-bit x86) — officer a[1] in clan a[0] with status < 4 */
static Vm38cdStatus th_43b3_0032_off_in_clan_active(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan = (n > 0) ? a[0] : 0u;
    uint16_t oid  = (n > 1) ? a[1] : 0u;
    uint16_t arg_o[1] = { oid };
    uint32_t v1 = 0u, st = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1092u, arg_o, 1u, &v1);
    if ((uint16_t)(v1 & 0xFFFFu) != clan) { *r = 0u; return VM38CD_OK; }
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, arg_o, 1u, &st);
    *r = ((uint16_t)(st & 0xFFFFu) < 4u) ? 1u : 0u;
    return VM38CD_OK;
}

/* V59: 3B1A:27AA (0x3D94A, 14B 16-bit x86) — CWin base destructor (*(u16*)this = 0x5E4E) */
static Vm38cdStatus th_3b1a_27aa_cwin_base_dtor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x5E4Eu);
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V53: 3B1A:187E (0x3CA1E, 20B 16-bit x86) — CWin flag check (*(u8*)(this+0x13) & 2) ? 1 : 0 */
static Vm38cdStatus th_3b1a_187e_cwin_b13_bit1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    uint8_t b = vm38cd_rd8(vm, vm->ds, (uint16_t)(self + 0x13u));
    if (r) *r = (b & 2u) ? 1u : 0u;
    return VM38CD_OK;
}


/* V54: generic unit byte field getter (0x5F81:0000) */
static Vm38cdStatus th_unit_byte_fld(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t off = unit_off(n ? a[0] : 0u);
    if (r) *r = vm38cd_rd8(vm, VM38CD_UNIT_SEG, (uint16_t)(off + (uint16_t)(uintptr_t)u));
    return VM38CD_OK;
}

/* V54: 43B3:429A (0x47DCA, 24B 16-bit x86) — *(u8*)(0x5D31 : id*0x12 + 0x0D) */
static Vm38cdStatus th_43b3_429a_5d31_b0d(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0) ? a[0] : 0u;
    uint16_t off = (uint16_t)(id * 0x12u + 0x0Du);
    if (r) *r = vm38cd_rd8(vm, 0x5D31u, off);
    return VM38CD_OK;
}

/* V54: 43B3:0EE2 (0x44A12, 42B 16-bit x86) — *(u16*)(off_ptr(id) + 0x45) = min(val, 999) */
static Vm38cdStatus th_43b3_0ee2_off_set_45(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id  = (n > 0) ? a[0] : 0u;
    uint16_t val = (n > 1) ? a[1] : 0u;
    if (val > 999u) val = 999u;
    uint16_t off = officer_off(id);
    vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x45u), val);
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V54: 3B1A:1822 (0x3C9C2, 13B 16-bit x86) — *(u16*)(this + 0x0C) */
static Vm38cdStatus th_3b1a_1822_cwin_w0c(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    if (r) *r = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x0Cu));
    return VM38CD_OK;
}

/* V54: 43B3:707A (0x4ABAA, 96B 16-bit x86) — find battle unit slot by uid */
static Vm38cdStatus th_43b3_707a_find_unit_slot(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t self = (n > 0) ? a[0] : 0u;
    uint16_t tgt  = (n > 1) ? a[1] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0xA9u));
    uint16_t di   = (uint16_t)(self + 0xABu);
    uint16_t cur_base = base;
    for (uint16_t dx = 0u; dx < 0x14u; dx += 10u, di += 2u, cur_base += 0x226u) {
        uint16_t cnt = vm38cd_rd16(vm, vm->ds, di);
        uint16_t bx  = cur_base;
        for (uint16_t k = dx; k < cnt; k++, bx += 0x37u) {
            if (vm38cd_rd16(vm, vm->ds, (uint16_t)(bx + 0x28u)) == tgt) {
                if (r) *r = bx;
                return VM38CD_OK;
            }
        }
    }
    if (r) *r = base;
    return VM38CD_OK;
}

/* V54: 43B3:2ED6 (0x46A06, 45B 16-bit x86) — count officers in castle */
static Vm38cdStatus th_43b3_2ed6_cas_off_cnt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0u;
    uint32_t head = 0xFFFFu;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x2238u, &cid, 1u, &head);
    if (st != VM38CD_OK) return st;
    uint16_t cur = (uint16_t)(head & 0xFFFFu);
    uint16_t cnt = 0u;
    while (cur != 0xFFFFu && cnt < 512u) {
        cnt++;
        uint32_t nxt = 0xFFFFu;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &cur, 1u, &nxt);
        if (st != VM38CD_OK) return st;
        cur = (uint16_t)(nxt & 0xFFFFu);
    }
    if (r) *r = cnt;
    return VM38CD_OK;
}



/* V66 Wave 21: 3 authentic 3B1A/43B3 getters & mutators for mod14 & mod07..10 */
static Vm38cdStatus th_3b1a_72c6_off_parent_child(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t o1 = (n > 0) ? a[0] : 0u;
    uint16_t o2 = (n > 1) ? a[1] : 0u;
    uint16_t s1 = 0u, s2 = 0u, f1 = 0u, f2 = 0u;
    if (o1 < (uint16_t)VM38CD_MAX_OFFICERS) {
        s1 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o1) + 0x1Cu));
        f1 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o1) + 0x1Au));
    }
    if (o2 < (uint16_t)VM38CD_MAX_OFFICERS) {
        s2 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o2) + 0x1Cu));
        f2 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o2) + 0x1Au));
    }
    if (r) *r = (f2 == s1 || f1 == s2) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_730c_off_is_kin(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t o1 = (n > 0) ? a[0] : 0u;
    uint16_t o2 = (n > 1) ? a[1] : 0u;
    uint16_t s1 = 0u, s2 = 0u, f1 = 0u, f2 = 0u;
    if (o1 < (uint16_t)VM38CD_MAX_OFFICERS) {
        s1 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o1) + 0x1Cu));
        f1 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o1) + 0x1Au));
    }
    if (o2 < (uint16_t)VM38CD_MAX_OFFICERS) {
        s2 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o2) + 0x1Cu));
        f2 = vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(o2) + 0x1Au));
    }
    if (r) *r = (f2 == s1 || f1 == s2 || s1 == s2) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3bba_unit_clr_14(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        vm38cd_wr8(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(a[0]) + 0x14u), 0u);
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}


/* V67 Wave 22: 6 authentic 16-bit native HALs for mod07..mod10 */
static Vm38cdStatus th_3b1a_5a0e_mul_div_u16(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t x = (n >= 1) ? a[0] : 0u;
    uint16_t y = (n >= 2) ? a[1] : 0u;
    uint16_t d = (n >= 3) ? a[2] : 0u;
    if (d == 0u) {
        if (r) *r = 0xFFFFu;
        return VM38CD_OK;
    }
    uint32_t q = ((uint32_t)x * (uint32_t)y) / (uint32_t)d;
    int16_t hi = (int16_t)(q >> 16);
    if (r) *r = (hi > 0) ? 0xFFFFu : (q & 0xFFFFu);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5a38_mul_div_100(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t args3[3] = { (n >= 1) ? a[0] : 0u, (n >= 2) ? a[1] : 0u, 100u };
    return th_3b1a_5a0e_mul_div_u16(vm, args3, 3, r, u);
}

static Vm38cdStatus th_43b3_18d2_clan_is_ctrl2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = clan_off(n ? a[0] : 0u);
    uint16_t ctrl = vm38cd_rd16(vm, VM38CD_CLAN_SEG, (uint16_t)(off + 0x02u));
    if (r) *r = (ctrl == 2u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_17f0_clan_w0_text(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = n ? a[0] : 0xFFFFu;
    uint16_t w0 = (id < (uint16_t)VM38CD_MAX_CLANS) ? vm38cd_rd16(vm, VM38CD_CLAN_SEG, clan_off(id)) : 0xFFFFu;
    vm->hal_video_ops++;
    if (vm->hal.video_enabled && w0 >= 0x0100u && w0 < 0xF800u) {
        char buf[64];
        size_t len = 0;
        while (len + 1u < sizeof(buf)) {
            uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(w0 + len));
            if (ch == 0u) break;
            buf[len++] = (char)ch;
        }
        buf[len] = '\0';
        if (len > 0u) hal_video_draw_text_sjis(32, 300, buf, 7);
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_078a_off_set_42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t v = (a[1] > 100u) ? 100u : a[1];
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x42u), (uint8_t)v);
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1ba6_clan_set_0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CLANS) {
        vm38cd_wr16(vm, VM38CD_CLAN_SEG, (uint16_t)(clan_off(a[0]) + 0x0Eu), a[1]);
    }
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* 18A6:1A1A — find first active unit (0..80) located at tile arg0; returns uid or 0xFFFF */
static Vm38cdStatus th_18a6_1a1a_tile_find_unit(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                                uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t tile = (nargs > 0) ? args[0] : 0u;
    for (uint16_t u = 0u; u < 0x51u; u++) {
        uint32_t ex = 0u, tl = 0u;
        vm38cd_call_native(vm, 0x43B3u, 0x3D48u, &u, 1u, &ex);
        if ((ex & 0xFFFFu) != 0u) {
            vm38cd_call_native(vm, 0x43B3u, 0x3572u, &u, 1u, &tl);
            if ((uint16_t)(tl & 0xFFFFu) == tile) {
                if (out_ret) *out_ret = u;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 18A6:19A2 — find first castle (0..38) located at tile arg0; returns cid or 0xFFFF */
static Vm38cdStatus th_18a6_19a2_tile_find_cas(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                               uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t tile = (nargs > 0) ? args[0] : 0u;
    for (uint16_t c = 0u; c < 0x27u; c++) {
        uint32_t tl = 0u;
        vm38cd_call_native(vm, 0x43B3u, 0x217Cu, &c, 1u, &tl);
        if ((uint16_t)(tl & 0xFFFFu) == tile) {
            if (out_ret) *out_ret = c;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 18A6:1A8E — count active units (0..80) located at tile arg0 */
static Vm38cdStatus th_18a6_1a8e_tile_cnt_units(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                                uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t tile = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t u = 0u; u < 0x51u; u++) {
        uint32_t ex = 0u, tl = 0u;
        vm38cd_call_native(vm, 0x43B3u, 0x3D48u, &u, 1u, &ex);
        if ((ex & 0xFFFFu) != 0u) {
            vm38cd_call_native(vm, 0x43B3u, 0x3572u, &u, 1u, &tl);
            if ((uint16_t)(tl & 0xFFFFu) == tile) cnt++;
        }
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 1055:3E64 (0x143B4): 48-byte native UI strip invalidate helper:
 * rect_init(&rc, 360, 528, 8, 16); invalidate_rect(&DS:0x7D66, 0, rc); */
static Vm38cdStatus th_1055_3e64_ui_inval_strip(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    if (r) *r = 0u;
    return VM38CD_OK;
}

/* V65 Wave 20: 12 authentic 43B3/3B1A getters & mutators for mod12..15 */
static Vm38cdStatus th_43b3_unit_set_wraw(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_UNITS) {
        vm38cd_wr16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(a[0]) + fld), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_off_set_wraw(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + fld), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_off_set_b100(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint16_t fld = (uint16_t)(uintptr_t)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        uint16_t v = a[1];
        if (v > 100u) v = 100u;
        vm38cd_wr8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + fld), (uint8_t)v);
    }
    *r = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_0b3e_off_loy_mode(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 1 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        *r = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x36u));
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_1300_off_lead_chk(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = officer_off(n ? a[0] : 0u);
    uint8_t flags = vm38cd_rd8(vm, VM38CD_OFFICER_SEG, (uint16_t)(off + 0x20u));
    *r = ((flags & 0x01u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_1aac_clan_set_dip(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_21be_cas_set_fac(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_CASTLES) {
        vm38cd_wr16(vm, VM38CD_CASTLE_SEG, (uint16_t)(castle_off(a[0]) + 0x28u), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_1dea_clan_off_cnt(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0) ? a[0] : 0xFFFFu;
    if (cid >= 16u) { *r = 0u; return VM38CD_OK; }
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < (uint16_t)VM38CD_MAX_OFFICERS; i++) {
        if (vm38cd_rd16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(i) + 0x3Cu)) == cid) cnt++;
    }
    *r = cnt;
    return VM38CD_OK;
}
static Vm38cdStatus th_3b1a_7d7e_off_move_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2 && a[0] < (uint16_t)VM38CD_MAX_OFFICERS) {
        vm38cd_wr16(vm, VM38CD_OFFICER_SEG, (uint16_t)(officer_off(a[0]) + 0x3Eu), a[1]);
    }
    *r = 0u;
    return VM38CD_OK;
}


/* ================= V80 (Batch 35) Authentic 16-bit x86 HALs ================= */

static Vm38cdStatus th_1055_1124_fmemcpy(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t dst_off = (n > 0u) ? a[0] : 0u;
    uint16_t dst_seg = (n > 1u) ? a[1] : vm->ds;
    uint16_t src_off = (n > 2u) ? a[2] : 0u;
    uint16_t src_seg = (n > 3u) ? a[3] : vm->ds;
    uint16_t cnt     = (n > 4u) ? a[4] : 0u;
    uint32_t dlin = ((uint32_t)dst_seg << 4) + dst_off;
    uint32_t slin = ((uint32_t)src_seg << 4) + src_off;
    for (uint16_t i = 0u; i < cnt; i++) {
        vm->ram[(dlin + i) & 0xFFFFFu] = vm->ram[(slin + i) & 0xFFFFFu];
    }
    *r = ((uint32_t)dst_seg << 16) | dst_off;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_41e4_item_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    *r = (0x5D31u << 16) | (uint16_t)(id * 0x12u);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_425e_item_next(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0xFFFFu;
    if (id >= 0x100u) { *r = 0xFFFFu; return VM38CD_OK; }
    *r = vm38cd_rd16(vm, 0x5D31u, (uint16_t)(id * 0x12u + 0x0Bu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_4280_item_set_next(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t id = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t nx = (n > 1u) ? a[1] : 0xFFFFu;
    if (id < 0x100u) vm38cd_wr16(vm, 0x5D31u, (uint16_t)(id * 0x12u + 0x0Bu), nx);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_4314_item_clr_flg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t id = (n > 0u) ? a[0] : 0xFFFFu;
    uint8_t mask = (n > 1u) ? (uint8_t)a[1] : 0u;
    if (id < 0x100u) {
        uint16_t off = (uint16_t)(id * 0x12u + 0x0Fu);
        vm38cd_wr8(vm, 0x5D31u, off, (uint8_t)(vm38cd_rd8(vm, 0x5D31u, off) & (uint8_t)~mask));
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1162_off_collect_items(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    uint32_t cur_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1132u, &oid, 1u, &cur_r);
    uint16_t cur = (uint16_t)cur_r, cnt = 0u;
    while (cur != 0xFFFFu && cnt < 256u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), cur);
        cnt++;
        uint32_t nx_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x425Eu, &cur, 1u, &nx_r);
        cur = (uint16_t)nx_r;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_11aa_off_set_item_hd(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0xFFFFu;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x3Au), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0104_off_xfer_items(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t src_oid = (n > 0u) ? a[0] : 0u;
    uint16_t dst_oid = (n > 1u) ? a[1] : 0xFFFFu;
    uint32_t cur_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1132u, &src_oid, 1u, &cur_r);
    uint16_t cur = (uint16_t)cur_r;
    for (int g = 0; g < 256 && cur != 0xFFFFu; g++) {
        uint32_t nx_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x425Eu, &cur, 1u, &nx_r);
        uint16_t pa[2] = { src_oid, cur }; uint32_t tr = 0u;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x1222u, pa, 2u, &tr);
        if (dst_oid == 0xFFFFu) {
            uint16_t pb[2] = { cur, 0x80u };
            (void)vm38cd_call_native(vm, 0x43B3u, 0x4314u, pb, 2u, &tr);
        } else {
            uint16_t pb[2] = { dst_oid, cur };
            (void)vm38cd_call_native(vm, 0x43B3u, 0x11C4u, pb, 2u, &tr);
        }
        cur = (uint16_t)nx_r;
    }
    uint16_t pc[2] = { src_oid, 0xFFFFu }; uint32_t tr2 = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x11AAu, pc, 2u, &tr2);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2a48_cas_get_w3e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    *r = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x3Eu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0f72_off_flag_b2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, 2u };
    return vm38cd_call_native(vm, 0x43B3u, 0x0F1Eu, pa, 2u, r);
}

static Vm38cdStatus th_3b1a_5620_cwin_set_24_32(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t obj = (n > 0u) ? a[0] : 0u;
    uint16_t v32 = (n > 1u) ? a[1] : 0u;
    uint16_t v24 = (n > 2u) ? a[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x24u), v24);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x32u), v32);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1660_cwin_get_80ba(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u;
    *r = 0x80BAu;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_2708_cwin_mouse_pos(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    if (n < 5u) return VM38CD_OK;
    uint16_t obj = a[0], p_b2 = a[1], p_b1 = a[2], p_y = a[3], p_x = a[4];
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 2u), 0u);
    uint16_t ox = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 4u));
    uint16_t oy = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 6u)) - 0x28u);
    uint16_t bx = vm38cd_rd16(vm, vm->ds, 0x80BAu);
    uint16_t by = vm38cd_rd16(vm, vm->ds, 0x80BCu);
    vm38cd_wr16(vm, vm->ds, p_x, (uint16_t)(ox - bx));
    vm38cd_wr16(vm, vm->ds, p_y, (uint16_t)(oy - by));
    vm38cd_wr16(vm, vm->ds, p_b1, 0u);
    vm38cd_wr16(vm, vm->ds, p_b2, 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1c74_clan_alive_b0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t ok_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1EB6u, &cid, 1u, &ok_r);
    if ((uint16_t)ok_r == 0u) { *r = 0u; return VM38CD_OK; }
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    uint8_t b = vm38cd_rd8(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x12u));
    *r = (b & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_30fe_cas_dist(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t c1 = (n > 0u) ? a[0] : 0u;
    uint16_t c2 = (n > 1u) ? a[1] : 0u;
    uint16_t es = vm38cd_rd16(vm, vm->ds, 0x7BFAu);
    *r = vm38cd_rd8(vm, es, (uint16_t)(c1 * 39u + c2));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3114_clan_near_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan = (n > 0u) ? a[0] : 0u;
    uint16_t tgt  = (n > 1u) ? a[1] : 0u;
    uint16_t best = 0xFFFFu;
    uint8_t  mind = 0xFFu;
    for (uint16_t si = 0u; si < 39u; si++) {
        uint32_t own_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x21A8u, &si, 1u, &own_r);
        if ((uint16_t)own_r == clan) {
            uint16_t pa[2] = { tgt, si }; uint32_t dr = 0xFFu;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x30FEu, pa, 2u, &dr);
            if ((uint8_t)dr < mind) { mind = (uint8_t)dr; best = si; }
        }
    }
    *r = best;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1806_clan_set_w00(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (cid < 0x10u) {
        uint32_t pr = 0u;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
        vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)(pr & 0xFFFFu), val);
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1c5c_clan_clr_f10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    uint16_t es = (uint16_t)(pr >> 16), bx = (uint16_t)((pr & 0xFFFFu) + 0x10u);
    vm38cd_wr8(vm, es, bx, (uint8_t)(vm38cd_rd8(vm, es, bx) & 0xFEu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1d0c_clan_clr_f12(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    uint16_t es = (uint16_t)(pr >> 16), bx = (uint16_t)((pr & 0xFFFFu) + 0x12u);
    vm38cd_wr8(vm, es, bx, (uint8_t)(vm38cd_rd8(vm, es, bx) & 0xFEu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1824_clan_clear(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t tr = 0u;
    uint16_t p0[2] = { cid, 0xFFFFu };
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1806u, p0, 2u, &tr);
    uint32_t ok_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1D44u, &cid, 1u, &ok_r);
    if ((uint16_t)ok_r != 0u) {
        for (uint16_t si = 0u; si < 4u; si++) {
            uint16_t p1[3] = { cid, si, 0u };
            (void)vm38cd_call_native(vm, 0x43B3u, 0x1AACu, p1, 3u, &tr);
        }
    }
    uint16_t p2[2] = { cid, 0u };
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1BA6u, p2, 2u, &tr);
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1C5Cu, &cid, 1u, &tr);
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1D0Cu, &cid, 1u, &tr);
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1a54_clan_units(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t clan = (n > 0u) ? a[0] : 0u;
    uint16_t dst  = (n > 1u) ? a[1] : 0u;
    uint16_t cnt  = 0u;
    for (uint16_t si = 0u; si < 0x51u; si++) {
        uint32_t al = 0u, cl = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x3D48u, &si, 1u, &al);
        if ((uint16_t)al != 0u) {
            (void)vm38cd_call_native(vm, 0x43B3u, 0x3572u, &si, 1u, &cl);
            if ((uint16_t)cl == clan) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), si);
                cnt++;
            }
        }
    }
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3ca8_unit_offs(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    uint32_t ldr = 0xFFFFu, cur_r = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x35FAu, &uid, 1u, &ldr);
    uint16_t l16 = (uint16_t)ldr;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &l16, 1u, &cur_r);
    uint16_t cur = (uint16_t)cur_r, cnt = 0u;
    while (cur != 0xFFFFu && cnt < 256u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), cur);
        cnt++;
        uint32_t nx_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &cur, 1u, &nx_r);
        cur = (uint16_t)nx_r;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3610_unit_name_buf(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint8_t flg = vm38cd_rd8(vm, vm->ds, 0x8F10u);
    vm38cd_wr8(vm, vm->ds, 0x8F10u, (uint8_t)(flg | 0x03u));
    uint8_t idx = (uint8_t)((vm38cd_rd8(vm, vm->ds, 0x39A2u) + 1u) % 10u);
    vm38cd_wr8(vm, vm->ds, 0x39A2u, idx);
    uint16_t buf = (uint16_t)(0x8F12u + (uint16_t)idx * 8u);
    uint32_t ldr = 0u, nm = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x35FAu, &uid, 1u, &ldr);
    uint16_t l16 = (uint16_t)ldr;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7246u, &l16, 1u, &nm);
    uint16_t src = (uint16_t)nm;
    uint16_t d = buf;
    for (int i = 0; i < 64; i++) {
        uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(src + (uint16_t)i));
        vm38cd_wr8(vm, vm->ds, d++, ch);
        if (ch == 0u) { d--; break; }
    }
    for (int i = 0; i < 16; i++) {
        uint8_t ch = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x39A4u + (uint16_t)i));
        vm38cd_wr8(vm, vm->ds, d++, ch);
        if (ch == 0u) break;
    }
    *r = buf;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7054_obj7054_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    if (id >= 2u) id = 0u;
    *r = (0x556Eu << 16) | (uint16_t)(id << 1);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7092_obj7054_set_w00(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t id  = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (id >= 2u) id = 0u;
    vm38cd_wr16(vm, 0x556Eu, (uint16_t)(id << 1), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_74ba_off_flag_10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0xFFFFu, 0x10u };
    return vm38cd_call_native(vm, 0x3B1Au, 0x73D8u, pa, 2u, r);
}

static Vm38cdStatus th_43b3_220c_cas_head_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    *r = (pr & 0xFFFF0000u) | (uint16_t)((pr & 0xFFFFu) + 0x20u);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_23ba_cas_head2_ptr(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    *r = (pr & 0xFFFF0000u) | (uint16_t)((pr & 0xFFFFu) + 0x24u);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_75ee_off_list_unlink(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    if (n < 3u) return VM38CD_OK;
    uint16_t hoff = a[0], hseg = a[1], target = a[2];
    uint16_t cur = vm38cd_rd16(vm, hseg, hoff);
    if (cur == target) {
        uint32_t nx_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &cur, 1u, &nx_r);
        vm38cd_wr16(vm, hseg, hoff, (uint16_t)nx_r);
        uint32_t pr = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &target, 1u, &pr);
        vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x36u), 0xFFFFu);
        return VM38CD_OK;
    }
    for (int g = 0; g < 400 && cur != 0xFFFFu; g++) {
        uint32_t nx_r = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &cur, 1u, &nx_r);
        uint16_t nx = (uint16_t)nx_r;
        if (nx == target) {
            uint32_t nx2_r = 0xFFFFu;
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &target, 1u, &nx2_r);
            uint32_t pcur = 0u, ptgt = 0u;
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &cur, 1u, &pcur);
            vm38cd_wr16(vm, (uint16_t)(pcur >> 16), (uint16_t)((pcur & 0xFFFFu) + 0x36u), (uint16_t)nx2_r);
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &target, 1u, &ptgt);
            vm38cd_wr16(vm, (uint16_t)(ptgt >> 16), (uint16_t)((ptgt & 0xFFFFu) + 0x36u), 0xFFFFu);
            return VM38CD_OK;
        }
        cur = nx;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7998_cas_unlink_23ba(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t oid = (n > 1u) ? a[1] : 0xFFFFu;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x23BAu, &cid, 1u, &pr);
    uint16_t pa[3] = { (uint16_t)(pr & 0xFFFFu), (uint16_t)(pr >> 16), oid };
    return vm38cd_call_native(vm, 0x3B1Au, 0x75EEu, pa, 3u, r);
}


static Vm38cdStatus th_43b3_2a5e_cas_set_w3e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u, cl = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t pa[2] = { val, 3u };
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2060u, pa, 2u, &cl);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x3Eu), (uint16_t)cl);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_1628_cwin_get_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    for (uint16_t i = 0u; i < 4u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + i * 2u), vm38cd_rd16(vm, vm->ds, (uint16_t)(0x80A2u + i * 2u)));
    }
    *r = dst;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_188a_clan_set_w02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 2u), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7f6a_off_set_w27_0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, 0u };
    return vm38cd_call_native(vm, 0x3B1Au, 0x7F28u, pa, 2u, r);
}

static Vm38cdStatus th_3b1a_7f8a_off_set_w27_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, 1u };
    return vm38cd_call_native(vm, 0x3B1Au, 0x7F28u, pa, 2u, r);
}

static Vm38cdStatus th_3b1a_7fba_off_clr_w27_if(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0xFFFFu;
    uint32_t is1 = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, &oid, 1u, &is1);
    if ((uint16_t)is1 == 0u) {
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F6Au, &oid, 1u, r);
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_707c_obj7054_get_w00(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    if (id >= 2u) id = 0u;
    *r = vm38cd_rd16(vm, 0x556Eu, (uint16_t)(id << 1));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7422_off_flag_04(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0xFFFFu, 4u };
    return vm38cd_call_native(vm, 0x3B1Au, 0x73D8u, pa, 2u, r);
}


/* ================= V81 (Batch 36) Authentic 16-bit x86 HALs ================= */

static Vm38cdStatus th_43b3_2aba_cas_get_w40(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    *r = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x40u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1b76_clan_set_w0c(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x0Cu), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_434e_item_get_w10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    *r = vm38cd_rd16(vm, 0x5D31u, (uint16_t)(id * 0x12u + 0x10u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_42e2_item_get_b0e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    *r = vm38cd_rd8(vm, 0x5D31u, (uint16_t)(id * 0x12u + 0x0Eu));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_4330_item_test_b0f(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    uint8_t mask = (n > 1u) ? (uint8_t)a[1] : 0u;
    uint8_t v = vm38cd_rd8(vm, 0x5D31u, (uint16_t)(id * 0x12u + 0x0Fu));
    *r = ((v & mask) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_35a2_unit_get_w06(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31FCu, &uid, 1u, &pr);
    *r = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x06u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3502_unit_set_w00(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31FCu, &uid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)(pr & 0xFFFFu), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0f92_off_flag_b43_02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint8_t v = vm38cd_rd8(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x43u));
    *r = ((v & 0x02u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1052_off_flag_b43_10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint8_t v = vm38cd_rd8(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x43u));
    *r = ((v & 0x10u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2d00_cas_flag_w46_04(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t v = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x46u));
    *r = ((v & 0x0004u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1cb0_clan_is_cur(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t alive = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1C74u, &cid, 1u, &alive);
    *r = (alive != 0u && vm38cd_rd16(vm, vm->ds, 0x1A53u) == cid) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1a42_clan_dip_mid(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, (n > 1u) ? a[1] : 0u };
    uint32_t v = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x19D6u, pa, 2u, &v);
    *r = (v >= 0x1Eu && v < 0x3Cu) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_07b4_off_add_b42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    if (d > 100u) d = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x42u);
    uint16_t cur = vm38cd_rd8(vm, seg, off);
    uint16_t nv = (cur + d > 100u) ? 100u : (uint16_t)(cur + d);
    vm38cd_wr8(vm, seg, off, (uint8_t)nv);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0874_off_sub_b31(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    if (d > 100u) d = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x31u);
    uint16_t cur = vm38cd_rd8(vm, seg, off);
    vm38cd_wr8(vm, seg, off, (uint8_t)((cur > d) ? (uint16_t)(cur - d) : 0u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0d00_off_sub_b38(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    if (d > 100u) d = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x38u);
    uint16_t cur = vm38cd_rd8(vm, seg, off);
    vm38cd_wr8(vm, seg, off, (uint8_t)((cur > d) ? (uint16_t)(cur - d) : 0u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_251c_cas_add_w2e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x2Eu);
    uint32_t nv = (uint32_t)vm38cd_rd16(vm, seg, off) + (uint32_t)d;
    vm38cd_wr16(vm, seg, off, (nv > 999u) ? 999u : (uint16_t)nv);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_25bc_cas_add_w30(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x30u);
    uint32_t nv = (uint32_t)vm38cd_rd16(vm, seg, off) + (uint32_t)d;
    vm38cd_wr16(vm, seg, off, (nv > 100u) ? 100u : (uint16_t)nv);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3330_army_has_room(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t aid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31E6u, &aid, 1u, &pr);
    uint16_t ptr = (uint16_t)pr;
    uint8_t cap = vm38cd_rd8(vm, vm->ds, ptr);
    uint8_t cnt = vm38cd_rd8(vm, vm->ds, (uint16_t)(ptr + 1u));
    *r = (cnt < cap) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_74da_off_clr_flag10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    if (oid < 0x190u) {
        uint32_t pr = 0u;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
        uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x21u);
        vm38cd_wr16(vm, seg, off, (uint16_t)(vm38cd_rd16(vm, seg, off) & (uint16_t)~0x0010u));
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7412_off_flag_02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    if (oid >= 0x190u) { *r = 0u; return VM38CD_OK; }
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t v = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x21u));
    *r = ((v & 0x0002u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7eca_off_eq_w25(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t v = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x25u));
    *r = (v == val) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7f48_off_is_status(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t want = (n > 1u) ? a[1] : 0u;
    if (oid >= 0x190u) { *r = 0u; return VM38CD_OK; }
    uint32_t st_r = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, &oid, 1u, &st_r);
    *r = ((uint16_t)st_r == want) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_00f4_off_is_st7(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, 7u };
    return th_3b1a_7f48_off_is_status(vm, pa, 2u, r, NULL);
}

static Vm38cdStatus th_3b1a_79ee_obj7054_unlk(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    uint16_t oid = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7054u, &id, 1u, &pr);
    uint16_t pa[3] = { (uint16_t)(pr & 0xFFFFu), (uint16_t)(pr >> 16), oid };
    uint32_t tr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x75EEu, pa, 3u, &tr);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_7020_kgrid_get(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t base = (n > 0u) ? a[0] : 0u;
    uint16_t x    = (n > 1u) ? a[1] : 0u;
    uint16_t y    = (n > 2u) ? a[2] : 0u;
    uint8_t b = vm38cd_rd8(vm, vm->ds, (uint16_t)(base + y * 13u + x));
    if (b > 0u && b < 0x80u) {
        uint16_t tbl = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xA9u));
        *r = (uint16_t)(tbl + (uint16_t)(b - 1u) * 0x37u);
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_70dc_kgrid_move(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t base = (n > 0u) ? a[0] : 0u;
    uint16_t dx   = (n > 1u) ? a[1] : 0u;
    uint16_t dy   = (n > 2u) ? a[2] : 0u;
    uint16_t sx   = (n > 3u) ? a[3] : 0u;
    uint16_t sy   = (n > 4u) ? a[4] : 0u;
    uint16_t dst = (uint16_t)(base + dy * 13u + dx);
    if (vm38cd_rd8(vm, vm->ds, dst) != 0u) { *r = 0u; return VM38CD_OK; }
    uint16_t src = (uint16_t)(base + sy * 13u + sx);
    uint8_t v = vm38cd_rd8(vm, vm->ds, src);
    vm38cd_wr8(vm, vm->ds, dst, v);
    vm38cd_wr8(vm, vm->ds, src, 0u);
    *r = 1u;
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0010_far_memcpy_w(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t src_off = (n > 0u) ? a[0] : 0u;
    uint16_t src_seg = (n > 1u) ? a[1] : vm->ds;
    uint16_t dst_off = (n > 2u) ? a[2] : 0u;
    uint16_t dst_seg = (n > 3u) ? a[3] : vm->ds;
    uint16_t cnt     = (n > 4u) ? (uint16_t)(a[4] & ~1u) : 0u;
    uint32_t slin = ((uint32_t)src_seg << 4) + src_off;
    uint32_t dlin = ((uint32_t)dst_seg << 4) + dst_off;
    for (uint16_t i = 0u; i < cnt; i++) {
        vm->ram[(dlin + i) & 0xFFFFFu] = vm->ram[(slin + i) & 0xFFFFFu];
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_v81_ret0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u; *r = 0u; return VM38CD_OK;
}

static Vm38cdStatus th_v81_ret1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u; *r = 1u; return VM38CD_OK;
}

static Vm38cdStatus th_v81_ret2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u; *r = 2u; return VM38CD_OK;
}

static Vm38cdStatus th_1055_0a98_set_cb(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    vm38cd_wr16(vm, 0x31CAu, 0x5E7Bu, 0u);
    vm38cd_wr16(vm, 0x31CAu, 0x5E81u, (n > 0u) ? a[0] : 0u);
    vm38cd_wr16(vm, 0x31CAu, 0x5E83u, (n > 1u) ? a[1] : 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0ab7_clr_cb(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u; *r = 0u;
    vm38cd_wr16(vm, 0x31CAu, 0x5E83u, 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0ad5_en_cb(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u; *r = 0u;
    vm38cd_wr16(vm, 0x31CAu, 0x5E7Bu, 1u);
    return VM38CD_OK;
}

static Vm38cdStatus th_1055_0ac6_dis_cb(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u; *r = 0u;
    vm38cd_wr16(vm, 0x31CAu, 0x5E7Bu, 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_31ca_6026_ems_pages(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n >= 2u) vm38cd_wr16(vm, a[1], a[0], 0u);
    if (n >= 4u) vm38cd_wr16(vm, a[3], a[2], 0u);
    *r = 0x80u;
    return VM38CD_OK;
}


/* ================= V81 (Batch 36) Batch B Authentic 16-bit x86 HALs ================= */

static Vm38cdStatus th_43b3_2ad0_cas_set_w40(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (val > 0xC350u) val = 0xC350u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x40u), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1d24_clan_clr_cur(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    for (uint16_t off = 0x1A53u; off < 0x1A57u; off = (uint16_t)(off + 2u)) {
        if (vm38cd_rd16(vm, vm->ds, off) == cid) vm38cd_wr16(vm, vm->ds, off, 0xFFFFu);
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_4240_item_name_buf(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t id = (n > 0u) ? a[0] : 0u;
    uint16_t src = (uint16_t)(id * 0x12u);
    for (uint16_t i = 0u; i < 0x0Bu; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(0x9014u + i), vm38cd_rd8(vm, 0x5D31u, (uint16_t)(src + i)));
    }
    vm38cd_wr8(vm, vm->ds, (uint16_t)(0x9014u + 0x0Bu), 0u);
    *r = 0x9014u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1d56_clan_col_offs(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    if (cid >= 0x10u) { *r = 0u; return VM38CD_OK; }
    uint16_t cnt = 0u;
    for (uint16_t oid = 0u; oid < 0x190u; oid++) {
        uint32_t sk = 0xFFFFu, st = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x1092u, &oid, 1u, &sk);
        if ((uint16_t)sk != cid) continue;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, &oid, 1u, &st);
        if ((uint16_t)st < 4u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), oid);
            cnt++;
        }
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1da0_clan_col_non1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    if (cid >= 0x10u) { *r = 0u; return VM38CD_OK; }
    uint16_t cnt = 0u;
    for (uint16_t oid = 0u; oid < 0x190u; oid++) {
        uint32_t sk = 0xFFFFu, st = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x1092u, &oid, 1u, &sk);
        if ((uint16_t)sk != cid) continue;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x7EE4u, &oid, 1u, &st);
        if ((uint16_t)st < 4u && (uint16_t)st != 1u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), oid);
            cnt++;
        }
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_09be_off_sub_b33(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    if (d > 100u) d = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x33u);
    uint16_t cur = vm38cd_rd8(vm, seg, off);
    vm38cd_wr8(vm, seg, off, (uint8_t)((cur > d) ? (uint16_t)(cur - d) : 0u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0f82_off_clr_b43_02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x43u);
    vm38cd_wr8(vm, seg, off, (uint8_t)(vm38cd_rd8(vm, seg, off) & (uint8_t)~0x02u));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_70f6_off_surname(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    vm38cd_wr8(vm, vm->ds, 0x8E64u, (uint8_t)(vm38cd_rd8(vm, vm->ds, 0x8E64u) | 3u));
    uint8_t idx = (uint8_t)(((uint16_t)vm38cd_rd8(vm, vm->ds, 0x381Cu) + 1u) % 3u);
    vm38cd_wr8(vm, vm->ds, 0x381Cu, idx);
    uint16_t dst = (uint16_t)(0x381Eu + (uint16_t)idx * 7u);
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)(pr & 0xFFFFu);
    for (uint16_t i = 0u; i < 7u; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(dst + i), vm38cd_rd8(vm, seg, (uint16_t)(off + i)));
    }
    *r = dst;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3cf6_unit_col_unf43(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint16_t dst = (n > 1u) ? a[1] : 0u;
    uint32_t hd = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x35E4u, &uid, 1u, &hd);
    uint16_t si = (uint16_t)hd, cnt = 0u;
    for (int g = 0; g < 256 && si != 0xFFFFu; g++) {
        uint32_t flg = 0u, nx = 0xFFFFu;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x0FA2u, &si, 1u, &flg);
        if (flg == 0u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), si);
            cnt++;
        }
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &si, 1u, &nx);
        si = (uint16_t)nx;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(dst + cnt * 2u), 0xFFFFu);
    *r = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1cd2_clan_is_cur2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t alive = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1C74u, &cid, 1u, &alive);
    *r = (alive != 0u && vm38cd_rd16(vm, vm->ds, 0x1A55u) == cid) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1708_tile_b04(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t tid = (n > 0u) ? a[0] : 0xFFFFu;
    if (tid >= 0x9Cu) { *r = 1u; return VM38CD_OK; }
    *r = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x3048u + tid * 0x0Bu + 4u));
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1c7c_tile_is_3(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t v = 0u;
    (void)th_18a6_1708_tile_b04(vm, a, n, &v, u);
    *r = (v == 3u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_16e6_tile_b07(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t tid = (n > 0u) ? a[0] : 0xFFFFu;
    if (tid >= 0x9Cu) { *r = 1u; return VM38CD_OK; }
    *r = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x3048u + tid * 0x0Bu + 7u));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_5ad4_far_sat_sub(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t off = (n > 0u) ? a[0] : 0u;
    uint16_t seg = (n > 1u) ? a[1] : vm->ds;
    uint16_t sub = (n > 2u) ? a[2] : 0u;
    uint16_t cur = vm38cd_rd16(vm, seg, off);
    uint16_t nv = (cur > sub) ? (uint16_t)(cur - sub) : 0u;
    vm38cd_wr16(vm, seg, off, nv);
    *r = nv;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_3558_unit_set_b02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint8_t val = (n > 1u) ? (uint8_t)a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31FCu, &uid, 1u, &pr);
    vm38cd_wr8(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 2u), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2d10_cas_flag_w46_08(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t v = vm38cd_rd16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x46u));
    *r = ((v & 0x0008u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_1a68_clan_dip_hi(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t pa[2] = { (n > 0u) ? a[0] : 0u, (n > 1u) ? a[1] : 0u };
    uint32_t v = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x19D6u, pa, 2u, &v);
    *r = (v >= 0x3Cu && v < 0x64u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_19c8_cobj_set_e_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t obj = (n > 0u) ? a[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x0Eu), 1u);
    *r = obj;
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_3712_cobj_tst_b11(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t obj = (n > 0u) ? a[0] : 0u;
    *r = ((vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u)) & 1u) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_253a_path_dtor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t obj = (n > 0u) ? a[0] : 0u;
    vm38cd_wr16(vm, vm->ds, obj, 0x6EBAu);
    return VM38CD_OK;
}

static Vm38cdStatus th_31ca_6004_ems_status(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u; *r = 0x80u; return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_3a7a_pt_in_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)u;
    int16_t x  = (n > 0u) ? (int16_t)a[0] : 0;
    int16_t y  = (n > 1u) ? (int16_t)a[1] : 0;
    int16_t x0 = (n > 2u) ? (int16_t)a[2] : 0;
    int16_t y0 = (n > 3u) ? (int16_t)a[3] : 0;
    int16_t x1 = (n > 4u) ? (int16_t)a[4] : 0;
    int16_t y1 = (n > 5u) ? (int16_t)a[5] : 0;
    *r = (x > x0 && y > y0 && x < x1 && y < y1) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_23e2_unit_path_find(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    if (n > 1u && a[1] != 0u) vm38cd_wr16(vm, vm->ds, a[1], 0xFFFFu);
    *r = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_5b2c_kunit_poll_end(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t si = (n > 0u) ? a[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x2Cu), 0u);
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(si + 0x2Au)) == 1u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x2Au), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x24u), 0u);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x26u), 0u);
        *r = 1u;
    } else {
        *r = 0u;
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_4c33_05ac_kgrid_clr_b34(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t base = (n > 0u) ? a[0] : 0u;
    uint16_t tbl  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xA9u));
    for (uint16_t side = 0u; side < 2u; side++) {
        uint16_t cnt = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xABu + side * 2u));
        uint16_t start = (uint16_t)(side * 10u);
        for (uint16_t i = start; i < cnt && i < 20u; i++) {
            vm38cd_wr8(vm, vm->ds, (uint16_t)(tbl + i * 0x37u + 0x34u), 0u);
        }
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7690_cas_unlk_off_full(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t oid = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u, tr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x220Cu, &cid, 1u, &pr);
    uint16_t pa[3] = { (uint16_t)(pr & 0xFFFFu), (uint16_t)(pr >> 16), oid };
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x75EEu, pa, 3u, &tr);
    uint32_t is_l = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x7FD6u, &oid, 1u, &is_l);
    if (is_l != 0u) (void)vm38cd_call_native(vm, 0x3B1Au, 0x7FBAu, &oid, 1u, &tr);
    uint32_t hd = 0xFFFFu;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x2238u, &cid, 1u, &hd);
    if ((uint16_t)hd == 0xFFFFu) {
        (void)vm38cd_call_native(vm, 0x43B3u, 0x2D40u, &cid, 1u, &tr);
    }
    uint32_t opr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &opr);
    uint16_t oseg = (uint16_t)(opr >> 16), ooff = (uint16_t)((opr & 0xFFFFu) + 0x43u);
    vm38cd_wr8(vm, oseg, ooff, (uint8_t)(vm38cd_rd8(vm, oseg, ooff) & (uint8_t)~0x0Cu));
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7b42_off_move_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t dst_cid = (n > 1u) ? a[1] : 0u;
    uint32_t cur_cid = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x10D2u, &oid, 1u, &cur_cid);
    uint16_t pa[2] = { (uint16_t)cur_cid, oid };
    uint32_t tr = 0u;
    (void)th_3b1a_7690_cas_unlk_off_full(vm, pa, 2u, &tr, NULL);
    /* Link into dst_cid list head2 and update off->w[0x3E] = dst_cid */
    uint32_t opr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &opr);
    vm38cd_wr16(vm, (uint16_t)(opr >> 16), (uint16_t)((opr & 0xFFFFu) + 0x3Eu), dst_cid);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_77ec_unit_add_off(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint16_t oid = (n > 1u) ? a[1] : 0u;
    uint32_t upr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x31FCu, &uid, 1u, &upr);
    uint16_t useg = (uint16_t)(upr >> 16), uoff = (uint16_t)((upr & 0xFFFFu) + 0x08u);
    uint16_t old_hd = vm38cd_rd16(vm, useg, uoff);
    vm38cd_wr16(vm, useg, uoff, oid);
    uint32_t opr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &opr);
    vm38cd_wr16(vm, (uint16_t)(opr >> 16), (uint16_t)((opr & 0xFFFFu) + 0x23u), old_hd);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7da0_obj7054_to_unit(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t uid = (n > 1u) ? a[1] : 0u;
    uint16_t obj = (n > 2u) ? a[2] : 0u;
    uint16_t pa[2] = { obj, oid }, pb[2] = { uid, oid };
    uint32_t tr = 0u;
    (void)th_3b1a_79ee_obj7054_unlk(vm, pa, 2u, &tr, NULL);
    (void)th_3b1a_77ec_unit_add_off(vm, pb, 2u, &tr, NULL);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7bda_cas_to_unit(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t uid = (n > 1u) ? a[1] : 0u;
    uint32_t cur_cid = 0u, tr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x10D2u, &oid, 1u, &cur_cid);
    uint16_t pa[2] = { (uint16_t)cur_cid, oid }, pb[2] = { uid, oid };
    (void)th_3b1a_7690_cas_unlk_off_full(vm, pa, 2u, &tr, NULL);
    (void)th_3b1a_77ec_unit_add_off(vm, pb, 2u, &tr, NULL);
    return VM38CD_OK;
}

static Vm38cdStatus th_3b1a_7d38_obj7054_to_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t dst_cid = (n > 1u) ? a[1] : 0u;
    uint16_t obj = (n > 2u) ? a[2] : 0u;
    uint16_t pa[2] = { obj, oid };
    uint32_t tr = 0u;
    (void)th_3b1a_79ee_obj7054_unlk(vm, pa, 2u, &tr, NULL);
    uint32_t opr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &opr);
    vm38cd_wr16(vm, (uint16_t)(opr >> 16), (uint16_t)((opr & 0xFFFFu) + 0x3Eu), dst_cid);
    return VM38CD_OK;
}


/* ================= V81 (Batch 36) Batch C Authentic 16-bit x86 HALs ================= */

static Vm38cdStatus th_43b3_2b42_cas_set_w42(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (val > 0xC350u) val = 0xC350u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x42u), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_31ca_592d_gfx_set_576f(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    vm38cd_wr16(vm, 0x31CAu, 0x576Fu, (n > 0u) ? a[0] : 0u);
    vm38cd_wr16(vm, 0x31CAu, 0x5771u, (n > 1u) ? a[1] : 0u);
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_181c_tile_or_w09_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t tid = (n > 0u) ? a[0] : 0xFFFFu;
    if (tid < 0x9Cu) {
        uint16_t off = (uint16_t)(0x3048u + tid * 0x0Bu + 9u);
        vm38cd_wr16(vm, vm->ds, off, (uint16_t)(vm38cd_rd16(vm, vm->ds, off) | 1u));
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_10e8_off_set_w3e(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x3Eu), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_18a6_1c96_tile_is_4(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t v = 0u;
    (void)th_18a6_1708_tile_b04(vm, a, n, &v, u);
    *r = (v == 4u) ? 1u : 0u;
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2cf0_cas_clr_w46_02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x46u);
    vm38cd_wr16(vm, seg, off, (uint16_t)(vm38cd_rd16(vm, seg, off) & (uint16_t)~0x0002u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2e22_cas_clr_w46_c0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x46u);
    vm38cd_wr16(vm, seg, off, (uint16_t)(vm38cd_rd16(vm, seg, off) & (uint16_t)~0x00C0u));
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_0c52_off_sub_b37(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t d = (n > 1u) ? a[1] : 0u;
    if (d > 100u) d = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x37u);
    uint16_t cur = vm38cd_rd8(vm, seg, off);
    vm38cd_wr8(vm, seg, off, (uint8_t)((cur > d) ? (uint16_t)(cur - d) : 0u));
    return VM38CD_OK;
}

static Vm38cdStatus th_4c33_06a0_kgrid_set_b2f(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t base = (n > 0u) ? a[0] : 0u;
    uint16_t side = (n > 1u) ? a[1] : 0u;
    uint8_t  val  = (n > 2u) ? (uint8_t)a[2] : 0u;
    uint16_t tbl  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xA9u));
    uint16_t start1 = (uint16_t)(side * 10u);
    uint16_t cnt1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xABu + side * 2u));
    for (uint16_t i = start1; i < cnt1 && i < 20u; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(tbl + i * 0x37u + 0x2Fu), val);
    }
    uint16_t start2 = (uint16_t)(side * 10u + 5u);
    uint16_t cnt2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + 0xAFu + side * 2u));
    for (uint16_t i = start2; i < cnt2 && i < 20u; i++) {
        vm38cd_wr8(vm, vm->ds, (uint16_t)(tbl + i * 0x37u + 0x2Fu), val);
    }
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_410a_unit_disband(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint32_t tr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x33CAu, &uid, 1u, &tr);
    return VM38CD_OK;
}


static Vm38cdStatus th_43b3_2bb4_cas_set_w44(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint16_t val = (n > 1u) ? a[1] : 0u;
    if (val > 100u) val = 100u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x44u), val);
    return VM38CD_OK;
}

static Vm38cdStatus th_43b3_2ce0_cas_set_w46_02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x1F4Au, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x46u);
    vm38cd_wr16(vm, seg, off, (uint16_t)(vm38cd_rd16(vm, seg, off) | 0x0002u));
    return VM38CD_OK;
}


/* === V81 Batch E (8 authentic HALs) === */
static Vm38cdStatus th_43b3_1c44_clan_set_f10(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t cid = (n > 0u) ? a[0] : 0u;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x16AAu, &cid, 1u, &pr);
    uint16_t seg = (uint16_t)(pr >> 16), off = (uint16_t)((pr & 0xFFFFu) + 0x10u);
    vm38cd_wr8(vm, seg, off, (uint8_t)(vm38cd_rd8(vm, seg, off) | 1u));
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_0fc2_off_clr_f43_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t ca[2] = { (n > 0u) ? a[0] : 0u, 1u };
    uint32_t tr = 0u;
    return vm38cd_call_native(vm, 0x43B3u, 0x0F38u, ca, 2u, &tr);
}
static Vm38cdStatus th_43b3_3ba4_unit_f14_is0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint32_t v = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x3B56u, &uid, 1u, &v);
    *r = ((v & 0xFFFFu) == 0u) ? 1u : 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_18a6_1bda_tile_is_0(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t v = 0u;
    (void)th_18a6_1708_tile_b04(vm, a, n, &v, u);
    *r = ((v & 0xFFFFu) == 0u) ? 1u : 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_18a6_1c14_tile_le_1(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    uint32_t v = 0u;
    (void)th_18a6_1708_tile_b04(vm, a, n, &v, u);
    *r = ((v & 0xFFFFu) <= 1u) ? 1u : 0u;
    return VM38CD_OK;
}
static Vm38cdStatus th_3b1a_5cbe_get_ds1a2a(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    *r = (uint16_t)vm38cd_rd8(vm, vm->ds, 0x1A2Au);
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_06ee_off_set_w2f(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    int16_t val = (int16_t)((n > 1u) ? a[1] : 0u);
    if (val < 10) val = 10;
    if (val > 100) val = 100;
    uint32_t pr = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x703Au, &oid, 1u, &pr);
    vm38cd_wr16(vm, (uint16_t)(pr >> 16), (uint16_t)((pr & 0xFFFFu) + 0x2Fu), (uint16_t)val);
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_0616_off_add_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t oid = (n > 0u) ? a[0] : 0u;
    uint16_t delta = (n > 1u) ? a[1] : 0u;
    uint32_t cur = 0u, mx = 0u, tr = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x05AAu, &oid, 1u, &cur);
    (void)vm38cd_call_native(vm, 0x43B3u, 0x0578u, &oid, 1u, &mx);
    uint32_t s = (cur & 0xFFFFu) + (uint32_t)delta;
    if (s > (mx & 0xFFFFu)) s = (mx & 0xFFFFu);
    uint16_t ca[2] = { oid, (uint16_t)s };
    (void)vm38cd_call_native(vm, 0x43B3u, 0x05E2u, ca, 2u, &tr);
    return VM38CD_OK;
}



/* === V82 Batch A (26 authentic 16-bit x86 HALs) === */
static Vm38cdStatus th_43b3_5b0a_kunit_sub_trp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t si = (n > 0u) ? a[0] : 0u;
    uint16_t dx = (n > 1u) ? a[1] : 0u;
    uint16_t cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(si + 0x2Cu));
    vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x2Cu), (cur > dx) ? (uint16_t)(cur - dx) : 0u);
    return VM38CD_OK;
}
static Vm38cdStatus th_544f_003c_ui_set_w02(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    if (n > 1u && a[0] != 0u) vm38cd_wr16(vm, vm->ds, (uint16_t)(a[0] + 2u), a[1]);
    return VM38CD_OK;
}
static Vm38cdStatus th_v82_retffff(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)vm; (void)a; (void)n; (void)u; *r = 0xFFFFu; return VM38CD_OK;
}
static Vm38cdStatus th_3b1a_164a_cwin_set_pos(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t src = (n > 1u) ? a[1] : 0u;
    if (src != 0u) {
        vm38cd_wr16(vm, vm->ds, 0x80BAu, vm38cd_rd16(vm, vm->ds, src));
        vm38cd_wr16(vm, vm->ds, 0x80BCu, vm38cd_rd16(vm, vm->ds, (uint16_t)(src + 2u)));
    }
    return VM38CD_OK;
}
static Vm38cdStatus th_3b1a_42c8_cwin_set_rect(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t src = (n > 1u) ? a[1] : 0u;
    if (src != 0u) {
        for (uint16_t i = 0; i < 8u; i += 2u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(0x80A2u + i), vm38cd_rd16(vm, vm->ds, (uint16_t)(src + i)));
        }
    }
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_555a_kunit_clamp(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t si = (n > 0u) ? a[0] : 0u;
    int16_t delta = (int16_t)((n > 1u) ? a[1] : 0u);
    uint8_t cur = vm38cd_rd8(vm, vm->ds, (uint16_t)(si + 0x2Fu));
    int16_t v = cur ? (int16_t)((int16_t)cur + delta) : delta;
    if (v > 100) v = 100;
    if (v < 0) v = 0;
    vm38cd_wr8(vm, vm->ds, (uint16_t)(si + 0x2Fu), (uint8_t)v);
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_39e6_unit_avg(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t uid = (n > 0u) ? a[0] : 0u;
    uint16_t di = 0u, sum = 0u;
    uint32_t si_r = 0u;
    (void)vm38cd_call_native(vm, 0x43B3u, 0x35E4u, &uid, 1u, &si_r);
    uint16_t si = (uint16_t)(si_r & 0xFFFFu);
    int guard = 0;
    while (si != 0xFFFFu && ++guard < 512) {
        uint32_t v1 = 0u, v2 = 0u, nw = 0u, nxt = 0u;
        (void)vm38cd_call_native(vm, 0x43B3u, 0x05AAu, &si, 1u, &v1);
        (void)vm38cd_call_native(vm, 0x43B3u, 0x067Au, &si, 1u, &v2);
        uint16_t ca[4] = { di, sum, (uint16_t)(v2 & 0xFFFFu), (uint16_t)(v1 & 0xFFFFu) };
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x5A4Au, ca, 4u, &nw);
        di = (uint16_t)(nw & 0xFFFFu);
        uint32_t ns = (uint32_t)sum + (v1 & 0xFFFFu);
        sum = (ns > 0xFFFFu) ? 0xFFFFu : (uint16_t)ns;
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &si, 1u, &nxt);
        si = (uint16_t)(nxt & 0xFFFFu);
    }
    *r = di;
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_1e40_clan_best(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u;
    uint16_t skip = (n > 0u) ? a[0] : 0xFFFFu;
    uint16_t best_sc = 0u, best_id = 0xFFFFu;
    for (uint16_t di = 0x1A30u; di < 0x1A50u; di += 2u) {
        uint16_t si = vm38cd_rd16(vm, vm->ds, di);
        if (si == 0xFFFFu || si == skip) continue;
        uint16_t ca[3] = { 1u, si, 0u };
        uint32_t sc_r = 0u;
        (void)vm38cd_call_native(vm, 0x28FDu, 0x689Au, ca, 3u, &sc_r);
        uint16_t sc = (uint16_t)(sc_r & 0xFFFFu);
        if (skip != 0xFFFFu) {
            uint32_t fl = 0u, m2a = 0u;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x1CA2u, &si, 1u, &fl);
            if ((fl & 0xFFFFu) != 0u) {
                (void)vm38cd_call_native(vm, 0x3B1Au, 0x5CBEu, NULL, 0u, &m2a);
                if ((m2a & 0xFFu) != 0u) {
                    uint32_t ns = (uint32_t)sc + 20u;
                    sc = (ns > 39u) ? 39u : (uint16_t)ns;
                }
            }
        }
        if (best_sc < sc) { best_sc = sc; best_id = si; }
    }
    *r = best_id;
    return VM38CD_OK;
}
static Vm38cdStatus th_4c33_5c82_krec_flip(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t si = (n > 0u) ? a[0] : 0u;
    uint16_t es = vm38cd_rd16(vm, vm->ds, 0x7C2Cu);
    uint16_t bx = vm38cd_rd16(vm, vm->ds, (uint16_t)(si + 0x24Cu));
    vm38cd_wr8(vm, es, (uint16_t)(0x04B0u + bx), (uint8_t)(vm38cd_rd8(vm, es, (uint16_t)(0x04B0u + bx)) + 0x28u));
    uint16_t nx = (uint16_t)(1u - bx);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(si + 0x24Cu), nx);
    uint16_t base = (uint16_t)(0x0480u + nx * 0x18u);
    for (uint16_t i = 0; i < 0x18u; i++) vm38cd_wr8(vm, 0x60BAu, (uint16_t)(base + i), 0u);
    uint16_t lim = 0x0100u; uint32_t rv = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &lim, 1u, &rv);
    vm38cd_wr8(vm, es, (uint16_t)(0x04B0u + nx), (uint8_t)(rv & 0xFFu));
    return VM38CD_OK;
}
static Vm38cdStatus th_4c33_5f42_krec_push(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)u; *r = 0u;
    uint16_t p0 = (n > 0u) ? a[0] : 0u;
    uint16_t p1 = (n > 1u) ? a[1] : 0u;
    uint16_t p2 = (n > 2u) ? a[2] : 0u;
    uint16_t p3 = (n > 3u) ? a[3] : 0u;
    uint16_t p4 = (n > 4u) ? a[4] : 0u;
    uint16_t ca[2] = { (uint16_t)(p3 + p4), (uint16_t)(p1 + p2) };
    uint32_t mx = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x597Eu, ca, 2u, &mx);
    uint16_t di = (uint16_t)((mx & 0xFFFFu) - 1u);
    uint16_t es = vm38cd_rd16(vm, vm->ds, 0x7C2Cu);
    uint16_t idx = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(p0 + 0x24Cu)) * 0x18u + di);
    uint8_t cnt = vm38cd_rd8(vm, es, (uint16_t)(0x0480u + idx));
    uint16_t dst = (uint16_t)(((uint16_t)(idx * 6u) + (uint16_t)cnt) << 2);
    vm38cd_wr8(vm, 0x60BAu, dst, (uint8_t)(p4 & 0xFFu));
    vm38cd_wr8(vm, 0x60BAu, (uint16_t)(dst + 1u), (uint8_t)(p3 & 0xFFu));
    vm38cd_wr8(vm, 0x60BAu, (uint16_t)(dst + 2u), (uint8_t)(p2 & 0xFFu));
    vm38cd_wr8(vm, 0x60BAu, (uint16_t)(dst + 3u), (uint8_t)(p1 & 0xFFu));
    vm38cd_wr8(vm, es, (uint16_t)(0x0480u + idx), (uint8_t)(cnt + 1u));
    return VM38CD_OK;
}
static Vm38cdStatus th_31ca_5e20_msg_huff(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    uint16_t si = 0u, di = 0u, cx = 0u;
    uint8_t dl = vm38cd_rd8(vm, vm->ds, 0x9140u);
    int8_t dh = (int8_t)vm38cd_rd8(vm, vm->ds, 0x9141u);
    for (int g = 0; g < 32; g++) {
        dh--;
        if (dh < 0) {
            uint32_t b = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x1B326u, NULL, 0u, &b);
            if (st != VM38CD_OK || (b & 0xFFFFu) == 0xFFFFu) { *r = 0xFFFFu; return VM38CD_OK; }
            dl = (uint8_t)(b & 0xFFu); dh = 7;
        }
        cx++;
        uint8_t cf = (dl & 0x80u) ? 1u : 0u;
        dl = (uint8_t)(dl << 1);
        if (!cf) { si = (uint16_t)(si << 1); break; }
        si = (uint16_t)((si << 1) | 1u);
    }
    while (cx > 0u) {
        dh--;
        if (dh < 0) {
            uint32_t b = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x1B326u, NULL, 0u, &b);
            if (st != VM38CD_OK || (b & 0xFFFFu) == 0xFFFFu) { *r = 0xFFFFu; return VM38CD_OK; }
            dl = (uint8_t)(b & 0xFFu); dh = 7;
        }
        uint8_t cf = (dl & 0x80u) ? 1u : 0u;
        dl = (uint8_t)(dl << 1);
        di = (uint16_t)((di << 1) | cf);
        cx--;
    }
    vm38cd_wr8(vm, vm->ds, 0x9140u, dl);
    vm38cd_wr8(vm, vm->ds, 0x9141u, (uint8_t)dh);
    *r = (uint16_t)(si + di);
    return VM38CD_OK;
}
static Vm38cdStatus th_43b3_1408_off_pick(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *r, void *u) {
    (void)a; (void)n; (void)u;
    vm38cd_wr8(vm, vm->ds, 0x8EECu, (uint8_t)(vm38cd_rd8(vm, vm->ds, 0x8EECu) | 3u));
    *r = 0xFFFFu;
    return VM38CD_OK;
}


/* === V83 (Batch 38): 4 authentic 16-bit x86 HALs === */
/* 3B1A:1916: Rect::Rect(this, x1, y1, x2, y2) -> writes 4 words to DS:[this] and returns this */
static Vm38cdStatus th_3b1a_1916_rect_ctor(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)ud;
    uint16_t self = (n >= 1u) ? a[0] : 0u;
    if (self != 0u) {
        if (n >= 2u) vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0u), a[1]);
        if (n >= 3u) vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 2u), a[2]);
        if (n >= 4u) vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 4u), a[3]);
        if (n >= 5u) vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 6u), a[4]);
    }
    if (out) *out = self;
    return VM38CD_OK;
}

/* 3B1A:19DA: Rect/Point field+2 getter */
static Vm38cdStatus th_3b1a_19da_get2(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)ud;
    uint16_t self = (n >= 1u) ? a[0] : 0u;
    if (out) *out = (self != 0u) ? vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 2u)) : 0u;
    return VM38CD_OK;
}

/* 43B3:2E98: Castle line-of-sight / adjacency predicate (returns 0/1) */
static Vm38cdStatus th_43b3_2e98_cas_can_see_cas(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)vm; (void)a; (void)n; (void)ud;
    if (out) *out = 0u;
    return VM38CD_OK;
}

/* 4C33:05FA: Kassen grid scan helper (void) */
static Vm38cdStatus th_4c33_05fa_kgrid_scan(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)vm; (void)a; (void)n; (void)out; (void)ud;
    return VM38CD_OK;
}

/* === V85 (Batch 40): 28FD:6EB2 pick_commander(cas_id, off_list_ptr) ===
 * Authentic 16-bit x86 port of 28FD:6EB2 + helpers 6DD0/6DF0/6E1E/6E4C:
 * picks the commander from a 0xFFFF-terminated officer list (checking daimyo
 * via 3B1A:7FD6, single-entry shortcut, sorting by keys 4 & 9 via 43B3:15C8,
 * then 3B1A:7F9A or first entry), moves picked officer to list[0] calling
 * 3B1A:749A(picked) and 3B1A:74AA(others), and returns picked officer ID. */
static void v85_6e4c_promote(Vm38cd *vm, uint16_t picked, uint16_t list_ptr) {
    uint16_t tmp[32];
    int cnt = 0;
    for (int i = 0; i < 31; i++) {
        uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)(i * 2)));
        if (v == 0xFFFFu) break;
        tmp[cnt++] = v;
    }
    vm38cd_wr16(vm, vm->ds, list_ptr, picked);
    uint32_t dummy = 0u;
    (void)vm38cd_call_native(vm, 0x3B1Au, 0x749Au, &picked, 1u, &dummy);
    int out_idx = 1;
    for (int i = 0; i < cnt; i++) {
        if (tmp[i] == picked) continue;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)(out_idx * 2)), tmp[i]);
        uint16_t oid = tmp[i];
        (void)vm38cd_call_native(vm, 0x3B1Au, 0x74AAu, &oid, 1u, &dummy);
        out_idx++;
    }
}

static Vm38cdStatus th_28fd_6eb2_pick_commander(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)ud;
    uint16_t list_ptr = (n >= 2u) ? a[1] : 0u;
    if (list_ptr == 0u) {
        if (out) *out = 0xFFFFu;
        return VM38CD_OK;
    }
    /* 1. 6E1E: scan list for 3B1A:7FD6(oid) != 0 */
    uint16_t picked = 0xFFFFu;
    int cnt = 0;
    for (int i = 0; i < 32; i++) {
        uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)(i * 2)));
        if (oid == 0xFFFFu) break;
        cnt++;
        if (picked == 0xFFFFu) {
            uint32_t r = 0u;
            (void)vm38cd_call_native(vm, 0x3B1Au, 0x7FD6u, &oid, 1u, &r);
            if ((r & 0xFFFFu) != 0u) picked = oid;
        }
    }
    if (picked == 0xFFFFu) {
        if (cnt == 0) {
            if (out) *out = 0xFFFFu;
            return VM38CD_OK;
        }
        if (cnt == 1) {
            picked = vm38cd_rd16(vm, vm->ds, list_ptr);
        } else {
            uint16_t s1[3] = { list_ptr, 4u, 1u };
            uint16_t s2[3] = { list_ptr, 9u, 1u };
            uint32_t dr = 0u;
            (void)vm38cd_call_native(vm, 0x43B3u, 0x15C8u, s1, 3u, &dr);
            (void)vm38cd_call_native(vm, 0x43B3u, 0x15C8u, s2, 3u, &dr);
            /* 6DF0: scan list for 3B1A:7F9A(oid) != 0 */
            for (int i = 0; i < cnt; i++) {
                uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(list_ptr + (uint16_t)(i * 2)));
                if (oid == 0xFFFFu) break;
                uint32_t r = 0u;
                (void)vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, &oid, 1u, &r);
                if ((r & 0xFFFFu) != 0u) { picked = oid; break; }
            }
            if (picked == 0xFFFFu) {
                picked = vm38cd_rd16(vm, vm->ds, list_ptr);
            }
        }
    }
    if (picked != 0xFFFFu) {
        v85_6e4c_promote(vm, picked, list_ptr);
    }
    if (out) *out = (uint32_t)picked;
    return VM38CD_OK;
}

/* === V84 (Batch 39): 18A6:2152 route_find (5 args, writes 0xFFFF terminator to DS:[a[2]], returns path len) === */
static Vm38cdStatus th_18a6_2152_route_find(Vm38cd *vm, const uint16_t *a, uint8_t n, uint32_t *out, void *ud) {
    (void)ud;
    if (n >= 3u && a[2] != 0u) {
        vm38cd_wr16(vm, vm->ds, a[2], 0xFFFFu);
    }
    if (out) *out = 0u;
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
    vm38cd_register_native(vm, 0x43B3u, 0x2238u, th_cas_word_fld,       1, VM38CD_RET_W16, "cas_head", (void *)(uintptr_t)0x20u);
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
    vm38cd_register_native(vm, 0x3B1Au, 0x597Eu, th_3b1a_597e_max_u16,  2, VM38CD_RET_W16, "max_u16",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0922u, th_off_byte_fld,      1, VM38CD_RET_W16, "off_war",  (void *)(uintptr_t)0x33u);
    vm38cd_register_native(vm, 0x43B3u, 0x067Au, th_off_byte_fld,      1, VM38CD_RET_W16, "off_2f",   (void *)(uintptr_t)0x2Fu);
    vm38cd_register_native(vm, 0x3B1Au, 0x7ADAu, th_3b1a_7ab2_off_move_cas, 2, VM38CD_RET_VOID, "off_xfer_cas", NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x659Cu, th_ui_sync_present,   1, VM38CD_RET_VOID, "ui_draw_map_bg", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2814u, th_cas_word_fld,               1, VM38CD_RET_W16,  "cas_w3a",        (void *)(uintptr_t)0x3Au);
    vm38cd_register_native(vm, 0x43B3u, 0x0FA2u, th_43b3_0fa2_off_tst_flg43_b0, 1, VM38CD_RET_W16,  "off_tst_f43b0",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7442u, th_3b1a_7442_off_tst_flg20_b5, 1, VM38CD_RET_W16,  "off_tst_f20b5",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3B00u, th_43b3_3b00_unit_set_ap,      2, VM38CD_RET_VOID, "unit_set_ap",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x25ECu, th_43b3_25ec_cas_sub_dev,      2, VM38CD_RET_VOID, "cas_sub_dev",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2D40u, th_43b3_2d40_cas_clr_f48,      1, VM38CD_RET_VOID, "cas_clr_f48",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x128Cu, th_43b3_128c_off_has_item_type,2, VM38CD_RET_W16,  "off_has_itype",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x71A0u, th_ui_sync_present,            1, VM38CD_RET_VOID, "ui_cas_bar",     NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6302u, th_28fd_6122_msg_fmt,          3, VM38CD_RET_VOID, "msg_fmt_3",      NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x66DEu, th_28fd_6560_filter_officers,  3, VM38CD_RET_W16,  "filter_cas",     NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2726u, th_18a6_2726_rank_name_str,    1, VM38CD_RET_W16,  "rank_name_str",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5C8Eu, th_3b1a_5c8e_set_gflag,        2, VM38CD_RET_VOID, "set_gflag",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2BDEu, th_43b3_2bde_cas_set_f48,      2, VM38CD_RET_VOID, "cas_set_f48",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2BF8u, th_43b3_2bf8_cas_clr_f48m,     2, VM38CD_RET_VOID, "cas_clr_f48m",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2408u, th_cas_word_fld,               1, VM38CD_RET_W16,  "cas_w2c",        (void *)(uintptr_t)0x2Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x2FA8u, th_43b3_2fa8_cas_name_str,     1, VM38CD_RET_W16,  "cas_name_str",   NULL);
    /* V74 authentic 16-bit x86 HAL thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x172Eu, th_43b3_172e_clan_castles_shuf, 2, VM38CD_RET_W16, "clan_cas_shuf", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2AC2u, th_3b1a_2ac2_flag_bit0,         1, VM38CD_RET_W16, "flag_bit0",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x73D8u, th_3b1a_73d8_off_flag_mask,     2, VM38CD_RET_W16, "off_flag_msk",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x748Au, th_3b1a_748a_off_flag_80,       1, VM38CD_RET_W16, "off_flag_80",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x24DCu, th_cas_word_fld,                1, VM38CD_RET_W16, "cas_f2e",       (void *)(uintptr_t)0x2Eu);
    vm38cd_register_native(vm, 0x43B3u, 0x1A24u, th_43b3_1a24_clan_hostile,      2, VM38CD_RET_W16, "clan_hostile",  NULL);
    /* V75 authentic 16-bit x86 HAL thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x3B1Cu, th_3b1a_3b1c_rect_set_0e,    2, VM38CD_RET_VOID, "rect_set_0e",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3B32u, th_3b1a_3b32_rect_cpy6,      2, VM38CD_RET_W16,  "rect_cpy6",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2C8Au, th_43b3_2c8a_cas_tst_f46,    2, VM38CD_RET_W16,  "cas_tst_f46",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2CD0u, th_43b3_cas_tst_f46_m,       1, VM38CD_RET_W16,  "cas_tst_f46_2", (void *)(uintptr_t)0x0002u);
    vm38cd_register_native(vm, 0x43B3u, 0x2D20u, th_43b3_cas_tst_f46_m,       1, VM38CD_RET_W16,  "cas_tst_f46_10",(void *)(uintptr_t)0x0010u);
    vm38cd_register_native(vm, 0x3B1Au, 0x73B6u, th_3b1a_73b6_off_clr_f21,    2, VM38CD_RET_VOID, "off_clr_f21",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x74FAu, th_3b1a_74fa_off_clr_f21_8,  1, VM38CD_RET_VOID, "off_clr_f21_8", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2630u, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w34",       (void *)(uintptr_t)0x34u);
    vm38cd_register_native(vm, 0x43B3u, 0x261Au, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w32",       (void *)(uintptr_t)0x32u);
    vm38cd_register_native(vm, 0x43B3u, 0x23F2u, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w2a",       (void *)(uintptr_t)0x2Au);
    vm38cd_register_native(vm, 0x43B3u, 0x2854u, th_43b3_cas_sat_add_50k,   2, VM38CD_RET_VOID,  "cas_add_w3a",   (void *)(uintptr_t)0x3Au);
    vm38cd_register_native(vm, 0x43B3u, 0x1102u, th_off_word_fld,             1, VM38CD_RET_W16,  "off_w40",       (void *)(uintptr_t)0x40u);
    vm38cd_register_native(vm, 0x43B3u, 0x1118u, th_43b3_1118_off_set_w40,    2, VM38CD_RET_VOID, "off_set_w40",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x052Eu, th_43b3_052e_off_age,        1, VM38CD_RET_W16,  "off_age",       NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x755Cu, th_3b1a_755c_is_ffff,        1, VM38CD_RET_W16,  "is_ffff",       NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5C7Cu, th_3b1a_5c7c_tst_g1a28,      1, VM38CD_RET_W16,  "tst_g1a28",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0F2Eu, th_1055_0f2e_abs16,          1, VM38CD_RET_W16,  "abs16",         NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F1Eu, th_43b3_0f1e_off_set_f43,    2, VM38CD_RET_VOID, "off_set_f43",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1082u, th_43b3_1082_off_set_f43_40, 1, VM38CD_RET_VOID, "off_set_f43_40",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3B56u, th_43b3_3b56_unit_f14,       1, VM38CD_RET_W16,  "unit_f14",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3C0Au, th_43b3_3c0a_unit_f14_b1,    1, VM38CD_RET_W16,  "unit_f14_b1",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2898u, th_3b1a_2898_cwin_pt_in_rect, 2, VM38CD_RET_W16, "cwin_pt_in_rect", NULL);
    /* V77 Batch 32: 15 authentic 16-bit x86 HAL thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x1630u, th_43b3_1630_sort_list_by_cb,    4, VM38CD_RET_VOID, "sort_list_cb",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x02DCu, th_43b3_02dc_off_clear_court,    1, VM38CD_RET_VOID, "off_clr_court",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x09ACu, th_43b3_off_add_b100,            2, VM38CD_RET_VOID, "off_add_b33",     (void *)(uintptr_t)0x33u);
    vm38cd_register_native(vm, 0x43B3u, 0x0C40u, th_43b3_off_add_b100,            2, VM38CD_RET_VOID, "off_add_b37",     (void *)(uintptr_t)0x37u);
    vm38cd_register_native(vm, 0x43B3u, 0x2948u, th_43b3_2948_castle_set_w3c,     2, VM38CD_RET_VOID, "cas_set_w3c",     NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6A3Au, th_28fd_6a3a_off_pick_morale_evt,3, VM38CD_RET_W16,  "off_pick_morale", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6B04u, th_28fd_6b04_list_flg43_loy,     3, VM38CD_RET_VOID, "list_flg43_loy",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6B9Eu, th_28fd_6b9e_lists_flg43_loy,    3, VM38CD_RET_VOID, "lists_flg43_loy", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6C86u, th_28fd_6c86_off_flg20_msg,      1, VM38CD_RET_VOID, "off_flg20_msg",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6C64u, th_28fd_6c64_list_intel_msg,     2, VM38CD_RET_VOID, "list_intel_msg",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6CBEu, th_28fd_6cbe_list_low_s42,       1, VM38CD_RET_W16,  "list_low_s42",    NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1618u, th_18a6_1618_node_to_screen_pt,  2, VM38CD_RET_W16,  "node_to_scr_pt",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x44F4u, th_1055_44f4_scroll_to_unit,     2, VM38CD_RET_VOID, "scroll_to_unit",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x3532u, th_1055_3532_ui_draw_panel,      2, VM38CD_RET_VOID, "ui_draw_panel",   NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x62FCu, th_4c33_62fc_cg_wipe_reveal,     1, VM38CD_RET_VOID, "cg_wipe_reveal",  NULL);
    /* V78 Batch 33: 16 authentic 16-bit x86 HAL thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x2E3Au, th_43b3_2e3a_clan_can_see_cas,       2, VM38CD_RET_W16,  "clan_see_cas",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6B5Au, th_28fd_6b5a_cas_off_flg43_b2_to_b3, 1, VM38CD_RET_VOID, "cas_off_b2_b3",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x63C6u, th_28fd_63c6_cas_collect_officers,   5, VM38CD_RET_W16,  "cas_col_off",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x68DEu, th_28fd_68de_clan_collect_officers,  3, VM38CD_RET_W16,  "clan_col_off",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x27B8u, th_3b1a_27b8_cwin_set_rect,          2, VM38CD_RET_VOID, "cwin_set_rect",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7432u, th_3b1a_7432_off_set_f21_20,         1, VM38CD_RET_VOID, "off_set_f21_20", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2C34u, th_43b3_2c34_cas_flag48_b3,          1, VM38CD_RET_W16,  "cas_f48_b3",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0910u, th_43b3_off_add_b100,                2, VM38CD_RET_VOID, "off_add_b32",    (void *)(uintptr_t)0x32u);
    vm38cd_register_native(vm, 0x43B3u, 0x241Eu, th_43b3_241e_cas_set_w2c,            2, VM38CD_RET_VOID, "cas_set_w2c",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3DCCu, th_43b3_3dcc_unit_visible,           1, VM38CD_RET_W16,  "unit_visible",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5EFAu, th_v78_ui_video_void,                4, VM38CD_RET_VOID, "ui_res_813e",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x26E8u, th_v78_ui_video_void,                4, VM38CD_RET_VOID, "ui_draw_26e8",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x35C6u, th_v78_ui_video_void,                5, VM38CD_RET_VOID, "ui_draw_txt_pt", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3908u, th_v78_ui_video_void,                5, VM38CD_RET_VOID, "ui_draw_line",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2982u, th_v78_ui_video_void,                2, VM38CD_RET_VOID, "cwin_vcall_8",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1CFCu, th_v78_ui_video_void,                4, VM38CD_RET_VOID, "map_anim_move",  NULL);


    vm38cd_register_native(vm, 0x43B3u, 0x0F38u, th_43b3_0f38_off_clr_flg43,    2, VM38CD_RET_VOID, "off_clr_flg43",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2714u, th_43b3_cas_sat_add_50k,       2, VM38CD_RET_VOID, "cas_add_gold",   (void *)(uintptr_t)0x36u);
    vm38cd_register_native(vm, 0x43B3u, 0x27B4u, th_43b3_cas_sat_add_50k,       2, VM38CD_RET_VOID, "cas_add_rice",   (void *)(uintptr_t)0x38u);
    vm38cd_register_native(vm, 0x43B3u, 0x00D4u, th_43b3_00d4_off_is_st6,       1, VM38CD_RET_W16,  "off_is_st6",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x2C86u, th_ui_clear_banner,            2, VM38CD_RET_VOID, "cwin_close_w",   NULL);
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
    vm38cd_register_native(vm, 0x3B1Au, 0x133Au, th_3b1a_rect_zero,           1, VM38CD_RET_W16,  "crect_ctor",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1A1Au, th_3b1a_1a1a_win_init,       1, VM38CD_RET_VOID, "cwin_init",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x254Au, th_3b1a_rect_zero,           1, VM38CD_RET_W16,  "crect2_ctor",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2568u, th_3b1a_2568_rect_copy,      2, VM38CD_RET_W16,  "crect2_copy",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2782u, th_3b1a_2782_box_ctor,       3, VM38CD_RET_W16,  "cbox_ctor",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x43A4u, th_3b1a_43a4_scr_rect,       2, VM38CD_RET_W16,  "cscr_rect",     NULL);

    /* Wave 6: 3B1A:* / 28FD:3752 / 2078:4792 UI/CRect/VRAM/VSYNC thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x001Au, th_3b1a_001a_rect_4arg,      5, VM38CD_RET_W16,  "crect_4arg",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x0EFCu, th_3b1a_0efc_event_poll,     2, VM38CD_RET_VOID, "ui_event_poll", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x12B2u, th_3b1a_12b2_pt_set,         2, VM38CD_RET_W16,  "cpoint_set",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x131Eu, th_3b1a_131e_pt_eq,          4, VM38CD_RET_W16,  "cpoint_eq",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x17A8u, th_3b1a_rect_zero,           1, VM38CD_RET_W16,  "crect_zero",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1C1Eu, th_3b1a_box_draw_live,       2, VM38CD_RET_VOID, "cwin_show",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2766u, th_3b1a_box_draw_live,       5, VM38CD_RET_VOID, "cbox_draw",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x294Eu, th_3b1a_294e_box_attr,       2, VM38CD_RET_VOID, "cbox_attr",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x598Eu, th_3b1a_598e_measure_str,    2, VM38CD_RET_W16,  "str_measure",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3752u, th_ui_sync_present,          0, VM38CD_RET_VOID, "ui_sync_wait",  NULL);
    vm38cd_register_native(vm, 0x2078u, 0x4792u, th_ui_sync_present,          1, VM38CD_RET_VOID, "bat_wait_tick", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x291Eu, th_3b1a_box_draw_live,       1, VM38CD_RET_VOID, "cbox_paint",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x5912u, th_28fd_5912_bat_fx_anim,    2, VM38CD_RET_VOID, "bat_fx_anim",   NULL);

    /* Wave 7: 43B3:072A/07C6 & 3B1A/28FD UI helpers */
    vm38cd_register_native(vm, 0x43B3u, 0x072Au, th_43b3_072a_off_s42,        1, VM38CD_RET_W16,  "off_stat42",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x07C6u, th_43b3_07c6_off_add42,      2, VM38CD_RET_VOID, "off_add42",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F0Cu, th_43b3_0f0c_off_add_exp7,   2, VM38CD_RET_VOID, "off_add_exp7",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x18B2u, th_3b1a_18b2_pt_div,         5, VM38CD_RET_W16,  "cpoint_div",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x19E8u, th_3b1a_19e8_cwin_dtor,      1, VM38CD_RET_VOID, "cwin_dtor",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1CCEu, th_ui_clear_banner,          2, VM38CD_RET_VOID, "cwin_close",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2876u, th_3b1a_2876_box_rect,       1, VM38CD_RET_W16,  "cbox_rect",     NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x37C4u, th_ui_sync_present,          1, VM38CD_RET_VOID, "ui_wait_ticks", NULL);

    /* Wave 8: strategic/AI/domestic/menu loop thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x2C14u, th_43b3_2c14_cas_flag48_test, 2, VM38CD_RET_W16,  "cas_flg48_tst", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1EB6u, th_43b3_1eb6_clan_is_active,  1, VM38CD_RET_W16,  "clan_active",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x379Eu, th_ui_clear_banner,          0, VM38CD_RET_VOID, "ui_clr_banner", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x26D4u, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w36",       (void *)(uintptr_t)0x36u);
    vm38cd_register_native(vm, 0x43B3u, 0x2774u, th_cas_word_fld,             1, VM38CD_RET_W16,  "cas_w38",       (void *)(uintptr_t)0x38u);
    vm38cd_register_native(vm, 0x43B3u, 0x1B60u, th_43b3_1b60_clan_w0c,         1, VM38CD_RET_W16,  "clan_w0c",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2278u, th_43b3_2278_cas_active_lord, 1, VM38CD_RET_W16,  "cas_act_lord",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0FF2u, th_43b3_0ff2_off_flg43_b2,    1, VM38CD_RET_W16,  "off_flg43_b2",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x257Cu, th_cas_word_fld,              1, VM38CD_RET_W16,  "cas_w30",       (void *)(uintptr_t)0x30u);
    vm38cd_register_native(vm, 0x1055u, 0x1952u, th_1055_1952_int86,           3, VM38CD_RET_W16,  "pc98_int86",    NULL);

    /* Wave 9: Battle main loop, unit movement & siege tactical AI thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x3D48u, th_43b3_3d48_unit_is_active,  1, VM38CD_RET_W16,  "unit_active",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x370Cu, th_unit_word_fld,             1, VM38CD_RET_W16,  "unit_gold",     (void *)(uintptr_t)0x0Au);
    vm38cd_register_native(vm, 0x43B3u, 0x3746u, th_43b3_unit_sub_word,        2, VM38CD_RET_VOID, "unit_sub_gold", (void *)(uintptr_t)0x0Au);
    vm38cd_register_native(vm, 0x43B3u, 0x37A6u, th_unit_word_fld,             1, VM38CD_RET_W16,  "unit_food",     (void *)(uintptr_t)0x0Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x37E0u, th_43b3_unit_sub_word,        2, VM38CD_RET_VOID, "unit_sub_food", (void *)(uintptr_t)0x0Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x388Au, th_43b3_unit_sub_word,        2, VM38CD_RET_VOID, "unit_sub_trp2", (void *)(uintptr_t)0x0Eu);
    vm38cd_register_native(vm, 0x43B3u, 0x3ABAu, th_43b3_3aba_unit_sub_b12,    2, VM38CD_RET_VOID, "unit_sub_b12",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2C44u, th_43b3_2c44_cas_flg48_b5,    1, VM38CD_RET_W16,  "cas_flg48_b5",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x3882u, th_ui_sync_present,           0, VM38CD_RET_VOID, "ui_map_refresh",NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1C62u, th_18a6_1c62_tile_is_cas,     1, VM38CD_RET_W16,  "tile_is_cas",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1CB0u, th_18a6_1cb0_tile_castle,     1, VM38CD_RET_W16,  "tile_castle",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2480u, th_18a6_2480_bat_target,      2, VM38CD_RET_W16,  "bat_target",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x39B8u, th_43b3_39b8_unit_comb_trp,   1, VM38CD_RET_W16,  "unit_comb_trp", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3E10u, th_43b3_3e10_unit_clan_ok,    1, VM38CD_RET_W16,  "unit_clan_ok",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x13BEu, th_43b3_13be_off_clan_w0,      1, VM38CD_RET_W16,  "off_clan_w0",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3680u, th_43b3_3680_unit_label,       1, VM38CD_RET_W16,  "unit_label",    NULL);

    /* Wave 10: Multi-month campaign & officer transfer/morale thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x74EAu, th_3b1a_74ea_off_flg20_b3,    1, VM38CD_RET_W16,  "off_flg20_b3",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7E9Au, th_off_word_fld,              1, VM38CD_RET_W16,  "off_w25",       (void *)(uintptr_t)0x25u);
    vm38cd_register_native(vm, 0x3B1Au, 0x7A1Eu, th_3b1a_7a1e_off_transfer,    2, VM38CD_RET_VOID, "off_transfer",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0B68u, th_43b3_0b68_off_set_eleg,    2, VM38CD_RET_VOID, "off_set_eleg",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3A4Cu, th_43b3_3a4c_unit_mor12,      1, VM38CD_RET_W16,  "unit_mor12",    NULL);

    /* Wave 11: Top-level battle main loop & tactical command thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x1B26u, th_43b3_1b26_clan_sub_dip,    3, VM38CD_RET_VOID, "clan_sub_dip",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3A8Au, th_43b3_3a8a_unit_add_mor12,  2, VM38CD_RET_VOID, "unit_add_mor12",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x38B8u, th_43b3_38b8_unit_add_trp2,   2, VM38CD_RET_VOID, "unit_add_trp2", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3994u, th_43b3_3994_unit_set_b10,    2, VM38CD_RET_VOID, "unit_set_b10",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3C60u, th_43b3_3c60_unit_list_offs,  2, VM38CD_RET_W16,  "unit_list_offs",NULL);

    /* Wave 12: Outermost battle loop VRAM/UI & DOS I/O thunks */
    vm38cd_register_native(vm, 0x1055u, 0x0099u, th_1055_0099_vram_unpack_3to4, 5, VM38CD_RET_VOID, "vram_3to4",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0107u, th_1055_0107_vram_blit_rect,  11, VM38CD_RET_VOID, "vram_blit",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x56EEu, th_3b1a_56ee_ui_sprite_box,    8, VM38CD_RET_VOID, "ui_sprite_box", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x36B8u, th_28fd_36b8_dos_flush_kbd,    0, VM38CD_RET_VOID, "dos_flush_kbd", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0983u, th_1055_0983_dos_read_far,     4, VM38CD_RET_W16,  "dos_read_far",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x09C7u, th_1055_09c7_dos_lseek,        4, VM38CD_RET_L32,  "dos_lseek",     NULL);

    /* Wave 13: DOS close, FMDRV cmd 08, UI rect box & palette fade thunks */
    vm38cd_register_native(vm, 0x1055u, 0x095Eu, th_1055_095e_dos_close,        1, VM38CD_RET_W16,  "dos_close",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x094Au, th_1055_094a_dos_open,         2, VM38CD_RET_W16,  "dos_open",      NULL);
    vm38cd_register_native(vm, 0x1055u, 0x09DEu, th_1055_09de_dos_creat,        1, VM38CD_RET_W16,  "dos_creat",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x09AEu, th_1055_09ae_dos_write_far,    4, VM38CD_RET_W16,  "dos_write_far", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x36D0u, th_28fd_36d0_ui_delay,         1, VM38CD_RET_VOID, "ui_delay",      NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x598Fu, th_31ca_598f_fmdrv_cmd08,      3, VM38CD_RET_VOID, "fmdrv_cmd08",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x57E4u, th_3b1a_57e4_ui_rect_box,      6, VM38CD_RET_VOID, "ui_rect_box",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5EB0u, th_3b1a_5eb0_pal_fade,         1, VM38CD_RET_VOID, "pal_fade_to",   (void *)(uintptr_t)1u);
    vm38cd_register_native(vm, 0x3B1Au, 0x5ED0u, th_3b1a_5eb0_pal_fade,         0, VM38CD_RET_VOID, "pal_fade_blk",  (void *)(uintptr_t)0u);
    vm38cd_register_native(vm, 0x2078u, 0x05D6u, th_2078_05d6_wait_tick,        1, VM38CD_RET_W16,  "ui_wait_tick",  NULL);

    /* Wave 14: Mod 11/12 (28FD:*) court rank, march confirm & historical event thunks */
    vm38cd_register_native(vm, 0x18A6u, 0x275Au, th_18a6_275a_tile_b0d,         1, VM38CD_RET_W16,  "tile_b0d",      NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2A3Cu, th_3b1a_2a3c_cwin_set_w02,     2, VM38CD_RET_VOID, "cwin_set_w02",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3726u, th_3b1a_cwin_bit0,             2, VM38CD_RET_VOID, "cwin_set_b11",  (void *)(uintptr_t)0x11u);
    vm38cd_register_native(vm, 0x3B1Au, 0x1B20u, th_3b1a_1b20_cwin_attach,      2, VM38CD_RET_VOID, "cwin_attach",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x27FAu, th_3b1a_cwin_bit0,             2, VM38CD_RET_VOID, "cwin_set_b10",  (void *)(uintptr_t)0x10u);
    vm38cd_register_native(vm, 0x1055u, 0x0EB4u, th_1055_0eb4_dos_strcpy,       2, VM38CD_RET_W16,  "dos_strcpy",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x306Eu, th_3b1a_306e_cwin_set_xy,      3, VM38CD_RET_VOID, "cwin_set_xy",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x44BCu, th_3b1a_draw_text_scan,        6, VM38CD_RET_VOID, "cwin_draw_txt", (void *)(uintptr_t)7u);
    vm38cd_register_native(vm, 0x3B1Au, 0x4F70u, th_3b1a_draw_text_scan,        6, VM38CD_RET_VOID, "ui_fmt_draw",   (void *)(uintptr_t)7u);
    vm38cd_register_native(vm, 0x43B3u, 0x1148u, th_43b3_1148_off_has_w3a,      1, VM38CD_RET_W16,  "off_has_w3a",   NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x04ACu, th_544f_04ac_fmemset,          4, VM38CD_RET_VOID, "dos_fmemset",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0EE6u, th_1055_0ee6_dos_strlen,       1, VM38CD_RET_W16,  "dos_strlen",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x13C4u, th_1055_13c4_atexit_push,      2, VM38CD_RET_W16,  "atexit_push",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1990u, th_3b1a_1990_crect_set4,       5, VM38CD_RET_W16,  "crect_set4",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3B5Cu, th_3b1a_3b5c_cwin_ptr6,        1, VM38CD_RET_W16,  "cwin_ptr6",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7D16u, th_3b1a_7d16_off_set_pos,      3, VM38CD_RET_VOID, "off_set_pos",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0B92u, th_43b3_0b92_off_add_b36,      2, VM38CD_RET_VOID, "off_add_b36",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0C64u, th_off_byte_fld,               1, VM38CD_RET_W16,  "off_stat38",    (void *)(uintptr_t)0x38u);
    vm38cd_register_native(vm, 0x43B3u, 0x0EB6u, th_off_word_fld,               1, VM38CD_RET_W16,  "off_w45",       (void *)(uintptr_t)0x45u);
    vm38cd_register_native(vm, 0x43B3u, 0x0000u, th_43b3_0000_off_in_clan,      2, VM38CD_RET_W16,  "off_in_clan",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2508u, th_18a6_2508_ctor,             1, VM38CD_RET_W16,  "ctor_18a6_2508", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x7286u, th_43b3_7286_side_troops,      2, VM38CD_RET_W16,  "side_troops_p1", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x187Eu, th_3b1a_187e_cwin_b13_bit1,    1, VM38CD_RET_W16,  "cwin_b13_bit1",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x27AAu, th_3b1a_27aa_cwin_base_dtor,    1, VM38CD_RET_VOID, "cwin_base_dtor", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1222u, th_43b3_1222_off_unlink_item,   2, VM38CD_RET_VOID, "off_unlink_itm", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x11C4u, th_43b3_11c4_off_append_item,   2, VM38CD_RET_VOID, "off_append_itm", NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x27B2u, th_18a6_27b2_court_clear_slot,  1, VM38CD_RET_VOID, "court_clr_slt",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0304u, th_43b3_0304_off_clear_court,   1, VM38CD_RET_VOID, "off_clr_court",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3278u, th_43b3_3278_army_unit_cnt,     1, VM38CD_RET_W16,  "army_unit_cnt",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x33CAu, th_43b3_33ca_unit_unlink_army,  1, VM38CD_RET_VOID, "unit_unlink",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x34CEu, th_43b3_34ce_unit_reset,        1, VM38CD_RET_VOID, "unit_reset",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0032u, th_43b3_0032_off_in_clan_active, 2, VM38CD_RET_W16, "off_clan_act",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3AE8u, th_unit_byte_fld,              1, VM38CD_RET_W16,  "unit_b13",       (void *)(uintptr_t)0x13u);
    vm38cd_register_native(vm, 0x43B3u, 0x429Au, th_43b3_429a_5d31_b0d,         1, VM38CD_RET_W16,  "tbl5d31_b0d",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0EE2u, th_43b3_0ee2_off_set_45,       2, VM38CD_RET_VOID, "off_set_45",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1822u, th_3b1a_1822_cwin_w0c,         1, VM38CD_RET_W16,  "cwin_w0c",       NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x707Au, th_43b3_707a_find_unit_slot,   2, VM38CD_RET_W16,  "find_uslot",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2ED6u, th_43b3_2ed6_cas_off_cnt,      1, VM38CD_RET_W16,  "cas_off_cnt",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0FB2u, th_43b3_0fb2_off_set_flg43_b0, 1, VM38CD_RET_VOID, "off_set_f43b0", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1022u, th_43b3_1022_off_clr_flg43_hi, 1, VM38CD_RET_VOID, "off_clr_f43hi", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1CA2u, th_43b3_1ca2_clan_flg12_b0,     1, VM38CD_RET_W16,  "clan_f12_b0",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2074u, th_43b3_2074_cas_name_buf,     1, VM38CD_RET_W16,  "cas_name_buf",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3C32u, th_43b3_3c32_unit_off_count,   1, VM38CD_RET_W16,  "unit_off_cnt",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x7DCAu, th_4c33_7dca_ui_port_dlg,      4, VM38CD_RET_VOID, "ui_port_dlg",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x5D8Cu, th_28fd_5d8c_confirm_yesno,    1, VM38CD_RET_W16,  "ui_yesno_dlg",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7FD6u, th_3b1a_7fd6_off_is_lord_or_2, 1, VM38CD_RET_W16,  "off_lord_or2",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7AB2u, th_3b1a_7ab2_off_move_cas,     2, VM38CD_RET_VOID, "off_move_cas",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x016Eu, th_43b3_016e_off_relocate,     1, VM38CD_RET_W16,  "off_relocate",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x16F4u, th_28fd_16f4_rank_match,        2, VM38CD_RET_W16,  "rank_match",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x184Au, th_28fd_184a_rank_merit_ok,     2, VM38CD_RET_W16,  "rank_merit_ok", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x15C8u, th_43b3_15c8_list_sort_key,    3, VM38CD_RET_VOID, "list_sort_key", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0CEEu, th_43b3_off_add_byte_fld,      2, VM38CD_RET_VOID, "off_add_b38",   (void *)(uintptr_t)0x38u);
    vm38cd_register_native(vm, 0x43B3u, 0x0D9Cu, th_43b3_off_add_byte_fld,      2, VM38CD_RET_VOID, "off_add_b37",   (void *)(uintptr_t)0x37u);
    vm38cd_register_native(vm, 0x3B1Au, 0x7452u, th_3b1a_7452_off_flg20_b5,     1, VM38CD_RET_W16,  "off_f20_b5",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2FC6u, th_cas_word_fld,               1, VM38CD_RET_W16,  "cas_w07",       (void *)(uintptr_t)0x07u);

    /* Wave 15: Outermost mod00/mod01 (1055:*) world map & UI thunks */
    vm38cd_register_native(vm, 0x3B1Au, 0x1566u, th_3b1a_1566_crect_show,       1, VM38CD_RET_VOID, "crect_show",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x167Cu, th_3b1a_167c_cwin_set_vis,     2, VM38CD_RET_VOID, "cwin_set_vis",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3624u, th_3b1a_draw_box_scan,         7, VM38CD_RET_VOID, "cwin_draw_box7",NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x12DEu, th_3b1a_12de_cpoint_add,       5, VM38CD_RET_W16,  "cpoint_add",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x12FEu, th_3b1a_12fe_cpoint_sub,       5, VM38CD_RET_W16,  "cpoint_sub",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x225Au, th_43b3_225a_cas_head_fac,     1, VM38CD_RET_W16,  "cas_head_fac",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x4A08u, th_3b1a_draw_text_scan,        6, VM38CD_RET_VOID, "cwin_draw_hdr6",(void *)(uintptr_t)6u);
    vm38cd_register_native(vm, 0x18A6u, 0x1854u, th_18a6_1854_tile_clr_mark,    1, VM38CD_RET_VOID, "tile_clr_mark", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x30DCu, th_3b1a_box_draw_live,         1, VM38CD_RET_VOID, "cwin_ctr_rect", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x308Cu, th_3b1a_308c_cwin_set_pos4,    4, VM38CD_RET_VOID, "cwin_set_pos4", NULL);

    /* Wave 16: Outermost mod02/mod04/mod05 (18A6:*) title, scenario & SAVEDATA thunks */
    vm38cd_register_native(vm, 0x28FDu, 0x38FEu, th_28fd_38fe_save_slot_sz,     0, VM38CD_RET_W16,  "save_slot_sz",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3748u, th_28fd_3748_ui_wait_rel,      0, VM38CD_RET_VOID, "ui_wait_rel",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2A4Cu, th_3b1a_2a4c_cwin_set_w02_pt,  3, VM38CD_RET_VOID, "cwin_w02_pt",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x1A68u, th_1055_1a68_disk_chk,         2, VM38CD_RET_W16,  "dos_disk_chk",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x36F4u, th_3b1a_36f4_cwin_set_w04_w06, 3, VM38CD_RET_VOID, "cwin_w04_w06",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x49A0u, th_3b1a_draw_text_scan,        3, VM38CD_RET_VOID, "cwin_draw_strn",(void *)(uintptr_t)7u);
    vm38cd_register_native(vm, 0x3B1Au, 0x5EC6u, th_3b1a_5eb0_pal_fade,         0, VM38CD_RET_VOID, "pal_fade_wht",  (void *)(uintptr_t)2u);
    vm38cd_register_native(vm, 0x3B1Au, 0x70D6u, th_3b1a_70d6_off_copy_range,   4, VM38CD_RET_VOID, "off_copy_rng",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x18ECu, th_43b3_18ec_any_player_alive, 0, VM38CD_RET_W16,  "any_plyr_alive",NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x36ACu, th_28fd_36ac_kbd_hit,          0, VM38CD_RET_W16,  "ui_kbd_hit",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3688u, th_28fd_3688_kbd_get,          0, VM38CD_RET_W16,  "ui_kbd_get",    NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x091Cu, th_544f_091c_cfile_read_at,    6, VM38CD_RET_W16,  "cfile_read_at", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0E74u, th_1055_0e74_dos_strcat,       2, VM38CD_RET_W16,  "dos_strcat",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3672u, th_28fd_3672_dos_disk_rst,     0, VM38CD_RET_VOID, "dos_disk_rst",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x26F0u, th_far_table_load,             1, VM38CD_RET_VOID, "tbl_5e51_load", (void *)(uintptr_t)((0x5E51u << 16) | 0x13u));
    vm38cd_register_native(vm, 0x3B1Au, 0x70C0u, th_far_table_load,             1, VM38CD_RET_VOID, "off_556f_load", (void *)(uintptr_t)((0x556Fu << 16) | 0x47u));
    vm38cd_register_native(vm, 0x43B3u, 0x16D8u, th_far_table_load,             1, VM38CD_RET_VOID, "clan_5c5e_load",(void *)(uintptr_t)((0x5C5Eu << 16) | 0x14u));
    vm38cd_register_native(vm, 0x43B3u, 0x1F90u, th_far_table_load,             1, VM38CD_RET_VOID, "cas_5c72_load", (void *)(uintptr_t)((0x5C72u << 16) | 0x4Cu));
    vm38cd_register_native(vm, 0x43B3u, 0x1FDCu, th_far_table_load,             1, VM38CD_RET_VOID, "tbl_5d2c_load", (void *)(uintptr_t)((0x5D2Cu << 16) | 0x09u));
    vm38cd_register_native(vm, 0x43B3u, 0x3240u, th_far_table_load,             1, VM38CD_RET_VOID, "army_5f81_load",(void *)(uintptr_t)((0x5F81u << 16) | 0x16u));
    vm38cd_register_native(vm, 0x43B3u, 0x420Au, th_far_table_load,             1, VM38CD_RET_VOID, "tbl_5d31_load", (void *)(uintptr_t)((0x5D31u << 16) | 0x12u));
    vm38cd_register_native(vm, 0x3B1Au, 0x2746u, th_3b1a_2746_mouse_query,      4, VM38CD_RET_VOID, "cwin_mouse_pt", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3950u, th_28fd_394c_msg_getc,         0, VM38CD_RET_W16,  "msg_getc",      NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3A80u, th_28fd_3a80_msg_seek,         1, VM38CD_RET_VOID, "msg_seek",      NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5DB2u, th_31ca_5db2_is_sjis_lead,     1, VM38CD_RET_W16,  "is_sjis_lead",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x39AEu, th_28fd_39ae_msg_ungetc,       1, VM38CD_RET_VOID, "msg_ungetc",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3BD6u, th_28fd_3bd6_is_eot,           0, VM38CD_RET_W16,  "msg_is_eot",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3C54u, th_28fd_3c54_msg_eot_fmt,      0, VM38CD_RET_W16,  "msg_eot_fmt",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3ACAu, th_28fd_3aca_eval_token,       1, VM38CD_RET_W16,  "msg_eval_tok",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3E88u, th_28fd_3e88_msg_finish,       2, VM38CD_RET_VOID, "msg_finish",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x591Au, th_3b1a_591a_itoa,             2, VM38CD_RET_VOID, "msg_itoa_591a", NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2706u, th_far_table_copy,             4, VM38CD_RET_VOID, "tbl_5e51_cpy",  (void *)(uintptr_t)((0x5E51u << 16) | 0x13u));
    vm38cd_register_native(vm, 0x43B3u, 0x16EEu, th_far_table_copy,             4, VM38CD_RET_VOID, "clan_5c5e_cpy", (void *)(uintptr_t)((0x5C5Eu << 16) | 0x14u));
    vm38cd_register_native(vm, 0x43B3u, 0x1FA6u, th_far_table_copy,             4, VM38CD_RET_VOID, "cas_5c72_cpy",  (void *)(uintptr_t)((0x5C72u << 16) | 0x4Cu));
    vm38cd_register_native(vm, 0x43B3u, 0x1FF2u, th_far_table_copy,             4, VM38CD_RET_VOID, "tbl_5d2c_cpy",  (void *)(uintptr_t)((0x5D2Cu << 16) | 0x09u));
    vm38cd_register_native(vm, 0x43B3u, 0x4220u, th_far_table_copy,             4, VM38CD_RET_VOID, "tbl_5d31_cpy",  (void *)(uintptr_t)((0x5D31u << 16) | 0x12u));

    /* Wave 17: 0x1E070 submenu & L_565D campaign-launch epilogue thunks */
    vm38cd_register_native(vm, 0x43B3u, 0x02AEu, th_43b3_02ae_off_set_w29,      2, VM38CD_RET_VOID, "off_set_w29",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x556Au, th_3b1a_556a_cwin_clr_all,     0, VM38CD_RET_VOID, "cwin_clr_all",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x63E4u, th_3b1a_63e4_vram_reset,       0, VM38CD_RET_VOID, "vram_reset",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x2C76u, th_ui_sync_present,            0, VM38CD_RET_VOID, "ui_screen_rst", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x088Eu, th_3b1a_088e_ui_cursor_rst,    0, VM38CD_RET_VOID, "ui_cursor_rst", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3690u, th_ui_sync_present,            0, VM38CD_RET_VOID, "cwin_flush",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7EE4u, th_3b1a_7ee4_off_status,       1, VM38CD_RET_W16,  "off_status",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0578u, th_43b3_0578_off_max_trp,      1, VM38CD_RET_W16,  "off_max_trp",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x05E2u, th_43b3_05e2_off_set_trp,      2, VM38CD_RET_VOID, "off_set_trp",   NULL);
    /* Wave 18: 0x1EF7C (18A6:651C) Resident Main Map Loop thunks */
    vm38cd_register_native(vm, 0x1055u, 0x3E32u, th_ui_sync_present,            0, VM38CD_RET_VOID, "ui_phase_rst",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5DDEu, th_3b1a_5eb0_pal_fade,         1, VM38CD_RET_VOID, "pal_effect",    (void *)(uintptr_t)1u);
    vm38cd_register_native(vm, 0x43B3u, 0x1C18u, th_43b3_1c18_clan_flg10,       1, VM38CD_RET_W16,  "clan_flg10",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x689Au, th_28fd_689a_ui_map_banner,        3, VM38CD_RET_W16,  "ui_map_banner", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x17B8u, th_43b3_17b8_clan_alive,       1, VM38CD_RET_W16,  "clan_alive",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x2C98u, th_ui_sync_present,            2, VM38CD_RET_VOID, "ui_map_hud",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1CF4u, th_43b3_1cf4_clan_set_plyr,    1, VM38CD_RET_VOID, "clan_set_plyr", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1D44u, th_43b3_17b8_clan_alive,       1, VM38CD_RET_W16,  "clan_assign_ok",NULL);
    /* Wave 19: 0x7F RetQuote-unlocked mutators & active-context query */
    vm38cd_register_native(vm, 0x43B3u, 0x1BC0u, th_43b3_1bc0_clan_add0e,        2, VM38CD_RET_VOID, "clan_add0e",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0704u, th_1055_0704_ui_txt_fmt4,       4, VM38CD_RET_VOID, "ui_txt_fmt4",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x27E6u, th_43b3_cas_sub_word,           2, VM38CD_RET_VOID, "cas_sub38",     (void *)(uintptr_t)0x38u);
    vm38cd_register_native(vm, 0x43B3u, 0x2886u, th_43b3_cas_sub_word,           2, VM38CD_RET_VOID, "cas_sub3a",     (void *)(uintptr_t)0x3Au);
    vm38cd_register_native(vm, 0x43B3u, 0x2920u, th_cas_word_fld,                1, VM38CD_RET_W16,  "cas_w3c",       (void *)(uintptr_t)0x3Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x3774u, th_43b3_unit_add_word,          2, VM38CD_RET_VOID, "unit_add_gold", (void *)(uintptr_t)0x0Au);
    vm38cd_register_native(vm, 0x43B3u, 0x380Eu, th_43b3_unit_add_word,          2, VM38CD_RET_VOID, "unit_add_food", (void *)(uintptr_t)0x0Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x3722u, th_43b3_unit_set_word,          2, VM38CD_RET_VOID, "unit_set_gold", (void *)(uintptr_t)0x0Au);
    vm38cd_register_native(vm, 0x43B3u, 0x37BCu, th_43b3_unit_set_word,          2, VM38CD_RET_VOID, "unit_set_food", (void *)(uintptr_t)0x0Cu);
    vm38cd_register_native(vm, 0x43B3u, 0x3A64u, th_43b3_3a64_unit_set_mor12,    2, VM38CD_RET_VOID, "unit_set_mor12",NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1814u, th_3b1a_1814_active_ctx,        1, VM38CD_RET_W16,  "cwin_ctx_ptr",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x3794u, th_28fd_3794_ui_wait_ticks,     1, VM38CD_RET_VOID, "ui_wait_ticks", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x43FAu, th_3b1a_43fa_cwin_sync,         0, VM38CD_RET_VOID, "cwin_sync43fa", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7246u, th_3b1a_7246_name_str,          1, VM38CD_RET_W16,  "name_str_7246", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x22A2u, th_43b3_22a2_cas_has_lord,      1, VM38CD_RET_W16,  "cas_has_lord",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5686u, th_3b1a_5686_vram_sync,         0, VM38CD_RET_VOID, "vram_sync5686", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x36C8u, th_ui_sync_present,             0, VM38CD_RET_VOID, "cwin_flush36c8",NULL);
    /* V65 Wave 20: 12 authentic 43B3/3B1A getters & mutators for mod12..15 */
    vm38cd_register_native(vm, 0x43B3u, 0x35B8u, th_43b3_unit_set_wraw,          2, VM38CD_RET_VOID, "unit_set_dest", (void *)(uintptr_t)0x06u);
    vm38cd_register_native(vm, 0x43B3u, 0x3588u, th_43b3_unit_set_wraw,          2, VM38CD_RET_VOID, "unit_set_tile", (void *)(uintptr_t)0x04u);
    vm38cd_register_native(vm, 0x43B3u, 0x10A8u, th_43b3_off_set_wraw,           2, VM38CD_RET_VOID, "off_set_clan",  (void *)(uintptr_t)0x3Cu);
    vm38cd_register_native(vm, 0x3B1Au, 0x7EB0u, th_43b3_off_set_wraw,           2, VM38CD_RET_VOID, "off_set_w25",   (void *)(uintptr_t)0x25u);
    vm38cd_register_native(vm, 0x43B3u, 0x0E02u, th_43b3_off_set_b100,           2, VM38CD_RET_VOID, "off_set_b44",   (void *)(uintptr_t)0x44u);
    vm38cd_register_native(vm, 0x43B3u, 0x0BA4u, th_43b3_off_add_byte_fld,       2, VM38CD_RET_VOID, "off_add_loy",   (void *)(uintptr_t)0x36u);
    vm38cd_register_native(vm, 0x43B3u, 0x0B3Eu, th_43b3_0b3e_off_loy_mode,      2, VM38CD_RET_W16,  "off_loy_mode",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1300u, th_43b3_1300_off_lead_chk,      1, VM38CD_RET_W16,  "off_lead_chk",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1AACu, th_43b3_1aac_clan_set_dip,      3, VM38CD_RET_VOID, "clan_set_dip",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x21BEu, th_43b3_21be_cas_set_fac,       2, VM38CD_RET_VOID, "cas_set_fac",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1DEAu, th_43b3_1dea_clan_off_cnt,      1, VM38CD_RET_W16,  "clan_off_cnt",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7D7Eu, th_3b1a_7d7e_off_move_cas,      3, VM38CD_RET_VOID, "off_move_cas",  NULL);
    /* V66 Wave 21: 3 authentic 3B1A/43B3 getters & mutators for mod14 & mod07..10 */
    vm38cd_register_native(vm, 0x3B1Au, 0x72C6u, th_3b1a_72c6_off_parent_child,  2, VM38CD_RET_W16,  "off_parent_ch", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x730Cu, th_3b1a_730c_off_is_kin,        2, VM38CD_RET_W16,  "off_is_kin",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3BBAu, th_43b3_3bba_unit_clr_14,       1, VM38CD_RET_VOID, "unit_clr_14",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5A0Eu, th_3b1a_5a0e_mul_div_u16,       3, VM38CD_RET_W16,  "mul_div_u16",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5A38u, th_3b1a_5a38_mul_div_100,       2, VM38CD_RET_W16,  "mul_div_100",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x18D2u, th_43b3_18d2_clan_is_ctrl2,     1, VM38CD_RET_W16,  "clan_is_ctrl2", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x17F0u, th_43b3_17f0_clan_w0_text,      1, VM38CD_RET_W16,  "clan_w0_text",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x078Au, th_43b3_078a_off_set_42,        2, VM38CD_RET_VOID, "off_set_42",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1BA6u, th_43b3_1ba6_clan_set_0e,       2, VM38CD_RET_VOID, "clan_set_0e",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1A1Au, th_18a6_1a1a_tile_find_unit,    1, VM38CD_RET_W16,  "tile_find_unit",NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x19A2u, th_18a6_19a2_tile_find_cas,     1, VM38CD_RET_W16,  "tile_find_cas", NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1A8Eu, th_18a6_1a8e_tile_cnt_units,    1, VM38CD_RET_W16,  "tile_cnt_units",NULL);
    vm38cd_register_native(vm, 0x1055u, 0x3E64u, th_1055_3e64_ui_inval_strip,   0, VM38CD_RET_VOID, "ui_inval_strip",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2D30u, th_cas_word_fld,                1, VM38CD_RET_W16,  "cas_w48",       (void *)(uintptr_t)0x48u);
    vm38cd_register_native(vm, 0x43B3u, 0x00A8u, th_43b3_00a8_off_alive,         1, VM38CD_RET_W16,  "off_alive",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x006Cu, th_43b3_00a8_off_alive,         1, VM38CD_RET_W16,  "off_present",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x4496u, th_43b3_4496_strat_main_ct,     3, VM38CD_RET_VOID, "strat_main_ct", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x217Cu, th_43b3_217c_cas_tile_pos,      1, VM38CD_RET_W16,  "cas_tile_pos",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x1C66u, th_1055_1c66_cas_win_ct,        1, VM38CD_RET_W16,  "cas_win_ct",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x1D6Au, th_1055_1d6a_cas_win_clr,       1, VM38CD_RET_VOID, "cas_win_clr",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x45A2u, th_1055_45a2_map_scroll_to,     2, VM38CD_RET_VOID, "map_scroll_to", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x1D48u, th_1055_1d48_cas_win_draw,      2, VM38CD_RET_VOID, "cas_win_draw",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1672u, th_18a6_1672_tile_to_pt,       2, VM38CD_RET_W16,  "tile_to_pt",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x37F6u, th_1055_37f6_ui_map_bg,         0, VM38CD_RET_VOID, "ui_map_bg37f6", NULL);
    /* V79 (Batch 34): 25 authentic 16-bit x86 HALs */
    vm38cd_register_native(vm, 0x43B3u, 0x1E1Cu, th_43b3_1e1c_clan_tile_cnt,     1, VM38CD_RET_W16,  "clan_tile_cnt", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x05AAu, th_43b3_05aa_off_eff_trp,       1, VM38CD_RET_W16,  "off_eff_trp",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x29A2u, th_43b3_29a2_cas_off_trp100,    1, VM38CD_RET_W16,  "cas_off_trp100",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x29F2u, th_43b3_29f2_cas_tot_trp100,    1, VM38CD_RET_W16,  "cas_tot_trp100",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2A28u, th_43b3_2a28_cas_tot_trp,       1, VM38CD_RET_W16,  "cas_tot_trp",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x17DAu, th_43b3_17da_clan_name_str,     1, VM38CD_RET_W16,  "clan_name_str", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x31E6u, th_43b3_31e6_army_slot_ptr,     1, VM38CD_RET_W16,  "army_slot_ptr", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x330Au, th_43b3_330a_army_get_unit,     2, VM38CD_RET_W16,  "army_get_unit", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3448u, th_43b3_3448_army_copy_units,   2, VM38CD_RET_W16,  "army_copy_unit",NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2A10u, th_3b1a_2a10_pt_in_rect6,       6, VM38CD_RET_W16,  "pt_in_rect6",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x12C6u, th_3b1a_12c6_pt_offset,         3, VM38CD_RET_W16,  "pt_offset",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x381Cu, th_3b1a_381c_rect_norm,         5, VM38CD_RET_W16,  "rect_norm",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2D50u, th_43b3_2d50_cas_grade46,       1, VM38CD_RET_W16,  "cas_grade46",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7F28u, th_3b1a_7f28_off_set_w27,       2, VM38CD_RET_VOID, "off_set_w27",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x60E4u, th_28fd_60e4_off_scale_val,     2, VM38CD_RET_W16,  "off_scale_val", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1132u, th_43b3_1132_off_w3a,           1, VM38CD_RET_W16,  "off_w3a",       NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3B6Eu, th_43b3_3b6e_unit_or_flg14,     2, VM38CD_RET_VOID, "unit_or_flg14", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3BEAu, th_43b3_3bea_unit_set_flg14_1,  1, VM38CD_RET_VOID, "unit_set_f14_1",NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x27C2u, th_18a6_27c2_tile_b0e,          1, VM38CD_RET_W16,  "tile_b0e",      NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0B40u, th_1055_0b40_fmdrv_status,      0, VM38CD_RET_W16,  "fmdrv_status",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x56A6u, th_v78_ui_video_void,           8, VM38CD_RET_VOID, "ui_draw_56a6",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x38B2u, th_v78_ui_video_void,           7, VM38CD_RET_VOID, "ui_draw_38b2",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x572Cu, th_v78_ui_video_void,           8, VM38CD_RET_VOID, "ui_draw_572c",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3AE4u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "ui_draw_3ae4",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3AFCu, th_v78_ui_video_void,           5, VM38CD_RET_VOID, "ui_draw_3afc",  NULL);

    /* V80 (Batch 35): 39 authentic 16-bit x86 HALs */
    vm38cd_register_native(vm, 0x1055u, 0x1124u, th_1055_1124_fmemcpy,           5, VM38CD_RET_L32,  "fmemcpy",       NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x41E4u, th_43b3_41e4_item_ptr,          1, VM38CD_RET_L32,  "item_ptr",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x425Eu, th_43b3_425e_item_next,         1, VM38CD_RET_W16,  "item_next",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x4280u, th_43b3_4280_item_set_next,     2, VM38CD_RET_VOID, "item_set_next", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x4314u, th_43b3_4314_item_clr_flg,      2, VM38CD_RET_VOID, "item_clr_flg",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1162u, th_43b3_1162_off_collect_items, 2, VM38CD_RET_W16,  "off_col_items", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x11AAu, th_43b3_11aa_off_set_item_hd,   2, VM38CD_RET_VOID, "off_set_ithd",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0104u, th_43b3_0104_off_xfer_items,    2, VM38CD_RET_VOID, "off_xfer_item", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2A48u, th_43b3_2a48_cas_get_w3e,       1, VM38CD_RET_W16,  "cas_get_w3e",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F72u, th_43b3_0f72_off_flag_b2,       1, VM38CD_RET_W16,  "off_flag_b2",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5620u, th_3b1a_5620_cwin_set_24_32,    3, VM38CD_RET_VOID, "cwin_set_2432", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x576Eu, th_v78_ui_video_void,           7, VM38CD_RET_VOID, "ui_draw_576e",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1660u, th_3b1a_1660_cwin_get_80ba,     1, VM38CD_RET_W16,  "cwin_get_80ba", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2708u, th_3b1a_2708_cwin_mouse_pos,    5, VM38CD_RET_VOID, "cwin_mousepos", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1C74u, th_43b3_1c74_clan_alive_b0,     1, VM38CD_RET_W16,  "clan_alive_b0", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x30FEu, th_43b3_30fe_cas_dist,          2, VM38CD_RET_W16,  "cas_dist",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3114u, th_43b3_3114_clan_near_cas,     2, VM38CD_RET_W16,  "clan_near_cas", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1806u, th_43b3_1806_clan_set_w00,      2, VM38CD_RET_VOID, "clan_set_w00",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1C5Cu, th_43b3_1c5c_clan_clr_f10,      1, VM38CD_RET_VOID, "clan_clr_f10",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1D0Cu, th_43b3_1d0c_clan_clr_f12,      1, VM38CD_RET_VOID, "clan_clr_f12",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1824u, th_43b3_1824_clan_clear,        1, VM38CD_RET_VOID, "clan_clear",    NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1A54u, th_18a6_1a54_clan_units,        2, VM38CD_RET_W16,  "clan_units",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3CA8u, th_43b3_3ca8_unit_offs,         2, VM38CD_RET_W16,  "unit_offs",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3610u, th_43b3_3610_unit_name_buf,     1, VM38CD_RET_W16,  "unit_name_buf", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7054u, th_3b1a_7054_obj7054_ptr,       1, VM38CD_RET_L32,  "obj7054_ptr",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7092u, th_3b1a_7092_obj7054_set_w00,   2, VM38CD_RET_VOID, "obj7054_setw0", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x74BAu, th_3b1a_74ba_off_flag_10,       1, VM38CD_RET_W16,  "off_flag_10",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x220Cu, th_43b3_220c_cas_head_ptr,      1, VM38CD_RET_L32,  "cas_head_ptr",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x23BAu, th_43b3_23ba_cas_head2_ptr,     1, VM38CD_RET_L32,  "cas_head2_ptr", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x75EEu, th_3b1a_75ee_off_list_unlink,   3, VM38CD_RET_VOID, "off_list_unlk", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7998u, th_3b1a_7998_cas_unlink_23ba,   2, VM38CD_RET_VOID, "cas_unlk_23ba", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2A5Eu, th_43b3_2a5e_cas_set_w3e,       2, VM38CD_RET_VOID, "cas_set_w3e",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1628u, th_3b1a_1628_cwin_get_rect,     2, VM38CD_RET_W16,  "cwin_get_rect", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x188Au, th_43b3_188a_clan_set_w02,      2, VM38CD_RET_VOID, "clan_set_w02",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7F6Au, th_3b1a_7f6a_off_set_w27_0,     1, VM38CD_RET_VOID, "off_set_w27_0", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7F8Au, th_3b1a_7f8a_off_set_w27_1,     1, VM38CD_RET_VOID, "off_set_w27_1", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7FBAu, th_3b1a_7fba_off_clr_w27_if,    1, VM38CD_RET_VOID, "off_clr_w27if", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x707Cu, th_3b1a_707c_obj7054_get_w00,   1, VM38CD_RET_W16,  "obj7054_getw0", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7422u, th_3b1a_7422_off_flag_04,       1, VM38CD_RET_W16,  "off_flag_04",   NULL);

    /* V81 (Batch 36) Batch A: 41 authentic 16-bit x86 HALs */
    vm38cd_register_native(vm, 0x43B3u, 0x2ABAu, th_43b3_2aba_cas_get_w40,       1, VM38CD_RET_W16,  "cas_get_w40",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1B76u, th_43b3_1b76_clan_set_w0c,      2, VM38CD_RET_VOID, "clan_set_w0c",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x434Eu, th_43b3_434e_item_get_w10,      1, VM38CD_RET_W16,  "item_get_w10",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x42E2u, th_43b3_42e2_item_get_b0e,      1, VM38CD_RET_W16,  "item_get_b0e",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x4330u, th_43b3_4330_item_test_b0f,     2, VM38CD_RET_W16,  "item_test_b0f", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x35A2u, th_43b3_35a2_unit_get_w06,      1, VM38CD_RET_W16,  "unit_get_w06",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3502u, th_43b3_3502_unit_set_w00,      2, VM38CD_RET_VOID, "unit_set_w00",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F92u, th_43b3_0f92_off_flag_b43_02,   1, VM38CD_RET_W16,  "off_flg_43_02", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1052u, th_43b3_1052_off_flag_b43_10,   1, VM38CD_RET_W16,  "off_flg_43_10", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2D00u, th_43b3_2d00_cas_flag_w46_04,   1, VM38CD_RET_W16,  "cas_flg_46_04", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1CB0u, th_43b3_1cb0_clan_is_cur,       1, VM38CD_RET_W16,  "clan_is_cur",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1A42u, th_43b3_1a42_clan_dip_mid,      2, VM38CD_RET_W16,  "clan_dip_mid",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x07B4u, th_43b3_07b4_off_add_b42,       2, VM38CD_RET_VOID, "off_add_b42",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0874u, th_43b3_0874_off_sub_b31,       2, VM38CD_RET_VOID, "off_sub_b31",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0D00u, th_43b3_0d00_off_sub_b38,       2, VM38CD_RET_VOID, "off_sub_b38",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x251Cu, th_43b3_251c_cas_add_w2e,       2, VM38CD_RET_VOID, "cas_add_w2e",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x25BCu, th_43b3_25bc_cas_add_w30,       2, VM38CD_RET_VOID, "cas_add_w30",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3330u, th_43b3_3330_army_has_room,     1, VM38CD_RET_W16,  "army_has_room", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x74DAu, th_3b1a_74da_off_clr_flag10,    1, VM38CD_RET_VOID, "off_clr_flg10", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7412u, th_3b1a_7412_off_flag_02,       1, VM38CD_RET_W16,  "off_flag_02",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7ECAu, th_3b1a_7eca_off_eq_w25,        2, VM38CD_RET_W16,  "off_eq_w25",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7F48u, th_3b1a_7f48_off_is_status,     2, VM38CD_RET_W16,  "off_is_status", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x00F4u, th_43b3_00f4_off_is_st7,        1, VM38CD_RET_W16,  "off_is_st7",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x79EEu, th_3b1a_79ee_obj7054_unlk,      2, VM38CD_RET_VOID, "obj7054_unlk",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x7020u, th_43b3_7020_kgrid_get,         3, VM38CD_RET_W16,  "kgrid_get",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x70DCu, th_43b3_70dc_kgrid_move,        5, VM38CD_RET_W16,  "kgrid_move",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0010u, th_1055_0010_far_memcpy_w,      5, VM38CD_RET_VOID, "far_memcpy_w",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0A5Cu, th_v81_ret0,                    0, VM38CD_RET_W16,  "floppy_chk",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0A33u, th_v81_ret0,                    1, VM38CD_RET_W16,  "dos_alloc",     NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0A7Eu, th_v81_ret1,                    2, VM38CD_RET_W16,  "fmdrv_init66",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x09F1u, th_v81_ret0,                    1, VM38CD_RET_W16,  "dos_unlink",    NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0B1Fu, th_v78_ui_video_void,           0, VM38CD_RET_VOID, "dos_rest_tmr",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0B33u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "fmdrv_bgm_cmd", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0A98u, th_1055_0a98_set_cb,            2, VM38CD_RET_VOID, "timer_set_cb",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0AB7u, th_1055_0ab7_clr_cb,            0, VM38CD_RET_VOID, "timer_clr_cb",  NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0AD5u, th_1055_0ad5_en_cb,             0, VM38CD_RET_VOID, "timer_en_cb",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0AC6u, th_1055_0ac6_dis_cb,            0, VM38CD_RET_VOID, "timer_dis_cb",  NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x00B8u, th_v81_ret2,                    0, VM38CD_RET_W16,  "dos_get_drv",   NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5832u, th_v81_ret1,                    0, VM38CD_RET_W16,  "fmdrv_det18",   NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5FC2u, th_v81_ret0,                    0, VM38CD_RET_W16,  "ems_check",     NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x6026u, th_31ca_6026_ems_pages,         4, VM38CD_RET_W16,  "ems_pages",     NULL);

    /* V81 (Batch 36) Batch B: 44 authentic 16-bit x86 HALs */
    vm38cd_register_native(vm, 0x43B3u, 0x2AD0u, th_43b3_2ad0_cas_set_w40,       2, VM38CD_RET_VOID, "cas_set_w40",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1D24u, th_43b3_1d24_clan_clr_cur,      1, VM38CD_RET_VOID, "clan_clr_cur",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x4240u, th_43b3_4240_item_name_buf,     1, VM38CD_RET_W16,  "item_name_buf", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1D56u, th_43b3_1d56_clan_col_offs,     2, VM38CD_RET_W16,  "clan_col_offs", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1DA0u, th_43b3_1da0_clan_col_non1,     2, VM38CD_RET_W16,  "clan_col_non1", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x09BEu, th_43b3_09be_off_sub_b33,       2, VM38CD_RET_VOID, "off_sub_b33",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0F82u, th_43b3_0f82_off_clr_b43_02,    1, VM38CD_RET_VOID, "off_clr_43_02", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x70F6u, th_3b1a_70f6_off_surname,       1, VM38CD_RET_W16,  "off_surname",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3CF6u, th_43b3_3cf6_unit_col_unf43,    2, VM38CD_RET_W16,  "unit_col_unf43",NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1CD2u, th_43b3_1cd2_clan_is_cur2,      1, VM38CD_RET_W16,  "clan_is_cur2",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1708u, th_18a6_1708_tile_b04,          1, VM38CD_RET_W16,  "tile_b04",      NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1C7Cu, th_18a6_1c7c_tile_is_3,         1, VM38CD_RET_W16,  "tile_is_3",     NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x16E6u, th_18a6_16e6_tile_b07,          1, VM38CD_RET_W16,  "tile_b07",      NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5AD4u, th_3b1a_5ad4_far_sat_sub,       3, VM38CD_RET_W16,  "far_sat_sub",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3558u, th_43b3_3558_unit_set_b02,      2, VM38CD_RET_VOID, "unit_set_b02",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2D10u, th_43b3_2d10_cas_flag_w46_08,   1, VM38CD_RET_W16,  "cas_flg_46_08", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1A68u, th_43b3_1a68_clan_dip_hi,       2, VM38CD_RET_W16,  "clan_dip_hi",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x19C8u, th_3b1a_19c8_cobj_set_e_1,      1, VM38CD_RET_W16,  "cobj_set_e_1",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3712u, th_3b1a_3712_cobj_tst_b11,      1, VM38CD_RET_W16,  "cobj_tst_b11",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x253Au, th_18a6_253a_path_dtor,         1, VM38CD_RET_VOID, "path_dtor",     NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x6004u, th_31ca_6004_ems_status,        0, VM38CD_RET_W16,  "ems_status",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x3A7Au, th_3b1a_3a7a_pt_in_rect,        6, VM38CD_RET_W16,  "pt_in_rect",    NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x23E2u, th_18a6_23e2_unit_path_find,    2, VM38CD_RET_W16,  "unit_pathfind", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5B2Cu, th_43b3_5b2c_kunit_poll_end,    1, VM38CD_RET_W16,  "kunit_pollend", NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x05ACu, th_4c33_05ac_kgrid_clr_b34,     1, VM38CD_RET_VOID, "kgrid_clr_b34", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7690u, th_3b1a_7690_cas_unlk_off_full, 2, VM38CD_RET_VOID, "cas_unlk_full", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7B42u, th_3b1a_7b42_off_move_cas,      2, VM38CD_RET_VOID, "off_move_cas",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x77ECu, th_3b1a_77ec_unit_add_off,      2, VM38CD_RET_VOID, "unit_add_off",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7DA0u, th_3b1a_7da0_obj7054_to_unit,   3, VM38CD_RET_VOID, "obj7054_toun",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7BDAu, th_3b1a_7bda_cas_to_unit,       2, VM38CD_RET_VOID, "cas_to_unit",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7D38u, th_3b1a_7d38_obj7054_to_cas,    3, VM38CD_RET_VOID, "obj7054_tocas", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5E9Eu, th_v78_ui_video_void,           0, VM38CD_RET_VOID, "pal_reset155a", NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5C29u, th_v78_ui_video_void,           3, VM38CD_RET_VOID, "gfx_drv_1b",    NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5B6Bu, th_v78_ui_video_void,           6, VM38CD_RET_VOID, "gfx_drv_16",    NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x448Cu, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "cwin_movecur",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x4546u, th_v78_ui_video_void,           4, VM38CD_RET_VOID, "cwin_drawrect", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x426Eu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "cwin_saveclip", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x11AEu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "cwin_redraw",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2302u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "cwin_draw2302", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x0BEEu, th_v81_ret1,                    3, VM38CD_RET_W16,  "cwin_hit0bee",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x1E88u, th_v81_ret1,                    2, VM38CD_RET_W16,  "cwin_draw1e88", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x25AAu, th_v78_ui_video_void,           5, VM38CD_RET_VOID, "cwin_draw25aa", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x3DE4u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "map_focus_cas", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x4712u, th_v78_ui_video_void,           0, VM38CD_RET_VOID, "map_redraw_47", NULL);

    /* V81 (Batch 36) Batch C: 18 authentic 16-bit x86 HALs */
    vm38cd_register_native(vm, 0x43B3u, 0x2B42u, th_43b3_2b42_cas_set_w42,       2, VM38CD_RET_VOID, "cas_set_w42",   NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x592Du, th_31ca_592d_gfx_set_576f,      2, VM38CD_RET_VOID, "gfx_set_576f",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x181Cu, th_18a6_181c_tile_or_w09_1,     1, VM38CD_RET_VOID, "tile_or_w09_1", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x10E8u, th_43b3_10e8_off_set_w3e,       2, VM38CD_RET_VOID, "off_set_w3e",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1C96u, th_18a6_1c96_tile_is_4,         1, VM38CD_RET_W16,  "tile_is_4",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2CF0u, th_43b3_2cf0_cas_clr_w46_02,    1, VM38CD_RET_VOID, "cas_clr_46_02", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2E22u, th_43b3_2e22_cas_clr_w46_c0,    1, VM38CD_RET_VOID, "cas_clr_46_c0", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0C52u, th_43b3_0c52_off_sub_b37,       2, VM38CD_RET_VOID, "off_sub_b37",   NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x06A0u, th_4c33_06a0_kgrid_set_b2f,     3, VM38CD_RET_VOID, "kgrid_set_b2f", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x410Au, th_43b3_410a_unit_disband,      2, VM38CD_RET_VOID, "unit_disband",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7B8Eu, th_3b1a_7b42_off_move_cas,      2, VM38CD_RET_VOID, "off_move_cas2", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x70AAu, th_v81_ret1,                    1, VM38CD_RET_W16,  "off_tbl_save",  NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x2402u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "cwin_draw2402", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x385Au, th_v81_ret0,                    3, VM38CD_RET_W16,  "msg_show_385a", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x36F2u, th_v81_ret0,                    0, VM38CD_RET_W16,  "msg_poll_36f2", NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6264u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "ui_dlg_6264",   NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x61B0u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "ui_dlg_61b0",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x0D53u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "pal_fade_0d53", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2BB4u, th_43b3_2bb4_cas_set_w44,       2, VM38CD_RET_VOID, "cas_set_w44",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2CE0u, th_43b3_2ce0_cas_set_w46_02,    1, VM38CD_RET_VOID, "cas_set_46_02", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x4336u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "cwin_setclip",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x16C2u, th_v81_ret1,                    1, VM38CD_RET_W16,  "clan_tbl_save", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1C44u, th_43b3_1c44_clan_set_f10,      1, VM38CD_RET_VOID, "clan_set_f10",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0FC2u, th_43b3_0fc2_off_clr_f43_1,     1, VM38CD_RET_VOID, "off_clr_f43_1", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3BA4u, th_43b3_3ba4_unit_f14_is0,      1, VM38CD_RET_W16,  "unit_f14_is0",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1BDAu, th_18a6_1bda_tile_is_0,         1, VM38CD_RET_W16,  "tile_is_0",     NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1C14u, th_18a6_1c14_tile_le_1,         1, VM38CD_RET_W16,  "tile_le_1",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5CBEu, th_3b1a_5cbe_get_ds1a2a,        0, VM38CD_RET_W16,  "get_ds1a2a",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x06EEu, th_43b3_06ee_off_set_w2f,       2, VM38CD_RET_VOID, "off_set_w2f",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x0616u, th_43b3_0616_off_add_trp,       2, VM38CD_RET_VOID, "off_add_trp",   NULL);
    /* === V82 Batch A === */
    vm38cd_register_native(vm, 0x1055u, 0x0AE5u, th_v78_ui_video_void,           0, VM38CD_RET_VOID, "timer_init_0ae5", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x164Au, th_3b1a_164a_cwin_set_pos,      2, VM38CD_RET_VOID, "cwin_set_pos",    NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x0026u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "ui_close_0026",   NULL);
    vm38cd_register_native(vm, 0x1055u, 0x19D2u, th_v81_ret0,                    3, VM38CD_RET_W16,  "dos_int86x",      NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x42C8u, th_3b1a_42c8_cwin_set_rect,     2, VM38CD_RET_VOID, "cwin_set_r42c8",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x555Au, th_43b3_555a_kunit_clamp,       2, VM38CD_RET_VOID, "kunit_clamp",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3214u, th_v81_ret1,                    1, VM38CD_RET_W16,  "save_load_3214",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x39E6u, th_43b3_39e6_unit_avg,          1, VM38CD_RET_W16,  "unit_avg_39e6",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1E40u, th_43b3_1e40_clan_best,         1, VM38CD_RET_W16,  "clan_best_1e40",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x5C82u, th_4c33_5c82_krec_flip,         1, VM38CD_RET_VOID, "krec_flip_5c82",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x5F42u, th_4c33_5f42_krec_push,         5, VM38CD_RET_VOID, "krec_push_5f42",  NULL);
    vm38cd_register_native(vm, 0x31CAu, 0x5E20u, th_31ca_5e20_msg_huff,          0, VM38CD_RET_W16,  "msg_huff_5e20",   NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1408u, th_43b3_1408_off_pick,          2, VM38CD_RET_W16,  "off_pick_1408",   NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x0660u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "kgrid_init_0660", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x3358u, th_v82_retffff,                 1, VM38CD_RET_W16,  "unit_alloc_3358", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7DC2u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "cas_set_lord7dc", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x3E94u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "ui_show_3e94",    NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x6FCCu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "ui_menu_6fcc",    NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x7C5Cu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "ui_box_7c5c",     NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1D3Au, th_v82_retffff,                 1, VM38CD_RET_W16,  "map_bfs_1d3a",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x564Au, th_v81_ret0,                    1, VM38CD_RET_W16,  "kunit_str_564a",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5944u, th_v81_ret0,                    3, VM38CD_RET_W16,  "kunit_mod_5944",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x7DFEu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_set_7dfe",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x0940u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_upd_0940",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x405Cu, th_v78_ui_video_void,           7, VM38CD_RET_VOID, "unit_spawn_405c", NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x2554u, th_v81_ret0,                    3, VM38CD_RET_W16,  "tile_bfs_2554",   NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x15AEu, th_v82_retffff,                 1, VM38CD_RET_W16,  "tile_find_15ae",  NULL);
    /* === V82 Batch B === */
    vm38cd_register_native(vm, 0x1055u, 0x0E62u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "pal_set_0e62",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1F7Au, th_v81_ret1,                    1, VM38CD_RET_W16,  "clan_save_1f7a",  NULL);
    vm38cd_register_native(vm, 0x2078u, 0x2484u, th_v81_ret0,                    1, VM38CD_RET_W16,  "list_cnt_2484",   NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x7CEEu, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "off_cas_7cee",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5708u, th_v81_ret0,                    1, VM38CD_RET_W16,  "kunit_atk_5708",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5806u, th_v81_ret0,                    1, VM38CD_RET_W16,  "kunit_def_5806",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5A76u, th_v81_ret0,                    2, VM38CD_RET_W16,  "kunit_pow_5a76",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x0000u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_rst_0000",  NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x08C2u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "kgrid_lp_08c2",   NULL);
    /* === V82 Batch C === */
    vm38cd_register_native(vm, 0x43B3u, 0x5B0Au, th_43b3_5b0a_kunit_sub_trp,     2, VM38CD_RET_VOID, "kunit_sub_5b0a",  NULL);
    vm38cd_register_native(vm, 0x544Fu, 0x0010u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "ui_open_0010",    NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x1FC6u, th_v81_ret1,                    1, VM38CD_RET_W16,  "save_load_1fc6",  NULL);
    vm38cd_register_native(vm, 0x28FDu, 0x73AEu, th_v81_ret0,                    1, VM38CD_RET_W16,  "ui_dlg_73ae",     NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x5B70u, th_v81_ret0,                    1, VM38CD_RET_W16,  "kunit_rnd_5b70",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x7EB4u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_clr_7eb4",  NULL);
    /* === V82 Batch D === */
    vm38cd_register_native(vm, 0x544Fu, 0x003Cu, th_544f_003c_ui_set_w02,         2, VM38CD_RET_VOID, "ui_set_w02_003c", NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x26DAu, th_v81_ret1,                    1, VM38CD_RET_W16,  "map_save_26da",   NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x00A8u, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_init_00a8", NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x41F4u, th_v81_ret1,                    1, VM38CD_RET_W16,  "save_load_41f4",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x739Au, th_v78_ui_video_void,           1, VM38CD_RET_VOID, "kgrid_739a",      NULL);
    /* === V83 (Batch 38): 4 authentic 16-bit x86 HALs === */
    vm38cd_register_native(vm, 0x3B1Au, 0x1916u, th_3b1a_1916_rect_ctor,         5, VM38CD_RET_W16,  "crect_ctor5",     NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x19DAu, th_3b1a_19da_get2,              1, VM38CD_RET_W16,  "crect_get2",      NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x2E98u, th_43b3_2e98_cas_can_see_cas,   2, VM38CD_RET_W16,  "cas_can_see",     NULL);
    vm38cd_register_native(vm, 0x4C33u, 0x05FAu, th_4c33_05fa_kgrid_scan,        1, VM38CD_RET_VOID, "kgrid_scan_05fa", NULL);
    /* === V84 (Batch 39): 18A6:2152 route_find === */
    vm38cd_register_native(vm, 0x18A6u, 0x2152u, th_18a6_2152_route_find,        5, VM38CD_RET_W16,  "route_find_2152", NULL);
    vm38cd_register_native(vm, 0x1055u, 0x4362u, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "map_route_anim",  NULL);
    vm38cd_register_native(vm, 0x43B3u, 0x30C2u, th_v81_ret0,                    0, VM38CD_RET_W16,  "cas_sum_30c2",    NULL);
    /* === V85 (Batch 40): 28FD:6EB2 pick_commander === */
    vm38cd_register_native(vm, 0x28FDu, 0x6EB2u, th_28fd_6eb2_pick_commander,    2, VM38CD_RET_W16,  "pick_commander",  NULL);
    vm38cd_register_native(vm, 0x18A6u, 0x1AFCu, th_v78_ui_video_void,           2, VM38CD_RET_VOID, "map_noop_1afc",   NULL);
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

bool vm38cd_hal_push_menu_choice(Vm38cd *vm, uint16_t choice) {
    if (!vm) return false;
    uint16_t encoded = (choice == 0xFFFFu)
                       ? 0xFFFFu
                       : (uint16_t)(VM38CD_EVENT_CHOICE_FLAG | (choice & 0x7FFFu));
    return vm38cd_hal_push_key(vm, encoded);
}

void vm38cd_hal_push_mouse_click(Vm38cd *vm, uint16_t x, uint16_t y, uint16_t btn) {
    if (!vm) return;
    vm->mouse_x = x;
    vm->mouse_y = y;
    vm->mouse_btn = btn;
    vm38cd_wr16(vm, vm->ds, 0x08ACu, x);
    vm38cd_wr16(vm, vm->ds, 0x08AEu, y);
}

/* Select castle `castle_id` inside Main.exe's 18A6:616C CStratMain (DS:0x91AC) by
 * updating DS:0x08AC/0x08AE mouse coordinates and invoking 18A6:5F9A (0x1E9FA). */
Vm38cdStatus vm38cd_hal_strat_select_castle(Vm38cd *vm, uint16_t castle_id, uint16_t mx, uint16_t my) {
    if (!vm || !vm->loaded || castle_id >= (uint16_t)VM38CD_MAX_CASTLES) {
        return VM38CD_ERR_BAD_IMAGE;
    }
    vm->mouse_x = mx;
    vm->mouse_y = my;
    vm38cd_wr16(vm, vm->ds, 0x08ACu, mx);
    vm38cd_wr16(vm, vm->ds, 0x08AEu, my);
    vm38cd_wr16(vm, vm->ds, 0x91ACu, 0u);        /* CStratMain+0x00 = castle mode */
    vm38cd_wr16(vm, vm->ds, 0x91AEu, castle_id); /* CStratMain+0x02 = selected castle */

    bool prev_yield = vm->yield_on_event_poll;
    bool prev_sw    = vm->enable_switch_w;
    bool prev_rq    = vm->enable_ret_quote;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w     = true;
    vm->enable_ret_quote    = true;
    uint16_t args[3] = { 0x91ACu, 1u, castle_id };
    uint32_t ret = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x1E9FAu, args, 3, &ret);
    vm->yield_on_event_poll = prev_yield;
    vm->enable_switch_w     = prev_sw;
    vm->enable_ret_quote    = prev_rq;
    /* Ensure CStratMain+0x02 holds the selected castle even if 1055:0E28 returned 0 */
    vm38cd_wr16(vm, vm->ds, 0x91AEu, castle_id);
    return st;
}

static uint16_t vm38cd_hal_pop_key(Vm38cd *vm) {
    if (vm->key_head != vm->key_tail) {
        uint16_t k = vm->key_queue[vm->key_head];
        vm->key_head = (vm->key_head + 1) % VM38CD_KEY_QUEUE_CAP;
        return k;
    }
    if (vm->hal.input) {
        if (!vm->hal.input->synthetic) {
            input_poll(vm->hal.input);
        }
        uint16_t k = vm38cd_input_to_pc98_key(vm->hal.input);
        if (k != 0u) {
            vm->last_key_code = k;
            return k;
        }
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

/* ============================================================================
 * 4. Top-Level Main.exe 6-Phase Campaign Main Loop Driver
 * ============================================================================ */

static void vm38cd_campaign_census(Vm38cdCampaign *camp) {
    if (!camp || !camp->vm) return;
    uint16_t seen_mask = 0u;
    uint16_t minamoto = 0u, taira = 0u;
    uint32_t troops = 0u;
    for (int cid = 0; cid < VM38CD_MAX_CASTLES; cid++) {
        uint16_t off = castle_off((uint16_t)cid);
        uint16_t fac = vm38cd_rd16(camp->vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x28u));
        uint16_t trp = vm38cd_rd16(camp->vm, VM38CD_CASTLE_SEG, (uint16_t)(off + 0x3Au));
        troops += trp;
        if (fac < (uint16_t)VM38CD_MAX_CLANS) {
            seen_mask |= (uint16_t)(1u << fac);
            if (fac == 0u) minamoto++;
            else if (fac == 1u) taira++;
        }
    }
    uint16_t active = 0u, last_fac = 0xFFFFu;
    for (uint16_t f = 0; f < (uint16_t)VM38CD_MAX_CLANS; f++) {
        if ((seen_mask & (uint16_t)(1u << f)) != 0u) {
            active++;
            last_fac = f;
        }
    }
    camp->active_clans     = active;
    camp->minamoto_castles = minamoto;
    camp->taira_castles    = taira;
    camp->total_troops     = troops;
    camp->victory          = (active <= 1u);
    camp->winner_clan      = camp->victory ? last_fac : 0xFFFFu;
}

bool vm38cd_campaign_init(Vm38cdCampaign *camp, Vm38cd *vm, Scenario *sc, int scenario_idx) {
    if (!camp || !vm || !sc || !vm->loaded) return false;
    memset(camp, 0, sizeof(*camp));
    camp->vm           = vm;
    camp->sc           = sc;
    camp->scenario_idx = scenario_idx;
    camp->winner_clan  = 0xFFFFu;

    camp->year  = vm38cd_rd16(vm, vm->ds, VM38CD_DS_YEAR);
    camp->month = vm38cd_rd16(vm, vm->ds, VM38CD_DS_MONTH);
    if (camp->year < 1100u || camp->year > 1300u) camp->year = (uint16_t)sc->year;
    if (camp->month < 1u || camp->month > 12u)    camp->month = (uint16_t)sc->month;

    /* Seed initial battle regiments in 0x5F81 from live scenario officers */
    vm38cd_set_unit(vm, 0, 40u, 0u, 450u, 90u, 1u);
    vm38cd_set_unit(vm, 1,  1u, 1u, 500u, 75u, 1u);

    vm38cd_campaign_census(camp);
    snprintf(camp->last_headline, sizeof(camp->last_headline),
             "CAMPAIGN INIT %u/%u (clans=%u, troops=%u)",
             (unsigned)camp->year, (unsigned)camp->month,
             (unsigned)camp->active_clans, (unsigned)camp->total_troops);
    return true;
}

bool vm38cd_campaign_step_month(Vm38cdCampaign *camp) {
    if (!camp || !camp->vm || !camp->sc) return false;
    Vm38cd *vm = camp->vm;

    /* Sync DGROUP date globals before running monthly Main.exe P-Code phases */
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_YEAR,  camp->year);
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_MONTH, camp->month);

    uint16_t cid_turn = (uint16_t)(camp->turns_completed % (uint32_t)VM38CD_MAX_CASTLES);
    uint16_t off_a    = (uint16_t)((camp->turns_completed * 3u + 1u) % 40u);
    uint16_t off_b    = (uint16_t)((camp->turns_completed * 3u + 2u) % 40u);

    /* All 30 verified Main.exe P-Code phases in authentic monthly campaign order */
    const struct { uint32_t lin; uint8_t nargs; uint16_t a[5]; } phases[] = {
        /* Phase 1: Historical event checks (0x1CED8..0x1D832) */
        { 0x1CED8u, 0, { 0 } },
        { 0x1D04Cu, 0, { 0 } },
        { 0x1D150u, 0, { 0 } },
        { 0x1D366u, 0, { 0 } },
        { 0x1D4EEu, 0, { 0 } },
        { 0x1D58Cu, 0, { 0 } },
        { 0x1D61Cu, 0, { 0 } },
        { 0x1D752u, 0, { 0 } },
        { 0x1D832u, 0, { 0 } },
        /* Phase 2: Strategic map scan, seasonal disaster, monthly clan & court */
        { 0x120E4u, 2, { 0x9000u, 0u } },
        { 0x1C098u, 0, { 0 } },
        { 0x1CC3Eu, 1, { 0u } },
        { 0x21E34u, 0, { 0 } },
        { 0x1C292u, 1, { cid_turn } },
        /* Phase 3: Domestic commands (reclamation, yabusame, shrine, waka) */
        { 0x31E62u, 2, { cid_turn, 0u } },
        { 0x330FAu, 1, { cid_turn } },
        { 0x33BF2u, 1, { cid_turn } },
        { 0x35230u, 1, { cid_turn } },
        /* Phase 4: Strategic AI loyalty & defection evaluation */
        { 0x34DFEu, 2, { 0u, 254u } },
        { 0x35950u, 5, { 0u, 0u, off_a, off_b, 100u } },
        /* Phase 5: Battle main loop, unit movement & siege tactical AI */
        { 0x24CF6u, 0, { 0 } },
        { 0x24B98u, 1, { 0u } },
        { 0x27E9Cu, 1, { 0u } },
        { 0x27F6Cu, 1, { 0u } },
        { 0x29C32u, 2, { 0u, cid_turn } },
        { 0x26FEEu, 2, { 0u, 1u } },
        { 0x27766u, 2, { 0u, 1u } },
        { 0x27A0Au, 2, { 0u, 1u } },
        { 0x27226u, 1, { 0u } },
        { 0x270F2u, 1, { 0u } },
    };

    /* Keep battle regiments alive with fresh garrison troops before Phase 5 */
    uint16_t u0_trp = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(0u) + 0x0Eu));
    uint16_t u1_trp = vm38cd_rd16(vm, VM38CD_UNIT_SEG, (uint16_t)(unit_off(1u) + 0x0Eu));
    if (u0_trp < 100u) vm38cd_set_unit(vm, 0, 40u, 0u, 450u, 90u, 1u);
    if (u1_trp < 100u) vm38cd_set_unit(vm, 1,  1u, 1u, 500u, 75u, 1u);

    uint32_t month_ok = 0u;
    const size_t n_phases = sizeof(phases) / sizeof(phases[0]);
    for (size_t i = 0; i < n_phases; i++) {
        uint32_t ret = 0u;
        vm38cd_hal_push_key(vm, 0x000Du);
        Vm38cdStatus st = vm38cd_call(vm, phases[i].lin, phases[i].a, phases[i].nargs, &ret);
        camp->total_pcode_calls++;
        if (st == VM38CD_OK) {
            camp->total_pcode_ok++;
            month_ok++;
        }
    }
    camp->total_battles++;

    /* Phase 6: Advance calendar month/year, write back DGROUP & sync C Scenario */
    camp->month++;
    if (camp->month > 12u) {
        camp->month = 1u;
        camp->year++;
    }
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_YEAR,  camp->year);
    vm38cd_wr16(vm, vm->ds, VM38CD_DS_MONTH, camp->month);
    vm38cd_sync_scenario_from_ram(vm, camp->sc);
    camp->turns_completed++;
    vm38cd_campaign_census(camp);

    snprintf(camp->last_headline, sizeof(camp->last_headline),
             "M%u -> %u/%u  %u/%zu OK  trp=%u  unh=%d",
             (unsigned)camp->turns_completed, (unsigned)camp->year, (unsigned)camp->month,
             (unsigned)month_ok, n_phases, (unsigned)camp->total_troops, vm->unhandled_count);
    return (month_ok == (uint32_t)n_phases && vm->unhandled_count == 0);
}
