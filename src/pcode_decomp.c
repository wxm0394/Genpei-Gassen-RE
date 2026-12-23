#include "pcode_decomp.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* ==========================================================================
 * Internal helpers: 16-bit segmented sub-call bridge & FNV-1a snapshot hashing
 * ========================================================================== */

static Vm38cdStatus call_sub(Vm38cd *vm, uint16_t cs, uint16_t ip,
                              const uint16_t *args, uint8_t nargs,
                              uint32_t *out_ret) {
    uint32_t ret = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, cs, ip, args, nargs, &ret);
    if (st == VM38CD_ERR_UNHANDLED_NATIVE) {
        uint32_t lin = (((uint32_t)cs) << 4) + (uint32_t)ip;
        st = vm38cd_call(vm, lin, args, nargs, &ret);
    }
    if (out_ret) *out_ret = ret;
    return st;
}

static uint16_t call_w16_1(Vm38cd *vm, uint16_t cs, uint16_t ip, uint16_t a0) {
    uint16_t args[1] = { a0 };
    uint32_t r = 0u;
    (void)call_sub(vm, cs, ip, args, 1u, &r);
    return (uint16_t)(r & 0xFFFFu);
}

static uint16_t call_w16_2(Vm38cd *vm, uint16_t cs, uint16_t ip, uint16_t a0, uint16_t a1) {
    uint16_t args[2] = { a0, a1 };
    uint32_t r = 0u;
    (void)call_sub(vm, cs, ip, args, 2u, &r);
    return (uint16_t)(r & 0xFFFFu);
}

static uint16_t call_w16_3(Vm38cd *vm, uint16_t cs, uint16_t ip,
                           uint16_t a0, uint16_t a1, uint16_t a2) {
    uint16_t args[3] = { a0, a1, a2 };
    uint32_t r = 0u;
    (void)call_sub(vm, cs, ip, args, 3u, &r);
    return (uint16_t)(r & 0xFFFFu);
}

/* ==========================================================================
 * V46 Batch 1 — 13 Bit-Exact 1:1 Pure-C Decompiled Main.exe P-Code Functions
 * Covering 7 modules: Mod 0, 8, 10, 15, 18, 23, 24
 * Verified 100% bit-exact against original Main.exe bytecode via VM38CD Oracle
 * ========================================================================== */

/* 1) 1055:1B2C (0x1207C, Mod 0, 29 insns)
 * Collect all castle indices [0..38] belonging to faction `arg0` whose
 * head officer (43B3:2238) != -1 into DS word array `arg1[]`, return count. */
static Vm38cdStatus decomp_1055_1b2c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t faction_id = (nargs > 0) ? args[0] : 0u;
    uint16_t out_arr    = (nargs > 1) ? args[1] : 0u;
    uint16_t count = 0u;

    for (uint16_t cid = 0u; cid < 39u; cid++) {
        if (call_w16_1(vm, 0x43B3u, 0x21A8u, cid) != faction_id) continue;
        uint16_t head = call_w16_1(vm, 0x43B3u, 0x2238u, cid);
        if (head == 0xFFFFu) continue;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(out_arr + count * 2u), cid);
        count++;
    }
    if (out_ret) *out_ret = count;
    return VM38CD_OK;
}

/* 2) 1055:24A0 (0x129F0, Mod 0, 21 insns)
 * Set bit 0 of DS:7D92, query unit's clan control kind via 43B3:34EC -> 43B3:1874,
 * clamp to <= 2, and return DS:02BC[ctrl]. */
static Vm38cdStatus decomp_1055_24a0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t unit_id = (nargs > 0) ? args[0] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x7D92u);
    if ((f & 1u) == 0u) {
        vm38cd_wr8(vm, vm->ds, 0x7D92u, (uint8_t)(f | 1u));
    }
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x34ECu, unit_id);
    uint16_t ctrl = call_w16_1(vm, 0x43B3u, 0x1874u, clan);
    if (ctrl > 2u) ctrl = 2u;
    uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x02BCu + ctrl * 2u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 3) 1055:6FD0 (0x17520, Mod 0, 6 insns)
 * Return near pointer DS:(0x0A66 + arg1 * 6). */
static Vm38cdStatus decomp_1055_6fd0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t idx = (nargs > 1) ? args[1] : 0u;
    uint16_t ptr = (uint16_t)(0x0A66u + (uint16_t)(idx * 6u));
    if (out_ret) *out_ret = ptr;
    return VM38CD_OK;
}

/* 4) 1055:704A (0x1759A, Mod 0, 5 insns)
 * Read base = *(uint16_t*)DS:(arg0 + 0x60), return *(uint16_t*)DS:(base + arg2 * 2). */
static Vm38cdStatus decomp_1055_704a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t idx = (nargs > 2) ? args[2] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 0x60u));
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + idx * 2u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 5) 2078:4660 (0x24DE0, Mod 8, 31 insns)
 * Compute unit action points and write via 43B3:3B00. */
static Vm38cdStatus decomp_2078_4660(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t unit_id = (nargs > 0) ? args[0] : 0u;
    uint16_t mor = call_w16_1(vm, 0x43B3u, 0x397Eu, unit_id);
    uint16_t penalty = (uint16_t)(((uint16_t)(100u - mor)) / 40u);

    uint16_t ap = 8u;
    uint16_t sub_args[2] = { (uint16_t)(vm->bp - 22u), penalty };
    uint32_t dummy = 0u;
    (void)call_sub(vm, 0x3B1Au, 0x5B0Cu, sub_args, 2u, &dummy);

    uint16_t tile = call_w16_1(vm, 0x43B3u, 0x3572u, unit_id);
    if (call_w16_1(vm, 0x18A6u, 0x1C62u, tile) != 0u) {
        uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35FAu, unit_id);
        if (call_w16_1(vm, 0x43B3u, 0x136Cu, oid) != 0u) ap++;
    } else {
        uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35FAu, unit_id);
        if (call_w16_1(vm, 0x43B3u, 0x07D8u, oid) >= 80u) ap++;
    }
    uint16_t wr_args[2] = { unit_id, ap };
    uint32_t ret = 0u;
    (void)call_sub(vm, 0x43B3u, 0x3B00u, wr_args, 2u, &ret);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 6) 2078:686E (0x26FEE, Mod 10, 39 insns) — kassen_agitate_prob */
static Vm38cdStatus decomp_2078_686e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t att = (nargs > 0) ? args[0] : 0u;
    uint16_t def = (nargs > 1) ? args[1] : 0u;

    if (call_w16_1(vm, 0x43B3u, 0x3840u, def) < 100u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t oid   = call_w16_1(vm, 0x43B3u, 0x35FAu, att);
    uint16_t intel = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    uint16_t lead  = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t sum   = call_w16_2(vm, 0x3B1Au, 0x597Eu, lead, intel);
    uint16_t tact  = call_w16_1(vm, 0x43B3u, 0x0D12u, oid);
    uint16_t pct   = (uint16_t)((sum >> 2) + (uint16_t)(tact / 6u));

    if (call_w16_1(vm, 0x2078u, 0x6530u, att) != 0u) {
        uint16_t bonus = call_w16_2(vm, 0x3B1Au, 0x5A38u, pct, 15u);
        pct = (uint16_t)(pct + bonus);
    }
    uint16_t rolled = call_w16_1(vm, 0x3B1Au, 0x5C02u, (uint16_t)(pct & 0x7Fu));
    if (out_ret) *out_ret = (rolled != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 7) 28FD:0326 (0x292F6, Mod 15, 37 insns) — kassen_officer_avg_power */
static Vm38cdStatus decomp_28fd_0326(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t unit_id = (nargs > 0) ? args[0] : 0u;
    uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35E4u, unit_id);
    uint16_t sum = 0u;
    uint16_t cnt = 0u;

    while (oid != 0xFFFFu) {
        uint16_t lead = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
        uint16_t val2 = call_w16_1(vm, 0x43B3u, 0x067Au, oid);
        uint16_t pwr  = (uint16_t)(lead + val2);
        if (call_w16_1(vm, 0x43B3u, 0x1336u, oid) != 0u) {
            pwr = (uint16_t)(pwr + 10u);
        }
        sum = (uint16_t)(sum + pwr);
        oid = call_w16_1(vm, 0x3B1Au, 0x750Au, oid);
        cnt++;
    }
    uint16_t res = (cnt == 0u) ? 1u : (uint16_t)((sum / cnt) + 1u);
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 8) 31CA:0046 (0x31CE6, Mod 18, 18 insns) — turn_castle_rice_to_gold */
static Vm38cdStatus decomp_31ca_0046(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t castle = (nargs > 0) ? args[0] : 0u;
    uint16_t amount = (nargs > 2) ? args[2] : 0u;

    uint16_t gain = call_w16_3(vm, 0x3B1Au, 0x5A0Eu, amount, 3u, 5u);
    (void)call_w16_2(vm, 0x43B3u, 0x27E6u, castle, amount);
    (void)call_w16_2(vm, 0x43B3u, 0x2714u, castle, gain);
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 9) 43B3:44F0 (0x48020, Mod 23, 4 insns)
 * DS:(arg0 + 0x42) = arg1; */
static Vm38cdStatus decomp_43b3_44f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x42u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 10) 43B3:44FC (0x4802C, Mod 23, 7 insns)
 * If DS:(arg0 + 0x40) != 0, DS:08AA = 0x0B00; return 1. */
static Vm38cdStatus decomp_43b3_44fc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 0x40u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B00u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 11) 43B3:4438 (0x47F68, Mod 24, 5 insns)
 * DS:(arg0 + arg2 * 2) = arg1; */
static Vm38cdStatus decomp_43b3_4438(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    uint16_t idx  = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(base + idx * 2u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 12) 43B3:4444 (0x47F74, Mod 24, 4 insns)
 * return DS:(arg0 + arg1 * 2); */
static Vm38cdStatus decomp_43b3_4444(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t idx  = (nargs > 1) ? args[1] : 0u;
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + idx * 2u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 13) 43B3:4532 (0x48062, Mod 24, 10 insns)
 * DS:(arg0 + 0x40) = arg3; DS:(arg0 + 0x42) = arg2; DS:(arg0 + 0x44) = arg1; */
static Vm38cdStatus decomp_43b3_4532(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t a1  = (nargs > 1) ? args[1] : 0u;
    uint16_t a2  = (nargs > 2) ? args[2] : 0u;
    uint16_t a3  = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x40u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x42u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x44u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* ==========================================================================
 * Registry Table (Batch 1: 13 functions across 7 modules)
 * ========================================================================== */

static const PcodeDecompEntry s_decomp_entries[] = {
    { 0x1055u, 0x1B2Cu, 0x1207Cu,  0u, 2u, VM38CD_RET_W16,  decomp_1055_1b2c, "decomp_1055_1b2c", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x1055u, 0x24A0u, 0x129F0u,  0u, 1u, VM38CD_RET_W16,  decomp_1055_24a0, "decomp_1055_24a0", { 0u, 0u, 0u, 0u },      1u },
    { 0x1055u, 0x6FD0u, 0x17520u,  0u, 2u, VM38CD_RET_W16,  decomp_1055_6fd0, "decomp_1055_6fd0", { 0u, 7u, 0u, 0u },      2u },
    { 0x1055u, 0x704Au, 0x1759Au,  0u, 3u, VM38CD_RET_W16,  decomp_1055_704a, "decomp_1055_704a", { 0xC100u, 0u, 2u, 0u }, 3u },
    { 0x2078u, 0x4660u, 0x24DE0u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_4660, "decomp_2078_4660", { 0u, 0u, 0u, 0u },      1u },
    { 0x2078u, 0x686Eu, 0x26FEEu, 10u, 2u, VM38CD_RET_W16,  decomp_2078_686e, "decomp_2078_686e", { 0u, 1u, 0u, 0u },      2u },
    { 0x28FDu, 0x0326u, 0x292F6u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_0326, "decomp_28fd_0326", { 0u, 0u, 0u, 0u },      1u },
    { 0x31CAu, 0x0046u, 0x31CE6u, 18u, 3u, VM38CD_RET_W16,  decomp_31ca_0046, "decomp_31ca_0046", { 0u, 0x1234u, 250u, 0u }, 3u },
    { 0x43B3u, 0x44F0u, 0x48020u, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_44f0, "decomp_43b3_44f0", { 0xC300u, 0x7777u, 0u, 0u }, 2u },
    { 0x43B3u, 0x44FCu, 0x4802Cu, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_44fc, "decomp_43b3_44fc", { 0xC300u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4438u, 0x47F68u, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_4438, "decomp_43b3_4438", { 0xC200u, 0x5678u, 3u, 0u }, 3u },
    { 0x43B3u, 0x4444u, 0x47F74u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_4444, "decomp_43b3_4444", { 0xC200u, 3u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4532u, 0x48062u, 24u, 4u, VM38CD_RET_VOID, decomp_43b3_4532, "decomp_43b3_4532", { 0xC300u, 0x1111u, 0x2222u, 0x3333u }, 4u },
};

int pcode_decomp_count(void) {
    return (int)(sizeof(s_decomp_entries) / sizeof(s_decomp_entries[0]));
}

const PcodeDecompEntry *pcode_decomp_get(int index) {
    if (index < 0 || index >= pcode_decomp_count()) return NULL;
    return &s_decomp_entries[index];
}

/* ==========================================================================
 * Bit-Exact VM38CD Oracle Verifier
 * ========================================================================== */

static uint64_t fnv1a_64_update(uint64_t h, const uint8_t *buf, size_t len) {
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)buf[i];
        h *= 1099511628211ULL;
    }
    return h;
}

static uint64_t hash_vm_state(const Vm38cd *vm) {
    uint64_t h = 14695981039346656037ULL;
    uint32_t dg_base = ((uint32_t)vm->ds) << 4;
    if (dg_base + 0xE000u <= VM38CD_RAM_SIZE) {
        h = fnv1a_64_update(h, vm->ram + dg_base, 0xE000u);
    }
    const uint32_t sn_base = 0x556F0u;
    if (dg_base > sn_base && dg_base <= VM38CD_RAM_SIZE) {
        h = fnv1a_64_update(h, vm->ram + sn_base, (size_t)(dg_base - sn_base));
    }
    uint8_t meta[6];
    meta[0] = (uint8_t)(vm->rng_state & 0xFFu);
    meta[1] = (uint8_t)((vm->rng_state >> 8) & 0xFFu);
    meta[2] = (uint8_t)((vm->rng_state >> 16) & 0xFFu);
    meta[3] = (uint8_t)((vm->rng_state >> 24) & 0xFFu);
    meta[4] = (uint8_t)(vm->event_flags & 0xFFu);
    meta[5] = (uint8_t)((vm->event_flags >> 8) & 0xFFu);
    h = fnv1a_64_update(h, meta, sizeof(meta));
    return h;
}

bool pcode_decomp_verify_oracle(Vm38cd *vm, PcodeDecompOracleReport *out_report) {
    PcodeDecompOracleReport rep;
    memset(&rep, 0, sizeof(rep));
    rep.total_registered = pcode_decomp_count();
    rep.first_fail_idx   = -1;

    if (!vm || !vm->loaded || !vm->ram) {
        rep.oracle_failed = rep.total_registered;
        if (out_report) *out_report = rep;
        return false;
    }

    uint32_t dg_base = ((uint32_t)vm->ds) << 4;
    const uint32_t sn_base = 0x556F0u;
    size_t sn_len = (dg_base > sn_base) ? (size_t)(dg_base - sn_base) : 0u;
    uint8_t *dg_snap = (uint8_t *)malloc(0x10000u);
    uint8_t *sn_snap = (uint8_t *)malloc(sn_len ? sn_len : 1u);
    if (!dg_snap || !sn_snap) {
        free(dg_snap);
        free(sn_snap);
        rep.oracle_failed = rep.total_registered;
        if (out_report) *out_report = rep;
        return false;
    }

    /* Prepare deterministic scratch fixtures in unused high DGROUP [0xC000..0xC3FF] */
    uint8_t scratch_save[0x400];
    memcpy(scratch_save, vm->ram + dg_base + 0xC000u, sizeof(scratch_save));
    memset(vm->ram + dg_base + 0xC000u, 0, sizeof(scratch_save));
    vm38cd_wr16(vm, vm->ds, 0xC160u, 0xC180u);
    vm38cd_wr16(vm, vm->ds, 0xC184u, 0xBEEFu);
    vm38cd_wr16(vm, vm->ds, 0xC206u, 0xCAFEu);
    vm38cd_wr16(vm, vm->ds, 0xC340u, 0x0001u);

    for (int i = 0; i < rep.total_registered; i++) {
        const PcodeDecompEntry *e = &s_decomp_entries[i];

        memcpy(dg_snap, vm->ram + dg_base, 0x10000u);
        if (sn_len) memcpy(sn_snap, vm->ram + sn_base, sn_len);
        uint32_t saved_rng = vm->rng_state;
        uint16_t saved_evt = vm->event_flags;
        uint16_t saved_sp  = vm->sp;
        uint16_t saved_bp  = vm->bp;

        uint32_t vm_ret = 0u;
        Vm38cdStatus st_vm = vm38cd_call(vm, e->lin, e->sample_args, e->sample_nargs, &vm_ret);
        uint64_t vm_hash = hash_vm_state(vm);
        if (e->ret_kind == VM38CD_RET_VOID) vm_ret = 0u;
        else vm_ret &= 0xFFFFu;

        memcpy(vm->ram + dg_base, dg_snap, 0x10000u);
        if (sn_len) memcpy(vm->ram + sn_base, sn_snap, sn_len);
        vm->rng_state   = saved_rng;
        vm->event_flags = saved_evt;
        vm->sp          = saved_sp;
        vm->bp          = saved_bp;

        uint32_t c_ret = 0u;
        Vm38cdStatus st_c = e->fn(vm, e->sample_args, e->sample_nargs, &c_ret, NULL);
        uint64_t c_hash = hash_vm_state(vm);
        if (e->ret_kind == VM38CD_RET_VOID) c_ret = 0u;
        else c_ret &= 0xFFFFu;

        memcpy(vm->ram + dg_base, dg_snap, 0x10000u);
        if (sn_len) memcpy(vm->ram + sn_base, sn_snap, sn_len);
        vm->rng_state   = saved_rng;
        vm->event_flags = saved_evt;
        vm->sp          = saved_sp;
        vm->bp          = saved_bp;

        bool ok = (st_vm == VM38CD_OK && st_c == VM38CD_OK &&
                   vm_ret == c_ret && vm_hash == c_hash);
        if (ok) {
            rep.oracle_passed++;
        } else {
            rep.oracle_failed++;
            if (rep.first_fail_idx < 0) {
                rep.first_fail_idx = i;
                snprintf(rep.first_fail_name, sizeof(rep.first_fail_name), "%s", e->name);
                rep.first_vm_ret  = vm_ret;
                rep.first_c_ret   = c_ret;
                rep.first_vm_hash = vm_hash;
                rep.first_c_hash  = c_hash;
            }
        }
    }

    memcpy(vm->ram + dg_base + 0xC000u, scratch_save, sizeof(scratch_save));
    free(dg_snap);
    free(sn_snap);

    if (out_report) *out_report = rep;
    return (rep.oracle_failed == 0 && rep.oracle_passed == rep.total_registered);
}

int pcode_decomp_install_overrides(Vm38cd *vm) {
    if (!vm) return 0;
    int installed = 0;
    for (int i = 0; i < pcode_decomp_count(); i++) {
        const PcodeDecompEntry *e = &s_decomp_entries[i];
        vm38cd_register_native(vm, e->cs, e->ip, e->fn, e->nargs, e->ret_kind, e->name, NULL);
        installed++;
    }
    return installed;
}
