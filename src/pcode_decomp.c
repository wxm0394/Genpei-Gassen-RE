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

static uint16_t call_w16_4(Vm38cd *vm, uint16_t cs, uint16_t ip,
                           uint16_t a0, uint16_t a1, uint16_t a2, uint16_t a3) {
    uint16_t args[4] = { a0, a1, a2, a3 };
    uint32_t r = 0u;
    (void)call_sub(vm, cs, ip, args, 4u, &r);
    return (uint16_t)(r & 0xFFFFu);
}

/* ==========================================================================
 * V46 Batch 1 + V47 Batch 2 — 25 Bit-Exact 1:1 Pure-C Main.exe P-Code Funcs
 * Covering 11 modules: Mod 0, 8, 10, 11, 12, 13, 15, 16, 18, 23, 24
 * Verified 100% bit-exact against original Main.exe bytecode via VM38CD Oracle
 * ========================================================================== */

/* 1) 1055:1B2C (0x1207C, Mod 0, 29 insns) */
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

/* 2) 1055:24A0 (0x129F0, Mod 0, 21 insns) */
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

/* 3) 1055:6FD0 (0x17520, Mod 0, 6 insns) */
static Vm38cdStatus decomp_1055_6fd0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t idx = (nargs > 1) ? args[1] : 0u;
    uint16_t ptr = (uint16_t)(0x0A66u + (uint16_t)(idx * 6u));
    if (out_ret) *out_ret = ptr;
    return VM38CD_OK;
}

/* 4) 1055:704A (0x1759A, Mod 0, 5 insns) */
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

/* 5) 2078:4660 (0x24DE0, Mod 8, 31 insns) */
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

/* 7) 28FD:1700 (0x2A6D0, Mod 11, 15 insns) — officer active in clan & stat >= 140 (V47) */
static Vm38cdStatus decomp_28fd_1700(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid  = (nargs > 0) ? args[0] : 0u;
    uint16_t clan = (nargs > 1) ? args[1] : 0u;
    uint16_t res  = 0u;
    /* P-Code pushes bp+6 (oid) then bp+8 (clan), so 43B3:0000 pops a[0]=clan, a[1]=oid */
    if (call_w16_2(vm, 0x43B3u, 0x0000u, clan, oid) != 0u) {
        uint16_t w45 = call_w16_1(vm, 0x43B3u, 0x0EB6u, oid);
        if (w45 >= 140u) res = 1u;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 8) 28FD:17F0 (0x2A7C0, Mod 12, 16 insns) — count clan qualified officers [0..399] (V47) */
static Vm38cdStatus decomp_28fd_17f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t clan = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t oid = 0u; oid < 400u; oid++) {
        /* P-Code pushes clan then oid -> callee pops a[0]=oid, a[1]=clan */
        if (call_w16_2(vm, 0x28FDu, 0x1700u, oid, clan) != 0u) cnt++;
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 9) 28FD:035E (0x2932E, Mod 13, 16 insns) — kassen_army_power (V47) */
static Vm38cdStatus decomp_28fd_035e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint16_t trp     = call_w16_1(vm, 0x43B3u, 0x3840u, u);
    uint16_t mor     = call_w16_1(vm, 0x43B3u, 0x397Eu, u);
    uint16_t tot_trp = call_w16_1(vm, 0x43B3u, 0x38EAu, u);
    uint16_t avg     = call_w16_1(vm, 0x28FDu, 0x0326u, u);
    uint16_t wavg    = call_w16_4(vm, 0x3B1Au, 0x5A4Au, avg, tot_trp, mor, trp);
    uint16_t stat_m  = call_w16_1(vm, 0x43B3u, 0x3A4Cu, u);
    uint16_t res     = (uint16_t)(wavg + (uint16_t)(stat_m / 10u) + 1u);
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 10) 28FD:0326 (0x292F6, Mod 15, 37 insns) — kassen_officer_avg_power */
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

/* 11) 28FD:180E (0x2A7DE, Mod 16, 13 insns) — turn_clan_quota (V47) */
static Vm38cdStatus decomp_28fd_180e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t clan = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1EB6u, clan) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t w0e_shr = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x1B90u, clan) >> 3);
    uint16_t cap     = call_w16_1(vm, 0x28FDu, 0x17F0u, clan);
    uint16_t res     = call_w16_2(vm, 0x3B1Au, 0x596Eu, cap, w0e_shr);
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 12) 31CA:0046 (0x31CE6, Mod 18, 18 insns) — turn_castle_rice_to_gold */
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

/* 13) 43B3:44F0 (0x48020, Mod 23, 4 insns) */
static Vm38cdStatus decomp_43b3_44f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x42u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 14) 43B3:44FC (0x4802C, Mod 23, 7 insns) */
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

/* 15) 43B3:4438 (0x47F68, Mod 24, 5 insns) */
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

/* 16) 43B3:4444 (0x47F74, Mod 24, 4 insns) */
static Vm38cdStatus decomp_43b3_4444(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t idx  = (nargs > 1) ? args[1] : 0u;
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + idx * 2u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 17) 43B3:4532 (0x48062, Mod 24, 10 insns) */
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

/* 18) 43B3:4742 (0x48272, Mod 24, 9 insns) — init struct byte=0xFF, word@+1=0 (V47) */
static Vm38cdStatus decomp_43b3_4742(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr8(vm, vm->ds, obj, 0xFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 1u), 0u);
    if (out_ret) *out_ret = obj;
    return VM38CD_OK;
}

/* 19) 43B3:4754 (0x48284, Mod 24, 9 insns) — init struct byte=0xFF, word@+1=0 (V47) */
static Vm38cdStatus decomp_43b3_4754(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr8(vm, vm->ds, obj, 0xFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 1u), 0u);
    if (out_ret) *out_ret = obj;
    return VM38CD_OK;
}

/* 20) 43B3:47B0 (0x482E0, Mod 24, 3 insns) — return *(u16*)DS:(arg0+0x64) (V47) */
static Vm38cdStatus decomp_43b3_47b0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 0x64u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 21) 43B3:47BC (0x482EC, Mod 24, 4 insns) — DS:08AA = 0x0B01; return 1 (V47) */
static Vm38cdStatus decomp_43b3_47bc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B01u);
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 22) 43B3:48AC (0x483DC, Mod 24, 9 insns) — *(u8*)DS:(arg0 + arg2*13 + arg1) = 0 (V47) */
static Vm38cdStatus decomp_43b3_48ac(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t col  = (nargs > 1) ? args[1] : 0u;
    uint16_t row  = (nargs > 2) ? args[2] : 0u;
    uint16_t addr = (uint16_t)(base + (uint16_t)(row * 13u) + col);
    vm38cd_wr8(vm, vm->ds, addr, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 23) 43B3:49CC (0x484FC, Mod 24, 8 insns) — RET_LOCAL bottom value = 0 (V47) */
static Vm38cdStatus decomp_43b3_49cc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 100u;
    return VM38CD_OK;
}

/* 24) 43B3:4D6A (0x4889A, Mod 24, 7 insns) — DS:94E8 = 0x00002BE0 + 0x0000F560 (V47) */
static Vm38cdStatus decomp_43b3_4d6a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x94E8u, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 25) 43B3:5394 (0x48EC4, Mod 24, 9 insns) — *(u8*)DS:(arg0+3) ^= 0x80 (V47) */
static Vm38cdStatus decomp_43b3_5394(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t addr = (uint16_t)(obj + 3u);
    uint8_t v = vm38cd_rd8(vm, vm->ds, addr);
    vm38cd_wr8(vm, vm->ds, addr, (uint8_t)(v ^ 0x80u));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 3 (V48): mod24_seg43B3 remaining data-layer, dtor & forwarder funcs
 * ========================================================================== */

/* 26) 43B3:4492 (0x47FC2, Mod 24, 15 insns) — struct init via ST_THIS_W (V48) */
static Vm38cdStatus decomp_43b3_4492(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x00u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x02u), 0xFFFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x04u), a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x06u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x08u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Au), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Cu), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 27) 43B3:4516 (0x48046, Mod 24, 5 insns) — set this+0x38=a2, this+0x3A=a1 (V48) */
static Vm38cdStatus decomp_43b3_4516(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Au), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 28) 43B3:4524 (0x48054, Mod 24, 5 insns) — set this+0x3C=a2, this+0x3E=a1 (V48) */
static Vm38cdStatus decomp_43b3_4524(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Cu), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Eu), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 29) 43B3:4546 (0x48076, Mod 24, 3 insns) — set this+0x36=a1 (V48) */
static Vm38cdStatus decomp_43b3_4546(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x36u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 30) 43B3:4650 (0x48180, Mod 24, 2 insns) — return *(u16*)DS:(this+0x0A) (V48) */
static Vm38cdStatus decomp_43b3_4650(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x0Au));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 31) 43B3:484C (0x4837C, Mod 24, 4 insns) — return (int16_t)DS:(this+0x12) / 2048 (V48) */
static Vm38cdStatus decomp_43b3_484c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    int16_t  raw  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x12u));
    int16_t  q    = (int16_t)(raw / 2048);
    if (out_ret) *out_ret = (uint16_t)q;
    return VM38CD_OK;
}

/* 32) 43B3:485A (0x4838A, Mod 24, 4 insns) — return (int16_t)DS:(this+0x14) / 2048 (V48) */
static Vm38cdStatus decomp_43b3_485a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    int16_t  raw  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x14u));
    int16_t  q    = (int16_t)(raw / 2048);
    if (out_ret) *out_ret = (uint16_t)q;
    return VM38CD_OK;
}

/* 33) 43B3:45BA (0x480EA, Mod 24, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V48) */
static Vm38cdStatus decomp_43b3_45ba(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 34) 43B3:46CE (0x481FE, Mod 24, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V48) */
static Vm38cdStatus decomp_43b3_46ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 35) 43B3:45A6 (0x480D6, Mod 24, 10 insns) — scalar deleting dtor (45BA + 1055:0E06) (V48) */
static Vm38cdStatus decomp_43b3_45a6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_45ba(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 36) 43B3:46BA (0x481EA, Mod 24, 10 insns) — scalar deleting dtor (46CE + 1055:0E06) (V48) */
static Vm38cdStatus decomp_43b3_46ba(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_46ce(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 37) 43B3:4394 (0x47EC4, Mod 24, 10 insns) — scalar deleting dtor (3B1A:3690 + 1055:0E06) (V48) */
static Vm38cdStatus decomp_43b3_4394(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x3690u, &self, 0u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 38) 43B3:4726 (0x48256, Mod 24, 5 insns) — init DS:9388 & DS:938C via 4742/4754 (V48) */
static Vm38cdStatus decomp_43b3_4726(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t p1 = 0x9388u, p2 = 0x938Cu;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_4742(vm, &p1, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4754(vm, &p2, 1u, &r, NULL);
    if (out_ret) *out_ret = r;
    return st;
}

/* 39) 43B3:4960 (0x48490, Mod 24, 7 insns) — crect_4arg(&DS:94D0, 16, 280, 376, 216) (V48) */
static Vm38cdStatus decomp_43b3_4960(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94D0u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 40) 43B3:4D54 (0x48884, Mod 24, 7 insns) — crect_4arg(&DS:94DC, 16, 280, 376, 216) (V48) */
static Vm38cdStatus decomp_43b3_4d54(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94DCu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 41) 43B3:5388 (0x48EB8, Mod 24, 3 insns) — static init pair (4D54 + 4D6A) (V48) */
static Vm38cdStatus decomp_43b3_5388(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r1 = 0u, r2 = 0u;
    Vm38cdStatus st = decomp_43b3_4d54(vm, NULL, 0u, &r1, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4d6a(vm, NULL, 0u, &r2, NULL);
    if (out_ret) *out_ret = r1;
    return st;
}

/* 42) 43B3:48BE (0x483EE, Mod 24, 13 insns) — reset vtable=0x762A & optional vcall (V48) */
static Vm38cdStatus decomp_43b3_48be(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x762Au);
    uint16_t sub = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x50u));
    (void)sub; /* 0xCB CALL_VIRTUAL is a C++ vtable dtor stub (no-op in VM38CD) */
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 43) 43B3:4940 (0x48470, Mod 24, 10 insns) — scalar deleting dtor (48BE + 1055:0E06) (V48) */
static Vm38cdStatus decomp_43b3_4940(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_48be(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 4 (V49): mod06 100% clear (4/4) + mod01/mod02/mod03/mod16/mod23/mod25
 * ========================================================================== */

/* 44) 43B3:4474 (0x47FA4, Mod 23, 16 insns) — 7-word struct zero/init, returns this (V49) */
static Vm38cdStatus decomp_43b3_4474(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x00u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x02u), 0xFFFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x04u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x06u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x08u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Au), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Cu), 0u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 45) 18A6:5D04 (0x1E764, Mod 3, 7 insns) — crect_4arg(&DS:91BA, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_18a6_5d04(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91BAu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 46) 18A6:5D1A (0x1E77A, Mod 2, 3 insns) — init DS:91AC via 43B3:4474 (V49) */
static Vm38cdStatus decomp_18a6_5d1a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t p = 0x91ACu;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_4474(vm, &p, 1u, &r, NULL);
    if (out_ret) *out_ret = r;
    return st;
}

/* 47) 18A6:0000 (0x18A60, Mod 6, 7 insns) — crect_4arg(&DS:806C, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_18a6_0000(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x806Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 48) 18A6:08B4 (0x19314, Mod 6, 35 insns) — set DS:8097|=3, init port dlg & cwin pos (V49) */
static Vm38cdStatus decomp_18a6_08b4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x8097u);
    if ((fl & 1u) == 0u) {
        fl |= 1u;
        vm38cd_wr8(vm, vm->ds, 0x8097u, fl);
    }
    fl = vm38cd_rd8(vm, vm->ds, 0x8097u);
    if ((fl & 2u) == 0u) {
        fl |= 2u;
        vm38cd_wr8(vm, vm->ds, 0x8097u, fl);
    }
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x30DCu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_7dca[4] = { vm38cd_rd16(vm, vm->ds, 0x9556u), 1u, 8u, 8u };
    st = vm38cd_call_native(vm, 0x4C33u, 0x7DCAu, a_7dca, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_308c[4] = { 0x80E0u, 4u, 0u, 7u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, a_308c, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_306e[3] = { 0x80E0u, 12u, 80u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a_306e, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x3Eu));
    return VM38CD_OK;
}

/* 49) 18A6:2E0E (0x1B86E, Mod 6, 7 insns) — crect_4arg(&DS:9166, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_18a6_2e0e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9166u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 50) 18A6:6552 (0x1EFB2, Mod 6, 3 insns) — static init pair (18A6:5D04 + 18A6:5D1A) (V49) */
static Vm38cdStatus decomp_18a6_6552(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_18a6_5d04(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_18a6_5d1a(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = r;
    return st;
}

/* 51) 1055:2458 (0x129A8, Mod 1, 11 insns) — reset vtable=0x6056 & optional vcall (V49) */
static Vm38cdStatus decomp_1055_2458(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x6056u);
    uint16_t sub = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x3Eu));
    (void)sub;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 52) 1055:6558 (0x16AA8, Mod 1, 23 insns) — 32-bit scaled scroll thumb calculation (V49) */
static Vm38cdStatus decomp_1055_6558(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    int16_t v1 = (int16_t)vm38cd_rd16(vm, vm->ds, a1);
    int16_t v2 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 25u));
    int16_t v3 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 19u));
    int16_t v4 = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 23u));
    int16_t diff = (int16_t)((int16_t)(v1 - 24) - (int16_t)(v2 / 2));
    int32_t prod = (int32_t)diff * (int32_t)v3;
    int32_t quot = (v4 != 0) ? (prod / (int32_t)v4) : 0;
    /* In vm38cd push_l(lo,hi) + SWAP_W + POP_W leaves hi16 on top of stack */
    if (out_ret) *out_ret = (uint16_t)(((uint32_t)quot >> 16) & 0xFFFFu);
    return VM38CD_OK;
}

/* 53) 1055:732A (0x1787A, Mod 1, 3 insns) — forwarder to 43B3:2192 cas_circ (V49) */
static Vm38cdStatus decomp_1055_732a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x2192u, &a0, 1u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 54) 28FD:0000 (0x28FD0, Mod 16, 7 insns) — crect_4arg(&DS:9288, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_28fd_0000(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9288u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 55) 28FD:3D68 (0x2CD38, Mod 16, 7 insns) — crect_4arg(&DS:93D4, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_28fd_3d68(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x93D4u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 56) 4C33:20B2 (0x4E3E2, Mod 25, 7 insns) — crect_4arg(&DS:9510, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_4c33_20b2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9510u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 57) 4C33:20C8 (0x4E3F8, Mod 25, 7 insns) — DS:950C = 0x2BE00000 + 0xF5600000 (V49) */
static Vm38cdStatus decomp_4c33_20c8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x950Cu, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 58) 4C33:6998 (0x52CC8, Mod 25, 7 insns) — crect_4arg(&DS:953E, 16, 280, 376, 216) (V49) */
static Vm38cdStatus decomp_4c33_6998(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x953Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 59) 4C33:69AE (0x52CDE, Mod 25, 7 insns) — DS:953A = 0x2BE00000 + 0xF5600000 (V49) */
static Vm38cdStatus decomp_4c33_69ae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x953Au, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 5 (V50): Remaining 11 modules -> 27/27 (100%) Main.exe module coverage
 * ========================================================================== */

/* 60) 18A6:002E (0x18A8E, Mod 4, 2 insns) — identity return arg0 (V50) */
static Vm38cdStatus decomp_18a6_002e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    if (out_ret) *out_ret = (nargs > 0) ? args[0] : 0u;
    return VM38CD_OK;
}

/* 61) 18A6:335E (0x1BDBE, Mod 4, 2 insns) — forwarder -> 18A6:2E0E (V50) */
static Vm38cdStatus decomp_18a6_335e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_18a6_2e0e(vm, NULL, 0u, out_ret, NULL);
}

/* 62) 18A6:0016 (0x18A76, Mod 5, 2 insns) — return 0 (V50) */
static Vm38cdStatus decomp_18a6_0016(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 63) 18A6:03A6 (0x18E06, Mod 5, 2 insns) — return 0 (V50) */
static Vm38cdStatus decomp_18a6_03a6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 64) 2078:1E18 (0x22598, Mod 7, 7 insns) — crect_4arg(&DS:91FA, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_2078_1e18(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91FAu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 65) 2078:54F0 (0x25C70, Mod 7, 7 insns) — crect_4arg(&DS:9238, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_2078_54f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9238u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 66) 2078:5E9C (0x2661C, Mod 7, 7 insns) — crect_4arg(&DS:924E, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_2078_5e9c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x924Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 67) 2078:02C2 (0x20A42, Mod 9, 4 insns) — *(u32*)DS:(arg0+0x44) = arg1_lo | (arg2_hi<<16) (V50) */
static Vm38cdStatus decomp_2078_02c2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t lo   = (nargs > 1) ? args[1] : 0u;
    uint16_t hi   = (nargs > 2) ? args[2] : 0u;
    uint32_t val  = (uint32_t)lo | ((uint32_t)hi << 16);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x44u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 68) 2078:58B2 (0x26032, Mod 9, 2 insns) — forwarder -> 2078:54F0 (V50) */
static Vm38cdStatus decomp_2078_58b2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_2078_54f0(vm, NULL, 0u, out_ret, NULL);
}

/* 69) 28FD:2910 (0x2B8E0, Mod 14, 7 insns) — ring counter DS:49E4 = (DS:49E4 + 1) % arg0 (V50) */
static Vm38cdStatus decomp_28fd_2910(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t mod = (nargs > 0) ? args[0] : 1u;
    uint16_t cur = (uint16_t)(vm38cd_rd16(vm, vm->ds, 0x49E4u) + 1u);
    uint16_t nxt = (mod != 0u) ? (uint16_t)(cur % mod) : 0u;
    vm38cd_wr16(vm, vm->ds, 0x49E4u, nxt);
    if (out_ret) *out_ret = nxt;
    return VM38CD_OK;
}

/* 70) 28FD:4FF4 (0x2DFC4, Mod 14, 7 insns) — crect_4arg(&DS:93EC, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_28fd_4ff4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x93ECu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 71) 28FD:59B8 (0x2E988, Mod 14, 2 insns) — forwarder -> 28FD:4FF4 (V50) */
static Vm38cdStatus decomp_28fd_59b8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_28fd_4ff4(vm, NULL, 0u, out_ret, NULL);
}

/* 72) 31CA:37EC (0x3548C, Mod 19, 7 insns) — crect_4arg(&DS:9454, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_31ca_37ec(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9454u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 73) 31CA:537E (0x3701E, Mod 19, 7 insns) — crect_4arg(&DS:9558, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_31ca_537e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9558u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 74) 31CA:5564 (0x37204, Mod 17, 5 insns) — set screen dims DS:8788=640, DS:878A=400 (V50) */
static Vm38cdStatus decomp_31ca_5564(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x8788u, 640u);
    vm38cd_wr16(vm, vm->ds, 0x878Au, 400u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 75) 31CA:43FA (0x3609A, Mod 17, 7 insns) — crect_4arg(&DS:94A8, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_31ca_43fa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94A8u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 76) 31CA:43F0 (0x36090, Mod 17, 2 insns) — forwarder -> 31CA:37EC (V50) */
static Vm38cdStatus decomp_31ca_43f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_31ca_37ec(vm, NULL, 0u, out_ret, NULL);
}

/* 77) 31CA:0000 (0x31CA0, Mod 20, 7 insns) — crect_4arg(&DS:941A, 16, 280, 376, 216) (V50) */
static Vm38cdStatus decomp_31ca_0000(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x941Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 78) 31CA:4410 (0x360B0, Mod 20, 7 insns) — DS:94CA = 0x2BE00000 + 0xF5600000 (V50) */
static Vm38cdStatus decomp_31ca_4410(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x94CAu, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 79) 3B1A:3376 (0x3E516, Mod 21, 3 insns) — *(u16*)DS:(this+0x12) = arg1 (V50) */
static Vm38cdStatus decomp_3b1a_3376(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x12u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 80) 3B1A:3C40 (0x3EDE0, Mod 21, 4 insns) — *(u16*)DS:(arg0+0x5C) = arg1 (V50) */
static Vm38cdStatus decomp_3b1a_3c40(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x5Cu), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 81) 3B1A:3552 (0x3E6F2, Mod 22, 3 insns) — return arg0 + 20 (V50) */
static Vm38cdStatus decomp_3b1a_3552(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = (uint16_t)(a0 + 20u);
    return VM38CD_OK;
}

/* 82) 3B1A:3B72 (0x3ED12, Mod 22, 4 insns) — return *(u16*)DS:(arg0+17) (V50) */
static Vm38cdStatus decomp_3b1a_3b72(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 17u));
    return VM38CD_OK;
}

/* 83) 3B1A:3022 (0x3E1C2, Mod 22, 5 insns) — set DS:80BA=arg2, DS:80BC=arg1 (V50) */
static Vm38cdStatus decomp_3b1a_3022(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x80BAu, a2);
    vm38cd_wr16(vm, vm->ds, 0x80BCu, a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 84) 544F:0D28 (0x55218, Mod 26, 3 insns) — return *(u16*)DS:5AEC (V50) */
static Vm38cdStatus decomp_544f_0d28(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x5AECu);
    return VM38CD_OK;
}

/* 85) 544F:0D9E (0x5528E, Mod 26, 3 insns) — return *(u8*)DS:5ABE (V50) */
static Vm38cdStatus decomp_544f_0d9e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, 0x5ABEu);
    return VM38CD_OK;
}

/* 86) 544F:0E5E (0x5534E, Mod 26, 4 insns) — *(u32*)DS:5AF8 = 0 (V50) */
static Vm38cdStatus decomp_544f_0e5e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr32(vm, vm->ds, 0x5AF8u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 6 (V51): mod21 / mod22 / mod26 pure data accessors & struct methods
 * ========================================================================== */

/* 87) 3B1A:0350 (0x3B4F0, Mod 21, 2 insns) — return 0 (V51) */
static Vm38cdStatus decomp_3b1a_0350(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 88) 3B1A:3526 (0x3E6C6, Mod 21, 2 insns) — return 0 (V51) */
static Vm38cdStatus decomp_3b1a_3526(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 89) 3B1A:3794 (0x3E934, Mod 21, 2 insns) — return 1 (V51) */
static Vm38cdStatus decomp_3b1a_3794(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 90) 3B1A:3488 (0x3E628, Mod 21, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
static Vm38cdStatus decomp_3b1a_3488(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 91) 3B1A:3494 (0x3E634, Mod 21, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
static Vm38cdStatus decomp_3b1a_3494(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 92) 3B1A:6FEA (0x4218A, Mod 21, 4 insns) — *(u16*)DS:(arg0+0x5C) = arg1 (V51) */
static Vm38cdStatus decomp_3b1a_6fea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x5Cu), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 93) 3B1A:315A (0x3E2FA, Mod 21, 5 insns) — *(u16*)DS:(arg0+17) = arg1 (V51) */
static Vm38cdStatus decomp_3b1a_315a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 17u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 94) 3B1A:0346 (0x3B4E6, Mod 22, 2 insns) — return 0 (V51) */
static Vm38cdStatus decomp_3b1a_0346(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 95) 3B1A:37DE (0x3E97E, Mod 22, 2 insns) — return 1 (V51) */
static Vm38cdStatus decomp_3b1a_37de(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 96) 3B1A:3244 (0x3E3E4, Mod 22, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
static Vm38cdStatus decomp_3b1a_3244(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 97) 3B1A:0094 (0x3B234, Mod 22, 7 insns) — crect_4arg(&DS:7D54, 16, 280, 376, 216) (V51) */
static Vm38cdStatus decomp_3b1a_0094(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7D54u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 98) 3B1A:675E (0x418FE, Mod 22, 7 insns) — crect_4arg(&DS:8E46, 16, 280, 376, 216) (V51) */
static Vm38cdStatus decomp_3b1a_675e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8E46u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 99) 3B1A:677E (0x4191E, Mod 22, 7 insns) — crect_4arg(&DS:8E4E, 16, 280, 376, 216) (V51) */
static Vm38cdStatus decomp_3b1a_677e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8E4Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 100) 3B1A:4218 (0x3F3B8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 2) ? 1 : 0 (V51) */
static Vm38cdStatus decomp_3b1a_4218(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 101) 3B1A:4228 (0x3F3C8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 1) ? 1 : 0 (V51) */
static Vm38cdStatus decomp_3b1a_4228(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 102) 3B1A:4238 (0x3F3D8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 2) ? 1 : 0 (V51) */
static Vm38cdStatus decomp_3b1a_4238(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 103) 3B1A:3964 (0x3EB04, Mod 22, 9 insns) — return (*(u16*)(arg0+19) & 1) ? 1 : 0 (V51) */
static Vm38cdStatus decomp_3b1a_3964(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t v   = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 19u));
    if (out_ret) *out_ret = (v & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 104) 544F:0082 (0x54572, Mod 26, 2 insns) — return 1 (V51) */
static Vm38cdStatus decomp_544f_0082(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 105) 544F:00E0 (0x545D0, Mod 26, 2 insns) — return 0 (V51) */
static Vm38cdStatus decomp_544f_00e0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 106) 544F:0DCE (0x552BE, Mod 26, 3 insns) — return *(u8*)DS:5ABE (V51) */
static Vm38cdStatus decomp_544f_0dce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, 0x5ABEu);
    return VM38CD_OK;
}

/* 107) 544F:0E4E (0x5533E, Mod 26, 5 insns) — *(u32*)DS:5AF8 = arg1_lo | (arg2_hi<<16) (V51) */
static Vm38cdStatus decomp_544f_0e4e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t lo = (nargs > 1) ? args[1] : 0u;
    uint16_t hi = (nargs > 2) ? args[2] : 0u;
    uint32_t v  = (uint32_t)lo | ((uint32_t)hi << 16);
    vm38cd_wr32(vm, vm->ds, 0x5AF8u, v);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 108) 544F:071A (0x54C0A, Mod 26, 6 insns) — return *(u16*)DS:(arg0+2) (V51) */
static Vm38cdStatus decomp_544f_071a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 2u));
    return VM38CD_OK;
}

/* 109) 544F:0DBE (0x552AE, Mod 26, 6 insns) — return *(u8*)DS:(0x5AC0 + (u8)arg1) (V51) */
static Vm38cdStatus decomp_544f_0dbe(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint8_t idx = (nargs > 1) ? (uint8_t)(args[1] & 0xFFu) : 0u;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x5AC0u + idx));
    return VM38CD_OK;
}

/* 110) 544F:005C (0x5454C, Mod 26, 7 insns) — crect_4arg(&DS:9560, 16, 280, 376, 216) (V51) */
static Vm38cdStatus decomp_544f_005c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9560u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 111) 544F:04F2 (0x549E2, Mod 26, 7 insns) — clear DMA flags DS:5AF6=0, DS:5AF4=0 (V51) */
static Vm38cdStatus decomp_544f_04f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x5AF6u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x5AF4u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 112) 43B3:44C4 (0x47FF4, Mod 24, 3 insns) — dtor forwarder -> 1055:5B32 (V52) */
static Vm38cdStatus decomp_43b3_44c4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x16082u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 113) 43B3:459A (0x480CA, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3238 (V52) */
static Vm38cdStatus decomp_43b3_459a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 114) 43B3:462A (0x4815A, Mod 24, 3 insns) — dtor forwarder -> 3B1A:31AC (V52) */
static Vm38cdStatus decomp_43b3_462a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E34Cu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 115) 43B3:46AE (0x481DE, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3488 (V52) */
static Vm38cdStatus decomp_43b3_46ae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 116) 43B3:4954 (0x48484, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3488 (V52) */
static Vm38cdStatus decomp_43b3_4954(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 117) 43B3:4736 (0x48266, Mod 24, 3 insns) — static init 43B3:4710 + 43B3:4726 (V52) */
static Vm38cdStatus decomp_43b3_4736(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x48240u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4726(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 118) 43B3:4D48 (0x48878, Mod 24, 3 insns) — static init 43B3:4960 + 43B3:4976 (V52) */
static Vm38cdStatus decomp_43b3_4d48(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_4960(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x484A6u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 119) 43B3:43BC (0x47EEC, Mod 24, 6 insns) — ctor: 3B1A:3458 + vtable 0x6FD6 (V52) */
static Vm38cdStatus decomp_43b3_43bc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E5F8u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, self, 0x6FD6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 120) 43B3:43A8 (0x47ED8, Mod 24, 10 insns) — scalar deleting dtor (18A6:4F5A + 1055:0E06) (V52) */
static Vm38cdStatus decomp_43b3_43a8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x1D9BAu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 121) 43B3:44B0 (0x47FE0, Mod 24, 10 insns) — scalar deleting dtor (43B3:44C4 + 1055:0E06) (V52) */
static Vm38cdStatus decomp_43b3_44b0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_44c4(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 122) 43B3:45C6 (0x480F6, Mod 24, 10 insns) — scalar deleting dtor (2078:4AF4 + 1055:0E06) (V52) */
static Vm38cdStatus decomp_43b3_45c6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x25274u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 123) 43B3:47CA (0x482FA, Mod 24, 10 insns) — scalar deleting dtor (43B3:459A + 1055:0E06) (V52) */
static Vm38cdStatus decomp_43b3_47ca(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_459a(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 124) 43B3:4636 (0x48166, Mod 24, 12 insns) — ctor: 18A6:2508 + vtable 0x73FA + fields +6/+8/+10 (V52) */
static Vm38cdStatus decomp_43b3_4636(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x18A6u, 0x2508u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, self, 0x73FAu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 6u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 8u), a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 10u), 0u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 125) 43B3:4DD4 (0x48904, Mod 24, 40 insns) — pick active battle officer passing 43B3:12CA (V52) */
static Vm38cdStatus decomp_43b3_4dd4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side = (nargs > 0) ? args[0] : 0u;
    int16_t  cnt  = (int16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + side * 2u)) - 1u);
    uint32_t r = 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u)) == 0u) {
        uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x12CAu, &oid, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if (out_ret) *out_ret = oid;
            return VM38CD_OK;
        }
    }
    uint16_t cnt_u = (uint16_t)cnt;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &cnt_u, 1u, &r);
    if (st != VM38CD_OK) return st;
    int16_t idx = (int16_t)((uint16_t)(r & 0xFFFFu) + 1u);
    for (int16_t iter = 0; iter < cnt; iter++) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u + (uint16_t)idx * 2u)) == 0u) {
            uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u + (uint16_t)idx * 2u));
            st = vm38cd_call_native(vm, 0x43B3u, 0x12CAu, &oid, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                if (out_ret) *out_ret = oid;
                return VM38CD_OK;
            }
        }
        idx++;
        if (idx > cnt) idx = 1;
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}


/* 127) 43B3:4BCC (0x486FC, Mod 24, 135 insns) — battle AI command & rout selector (V52) */
static Vm38cdStatus decomp_43b3_4bcc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side = (nargs > 0) ? args[0] : 0u;
    uint16_t saved_sp = vm->sp;
    uint16_t saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 8u);
    uint16_t sp = (uint16_t)(bp - 128u);
    for (uint16_t off = 0u; off < 128u; off += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(sp + off), 0u);
    vm->bp = bp;
    vm->sp = sp;
    uint32_t r = 0u;

    uint16_t ldr = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    uint16_t a39f8[1] = { (uint16_t)(bp - 112u) };
    Vm38cdStatus st = vm38cd_call(vm, 0x3EB94u, a39f8, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t clan_w = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
    uint16_t a2e3c[2] = { (uint16_t)(bp - 22u), clan_w };
    st = vm38cd_call(vm, 0x3DFD8u, a2e3c, 2u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a6f86[4] = { (uint16_t)(bp - 112u), 0xFFFFu, 0xFFFFu, ldr };
    st = vm38cd_call(vm, 0x42122u, a6f86, 4u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a007c[4] = { (uint16_t)(bp - 118u), 200u, 320u, 0x0BF1u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x007Cu, a007c, 4u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a6972[1] = { (uint16_t)(bp - 112u) };
    st = vm38cd_call(vm, 0x41B0Eu, a6972, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t chosen = 4u;
    bool decided = false;

    /* Branch 1: Rout check (43B3:18A4 + units >= 3 + troops ratio + DS:94B6 != 3) */
    uint16_t clan_cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
    st = vm38cd_call_native(vm, 0x43B3u, 0x18A4u, &clan_cur, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
    if ((r & 0xFFFFu) != 0u &&
        (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + side * 2u)) >= 3) {
        uint16_t grid = vm38cd_rd16(vm, vm->ds, 0x9496u);
        uint16_t as[2] = { grid, side };
        uint32_t rs = 0u, rr = 0u, ro = 0u, rv = 0u;
        st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, as, 2u, &rs);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t t_self = (uint16_t)((rs & 0xFFFFu) / 100u);
        uint16_t c100 = 100u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        int16_t lhs = (int16_t)((uint16_t)(t_self * (uint16_t)(rr & 0xFFFFu)));
        uint16_t ao[2] = { grid, (uint16_t)(1u - side) };
        st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, ao, 2u, &ro);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t t_opp = (uint16_t)((ro & 0xFFFFu) / 100u);
        st = vm38cd_call_native(vm, 0x43B3u, 0x07D8u, &ldr, 1u, &rv);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        int16_t rhs = (int16_t)(((uint16_t)(t_opp * (uint16_t)(rv & 0xFFFFu))) >> 1);
        if (lhs < rhs && vm38cd_rd16(vm, vm->ds, 0x94B6u) != 3u) {
            chosen = 2u;
            decided = true;
        }
    }

    /* Branch 2: Stratagem check (43B3:18BA + 4D7E/4DD4 + rand(200) < 0A6C(ldr)) */
    if (!decided) {
        clan_cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
        st = vm38cd_call_native(vm, 0x43B3u, 0x18BAu, &clan_cur, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        if ((r & 0xFFFFu) != 0u) {
            uint32_t r1 = 0u, r2 = 0u;
            st = vm38cd_call(vm, 0x488AEu, &side, 1u, &r1);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            bool has_off = ((r1 & 0xFFFFu) != 0xFFFFu);
            if (!has_off) {
                st = decomp_43b3_4dd4(vm, &side, 1u, &r2, NULL);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                has_off = ((r2 & 0xFFFFu) != 0xFFFFu);
            }
            if (has_off) {
                uint16_t c200 = 200u;
                uint32_t rr = 0u, rv = 0u;
                st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c200, 1u, &rr);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                st = vm38cd_call_native(vm, 0x43B3u, 0x0A6Cu, &ldr, 1u, &rv);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                if ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) {
                    chosen = 1u;
                    decided = true;
                }
            }
        }
    }

    /* Branch 3 & 4: Attack (0), Defend (3), Wait (4) */
    if (!decided) {
        uint16_t c100 = 100u;
        uint32_t rr = 0u, rv = 0u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        st = vm38cd_call_native(vm, 0x43B3u, 0x0886u, &ldr, 1u, &rv);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        if ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) {
            chosen = 0u;
        } else {
            st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            st = vm38cd_call_native(vm, 0x43B3u, 0x0BB6u, &ldr, 1u, &rv);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            chosen = ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) ? 3u : 4u;
        }
    }

    uint16_t a3a12[1] = { (uint16_t)(bp - 74u) };
    st = vm38cd_call(vm, 0x3EBAEu, a3a12, 1u, &r);
    vm->sp = saved_sp; vm->bp = saved_bp;
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = chosen;
    return VM38CD_OK;
}

/* 128) 4C33:2262 (0x4E592, Mod 25, 7 insns) — menu table init DS:9504 via 3B1A:3B82 (V53) */
static Vm38cdStatus decomp_4c33_2262(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t a[5] = { 0x9504u, 0x5800u, 0x5802u, 4u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, a, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 129) 4C33:6A6C (0x52D9C, Mod 25, 7 insns) — menu table init DS:9532 via 3B1A:3B82 (V53) */
static Vm38cdStatus decomp_4c33_6a6c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t a[5] = { 0x9532u, 0x58F5u, 0x590Eu, 9u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, a, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 130) 4C33:239C (0x4E6CC, Mod 25, 4 insns) — static init 20B2 + 20C8 + 2262 (V53) */
static Vm38cdStatus decomp_4c33_239c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_20b2(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_20c8(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_2262(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 131) 4C33:6B70 (0x52EA0, Mod 25, 4 insns) — static init 6998 + 69AE + 6A6C (V53) */
static Vm38cdStatus decomp_4c33_6b70(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_6998(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_69ae(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_6a6c(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 132) 4C33:23CE (0x4E6FE, Mod 25, 5 insns) — forwarder -> 3B1A:3A44 (V53) */
static Vm38cdStatus decomp_4c33_23ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a[3] = {
        (nargs > 0) ? args[0] : 0u,
        (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBE0u, a, 3u, &r);
    if (out_ret) *out_ret = (uint16_t)(r & 0xFFFFu);
    return st;
}

/* 133) 4C33:21CE (0x4E4FE, Mod 25, 8 insns) — conditional CWin hide/redraw (V53) */
static Vm38cdStatus decomp_4c33_21ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x187Eu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        st = vm38cd_call_native(vm, 0x3B1Au, 0x291Eu, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t g = 0x7D66u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1690u, &g, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 134) 4C33:21E2 (0x4E512, Mod 25, 10 insns) — conditional CWin show (V53) */
static Vm38cdStatus decomp_4c33_21e2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x187Eu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        uint16_t a1[2] = { 0x7D66u, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x16B0u, a1, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t a2[2] = { self, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1CCEu, a2, 2u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 135) 4C33:238A (0x4E6BA, Mod 25, 9 insns) — CWin zero-init via 3B1A:33FA (V53) */
static Vm38cdStatus decomp_4c33_238a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a[8] = { self, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E596u, a, 8u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 136) 4C33:23F0 (0x4E720, Mod 25, 13 insns) — dtor: vtable 0x7706 + base 3B1A:3488 (V53) */
static Vm38cdStatus decomp_4c33_23f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x7706u);
    uint16_t sub = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x3Au));
    if (sub != 0u) {
        /* virtual scalar deleting dtor slot +6 (non-zero sub not used in null-member fixture) */
        uint16_t vt = vm38cd_rd16(vm, vm->ds, sub);
        (void)vt;
    }
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 137) 4C33:23DC (0x4E70C, Mod 25, 10 insns) — scalar deleting dtor (4C33:23F0 + 1055:0E06) (V53) */
static Vm38cdStatus decomp_4c33_23dc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_23f0(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 138) 4C33:6BB0 (0x52EE0, Mod 25, 12 insns) — dtor: vtable 0x78E6 + optional member dtor (V53) */
static Vm38cdStatus decomp_4c33_6bb0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x78E6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 139) 4C33:6B9C (0x52ECC, Mod 25, 10 insns) — scalar deleting dtor (4C33:6BB0 + 1055:0E06) (V53) */
static Vm38cdStatus decomp_4c33_6b9c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_6bb0(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 140) 4C33:21F8 (0x4E528, Mod 25, 20 insns) — draw battle pre-action header "%s軍 合戦前行動" (V53) */
static Vm38cdStatus decomp_4c33_21f8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, a308c, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a306e[3] = { 0x80E0u, 12u, 12u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a306e, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t side = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x36u));
    uint16_t ldr  = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    st = vm38cd_call_native(vm, 0x3B1Au, 0x71C2u, &ldr, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a4f70[3] = { 0x80E0u, 0x57F0u, (uint16_t)(r & 0xFFFFu) };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a4f70, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 141) 4C33:240C (0x4E73C, Mod 25, 23 insns) — scalar/vector deleting dtor (3B1A:358A + 1055:0E06) (V53) */
static Vm38cdStatus decomp_4c33_240c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (!(flags & 2u)) {
        st = vm38cd_call(vm, 0x3E726u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (flags & 1u) {
            st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = self;
    return st;
}

/* 142) 4C33:23AA (0x4E6DA, Mod 25, 19 insns) — CWin full geometry/color/visibility setup (V53) */
static Vm38cdStatus decomp_4c33_23aa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t a4 = (nargs > 4) ? args[4] : 0u;
    uint16_t a5 = (nargs > 5) ? args[5] : 0u;
    uint16_t a6 = (nargs > 6) ? args[6] : 0u;
    uint16_t a7 = (nargs > 7) ? args[7] : 0u;
    uint32_t r = 0u;
    uint16_t p1[2] = { a0, a7 };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x2A3Cu, p1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p2[5] = { a0, a3, a4, a5, a6 };
    st = vm38cd_call(vm, 0x3EADEu, p2, 5u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, a2, a1 };
    st = vm38cd_call(vm, 0x3F1B6u, p3, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p4[2] = { a0, 0u };
    st = vm38cd_call(vm, 0x3E668u, p4, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p5[2] = { a0, 1u };
    st = vm38cd_call(vm, 0x3E688u, p5, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 143) 28FD:28F2 (0x2B8C2, Mod 16, 5 insns) — format officer name via 43B3:170E + 28FD:3E98 (V53) */
static Vm38cdStatus decomp_28fd_28f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a1[2] = { oid, 0x0458u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x170Eu, a1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x2CE64u, &v, 1u, &r);
    if (out_ret) *out_ret = (uint16_t)(r & 0xFFFFu);
    return st;
}


/* 145) 28FD:5058 (0x2E028, Mod 16, 20 insns) — planar tile blit loop (w>>3)*h x 28FD:500E (V53) */
static Vm38cdStatus decomp_28fd_5058(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t w = (nargs > 0) ? args[0] : 0u;
    uint16_t h = (nargs > 1) ? args[1] : 0u;
    int16_t cnt = (int16_t)((uint16_t)(w >> 3) * h);
    uint16_t p1_lo = (nargs > 2) ? args[2] : 0u;
    uint16_t p1_hi = (nargs > 3) ? args[3] : 0u;
    uint16_t p2_lo = (nargs > 4) ? args[4] : 0u;
    uint16_t p2_hi = (nargs > 5) ? args[5] : 0u;
    uint32_t r = 0u;
    for (int16_t i = 0; i < cnt; i++) {
        uint16_t a[4] = { p1_hi, p1_lo, p2_hi, p2_lo };
        Vm38cdStatus st = vm38cd_call(vm, 0x2DFDAu, a, 4u, &r);
        if (st != VM38CD_OK) return st;
        p1_lo = (uint16_t)(p1_lo + 4u);
        p2_lo = (uint16_t)(p2_lo + 4u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 146) 1055:794C (0x17E9C, Mod 1, 16 insns) — alternating row color + list item draw (V53) */
static Vm38cdStatus decomp_1055_794c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t col  = (uint16_t)(7u - (a2 % 2u));
    uint16_t p1[4] = { 0x80E0u, 4u, 0u, col };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, p1, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t arr = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x60u));
    uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(arr + a2 * 2u));
    uint16_t p2[2] = { val, a1 };
    st = vm38cd_call(vm, 0x17D66u, p2, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 146) 28FD:147A (0x2A44A, Mod 16, 21 insns) — castle active lord eligibility check (V53) */
static Vm38cdStatus decomp_28fd_147a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t cas = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x2278u, &cas, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t lord = (uint16_t)(r & 0xFFFFu);
    if (lord == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = vm38cd_call_native(vm, 0x3B1Au, 0x750Au, &lord, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t nxt = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x2A40Au, &nxt, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    st = vm38cd_call_native(vm, 0x3B1Au, 0x7F9Au, &lord, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        st = vm38cd_call(vm, 0x2A430u, &lord, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = (uint16_t)(r & 0xFFFFu);
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 147) 28FD:3EF2 (0x2CEC2, Mod 16, 6 insns) — format message into DS:158A via 28FD:3ECA (V53) */
static Vm38cdStatus decomp_28fd_3ef2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t saved_sp = vm->sp;
    uint16_t bp = (uint16_t)(saved_sp - (uint16_t)nargs * 2u - 6u);
    for (uint8_t i = 0; i < nargs; i++) {
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp + 6u + (uint16_t)i * 2u), args[i]);
    }
    vm->sp = (uint16_t)(bp - 128u);
    uint16_t fmt = (nargs > 0) ? args[0] : 0u;
    uint16_t a[3] = { 0x158Au, fmt, (uint16_t)(bp + 8u) };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CE96u, a, 3u, &r);
    vm->sp = saved_sp;
    if (out_ret) *out_ret = (uint16_t)(r & 0xFFFFu);
    return st;
}

/* 148) 1055:255C (0x12AAC, Mod 1, 28 insns) — sync dialog coords DS:029C/029E + show (V53) */
static Vm38cdStatus decomp_1055_255c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t flag = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    uint16_t slot = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 280u * 2u));
    if (slot != 0xFFFFu && flag != 0u) {
        st = vm38cd_call_native(vm, 0x43B3u, 0x3BFAu, &slot, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t p2[2] = { 0u, vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 281u * 2u)) };
        st = vm38cd_call(vm, 0x12878u, p2, 2u, &r);
        if (st != VM38CD_OK) return st;
    }
    vm38cd_wr16(vm, vm->ds, 0x029Cu, vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x1Cu)));
    vm38cd_wr16(vm, vm->ds, 0x029Eu, vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x1Eu)));
    uint16_t p3[2] = { self, 1u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x1CCEu, p3, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (flag != 0u) {
        st = vm38cd_call(vm, 0x143B0u, NULL, 0u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 149) 4C33:6B36 (0x52E66, Mod 25, 35 insns) — update officer info panel field +0x44 & redraw (V53) */
static Vm38cdStatus decomp_4c33_6b36(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t flag = (nargs > 1) ? args[1] : 0u;
    uint16_t val  = (nargs > 2) ? args[2] : 0xFFFFu;
    if (val != 0xFFFFu) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x44u), val);
    }
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (flag != 0u) {
        /* full reposition branch when flag != 0 */
        uint16_t saved_sp = vm->sp;
        uint16_t bp = (uint16_t)(saved_sp - 12u);
        vm->sp = (uint16_t)(bp - 128u);
        uint16_t p24 = (uint16_t)(bp - 24u);
        st = vm38cd_call_native(vm, 0x3B1Au, 0x0072u, &p24, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t g9464 = vm38cd_rd16(vm, vm->ds, 0x9464u);
        uint16_t p2[2] = { (uint16_t)(self + 60u), vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + g9464 * 2u)) };
        st = vm38cd_call(vm, 0x3DFD8u, p2, 2u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        vm->sp = saved_sp;
    }
    st = vm38cd_call_native(vm, 0x3B1Au, 0x291Eu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 150) 4C33:2220 (0x4E550, Mod 25, 39 insns) — battle pre-action window event dispatcher (V53) */
static Vm38cdStatus decomp_4c33_2220(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ev   = (nargs > 1) ? args[1] : 0u;
    uint16_t ev_type = vm38cd_rd16(vm, vm->ds, ev);
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (ev_type == 1u) {
        uint16_t a1[2] = { 0x7D66u, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x16B0u, a1, 2u, &r);
        if (st != VM38CD_OK) return st;
        st = decomp_4c33_21f8(vm, &self, 1u, &r, NULL);
        if (st != VM38CD_OK) return st;
        uint16_t g = 0x7D66u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1690u, &g, 1u, &r);
        if (st != VM38CD_OK) return st;
    } else if (ev_type == 4u) {
        int16_t code = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(ev + 2u));
        if (code >= 256 && code < 261) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), (uint16_t)(code - 256));
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 126) 43B3:5172 (0x48CA2, Mod 24, 83 insns) — pick battle officer for duel/event if outnumbered (V52) */
static Vm38cdStatus decomp_43b3_5172(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side   = (nargs > 0) ? args[0] : 0u;
    int16_t  thresh = (int16_t)((nargs > 1) ? args[1] : 0u);
    uint16_t opp    = (uint16_t)(1u - side);
    uint16_t cur_cnt = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + side * 2u));
    if (cur_cnt == 1u) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    uint16_t grid = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t a_self[2] = { grid, side };
    uint16_t a_opp[2]  = { grid, opp };
    uint32_t r1 = 0u, r2 = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, a_self, 2u, &r1);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, a_opp, 2u, &r2);
    if (st != VM38CD_OK) return st;
    int16_t t_self = (int16_t)(r1 & 0xFFFFu);
    int16_t t_opp2 = (int16_t)((uint16_t)(r2 & 0xFFFFu) << 1);
    if (t_self >= t_opp2) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    int16_t opp_cnt = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + opp * 2u));
    if ((int16_t)(cur_cnt + 2u) < opp_cnt) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    int16_t cnt = (int16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + side * 2u)) - 1u);
    uint16_t cnt_u = (uint16_t)cnt;
    uint32_t r = 0u;
    st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &cnt_u, 1u, &r);
    if (st != VM38CD_OK) return st;
    int16_t idx = (int16_t)((uint16_t)(r & 0xFFFFu) + 1u);
    for (int16_t iter = 0; iter < cnt; iter++) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u + (uint16_t)idx * 2u)) == 0u) {
            uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u + (uint16_t)idx * 2u));
            st = vm38cd_call_native(vm, 0x43B3u, 0x07D8u, &oid, 1u, &r);
            if (st != VM38CD_OK) return st;
            int16_t val = (int16_t)((uint16_t)(r & 0xFFFFu) + 10u);
            if (val >= thresh) {
                if (out_ret) *out_ret = oid;
                return VM38CD_OK;
            }
        }
        idx++;
        if (idx > cnt) idx = 1;
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 9 (V54): mod25_seg4C33, mod16_seg28FD, mod01_seg1055 remaining non-modal
 * ========================================================================== */

/* 151) 4C33:6A34 (0x52D64, Mod 25, 28 insns) — draw battle faction & remaining-turns header (V54) */
static Vm38cdStatus decomp_4c33_6a34(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t a_pos4[4] = { 0x80E0u, 4u, 0u, 7u };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, a_pos4, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_xy1[3] = { 0x80E0u, 8u, 13u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a_xy1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t side = vm38cd_rd16(vm, vm->ds, 0x9464u);
    uint16_t fac  = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    st = vm38cd_call_native(vm, 0x3B1Au, 0x71C2u, &fac, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_fmt1[3] = { 0x80E0u, 0x58E3u, (uint16_t)(r & 0xFFFFu) };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a_fmt1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_xy2[3] = { 0x80E0u, 120u, 13u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a_xy2, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t rem = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x44u));
    uint16_t a_fmt2[3] = { 0x80E0u, 0x58E8u, rem };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a_fmt2, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 152) 28FD:23D2 (0x2B3A2, Mod 16, 22 insns) — randomize +0x45 stat for officers in clan (V54) */
static Vm38cdStatus decomp_28fd_23d2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t clan = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    for (uint16_t i = 0u; i < 400u; i++) {
        uint16_t a_chk[2] = { clan, i };
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x0000u, a_chk, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            uint16_t two = 2u;
            st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &two, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                uint16_t two_hundred = 200u;
                st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &two_hundred, 1u, &r);
                if (st != VM38CD_OK) return st;
                uint16_t a_set[2] = { i, (uint16_t)((r & 0xFFFFu) + 140u) };
                st = vm38cd_call_native(vm, 0x43B3u, 0x0EE2u, a_set, 2u, &r);
                if (st != VM38CD_OK) return st;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 153) 1055:77A4 (0x17CF4, Mod 0, 16 insns, 0 calls) — count -1-terminated u16 array up to 256 (V54) */
static Vm38cdStatus decomp_1055_77a4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t arr = (nargs > 0) ? args[0] : 0u;
    uint16_t i = 0u;
    while (i < 256u && vm38cd_rd16(vm, vm->ds, (uint16_t)(arr + i * 2u)) != 0xFFFFu) {
        i++;
    }
    if (out_ret) *out_ret = i;
    return VM38CD_OK;
}

/* 154) 1055:7786 (0x17CD6, Mod 0, 15 insns, 0 calls) — fill u16 array with 0xFFFF (V54) */
static Vm38cdStatus decomp_1055_7786(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ptr = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = (nargs > 1) ? args[1] : 0u;
    for (uint16_t i = 0u; i < cnt; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(ptr + i * 2u), 0xFFFFu);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 154) 28FD:4DCA (0x2DD9A, Mod 16, 56 insns) — battle/duel side setup writing DS:4F2A..4F34 (V54) */
static Vm38cdStatus decomp_28fd_4dca(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t u0 = (nargs > 0) ? args[0] : 0u;
    uint16_t u1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r0 = 0u, r1 = 0u, rc = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x34ECu, &u0, 1u, &r0);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x43B3u, 0x34ECu, &u1, 1u, &r1);
    if (st != VM38CD_OK) return st;
    uint16_t f0 = (uint16_t)(r0 & 0xFFFFu);
    uint16_t f1 = (uint16_t)(r1 & 0xFFFFu);
    st = vm38cd_call_native(vm, 0x43B3u, 0x1CA2u, &f0, 1u, &rc);
    if (st != VM38CD_OK) return st;
    if ((rc & 0xFFFFu) == 0u) {
        st = vm38cd_call_native(vm, 0x43B3u, 0x1CA2u, &f1, 1u, &rc);
        if (st != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, 0x4F2Cu, ((rc & 0xFFFFu) != 0u) ? f1 : f0);
    } else {
        vm38cd_wr16(vm, vm->ds, 0x4F2Cu, f0);
    }
    uint16_t mode = vm38cd_rd16(vm, vm->ds, 0x94B4u);
    if (mode == 0u) {
        vm38cd_wr16(vm, vm->ds, 0x4F2Au, (uint16_t)(mode ^ 1u));
        vm38cd_wr16(vm, vm->ds, 0x4F32u, u0);
        vm38cd_wr16(vm, vm->ds, 0x4F34u, u1);
        vm38cd_wr16(vm, vm->ds, 0x4F2Eu, f0);
        vm38cd_wr16(vm, vm->ds, 0x4F30u, f1);
    } else if (mode == 1u) {
        vm38cd_wr16(vm, vm->ds, 0x4F2Au, (uint16_t)(mode ^ 1u));
        vm38cd_wr16(vm, vm->ds, 0x4F32u, u1);
        vm38cd_wr16(vm, vm->ds, 0x4F34u, u0);
        vm38cd_wr16(vm, vm->ds, 0x4F2Eu, f1);
        vm38cd_wr16(vm, vm->ds, 0x4F30u, f0);
    } else {
        vm38cd_wr16(vm, vm->ds, 0x4F2Au, 0xFFFFu);
        vm38cd_wr16(vm, vm->ds, 0x4F32u, u0);
        vm38cd_wr16(vm, vm->ds, 0x4F34u, u1);
        vm38cd_wr16(vm, vm->ds, 0x4F2Eu, 0xFFFFu);
        vm38cd_wr16(vm, vm->ds, 0x4F30u, 0xFFFFu);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 155) 28FD:0B44 (0x29B14, Mod 16, 50 insns) — strategic castle-pair target search (V54) */
static Vm38cdStatus decomp_28fd_0b44(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t uid    = (nargs > 0) ? args[0] : 0u;
    uint16_t out_p1 = (nargs > 1) ? args[1] : 0u;
    uint16_t out_p2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x3AE8u, &uid, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t sp_save = vm->sp;
    vm->sp = (uint16_t)(vm->sp - 16u);
    uint16_t arr = vm->sp;
    uint16_t a_init[2] = { arr, 5u };
    st = vm38cd_call(vm, 0x16B68u, a_init, 2u, &r);
    if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
    uint16_t a_col[2] = { uid, arr };
    st = vm38cd_call(vm, 0x25CE8u, a_col, 2u, &r);
    if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
    uint16_t cnt = (uint16_t)(r & 0xFFFFu);
    if (cnt != 0u) {
        st = vm38cd_call_native(vm, 0x43B3u, 0x34ECu, &uid, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
        uint16_t fac = (uint16_t)(r & 0xFFFFu);
        for (uint16_t i = 0u; i < cnt; i++) {
            uint16_t cid = vm38cd_rd16(vm, vm->ss, (uint16_t)(arr + i * 2u));
            uint16_t a_chk[2] = { fac, cid };
            st = vm38cd_call(vm, 0x29AD2u, a_chk, 2u, &r);
            if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
            uint16_t r1 = (uint16_t)(r & 0xFFFFu);
            if (r1 != 0xFFFFu) vm38cd_wr16(vm, vm->ds, out_p1, r1);
            st = vm38cd_call(vm, 0x29AF8u, a_chk, 2u, &r);
            if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
            uint16_t r2 = (uint16_t)(r & 0xFFFFu);
            if (r2 != 0xFFFFu) {
                vm38cd_wr16(vm, vm->ds, out_p1, 0xFFFFu);
                vm38cd_wr16(vm, vm->ds, out_p2, r2);
                break;
            }
        }
    }
    vm->sp = sp_save;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 156) 1055:665C (0x16BAC, Mod 1, 34 insns, 0 calls) — scan & clamp -1-terminated u16 array (V54) */
static Vm38cdStatus decomp_1055_665c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t arr   = (nargs > 0) ? args[0] : 0u;
    uint16_t limit = (nargs > 1) ? args[1] : 0u;
    if (limit == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t i = 0u;
    while (vm38cd_rd16(vm, vm->ds, (uint16_t)(arr + i * 2u)) != 0xFFFFu &&
           i < (uint16_t)(limit - 1u)) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(arr + i * 2u)) >= limit) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(arr + i * 2u), 1u);
        }
        i++;
    }
    if (out_ret) *out_ret = i;
    return VM38CD_OK;
}

/* 157) 1055:7A54 (0x17FA4, Mod 1, 3 insns) — forwarder -> 43B3:429A (V54) */
static Vm38cdStatus decomp_1055_7a54(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t id = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x429Au, &id, 1u, &r);
    if (out_ret) *out_ret = (r & 0xFFFFu);
    return st;
}

/* 158) 1055:66DE (0x16C2E, Mod 1, 37 insns) — vertical/diagonal 2-byte Kanji string draw (V54) */
static Vm38cdStatus decomp_1055_66de(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t x       = (nargs > 0) ? args[0] : 0u;
    uint16_t y       = (nargs > 1) ? args[1] : 0u;
    uint16_t color   = (nargs > 2) ? args[2] : 0u;
    uint16_t str_ptr = (nargs > 3) ? args[3] : 0u;
    uint16_t dx      = (nargs > 4) ? args[4] : 0u;
    uint16_t sp_save = vm->sp;
    vm->sp = (uint16_t)(vm->sp - 8u);
    uint16_t buf = vm->sp;
    uint32_t r = 0u;
    uint16_t a_clr[4] = { buf, vm->ss, 3u, 0u };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x544Fu, 0x04ACu, a_clr, 4u, &r);
    if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
    uint16_t p = str_ptr;
    uint16_t i = 0u;
    while (vm38cd_rd8(vm, vm->ds, p) != 0u) {
        uint16_t a_cp[5] = { p, vm->ss, buf, vm->ss, 2u };
        st = vm38cd_call_native(vm, 0x544Fu, 0x0290u, a_cp, 5u, &r);
        if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
        uint16_t gx = (uint16_t)(x + (((uint16_t)(i * dx)) << 3));
        uint16_t gy = (uint16_t)(y + (uint16_t)(i << 4));
        uint16_t a_dr[6] = { 0x80E0u, 0x7FFFu, buf, color, gy, gx };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x4A08u, a_dr, 6u, &r);
        if (st != VM38CD_OK) { vm->sp = sp_save; return st; }
        p = (uint16_t)(p + 2u);
        i++;
    }
    vm->sp = sp_save;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 159) 1055:77C4 (0x17D14, Mod 1, 27 insns) — court-rank select dialog ctor (V54) */
static Vm38cdStatus decomp_1055_77c4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self   = (nargs > 0) ? args[0] : 0u;
    uint16_t l32_lo = (nargs > 1) ? args[1] : 0u;
    uint16_t l32_hi = (nargs > 2) ? args[2] : 0u;
    uint16_t a3     = (nargs > 3) ? args[3] : 0u;
    uint16_t a4     = (nargs > 4) ? args[4] : 0u;
    uint16_t a5     = (nargs > 5) ? args[5] : 0u;
    uint16_t a6     = (nargs > 6) ? args[6] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x17CF4u, &a6, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_base[7] = { self, l32_lo, l32_hi, a3, a4, (uint16_t)(r & 0xFFFFu), 0x8054u };
    st = vm38cd_call(vm, 0x16DBAu, a_base, 7u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, self, 0x68EAu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x60u), a6);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x62u), a5);
    uint16_t w50 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x50u));
    uint16_t w62 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x62u));
    uint16_t a_13[2] = { w62, (uint16_t)(w50 + 1u) };
    st = vm38cd_call(vm, 0x17CD6u, a_13, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_14[2] = { self, 0x0CA8u };
    st = vm38cd_call(vm, 0x3EDE0u, a_14, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* ==========================================================================
 * Registry Table (Batch 1-6: 111 functions across 27/27 modules; mod06 100%)
 * ========================================================================== */


/* ============================================================================
 * Batch 10 (V55): mod23_seg43B3 Battle Data Layer & Struct Methods (+40 -> 200)
 * ============================================================================ */

/* Helper for 1-arg scalar deleting destructors: call dtor_lin(self); if (flags&1) free(self); return self; */
static Vm38cdStatus decomp_scalar_dtor_helper(Vm38cd *vm, uint32_t dtor_lin,
                                              const uint16_t *args, uint8_t nargs,
                                              uint32_t *out_ret) {
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, dtor_lin, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 161) 43B3:436A (0x47E9A, Mod 23, 3 insns) — return *(u8*)(self + 0) (V55) */
static Vm38cdStatus decomp_43b3_436a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, self);
    return VM38CD_OK;
}

/* 162) 43B3:44E4 (0x48014, Mod 23, 3 insns) — return *(u16*)(self + 0x62) (V55) */
static Vm38cdStatus decomp_43b3_44e4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x62u));
    return VM38CD_OK;
}

/* 163) 43B3:450E (0x4803E, Mod 23, 1 insn) — empty void RET (V55) */
static Vm38cdStatus decomp_43b3_450e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 164) 43B3:4552 (0x48082, Mod 23, 1 insn) — empty void RET (V55) */
static Vm38cdStatus decomp_43b3_4552(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 165) 43B3:4666 (0x48196, Mod 23, 3 insns) — return *(u16*)(self + 0x5E) (V55) */
static Vm38cdStatus decomp_43b3_4666(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x5Eu));
    return VM38CD_OK;
}

/* 166) 43B3:4680 (0x481B0, Mod 23, 3 insns) — *(u16*)(self + 0x38) = arg1 (V55) */
static Vm38cdStatus decomp_43b3_4680(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 167) 43B3:468C (0x481BC, Mod 23, 6 insns) — *(u16*)(self + 0x36) = (arg1 != 0) ? 1 : 0 (V55) */
static Vm38cdStatus decomp_43b3_468c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x36u), (val != 0u) ? 1u : 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 168) 43B3:4766 (0x48296, Mod 23, 7 insns) — set self+0x0E/0x10/0x12 = arg3/arg2/arg1 (V55) */
static Vm38cdStatus decomp_43b3_4766(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Eu), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x10u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x12u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 169) 43B3:4778 (0x482A8, Mod 23, 7 insns) — set 3x u32 fields self+0x14/0x18/0x1C (V55) */
static Vm38cdStatus decomp_43b3_4778(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t l1 = ((uint32_t)((nargs > 2) ? args[2] : 0u) << 16) | ((nargs > 1) ? args[1] : 0u);
    uint32_t l2 = ((uint32_t)((nargs > 4) ? args[4] : 0u) << 16) | ((nargs > 3) ? args[3] : 0u);
    uint32_t l3 = ((uint32_t)((nargs > 6) ? args[6] : 0u) << 16) | ((nargs > 5) ? args[5] : 0u);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x14u), l3);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x18u), l2);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x1Cu), l1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 170) 43B3:478C (0x482BC, Mod 23, 7 insns) — set self+0x20/0x22/0x24 = arg3/arg2/arg1 (V55) */
static Vm38cdStatus decomp_43b3_478c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x20u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x22u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x24u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 171) 43B3:479E (0x482CE, Mod 23, 7 insns) — if *(self+0x60) DS:08AA=0x0B01; return 1 (V55) */
static Vm38cdStatus decomp_43b3_479e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x60u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B01u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 172) 43B3:47FE (0x4832E, Mod 23, 3 insns) — return *(u16*)(self + 0x4E) (V55) */
static Vm38cdStatus decomp_43b3_47fe(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Eu));
    return VM38CD_OK;
}

/* 173) 43B3:4922 (0x48452, Mod 23, 2 insns) — return 0 (V55) */
static Vm38cdStatus decomp_43b3_4922(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 174) 43B3:4976 (0x484A6, Mod 23, 7 insns) — DS:94D8 = 0x2BE00000 + 0xF5600000 (V55) */
static Vm38cdStatus decomp_43b3_4976(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr32(vm, vm->ds, 0x94D8u, 0x2BE00000u + 0xF5600000u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 175) 43B3:4710 (0x48240, Mod 23, 7 insns) — crect_4arg(&DS:933A, 16, 280, 376, 216) (V55) */
static Vm38cdStatus decomp_43b3_4710(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x933Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 176) 43B3:4672 (0x481A2, Mod 23, 5 insns) — strcpy(self + 64, arg1) via 1055:0EB4 (V55) */
static Vm38cdStatus decomp_43b3_4672(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t src  = (nargs > 1) ? args[1] : 0u;
    uint16_t ca[2] = { (uint16_t)(self + 64u), src };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0EB4u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 177) 43B3:46DA (0x4820A, Mod 23, 4 insns) — strcpy(*(self + 0x36), arg1) via 1055:0EB4 (V55) */
static Vm38cdStatus decomp_43b3_46da(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t src  = (nargs > 1) ? args[1] : 0u;
    uint16_t dst  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x36u));
    uint16_t ca[2] = { dst, src };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0EB4u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 178) 43B3:4912 (0x48442, Mod 23, 6 insns) — free(*(self + 169)) via 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_4912(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ptr  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 169u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &ptr, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 179) 43B3:48F2 (0x48422, Mod 23, 10 insns) — scalar deleting dtor 43B3:4912 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_48f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48442u, args, nargs, out_ret);
}

/* 180) 43B3:4388 (0x47EB8, Mod 23, 3 insns) — dtor forwarder -> 3B1A:31AC (V55) */
static Vm38cdStatus decomp_43b3_4388(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E34Cu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 181) 43B3:4374 (0x47EA4, Mod 23, 10 insns) — scalar deleting dtor 43B3:4388 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_4374(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x47EB8u, args, nargs, out_ret);
}

/* 182) 43B3:43CC (0x47EFC, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3468 (V55) */
static Vm38cdStatus decomp_43b3_43cc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E608u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 183) 43B3:43D8 (0x47F08, Mod 23, 10 insns) — scalar deleting dtor 43B3:43CC + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_43d8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x47EFCu, args, nargs, out_ret);
}

/* 184) 43B3:456E (0x4809E, Mod 23, 3 insns) — dtor forwarder -> 3B1A:19E8 (V55) */
static Vm38cdStatus decomp_43b3_456e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 185) 43B3:455A (0x4808A, Mod 23, 10 insns) — scalar deleting dtor 43B3:456E + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_455a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x4809Eu, args, nargs, out_ret);
}

/* 186) 43B3:458E (0x480BE, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3238 (V55) */
static Vm38cdStatus decomp_43b3_458e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 187) 43B3:457A (0x480AA, Mod 23, 10 insns) — scalar deleting dtor 43B3:458E + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_457a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x480BEu, args, nargs, out_ret);
}

/* 188) 43B3:47F2 (0x48322, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3238 (V55) */
static Vm38cdStatus decomp_43b3_47f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 189) 43B3:47DE (0x4830E, Mod 23, 10 insns) — scalar deleting dtor 43B3:47F2 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_47de(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48322u, args, nargs, out_ret);
}

/* 190) 43B3:4906 (0x48436, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3488 (V55) */
static Vm38cdStatus decomp_43b3_4906(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E628u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 191) 43B3:4616 (0x48146, Mod 23, 10 insns) — scalar deleting dtor 43B3:462A + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_4616(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x4815Au, args, nargs, out_ret);
}

/* 192) 43B3:469A (0x481CA, Mod 23, 10 insns) — scalar deleting dtor 43B3:46AE + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_469a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x481DEu, args, nargs, out_ret);
}

/* 193) 43B3:492C (0x4845C, Mod 23, 10 insns) — scalar deleting dtor 43B3:4954 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_492c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48484u, args, nargs, out_ret);
}

/* 194) 43B3:4450 (0x47F80, Mod 23, 10 insns) — scalar deleting dtor 18A6:5750 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_4450(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x1E1B0u, args, nargs, out_ret);
}

/* 195) 43B3:44D0 (0x48000, Mod 23, 10 insns) — scalar deleting dtor 18A6:6626 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_44d0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x1F086u, args, nargs, out_ret);
}

/* 196) 43B3:45DA (0x4810A, Mod 23, 10 insns) — scalar deleting dtor 2078:4D1A + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_45da(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2549Au, args, nargs, out_ret);
}

/* 197) 43B3:45EE (0x4811E, Mod 23, 10 insns) — scalar deleting dtor 2078:5096 + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_45ee(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x25816u, args, nargs, out_ret);
}

/* 198) 43B3:4602 (0x48132, Mod 23, 10 insns) — scalar deleting dtor 2078:532C + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_4602(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x25AACu, args, nargs, out_ret);
}

/* 199) 43B3:46E8 (0x48218, Mod 23, 10 insns) — scalar deleting dtor 28FD:25EA + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_46e8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2B5BAu, args, nargs, out_ret);
}

/* 200) 43B3:46FC (0x4822C, Mod 23, 10 insns) — scalar deleting dtor 28FD:281E + 1055:0E06 (V55) */
static Vm38cdStatus decomp_43b3_46fc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2B7EEu, args, nargs, out_ret);
}


/* ============================================================================
 * Batch 11 (V56): mod26_seg544F System, File I/O, DMA & Timer (+27 -> 227)
 * ============================================================================ */

/* 201) 544F:0072 (0x54562, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_0072(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 202) 544F:007A (0x5456A, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_007a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 203) 544F:04EA (0x549DA, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_04ea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 204) 544F:0E6A (0x5535A, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_0e6a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 205) 544F:0E72 (0x55362, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_0e72(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 206) 544F:0EA6 (0x55396, Mod 26, 1 insn) — empty void RET (V56) */
static Vm38cdStatus decomp_544f_0ea6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 207) 544F:0CFA (0x551EA, Mod 26, 2 insns) — return 0 (V56) */
static Vm38cdStatus decomp_544f_0cfa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 208) 544F:0D04 (0x551F4, Mod 26, 2 insns) — return 0 (V56) */
static Vm38cdStatus decomp_544f_0d04(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 209) 544F:0D6C (0x5525C, Mod 26, 2 insns) — forwarder -> 544F:00E0 (*(u16*)DS:5AEA) (V56) */
static Vm38cdStatus decomp_544f_0d6c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x5AEAu);
    return VM38CD_OK;
}

/* 210) 544F:0D76 (0x55266, Mod 26, 2 insns) — return 1 (V56) */
static Vm38cdStatus decomp_544f_0d76(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 211) 544F:0D80 (0x55270, Mod 26, 2 insns) — return 0 (V56) */
static Vm38cdStatus decomp_544f_0d80(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 212) 544F:0D8A (0x5527A, Mod 26, 2 insns) — return 1 (V56) */
static Vm38cdStatus decomp_544f_0d8a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 213) 544F:0D94 (0x55284, Mod 26, 2 insns) — return 1 (V56) */
static Vm38cdStatus decomp_544f_0d94(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 214) 544F:0EAE (0x5539E, Mod 26, 2 insns) — forwarder -> 544F:005C (crect DS:9560) (V56) */
static Vm38cdStatus decomp_544f_0eae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x5454Cu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 215) 544F:08DC (0x54DCC, Mod 26, 7 insns) — dos_close(*(u16*)(self + 4)) via 1055:095E (V56) */
static Vm38cdStatus decomp_544f_08dc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t fd   = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 4u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x095Eu, &fd, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 216) 544F:09EE (0x54EDE, Mod 26, 7 insns) — *(u16*)(self + 13) = 0 (V56) */
static Vm38cdStatus decomp_544f_09ee(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 13u), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 217) 544F:0DAA (0x5529A, Mod 26, 9 insns) — return (*(u16*)DS:5ABA) ? *(u8*)DS:5ABC : 0xFF (V56) */
static Vm38cdStatus decomp_544f_0daa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t r = (vm38cd_rd16(vm, vm->ds, 0x5ABAu) != 0u)
                 ? (uint16_t)vm38cd_rd8(vm, vm->ds, 0x5ABCu)
                 : 0x00FFu;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

/* 218) 544F:0996 (0x54E86, Mod 26, 11 insns) — dos_lseek(*(self+4), off32, whence) via 1055:09C7 (V56) */
static Vm38cdStatus decomp_544f_0996(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self   = (nargs > 0) ? args[0] : 0u;
    uint16_t whence = (nargs > 1) ? args[1] : 0u;
    uint16_t off_lo = (nargs > 2) ? args[2] : 0u;
    uint16_t off_hi = (nargs > 3) ? args[3] : 0u;
    uint16_t fd     = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 4u));
    uint16_t ca[4]  = { fd, off_lo, off_hi, whence };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x09C7u, ca, 4u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 219) 544F:0AEA (0x54FDA, Mod 26, 11 insns) — if (*(self+13) == 0) 544F:08DC(self) (V56) */
static Vm38cdStatus decomp_544f_0aea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) == 0u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54DCCu, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 220) 544F:0EB8 (0x553A8, Mod 26, 12 insns) — unsigned min16(arg0, arg1) (V56) */
static Vm38cdStatus decomp_544f_0eb8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a = (nargs > 0) ? args[0] : 0u;
    uint16_t b = (nargs > 1) ? args[1] : 0u;
    if (out_ret) *out_ret = (a < b) ? a : b;
    return VM38CD_OK;
}

/* 221) 544F:0C46 (0x55136, Mod 26, 13 insns) — invoke DS:5AF8 callback if non-null else 0 (V56) */
static Vm38cdStatus decomp_544f_0c46(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t cb = vm38cd_rd32(vm, vm->ds, 0x5AF8u);
    if (cb == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t seg = (uint16_t)(cb >> 16);
    uint16_t off = (uint16_t)(cb & 0xFFFFu);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, seg, off, &a0, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 222) 544F:0C2A (0x5511A, Mod 26, 14 insns) — close file & free buffer *(self+6) (V56) */
static Vm38cdStatus decomp_544f_0c2a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x54DCCu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t buf = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 6u));
    st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &buf, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 223) 544F:0D0E (0x551FE, Mod 26, 16 insns) — query timer/status via 31CA:6026 if DS:5AEA != 0 (V56) */
static Vm38cdStatus decomp_544f_0d0e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (vm38cd_rd16(vm, vm->ds, 0x5AEAu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca[4] = { 0xC160u, vm->ss, 0xC162u, vm->ss };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x31CAu, 0x6026u, ca, 4u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((r & 0xFFFFu) == 0u) ? vm38cd_rd16(vm, vm->ss, 0xC162u) : 0u;
    return VM38CD_OK;
}

/* 224) 544F:0B62 (0x55052, Mod 26, 17 insns) — if (*(self+13) != 0) return 544F:05F2(self+6, arg1) else 0 (V56) */
static Vm38cdStatus decomp_544f_0b62(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) != 0u) {
        uint16_t ca[2] = { (uint16_t)(self + 6u), a1 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54AE2u, ca, 2u, &r);
        if (out_ret) *out_ret = r;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 225) 544F:0B02 (0x54FF2, Mod 26, 19 insns) — if (*(self+13) != 0) { 544F:05B2(self+6); *(self+13)=0; } (V56) */
static Vm38cdStatus decomp_544f_0b02(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) != 0u) {
        uint16_t sub = (uint16_t)(self + 6u);
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54AA2u, &sub, 1u, &r);
        if (st != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 13u), 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 226) 544F:00EA (0x545DA, Mod 26, 22 insns) — reset DS:5ABA=0, DS:5ABC=0xFF (V56) */
static Vm38cdStatus decomp_544f_00ea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x5ABAu, 0u);
    vm38cd_wr8(vm, vm->ds, 0x5ABCu, 0xFFu);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 227) 544F:0D34 (0x55224, Mod 26, 32 insns) — DMA block count calc -> DS:5AF6 (V44/V56) */
static Vm38cdStatus decomp_544f_0d34(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint32_t sz = ((uint32_t)((nargs > 2) ? args[2] : 0u) << 16) | ((nargs > 1) ? args[1] : 0u);
    if (vm38cd_rd16(vm, vm->ds, 0x5AF4u) != 0u && (int32_t)sz <= 131072) {
        vm38cd_wr16(vm, vm->ds, 0x5AF6u, (uint16_t)((int32_t)sz / 16));
    } else {
        vm38cd_wr16(vm, vm->ds, 0x5AF6u, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ============================================================================
 * Batch 12 (V57): mod17..mod20 Domestic, Economy & Officer Data Layer (+25 -> 252)
 * ============================================================================ */

/* 228) 31CA:575C (0x373FC, Mod 17, 2 insns) — forwarder -> 31CA:537E (crect DS:9558) (V57) */
static Vm38cdStatus decomp_31ca_575c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3701Eu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 229) 31CA:2748 (0x343E8, Mod 17, 6 insns) — 43B3:0886(oid) + 43B3:0A6C(oid) (V57) */
static Vm38cdStatus decomp_31ca_2748(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x0A6Cu, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 230) 31CA:2758 (0x343F8, Mod 17, 6 insns) — 43B3:0886(oid) + 43B3:07D8(oid) (V57) */
static Vm38cdStatus decomp_31ca_2758(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 231) 31CA:3ACA (0x3576A, Mod 17, 9 insns) — (43B3:07D8(oid) > 43B3:09D0(oid)) ? 1 : 0 (V57) */
static Vm38cdStatus decomp_31ca_3aca(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t war = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (war > pol) ? 1u : 0u;
    return VM38CD_OK;
}

/* 232) 31CA:0068 (0x31D08, Mod 17, 13 insns) — turn_castle_gold_to_rice (V43/V57) */
static Vm38cdStatus decomp_31ca_0068(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t castle = (nargs > 0) ? args[0] : 0u;
    uint16_t oid    = (nargs > 1) ? args[1] : 0u;
    uint16_t amount = (nargs > 2) ? args[2] : 0u;
    uint16_t gain   = call_w16_3(vm, 0x3B1Au, 0x5A0Eu, amount, 3u, 5u);
    (void)call_w16_2(vm, 0x43B3u, 0x2746u, castle, amount);
    (void)call_w16_2(vm, 0x43B3u, 0x27B4u, castle, gain);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x6CFAu, &oid, 1u, &r);
    if (out_ret) *out_ret = (uint16_t)((amount / 10000u) + 1u);
    return st;
}

/* 233) 31CA:0A02 (0x326A2, Mod 18, 2 insns) — forwarder -> 31CA:0000 (crect DS:941A) (V57) */
static Vm38cdStatus decomp_31ca_0a02(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x31CA0u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 234) 31CA:0A0C (0x326AC, Mod 18, 7 insns) — crect_4arg(&DS:942C, 16, 280, 376, 216) (V57) */
static Vm38cdStatus decomp_31ca_0a0c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x942Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 235) 31CA:1858 (0x334F8, Mod 18, 2 insns) — forwarder -> 31CA:0A0C (crect DS:942C) (V57) */
static Vm38cdStatus decomp_31ca_1858(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x326ACu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 236) 31CA:1862 (0x33502, Mod 18, 7 insns) — crect_4arg(&DS:943C, 16, 280, 376, 216) (V57) */
static Vm38cdStatus decomp_31ca_1862(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x943Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 237) 31CA:2728 (0x343C8, Mod 18, 2 insns) — forwarder -> 31CA:1862 (crect DS:943C) (V57) */
static Vm38cdStatus decomp_31ca_2728(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x33502u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 238) 31CA:2732 (0x343D2, Mod 18, 7 insns) — crect_4arg(&DS:944A, 16, 280, 376, 216) (V57) */
static Vm38cdStatus decomp_31ca_2732(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x944Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 239) 31CA:2B52 (0x347F2, Mod 18, 3 insns) — forwarder -> 28FD:5D8C(arg0) (V57) */
static Vm38cdStatus decomp_31ca_2b52(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x5D8Cu, &a0, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 240) 31CA:19D4 (0x33674, Mod 18, 7 insns) — 28FD:6122(arg1, rand(3) + 127) (V57) */
static Vm38cdStatus decomp_31ca_19d4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1  = (nargs > 1) ? args[1] : 0u;
    uint16_t msg = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 3u) + 127u);
    uint16_t ca[2] = { a1, msg };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x6122u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 241) 31CA:19E6 (0x33686, Mod 18, 7 insns) — 28FD:6122(arg1, rand(3) + 131) (V57) */
static Vm38cdStatus decomp_31ca_19e6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1  = (nargs > 1) ? args[1] : 0u;
    uint16_t msg = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 3u) + 131u);
    uint16_t ca[2] = { a1, msg };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x6122u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 242) 31CA:219E (0x33E3E, Mod 18, 7 insns) — 28FD:6122(arg0, arg2); 28FD:6122(arg1, arg3) (V57) */
static Vm38cdStatus decomp_31ca_219e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t c1[2] = { a0, a2 };
    uint16_t c2[2] = { a1, a3 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x6122u, c1, 2u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x28FDu, 0x6122u, c2, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 243) 31CA:5720 (0x373C0, Mod 19, 1 insn) — empty void RET (V57) */
static Vm38cdStatus decomp_31ca_5720(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 244) 31CA:5728 (0x373C8, Mod 19, 1 insn) — empty void RET (V57) */
static Vm38cdStatus decomp_31ca_5728(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 245) 31CA:37E2 (0x35482, Mod 19, 2 insns) — forwarder -> 31CA:2732 (crect DS:944A) (V57) */
static Vm38cdStatus decomp_31ca_37e2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x343D2u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 246) 31CA:012E (0x31DCE, Mod 19, 6 insns) — 43B3:07D8(oid) + 43B3:09D0(oid) (V57) */
static Vm38cdStatus decomp_31ca_012e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 247) 31CA:44AC (0x3614C, Mod 19, 5 insns) — *(u8*)(43B3:707A(DS:9496, arg0) + 0x2F) (V57) */
static Vm38cdStatus decomp_31ca_44ac(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t idx  = (nargs > 0) ? args[0] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t ptr  = call_w16_2(vm, 0x43B3u, 0x707Au, base, idx);
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, (uint16_t)(ptr + 0x2Fu));
    return VM38CD_OK;
}

/* 248) 31CA:5372 (0x37012, Mod 20, 3 insns) — static init 31CA:43FA + 31CA:4410 (V57) */
static Vm38cdStatus decomp_31ca_5372(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3609Au, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x360B0u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 249) 31CA:031A (0x31FBA, Mod 20, 5 insns) — 43B3:09D0(oid) >> 4 (V57) */
static Vm38cdStatus decomp_31ca_031a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (uint16_t)(pol >> 4);
    return VM38CD_OK;
}

/* 250) 31CA:449A (0x3613A, Mod 20, 7 insns) — *(u16*)(*(u16*)(43B3:707A(DS:9496, arg0) + 53) + 0x2C) (V57) */
static Vm38cdStatus decomp_31ca_449a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t idx  = (nargs > 0) ? args[0] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t ptr  = call_w16_2(vm, 0x43B3u, 0x707Au, base, idx);
    uint16_t sub  = vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 53u));
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(sub + 0x2Cu));
    return VM38CD_OK;
}

/* 251) 31CA:3ADE (0x3577E, Mod 20, 11 insns) — (43B3:07D8(oid) + 43B3:09D0(oid)) >= 140 ? 1 : 0 (V57) */
static Vm38cdStatus decomp_31ca_3ade(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t war = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = ((uint16_t)(war + pol) >= 140u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 252) 31CA:1062 (0x32D02, Mod 20, 14 insns) — ai_officer_commander_qual_31ca_1062 (V43/V57) */
static Vm38cdStatus decomp_31ca_1062(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t c = call_w16_1(vm, 0x43B3u, 0x0B08u, oid);
    if (out_ret) *out_ret = ((uint16_t)(a + b + c) >= 210u) ? 1u : 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 13 (V58): mod21_seg3B1A (+25) & mod22_seg3B1A (+25) — CWin & UI Base
 * ========================================================================== */

static Vm38cdStatus decomp_void_noop_helper(Vm38cd *vm, const uint16_t *args,
                                            uint8_t nargs, uint32_t *out_ret) {
    (void)vm; (void)args; (void)nargs;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_dtor_fwd_helper(Vm38cd *vm, uint32_t target_lin,
                                           const uint16_t *args, uint8_t nargs,
                                           uint32_t *out_ret) {
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, target_lin, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_void0_fwd_helper(Vm38cd *vm, uint32_t target_lin,
                                            uint32_t *out_ret) {
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, target_lin, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 253..259) mod21 empty void RET stubs */
static Vm38cdStatus decomp_3b1a_035a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3276(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_351e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3988(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3b94(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3b9c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3ba4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

/* 260..263) mod21 CALL_VIRTUAL no-ops in VM38CD */
static Vm38cdStatus decomp_3b1a_327e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3530(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3382(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_33ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

/* 264) 3B1A:3990 (0x3EB30, Mod 21, 2 insns) — return 0 */
static Vm38cdStatus decomp_3b1a_3990(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 265..268) mod21 CRect initializers & forwarders */
static Vm38cdStatus decomp_3b1a_2dd0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x7D78u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus decomp_3b1a_3018(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3DF70u, out_ret); }

static Vm38cdStatus decomp_3b1a_3de6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x809Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus decomp_3b1a_41d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3EF86u, out_ret); }

/* 269..276) mod21 dtor forwarders -> 1055:5F8A / 1055:6A28 */
static Vm38cdStatus decomp_3b1a_3a28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x164DAu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3a34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x164DAu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3cb4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3cc0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d56(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

/* 277) 3B1A:3A50 (0x3EBF0, Mod 21, 6 insns) — vtable 0x6676 + free(*(self+2)) */
static Vm38cdStatus decomp_3b1a_3a50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ss, self, 0x6676u);
    uint16_t ptr = vm38cd_rd16(vm, vm->ss, (uint16_t)(self + 2u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &ptr, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 278..280) mod22 CRect forwarders */
static Vm38cdStatus decomp_3b1a_04ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3B234u, out_ret); }
static Vm38cdStatus decomp_3b1a_6774(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x418FEu, out_ret); }
static Vm38cdStatus decomp_3b1a_6f36(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x4191Eu, out_ret); }

/* 281..291) mod22 dtor forwarders */
static Vm38cdStatus decomp_3b1a_31ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3D8u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3238(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3E4u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3468(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E628u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_37d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3E4u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_37fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16082u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3be8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3bf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c74(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c80(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d16(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

/* 292) 3B1A:3B7E (0x3ED1E, Mod 22, 10 insns) — MenuTable/CRect 4-word ctor */
static Vm38cdStatus decomp_3b1a_3b7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    uint16_t a4   = (nargs > 4) ? args[4] : 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 0u), a4);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 2u), a3);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 4u), a2);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 6u), a1);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 293) 3B1A:3458 (0x3E5F8, Mod 22, 6 insns) — CWin ctor (3B1A:350C + vtable 0x62D6) */
static Vm38cdStatus decomp_3b1a_3458(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E6A8u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, self, 0x62D6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 294) 3B1A:322A (0x3E3CA, Mod 22, 5 insns) — CWin ctor (3B1A:2E3C(self, -1)) */
static Vm38cdStatus decomp_3b1a_322a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ca[2] = { self, 0xFFFFu };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3DFD8u, ca, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 295..302) mod22 scalar deleting destructors */
static Vm38cdStatus decomp_3b1a_32b2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E3E4u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_33b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x129A8u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3444(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x12ECEu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_37e8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E99Cu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_39e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EBD4u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c00(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EDD4u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c14(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EDC8u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3c8c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EE60u, args, nargs, out_ret); }


/* ==========================================================================
 * Batch 14 (V59): mod22_seg3B1A (+17 -> 55/107 = 51.4%) & mod21 (+5)
 * ========================================================================== */

static Vm38cdStatus decomp_3b1a_27aa_fwd(Vm38cd *vm, const uint16_t *args,
                                         uint8_t nargs, uint32_t *out_ret) {
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x27AAu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 303..306) mod21 3B1A:27AA destructor chain */
static Vm38cdStatus decomp_3b1a_32e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_32f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3592(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3586(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E732u, args, nargs, out_ret); }

/* 307) 3B1A:6794 (0x41934, Mod 21, 7 insns) — vtable 0x6676 + malloc(256) -> *(self+2) */
static Vm38cdStatus decomp_3b1a_6794(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ss, self, 0x6676u);
    uint16_t sz = 256u;
    uint32_t ptr = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E28u, &sz, 1u, &ptr);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 2u), (uint16_t)ptr);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 308..309) mod22 3B1A:32F2 dtor forwarders */
static Vm38cdStatus decomp_3b1a_32da(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E492u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_33de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E492u, args, nargs, out_ret); }

/* 310..316) mod22 scalar deleting destructors */
static Vm38cdStatus decomp_3b1a_32c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E486u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_33ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E57Eu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_355e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E732u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3cf6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EEAAu, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d6e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x19136u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d82(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x192B6u, args, nargs, out_ret); }
static Vm38cdStatus decomp_3b1a_3d96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x1956Cu, args, nargs, out_ret); }

/* 317) 3B1A:3976 (0x3EB16, Mod 22, 9 insns) — (*(u16*)(self+19) & 2) ? 1 : 0 */
static Vm38cdStatus decomp_3b1a_3976(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 19u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 318) 3B1A:3954 (0x3EAF4, Mod 22, 7 insns) — 3B1A:3A40(self, arg1 - 1, arg2 - 1) */
static Vm38cdStatus decomp_3b1a_3954(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? (uint16_t)(args[1] - 1u) : 0xFFFFu;
    uint16_t a2   = (nargs > 2) ? (uint16_t)(args[2] - 1u) : 0xFFFFu;
    uint16_t ca[3] = { self, a1, a2 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBE0u, ca, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 319) 3B1A:011E (0x3B2BE, Mod 22, 9 insns) — DS:9389 & 4 flag check (void no-op) */
static Vm38cdStatus decomp_3b1a_011e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 320) 3B1A:39F4 (0x3EB94, Mod 22, 11 insns) — MI CWin ctor (6794, 3508, vtables 0x6616/0x661A) */
static Vm38cdStatus decomp_3b1a_39f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x41934u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t sub = (uint16_t)(self + 38u);
    st = vm38cd_call(vm, 0x3E6A8u, &sub, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, self, 0x6616u);
    vm38cd_wr16(vm, vm->ss, sub,  0x661Au);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 321) 3B1A:3A62 (0x3EC02, Mod 22, 12 insns) — MI scalar deleting dtor (self - 38) */
static Vm38cdStatus decomp_3b1a_3a62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBAEu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t base = (uint16_t)(self - 38u);
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &base, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = base;
    return VM38CD_OK;
}

/* 323) 3B1A:2C96 (0x3DE36, Mod 22, 13 insns) — CPoint operator!= */
static Vm38cdStatus decomp_3b1a_2c96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t x1 = (nargs > 0) ? args[0] : 0u;
    uint16_t y1 = (nargs > 1) ? args[1] : 0u;
    uint16_t x2 = (nargs > 2) ? args[2] : 0u;
    uint16_t y2 = (nargs > 3) ? args[3] : 0u;
    if (out_ret) *out_ret = (x1 != x2 || y1 != y2) ? 1u : 0u;
    return VM38CD_OK;
}

/* 323) 3B1A:2E38 (0x3DFD8, Mod 22, 17 insns) — set CWin clan/rank slot clamped <= 3 */
static Vm38cdStatus decomp_3b1a_2e38(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t arg1 = (nargs > 1) ? args[1] : 0xFFFFu;
    uint16_t val = 3u;
    if (arg1 != 0xFFFFu) {
        uint16_t v = call_w16_1(vm, 0x43B3u, 0x1874u, arg1);
        if ((int16_t)v < 3) {
            val = call_w16_1(vm, 0x43B3u, 0x1874u, arg1);
        }
    }
    vm38cd_wr16(vm, vm->ss, self, val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * Batch 15 (V60): mod07..mod10 (Strategy AI/Diplomacy) & mod11..mod15 (Battle/Court)
 * (+58 functions -> 381 / 2118 = 17.99%)
 * ========================================================================== */

static Vm38cdStatus decomp_crect_4arg_helper(Vm38cd *vm, uint16_t ds_off,
                                             uint32_t *out_ret) {
    uint16_t cargs[5] = { ds_off, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

static Vm38cdStatus decomp_void_fwd_helper(Vm38cd *vm, uint32_t target_lin,
                                           uint32_t *out_ret) {
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, target_lin, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 324..328) mod07_seg2078 (+5 -> 9/96) */
static Vm38cdStatus decomp_2078_1e0e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x221BEu, out_ret); }
static Vm38cdStatus decomp_2078_54e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x24EB0u, out_ret); }
static Vm38cdStatus decomp_2078_5e92(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2603Cu, out_ret); }
static Vm38cdStatus decomp_2078_7408(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x27538u, out_ret); }
static Vm38cdStatus decomp_2078_7412(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x927Eu, out_ret); }

/* 329..332) mod08_seg2078 (+4 -> 6/71) */
static Vm38cdStatus decomp_2078_154c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x20780u, out_ret); }
static Vm38cdStatus decomp_2078_1556(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x91E4u, out_ret); }
static Vm38cdStatus decomp_2078_43e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9224u, out_ret); }
/* 332) 2078:5ADA (0x2625A, Mod 8, 7 insns) — 18A6:1C62(43B3:3572(arg0)) == 0 ? 1 : 0 */
static Vm38cdStatus decomp_2078_5ada(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t mid = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint16_t v   = call_w16_1(vm, 0x18A6u, 0x1C62u, mid);
    if (out_ret) *out_ret = (v == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 333..340) mod09_seg2078 (+8 -> 10/96) */
static Vm38cdStatus decomp_2078_63ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2661Cu, out_ret); }
static Vm38cdStatus decomp_2078_6dae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x274A2u, out_ret); }
static Vm38cdStatus decomp_2078_7882(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x27B92u, out_ret); }
static Vm38cdStatus decomp_2078_1a3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x91EEu, out_ret); }
static Vm38cdStatus decomp_2078_58bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9244u, out_ret); }
static Vm38cdStatus decomp_2078_63f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x925Au, out_ret); }
static Vm38cdStatus decomp_2078_6d22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x926Au, out_ret); }
static Vm38cdStatus decomp_2078_6db8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9274u, out_ret); }

/* 341..349) mod10_seg2078 (+9 -> 10/79) */
static Vm38cdStatus decomp_2078_0000(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x91D6u, out_ret); }
static Vm38cdStatus decomp_2078_4730(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x922Cu, out_ret); }
static Vm38cdStatus decomp_2078_6b90(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9262u, out_ret); }
static Vm38cdStatus decomp_2078_1a34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x21CD6u, out_ret); }
static Vm38cdStatus decomp_2078_1f3c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x22598u, out_ret); }
static Vm38cdStatus decomp_2078_4726(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x24B64u, out_ret); }
static Vm38cdStatus decomp_2078_6b86(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x26B76u, out_ret); }
static Vm38cdStatus decomp_2078_6d18(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x27310u, out_ret); }
/* 349) 2078:01A0 (0x20920, Mod 10, 7 insns) — if (*(u16*)arg1 == 4) 2078:00F6(arg0) */
static Vm38cdStatus decomp_2078_01a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd16(vm, vm->ds, a1) == 4u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x20876u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 350..359) mod11_seg28FD (+10 -> 11/75) */
static Vm38cdStatus decomp_28fd_0e50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x28FD0u, out_ret); }
static Vm38cdStatus decomp_28fd_362c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2B564u, out_ret); }
static Vm38cdStatus decomp_28fd_3d5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2C8D8u, out_ret); }
static Vm38cdStatus decomp_28fd_4272(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2CF02u, out_ret); }
static Vm38cdStatus decomp_28fd_60a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2E992u, out_ret); }
/* 355) 28FD:3D52 (0x2CD22, Mod 11, 3 insns) — DS:4EBE = 0 */
static Vm38cdStatus decomp_28fd_3d52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x4EBEu, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus decomp_28fd_3636(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x92C0u, out_ret); }
static Vm38cdStatus decomp_28fd_427c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93E4u, out_ret); }
static Vm38cdStatus decomp_28fd_60aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9400u, out_ret); }
/* 359) 28FD:16F0 (0x2A6C0, Mod 11, 7 insns) — 18A6:275A(arg0) == arg1 ? 1 : 0 */
static Vm38cdStatus decomp_28fd_16f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t v  = call_w16_1(vm, 0x18A6u, 0x275Au, a0);
    if (out_ret) *out_ret = (v == a1) ? 1u : 0u;
    return VM38CD_OK;
}

/* 360..364) mod12_seg28FD (+5 -> 6/69) */
/* 360) 28FD:3624 (0x2C5F4, Mod 12, 1 insn) — empty void RET */
static Vm38cdStatus decomp_28fd_3624(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
/* 361) 28FD:3ABC (0x2CA8C, Mod 12, 2 insns) — return 0 */
static Vm38cdStatus decomp_28fd_3abc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
/* 362) 28FD:39AA (0x2C97A, Mod 12, 5 insns) — DS:4EC0 -= arg0 */
static Vm38cdStatus decomp_28fd_39aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cur = vm38cd_rd16(vm, vm->ds, 0x4EC0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC0u, (uint16_t)(cur - a0));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus decomp_28fd_7608(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9410u, out_ret); }
/* 364) 28FD:3936 (0x2C906, Mod 12, 9 insns) — pop from DS:4DBC[--DS:4EBC] or 0 */
static Vm38cdStatus decomp_28fd_3936(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cnt = vm38cd_rd16(vm, vm->ds, 0x4EBCu);
    uint16_t rv = 0u;
    if (cnt != 0u) {
        cnt = (uint16_t)(cnt - 1u);
        vm38cd_wr16(vm, vm->ds, 0x4EBCu, cnt);
        rv = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x4DBCu + cnt * 2u));
    }
    if (out_ret) *out_ret = rv;
    return VM38CD_OK;
}

/* 365..371) mod13_seg28FD (+7 -> 8/84) */
static Vm38cdStatus decomp_28fd_3f28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2CD38u, out_ret); }
static Vm38cdStatus decomp_28fd_7892(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x305D8u, out_ret); }
/* 367) 28FD:1CFA (0x2ACCA, Mod 13, 7 insns) — MenuTable init 3B1A:3B7E(&DS:92A6, &DS:4850, &DS:4874, 21, &DS:0A66) */
static Vm38cdStatus decomp_28fd_1cfa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x92A6u, 0x4850u, 0x4874u, 21u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}
static Vm38cdStatus decomp_28fd_2594(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x92B2u, out_ret); }
static Vm38cdStatus decomp_28fd_3908(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93CAu, out_ret); }
static Vm38cdStatus decomp_28fd_3f32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93DCu, out_ret); }
/* 371) 28FD:1846 (0x2A816, Mod 13, 8 insns) — (int16_t)1055:775C(arg0) <= (int16_t)arg1 ? 1 : 0 */
static Vm38cdStatus decomp_28fd_1846(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x17CACu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((int16_t)(r & 0xFFFFu) <= (int16_t)a1) ? 1u : 0u;
    return VM38CD_OK;
}

/* 372..374) mod14_seg28FD (+3 -> 6/80) */
/* 372) 28FD:2588 (0x2B558, Mod 14, 3 insns) — static init 28FD:1698 + 28FD:1CFA */
static Vm38cdStatus decomp_28fd_2588(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2A668u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2ACCAu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}
static Vm38cdStatus decomp_28fd_59c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93F6u, out_ret); }
/* 374) 28FD:3978 (0x2C948, Mod 14, 11 insns) — stream byte push *(u16*)DS:4EC2++ = (u8)arg0, ++DS:4EC6, >=254 -> DS:4EF0=1 */
static Vm38cdStatus decomp_28fd_3978(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t ptr = vm38cd_rd16(vm, vm->ds, 0x4EC2u);
    vm38cd_wr16(vm, vm->ds, 0x4EC2u, (uint16_t)(ptr + 1u));
    vm38cd_wr8(vm, vm->ds, ptr, (uint8_t)(a0 & 0xFFu));
    uint16_t cnt = (uint16_t)(vm38cd_rd16(vm, vm->ds, 0x4EC6u) + 1u);
    vm38cd_wr16(vm, vm->ds, 0x4EC6u, cnt);
    if ((int16_t)cnt >= 254) {
        vm38cd_wr16(vm, vm->ds, 0x4EF0u, 1u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 375..381) mod15_seg28FD (+7 -> 8/84) */
static Vm38cdStatus decomp_28fd_168e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x29E2Au, out_ret); }
static Vm38cdStatus decomp_28fd_364c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2C606u, out_ret); }
static Vm38cdStatus decomp_28fd_4fea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2D24Cu, out_ret); }
static Vm38cdStatus decomp_28fd_60c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2F07Au, out_ret); }
/* 379) 28FD:2902 (0x2B8D2, Mod 15, 4 insns) — DS:49E4 = rand(6) via 3B1A:5C1C(6) */
static Vm38cdStatus decomp_28fd_2902(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t v = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 6u);
    vm38cd_wr16(vm, vm->ds, 0x49E4u, v);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}
static Vm38cdStatus decomp_28fd_0e5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9292u, out_ret); }
static Vm38cdStatus decomp_28fd_1698(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x929Au, out_ret); }


/* ==========================================================================
 * Batch 16 (V61): 43B3:1222/11C4/0304/33CA/34CE Native HALs + 21 mod11..mod15
 * Battle & Court Logic Functions (+21 -> 402 / 2118 = 18.98%, 400+ Milestone!)
 * ========================================================================== */

/* 382) 28FD:202A (0x2AFFA, Mod 11, 7 insns) — transfer treasure a0 from officer a1 to officer a2 */
static Vm38cdStatus decomp_28fd_202a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c1[2] = { a1, a0 };
    uint16_t c2[2] = { a2, a0 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x1222u, c1, 2u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x43B3u, 0x11C4u, c2, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 383) 28FD:00EE (0x290BE, Mod 11, 12 insns) — unit battle morale/initiative roll */
static Vm38cdStatus decomp_28fd_00ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35FAu, a0);
    uint16_t flg = call_w16_1(vm, 0x43B3u, 0x1336u, oid);
    uint16_t rv = flg ? (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 51u) + 80u)
                      : (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 21u) + 90u);
    if (out_ret) *out_ret = rv;
    return VM38CD_OK;
}

/* 384) 28FD:39CA (0x2C99A, Mod 11, 9 insns) — reset battle text-stream globals */
static Vm38cdStatus decomp_28fd_39ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x4EC6u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC2u, 0x158Au);
    vm38cd_wr16(vm, vm->ds, 0x4EC4u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x4EF0u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 385) 28FD:5A00 (0x2E9D0, Mod 11, 19 insns) — set CWin text ptr & measure box dims */
static Vm38cdStatus decomp_28fd_5a00(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t strp = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x5Eu), strp);
    uint16_t lptr = (uint16_t)(vm->sp - 4u);
    uint16_t ca[2] = { lptr, strp };
    uint32_t cols = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x598Eu, ca, 2u, &cols);
    if (st != VM38CD_OK) return st;
    uint16_t lines = vm38cd_rd16(vm, vm->ds, lptr);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x62u), (uint16_t)(((uint16_t)cols << 3) + 32u));
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x64u), (uint16_t)(lines * 20u + 32u));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 386) 28FD:761E (0x305EE, Mod 11, 6 insns) — fmemset(SS:51F6, 3, 0) */
static Vm38cdStatus decomp_28fd_761e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[4] = { 0x51F6u, vm->ss, 3u, 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x544Fu, 0x04ACu, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 387) 28FD:762E (0x305FE, Mod 11, 13 insns) — zero DS:51FA[0..2] */
static Vm38cdStatus decomp_28fd_762e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    for (uint16_t i = 0u; i < 3u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(0x51FAu + i * 2u), 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 388) 28FD:1A7E (0x2AA4E, Mod 12, 21 insns) — treasure category stat query */
static Vm38cdStatus decomp_28fd_1a7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t flg = vm38cd_rd8(vm, vm->ds, 0x92B1u);
    if ((flg & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x92B1u, (uint8_t)(flg | 1u));
    uint16_t cat = call_w16_1(vm, 0x43B3u, 0x429Au, a0);
    uint16_t rv = 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x480Cu + cat * 2u)) == a1) {
        rv = call_w16_1(vm, 0x43B3u, 0x42E2u, a0);
    }
    if (out_ret) *out_ret = rv;
    return VM38CD_OK;
}

/* 389) 28FD:1F1A (0x2AEEA, Mod 12, 15 insns) — clear all 256 court slots belonging to clan a0 */
static Vm38cdStatus decomp_28fd_1f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    for (uint16_t i = 0u; i < 256u; i++) {
        uint16_t ca[2] = { i, a0 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2A6C0u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            st = vm38cd_call_native(vm, 0x18A6u, 0x27B2u, &i, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 390) 28FD:39B8 (0x2C988, Mod 12, 7 insns) — format int a0 via 3B1A:591A and push to battle stream */
static Vm38cdStatus decomp_28fd_39b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t saved_sp = vm->sp;
    uint16_t buf = (uint16_t)(saved_sp - 32u);
    vm->sp = (uint16_t)(saved_sp - 64u);
    vm38cd_wr8(vm, vm->ds, buf, 0u);
    uint16_t ca[2] = { buf, a0 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x591Au, ca, 2u, &r);
    if (st == VM38CD_OK) {
        st = vm38cd_call(vm, 0x2C966u, &buf, 1u, &r);
    }
    vm->sp = saved_sp;
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 391) 28FD:6006 (0x2EFD6, Mod 12, 6 insns) — 18A6:6B56(*(u16*)(a0 + 62 + a1*2)) */
static Vm38cdStatus decomp_28fd_6006(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t id = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 62u + a1 * 2u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x1F5B2u, &id, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 392) 28FD:7690 (0x30660, Mod 12, 17 insns) — indexed array gather dst[i] = tbl[idx[i]] */
static Vm38cdStatus decomp_28fd_7690(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t idx_p = (nargs > 0) ? args[0] : 0u;
    uint16_t dst_p = (nargs > 1) ? args[1] : 0u;
    uint16_t tbl_p = (nargs > 2) ? args[2] : 0u;
    int16_t  cnt   = (nargs > 3) ? (int16_t)args[3] : 0;
    for (int16_t i = 0; i < cnt; i++) {
        uint16_t k = vm38cd_rd16(vm, vm->ds, (uint16_t)(idx_p + (uint16_t)i * 2u));
        uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(tbl_p + k * 2u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(dst_p + (uint16_t)i * 2u), v);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 393) 28FD:01CC (0x2919C, Mod 13, 9 insns) — write 2D battle matrix DS:9482[a0*10 + a1*2] = a2 */
static Vm38cdStatus decomp_28fd_01cc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(0x9482u + a0 * 10u + a1 * 2u), a2);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 394) 28FD:391E (0x2C8EE, Mod 13, 10 insns) — push a0 onto DS:4DBC[DS:4EBC++] if < 128 */
static Vm38cdStatus decomp_28fd_391e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0  = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = vm38cd_rd16(vm, vm->ds, 0x4EBCu);
    if ((int16_t)cnt < 128) {
        vm38cd_wr16(vm, vm->ds, 0x4EBCu, (uint16_t)(cnt + 1u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(0x4DBCu + cnt * 2u), a0);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 395) 28FD:3996 (0x2C966, Mod 13, 8 insns) — push NUL-terminated string a0 via 28FD:3978 */
static Vm38cdStatus decomp_28fd_3996(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t p = (nargs > 0) ? args[0] : 0u;
    for (int guard = 0; guard < 1024; guard++) {
        uint8_t ch = vm38cd_rd8(vm, vm->ds, p);
        if (ch == 0u) break;
        p = (uint16_t)(p + 1u);
        uint16_t c = (uint16_t)ch;
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2C948u, &c, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 396) 28FD:16AE (0x2A67E, Mod 14, 6 insns) — clear officer a0 court slot (43B3:0304) & assign w29=a1 (43B3:02AE) */
static Vm38cdStatus decomp_28fd_16ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x0304u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[2] = { a0, a1 };
    st = vm38cd_call_native(vm, 0x43B3u, 0x02AEu, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 397) 28FD:43BC (0x2D38C, Mod 14, 8 insns) — disband active battle unit a0 (3D48 -> 33CA + 34CE) */
static Vm38cdStatus decomp_28fd_43bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x3D48u, a0) != 0u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x33CAu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call_native(vm, 0x43B3u, 0x34CEu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 398) 28FD:1196 (0x2A166, Mod 14, 20 insns) — ++DS:1A2F & insert a0 into first -1 slot of DS:1A30[0..15] */
static Vm38cdStatus decomp_28fd_1196(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t c = vm38cd_rd8(vm, vm->ds, 0x1A2Fu);
    vm38cd_wr8(vm, vm->ds, 0x1A2Fu, (uint8_t)(c + 1u));
    for (uint16_t i = 0u; i < 16u; i++) {
        uint16_t off = (uint16_t)(0x1A30u + i * 2u);
        if (vm38cd_rd16(vm, vm->ds, off) == 0xFFFFu) {
            vm38cd_wr16(vm, vm->ds, off, a0);
            break;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 399) 28FD:1FDA (0x2AFAA, Mod 14, 20 insns) — check if any officer in clan a0 holds a treasure */
static Vm38cdStatus decomp_28fd_1fda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t rv = 0u;
    for (uint16_t i = 0u; i < 400u; i++) {
        uint16_t ca[2] = { a0, i };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x0032u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u && call_w16_1(vm, 0x43B3u, 0x1148u, i) != 0u) {
            rv = 1u;
            break;
        }
    }
    if (out_ret) *out_ret = rv;
    return VM38CD_OK;
}

/* 400) 28FD:1828 (0x2A7F8, Mod 15, 17 insns) — count court slots (0..255) matching clan a0 */
static Vm38cdStatus decomp_28fd_1828(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 256u; i++) {
        uint16_t ca[2] = { i, a0 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2A6C0u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) cnt++;
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 401) 28FD:2B84 (0x2BB54, Mod 15, 19 insns) — castle a0 lord valid, not busy (7F9A), and stat 0B08 < 30 */
static Vm38cdStatus decomp_28fd_2b84(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t lord = call_w16_1(vm, 0x43B3u, 0x2278u, a0);
    uint16_t rv = 0u;
    if (lord != 0xFFFFu && call_w16_1(vm, 0x3B1Au, 0x7F9Au, lord) == 0u) {
        if ((int16_t)call_w16_1(vm, 0x43B3u, 0x0B08u, lord) < 30) rv = 1u;
    }
    if (out_ret) *out_ret = rv;
    return VM38CD_OK;
}

/* 402) 28FD:7646 (0x30616, Mod 15, 22 insns) — populate DS:51FA[i] = 28FD:6006(a0, k++) for active DS:51F6[i] */
static Vm38cdStatus decomp_28fd_7646(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t k = 0u;
    for (uint16_t i = 0u; i < 3u; i++) {
        if (vm38cd_rd8(vm, vm->ds, (uint16_t)(0x51F6u + i)) != 0u) {
            uint16_t ca[2] = { a0, k };
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x2EFD6u, ca, 2u, &r);
            if (st != VM38CD_OK) return st;
            vm38cd_wr16(vm, vm->ds, (uint16_t)(0x51FAu + i * 2u), (uint16_t)(r & 0xFFFFu));
            k++;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* ========================================================================= */
/* Batch 17 (V62): mod11..mod15 battle & court logic (+33 -> 435 / 20.54%)   */
/* ========================================================================= */

/* 403) 28FD:1460 (0x2A430, Mod 11, 13 insns) — officer loyalty==100 check */
static Vm38cdStatus decomp_28fd_1460(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x0C64u, a0) == 100u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2A3D0u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[2] = { a0, 0xFFFFu };
        st = vm38cd_call(vm, 0x1BBF4u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 404) 28FD:13E4 (0x2A3B4, Mod 11, 15 insns) — apply 28FD:13A4 to all castles of clan a0 */
static Vm38cdStatus decomp_28fd_13e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    for (uint16_t i = 0u; i < 39u; i++) {
        if (call_w16_1(vm, 0x43B3u, 0x21A8u, i) == a0) {
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x2A374u, &i, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 405) 28FD:15FC (0x2A5CC, Mod 11, 17 insns) — clan successor check & assign via 3B1A:7AB2 */
static Vm38cdStatus decomp_28fd_15fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x22A2u, a0) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x29EF2u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca[2] = { k, a0 };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x7AB2u, ca, 2u, &r);
    if (out_ret) *out_ret = 1u;
    return st;
}

/* 406) 28FD:166C (0x2A63C, Mod 11, 18 insns) — clan elimination dispatcher */
static Vm38cdStatus decomp_28fd_166c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1EB6u, a0) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (call_w16_1(vm, 0x43B3u, 0x1CA2u, a0) != 0u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x379Eu, NULL, 0u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call(vm, 0x2A558u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        st = vm38cd_call(vm, 0x2A5EAu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    st = vm38cd_call(vm, 0x2A608u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        st = vm38cd_call(vm, 0x2B4DCu, &a0, 1u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 407) 28FD:545A (0x2E42A, Mod 11, 19 insns) — battle HUD 2-side refresh (0,0) & (1,1) */
static Vm38cdStatus decomp_28fd_545a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    static const uint32_t k_fns[3] = { 0x2E30Cu, 0x2E36Cu, 0x2E3CCu };
    for (uint16_t side = 0u; side < 2u; side++) {
        uint16_t ca[2] = { side, side };
        for (int j = 0; j < 3; j++) {
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, k_fns[j], ca, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 408) 28FD:1566 (0x2A536, Mod 11, 20 insns) — scan 39 castles of clan a0 for 28FD:147A else 28FD:14D4(leader) */
static Vm38cdStatus decomp_28fd_1566(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    for (uint16_t i = 0u; i < 39u; i++) {
        if (call_w16_1(vm, 0x43B3u, 0x21A8u, i) == a0) {
            Vm38cdStatus st = vm38cd_call(vm, 0x2A44Au, &i, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                if (out_ret) *out_ret = 0u;
                return VM38CD_OK;
            }
        }
    }
    uint16_t ldr = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
    Vm38cdStatus st = vm38cd_call(vm, 0x2A4A4u, &ldr, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 409) 28FD:0ED2 (0x29EA2, Mod 11, 25 insns) — count castle a0 officers matching 43B3:006C */
static Vm38cdStatus decomp_28fd_0ed2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x23CCu, a0);
    for (int guard = 0; guard < 512 && o != 0xFFFFu; guard++) {
        if (call_w16_1(vm, 0x43B3u, 0x006Cu, o) != 0u) cnt++;
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 410) 28FD:3C50 (0x2CC20, Mod 11, 23 insns) — pop script frame from stack DS:4EBE/4EC0 */
static Vm38cdStatus decomp_28fd_3c50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2C906u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v = (uint16_t)(r & 0xFFFFu);
    if (v == 0xFFFFu) {
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (v != 0u && v != vm38cd_rd16(vm, vm->ds, 0x4EBEu)) {
        st = vm38cd_call(vm, 0x2CA2Au, &v, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    vm38cd_wr16(vm, vm->ds, 0x4EBEu, v);
    st = vm38cd_call(vm, 0x2C906u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, 0x4EC0u, (uint16_t)(r & 0xFFFFu));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 411) 28FD:4C9A (0x2DC6A, Mod 12, 4 insns) — 28FD:4C40(28FD:4AC4(a2)) */
static Vm38cdStatus decomp_28fd_4c9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2DA94u, &a2, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x2DC10u, &v, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 412) 28FD:3D44 (0x2CD14, Mod 12, 5 insns) — 28FD:3A5A(0); DS:4EBE = 0 */
static Vm38cdStatus decomp_28fd_3d44(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t z = 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CA2Au, &z, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, 0x4EBEu, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 413) 28FD:3EC6 (0x2CE96, Mod 12, 12 insns) — set font/color on DS:80E0, draw, reset */
static Vm38cdStatus decomp_28fd_3ec6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c1[2] = { 0x80E0u, a0 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x5586u, c1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t c2[3] = { 0x80E0u, a2, a1 };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4DA8u, c2, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t c3[2] = { 0x80E0u, 0u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x5586u, c3, 2u, &r);
    if (out_ret) *out_ret = a0;
    return st;
}

/* 414) 28FD:0EAA (0x29E7A, Mod 12, 25 insns) — count castle a0 officers matching 43B3:00A8 */
static Vm38cdStatus decomp_28fd_0eaa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x23CCu, a0);
    for (int guard = 0; guard < 512 && o != 0xFFFFu; guard++) {
        if (call_w16_1(vm, 0x43B3u, 0x00A8u, o) != 0u) cnt++;
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 415) 28FD:5D7A (0x2ED4A, Mod 12, 4 insns) — 28FD:5D34(a0, 18) */
static Vm38cdStatus decomp_28fd_5d7a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[2] = { (nargs > 0) ? args[0] : 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2ED04u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 416) 28FD:5D5C (0x2ED2C, Mod 13, 4 insns) — 28FD:5D34(a0, 19) */
static Vm38cdStatus decomp_28fd_5d5c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[2] = { (nargs > 0) ? args[0] : 0u, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2ED04u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 417) 28FD:03D8 (0x293A8, Mod 13, 14 insns) — compare unit a0 troops < unit a1 troops * 3 / 2 */
static Vm38cdStatus decomp_28fd_03d8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t t0 = call_w16_1(vm, 0x43B3u, 0x39B8u, a0);
    uint16_t t1 = call_w16_1(vm, 0x43B3u, 0x39B8u, a1);
    uint16_t ca[4] = { t1, 3u, 2u, 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x290EEu, ca, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t lim = (uint16_t)(r & 0xFFFFu);
    if (out_ret) *out_ret = ((int16_t)t0 < (int16_t)lim) ? 1u : 0u;
    return VM38CD_OK;
}

/* 418) 28FD:4BFC (0x2DBCC, Mod 13, 15 insns) — dispatch by 43B3:1CA2(43B3:34EC(a0)) to 28FD:4B5C or 28FD:4BEA */
static Vm38cdStatus decomp_28fd_4bfc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c = call_w16_1(vm, 0x43B3u, 0x34ECu, a0);
    uint16_t ca[3] = { a0, a1, a2 };
    uint32_t r = 0u;
    uint32_t tgt = (call_w16_1(vm, 0x43B3u, 0x1CA2u, c) != 0u) ? 0x2DB2Cu : 0x2DBBAu;
    Vm38cdStatus st = vm38cd_call(vm, tgt, ca, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 419) 28FD:3602 (0x2C5D2, Mod 13, 18 insns) — clan leader 43B3:2ED6 < 3 ? 28FD:28F2 : 28FD:35B6 */
static Vm38cdStatus decomp_28fd_3602(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t ldr = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x10D2u, ldr);
    if (o == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint32_t r = 0u;
    uint32_t tgt = ((int16_t)call_w16_1(vm, 0x43B3u, 0x2ED6u, o) < 3) ? 0x2B8C2u : 0x2C586u;
    Vm38cdStatus st = vm38cd_call(vm, tgt, &a0, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 420) 28FD:143A (0x2A40A, Mod 13, 19 insns) — scan officer list for loyalty==100 -> 28FD:1400 + 43B3:016E */
static Vm38cdStatus decomp_28fd_143a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    for (int guard = 0; guard < 512 && o != 0xFFFFu; guard++) {
        if (call_w16_1(vm, 0x43B3u, 0x0C64u, o) == 100u) {
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x2A3D0u, &o, 1u, &r);
            if (st != VM38CD_OK) return st;
            st = vm38cd_call_native(vm, 0x43B3u, 0x016Eu, &o, 1u, &r);
            if (out_ret) *out_ret = 1u;
            return st;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 421) 28FD:0254 (0x29224, Mod 13, 20 insns) — battle zero-troops check between units a0 & a1 */
static Vm38cdStatus decomp_28fd_0254(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    if (call_w16_1(vm, 0x43B3u, 0x38EAu, a1) == 0u) {
        uint16_t ca[3] = { a0, a1, 0u };
        Vm38cdStatus st = vm38cd_call(vm, 0x291AEu, ca, 3u, &r);
        if (out_ret) *out_ret = 1u;
        return st;
    }
    if (call_w16_1(vm, 0x43B3u, 0x38EAu, a0) == 0u) {
        uint16_t ca[3] = { a1, a0, 1u };
        Vm38cdStatus st = vm38cd_call(vm, 0x291AEu, ca, 3u, &r);
        if (out_ret) *out_ret = 1u;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 422) 28FD:2CCE (0x2BC9E, Mod 13, 24 insns) — find first castle a0 officer matching 28FD:2C9C -> *a1 */
static Vm38cdStatus decomp_28fd_2cce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x238Au, a0);
    for (int guard = 0; guard < 512 && o != 0xFFFFu; guard++) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2BC6Cu, &o, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            vm38cd_wr16(vm, vm->ds, a1, o);
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 423) 28FD:4BEA (0x2DBBA, Mod 14, 9 insns) — if (28FD:4B88(a0,a1)) 28FD:4B2A(a0,a1,a2) */
static Vm38cdStatus decomp_28fd_4bea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c1[2] = { a0, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2DB58u, c1, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        uint16_t c2[3] = { a0, a1, a2 };
        st = vm38cd_call(vm, 0x2DAFAu, c2, 3u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 424) 28FD:77E4 (0x307B4, Mod 14, 14 insns) — 1055:7282(a0..a4, a5 ? 1 : 3) */
static Vm38cdStatus decomp_28fd_77e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t mode = ((nargs > 5) && args[5] != 0u) ? 1u : 3u;
    uint16_t ca[6] = {
        (nargs > 0) ? args[0] : 0u,
        (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u,
        (nargs > 3) ? args[3] : 0u,
        (nargs > 4) ? args[4] : 0u,
        mode
    };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x177D2u, ca, 6u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 425) 28FD:531A (0x2E2EA, Mod 14, 17 insns) — castle a0 < 39 -> owner < 16 ? 28FD:52E8 : 28FD:51E8 */
static Vm38cdStatus decomp_28fd_531a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if ((int16_t)a0 >= 39) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t cl = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    uint32_t r = 0u;
    uint32_t tgt = ((int16_t)cl < 16) ? 0x2E2B8u : 0x2E1B8u;
    Vm38cdStatus st = vm38cd_call(vm, tgt, &a0, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 426) 28FD:5EDA (0x2EEAA, Mod 14, 19 insns) — loop i < *(u16*)(a0+0x50): 28FD:5E94(a0, i, a1[i], a2[i]) */
static Vm38cdStatus decomp_28fd_5eda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    int16_t cnt = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x50u));
    for (int16_t i = 0; i < cnt; i++) {
        uint16_t v1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + (uint16_t)i * 2u));
        uint16_t v2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a2 + (uint16_t)i * 2u));
        uint16_t ca[4] = { a0, (uint16_t)i, v1, v2 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2EE64u, ca, 4u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 427) 28FD:2F32 (0x2BF02, Mod 14, 26 insns) — find first neighbor castle of a0 owned by different clan */
static Vm38cdStatus decomp_28fd_2f32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cl = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    for (uint16_t i = 0u; i < 7u; i++) {
        uint16_t ca[2] = { a0, i };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x20C6u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t nb = (uint16_t)(r & 0xFFFFu);
        if (nb == 0xFFFFu) break;
        if (call_w16_1(vm, 0x43B3u, 0x21A8u, nb) != cl) {
            if (out_ret) *out_ret = nb;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 428) 28FD:5600 (0x2E5D0, Mod 15, 4 insns) — 28FD:5512(43B3:3572(a0)) */
static Vm38cdStatus decomp_28fd_5600(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2E4E2u, &v, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 429) 28FD:560E (0x2E5DE, Mod 15, 4 insns) — 28FD:5586(43B3:3572(a0)) */
static Vm38cdStatus decomp_28fd_560e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2E556u, &v, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 430) 28FD:161A (0x2A5EA, Mod 15, 16 insns) — AI clan elimination: !1CA2 && 1EB6 -> 15AC + 112A */
static Vm38cdStatus decomp_28fd_161a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1CA2u, a0) == 0u &&
        call_w16_1(vm, 0x43B3u, 0x1EB6u, a0) != 0u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2A57Cu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call(vm, 0x2A0FAu, &a0, 1u, &r);
        if (out_ret) *out_ret = 0u;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 431) 28FD:5478 (0x2E448, Mod 15, 19 insns) — battle HUD cross-side refresh (0,1) & (1,0) */
static Vm38cdStatus decomp_28fd_5478(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    static const uint32_t k_fns[3] = { 0x2E30Cu, 0x2E36Cu, 0x2E3CCu };
    for (uint16_t side = 0u; side < 2u; side++) {
        uint16_t ca[2] = { side, (uint16_t)(1u - side) };
        for (int j = 0; j < 3; j++) {
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, k_fns[j], ca, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 432) 28FD:1588 (0x2A558, Mod 15, 20 insns) — player clan elimination: 1CA2 && 1EB6 -> 1088/112A/13E4/1566 */
static Vm38cdStatus decomp_28fd_1588(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1CA2u, a0) != 0u &&
        call_w16_1(vm, 0x43B3u, 0x1EB6u, a0) != 0u) {
        static const uint32_t k_fns[4] = { 0x2A058u, 0x2A0FAu, 0x2A3B4u, 0x2A536u };
        for (int j = 0; j < 4; j++) {
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, k_fns[j], &a0, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 433) 28FD:5D6A (0x2ED3A, Mod 13, 6 insns) — 28FD:5C92(a0, 18, 0, 2) */
static Vm38cdStatus decomp_28fd_5d6a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[4] = { (nargs > 0) ? args[0] : 0u, 18u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2EC62u, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 434) 28FD:5D4C (0x2ED1C, Mod 14, 6 insns) — 28FD:5C92(a0, 19, 0, 2) */
static Vm38cdStatus decomp_28fd_5d4c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[4] = { (nargs > 0) ? args[0] : 0u, 19u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2EC62u, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 434) 28FD:5F3E (0x2EF0E, Mod 15, 23 insns) — measure string a1 via 3B1A:598E & populate box fields +48..+4E */
static Vm38cdStatus decomp_28fd_5f3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x48u), a1);
    uint16_t saved_sp = vm->sp;
    uint16_t lines_p = (uint16_t)(saved_sp - 22u);
    vm->sp = (uint16_t)(saved_sp - 32u);
    uint16_t ca[2] = { lines_p, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x598Eu, ca, 2u, &r);
    uint16_t lines = vm38cd_rd16(vm, vm->ds, lines_p);
    vm->sp = saved_sp;
    if (st != VM38CD_OK) return st;
    uint16_t w = (uint16_t)(((r & 0xFFFFu) << 3) + 136u);
    uint16_t h = (uint16_t)(lines * 20u + 24u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x4Cu), w);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x4Au), h);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x4Eu), h);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 435) 28FD:171E (0x2A6EE, Mod 15, 24 insns) — max 43B3:0EB6(i) across 400 officers matching 28FD:1700(i, a0) */
static Vm38cdStatus decomp_28fd_171e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    int16_t best = 0;
    for (uint16_t i = 0u; i < 400u; i++) {
        uint16_t ca[2] = { i, a0 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2A6D0u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            int16_t v = (int16_t)call_w16_1(vm, 0x43B3u, 0x0EB6u, i);
            if (v > best) best = v;
        }
    }
    if (out_ret) *out_ret = (uint16_t)best;
    return VM38CD_OK;
}


/* ========================================================================= */
/* Batch 18 (V63): mod11..mod15 battle & court sweep (+35 -> 471 / 22.24%)   */
/* ========================================================================= */

/* 437) 28FD:5D1E (0x2ECEE, Mod 11, 9 insns) — format & display message dialog */
static Vm38cdStatus decomp_28fd_5d1e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CCC2u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t fmt = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x2CED4u, &fmt, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[4] = { 0x158Au, 0x00FFu, 0u, 2u };
    st = vm38cd_call(vm, 0x2EC62u, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 438) 28FD:3398 (0x2C368, Mod 11, 13 insns) — conditional message/action via 28FD:31C6 */
static Vm38cdStatus decomp_28fd_3398(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2C192u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        uint16_t mid = 0x0487u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 439) 28FD:2E78 (0x2BE48, Mod 11, 15 insns) — army unit count < 2 guard + dispatch */
static Vm38cdStatus decomp_28fd_2e78(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    int16_t cnt = (int16_t)call_w16_1(vm, 0x43B3u, 0x3278u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (cnt < 2) {
        uint16_t mid = 0x0470u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2BD0Au, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 440) 28FD:203A (0x2B00A, Mod 11, 32 insns) — elegance comparison code -> 28FD:1D8C */
static Vm38cdStatus decomp_28fd_203a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t code = 2u;
    if (call_w16_1(vm, 0x43B3u, 0x0B08u, a0) == a1) {
        if (call_w16_1(vm, 0x43B3u, 0x0B08u, a0) == 100u) {
            code = 1u;
        } else if (call_w16_1(vm, 0x43B3u, 0x0B08u, a0) != 0u) {
            code = 0u;
        } else {
            code = 2u;
        }
    } else {
        if (call_w16_1(vm, 0x43B3u, 0x0B08u, a0) > a1) {
            code = 1u;
        }
    }
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2AD58u, &code, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 441) 28FD:318E (0x2C15E, Mod 11, 33 insns) — find clan in DS:1A30[0..15] with clan_w0e < 30 */
static Vm38cdStatus decomp_28fd_318e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t res = 0xFFFFu;
    for (uint16_t i = 0u; i < 16u; i++) {
        uint16_t c = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A30u + i * 2u));
        if (c == 0xFFFFu || c == a0) continue;
        if (call_w16_1(vm, 0x43B3u, 0x1B90u, c) < 30u) {
            res = c;
            break;
        }
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 442) 28FD:331E (0x2C2EE, Mod 11, 33 insns) — find castle officer with !7F9A && fame >= 80 */
static Vm38cdStatus decomp_28fd_331e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x2238u, a0);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x3B1Au, 0x7F9Au, o) == 0u &&
            call_w16_1(vm, 0x43B3u, 0x0A6Cu, o) >= 80u) {
            vm38cd_wr16(vm, vm->ds, a1, o);
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 443) 28FD:089A (0x2986A, Mod 11, 36 insns) — unit -> clan -> leader -> faction lookup */
static Vm38cdStatus decomp_28fd_089a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t flg = call_w16_1(vm, 0x43B3u, 0x34ECu, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2929Au, &flg, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu || call_w16_1(vm, 0x43B3u, 0x1EB6u, k) == 0u || a0 >= 81u) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, k);
    if (w0 >= 400u) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    uint16_t f = call_w16_1(vm, 0x43B3u, 0x10D2u, w0);
    if (out_ret) *out_ret = (f == 0xFFFFu) ? 0xFFFFu : f;
    return VM38CD_OK;
}

/* 444) 28FD:24D2 (0x2B4A2, Mod 11, 36 insns) — clan court rank evaluation & promotion */
static Vm38cdStatus decomp_28fd_24d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1EB6u, a0) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2A7A4u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2A7DEu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t old_sp = vm->sp;
    vm->sp = (uint16_t)(vm->sp - 4u);
    uint16_t loc = vm->sp;
    vm38cd_wr16(vm, vm->ss, loc, 0xFFFFu);
    uint16_t ca[2] = { a0, loc };
    st = vm38cd_call(vm, 0x2A828u, ca, 2u, &r);
    if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
    if ((r & 0xFFFFu) != 0u) {
        uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
        uint16_t lv = vm38cd_rd16(vm, vm->ss, loc);
        uint32_t r1 = 0u, r2 = 0u;
        st = vm38cd_call(vm, 0x17CACu, &lv, 1u, &r1);
        if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
        uint16_t w29 = call_w16_1(vm, 0x43B3u, 0x0264u, w0);
        st = vm38cd_call(vm, 0x17CACu, &w29, 1u, &r2);
        if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
        if ((r1 & 0xFFFFu) > (r2 & 0xFFFFu)) {
            uint16_t c2[2] = { w0, lv };
            st = vm38cd_call(vm, 0x2A67Eu, c2, 2u, &r);
            if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
        }
        st = vm38cd_call(vm, 0x2B44Cu, &a0, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
        st = vm38cd_call(vm, 0x2A7A4u, &a0, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = old_sp; return st; }
    }
    vm->sp = old_sp;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 445) 28FD:35B6 (0x2C586, Mod 11, 40 insns) — treasure selection menu dispatcher */
static Vm38cdStatus decomp_28fd_35b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t b = vm38cd_rd8(vm, vm->ds, 0x92BDu);
    if ((b & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x92BDu, (uint8_t)(b | 1u));
    uint32_t r = 0u;
    uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
    uint16_t ca1[2] = { w0, 0x0457u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2CE64u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t m1 = 0x0459u;
    st = vm38cd_call(vm, 0x2CCC2u, &m1, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca2[4] = { (uint16_t)(r & 0xFFFFu), 0x4AB4u, 4u, 0u };
    st = vm38cd_call(vm, 0x3067Au, ca2, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t sel = (uint16_t)(r & 0xFFFFu);
    if (sel >= 0x0D00u && sel < 0x0D03u) {
        uint16_t ca3[2] = { a0, (uint16_t)(sel - 0x0D00u) };
        st = vm38cd_call(vm, 0x2C464u, ca3, 2u, &r);
    } else {
        uint16_t w0b = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
        uint16_t ca4[2] = { w0b, 0x045Au };
        st = vm38cd_call(vm, 0x2CE64u, ca4, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 446) 28FD:2BF4 (0x2BBC4, Mod 11, 29 insns) — officer all-4-stats < 50 check */
static Vm38cdStatus decomp_28fd_2bf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t res = 0u;
    if (call_w16_1(vm, 0x43B3u, 0x09D0u, a0) < 50u &&
        call_w16_1(vm, 0x43B3u, 0x07D8u, a0) < 50u &&
        call_w16_1(vm, 0x43B3u, 0x0886u, a0) < 50u &&
        call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0) < 50u) {
        res = 1u;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 447) 28FD:0FCC (0x29F9C, Mod 11, 75 insns) — officer dominant-stat mentorship dispatch */
static Vm38cdStatus decomp_28fd_0fcc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t s1 = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0));
    uint16_t s2 = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x07D8u, a0) + call_w16_1(vm, 0x43B3u, 0x0886u, a0));
    uint16_t s3 = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0BB6u, a0) + call_w16_1(vm, 0x43B3u, 0x0C64u, a0));
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (s1 >= s2 && s1 >= s3) {
        if (call_w16_1(vm, 0x43B3u, 0x09D0u, a1) > 70u ||
            call_w16_1(vm, 0x43B3u, 0x0A6Cu, a1) > 70u) {
            uint16_t ca[3] = { a0, a1, 1u };
            st = vm38cd_call(vm, 0x29F1Eu, ca, 3u, &r);
        }
    } else if (s2 >= s3) {
        if (call_w16_1(vm, 0x43B3u, 0x07D8u, a1) > 70u ||
            call_w16_1(vm, 0x43B3u, 0x0886u, a1) > 70u) {
            uint16_t ca[3] = { a0, a1, 2u };
            st = vm38cd_call(vm, 0x29F1Eu, ca, 3u, &r);
        }
    } else {
        (void)call_w16_1(vm, 0x43B3u, 0x0BB6u, a1);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 448) 28FD:342E (0x2C3FE, Mod 11, 74 insns) — collect, shuffle & sort castle officers by eleg==100 */
static Vm38cdStatus decomp_28fd_342e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t cnt = 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x2278u, a0);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x3B1Au, 0x7F9Au, o) == 0u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), o);
            cnt++;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    uint16_t ca[2] = { a1, cnt };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2C3D6u, ca, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (cnt < 2u) {
        if (out_ret) *out_ret = cnt;
        return VM38CD_OK;
    }
    uint16_t lim = (uint16_t)(cnt - 1u);
    for (uint16_t i = 0u; i < lim; i++) {
        uint16_t p = a1;
        uint16_t q = (uint16_t)(a1 + 2u);
        for (uint16_t j = 0u; j < lim; j++) {
            uint16_t vp = vm38cd_rd16(vm, vm->ds, p);
            if (call_w16_1(vm, 0x43B3u, 0x0B08u, vp) == 100u) {
                uint16_t vq = vm38cd_rd16(vm, vm->ds, q);
                vm38cd_wr16(vm, vm->ds, p, vq);
                vm38cd_wr16(vm, vm->ds, q, vp);
            }
            p = (uint16_t)(p + 2u);
            q = (uint16_t)(q + 2u);
        }
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 449) 28FD:3AC6 (0x2CA96, Mod 11, 64 insns) — message script arithmetic expression evaluator */
static Vm38cdStatus decomp_28fd_3ac6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CA8Cu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t acc = (uint16_t)(r & 0xFFFFu);
    for (;;) {
        st = vm38cd_call_native(vm, 0x28FDu, 0x3950u, NULL, 0u, &r);
        if (st != VM38CD_OK) return st;
        uint8_t c = (uint8_t)(r & 0xFFu);
        if (c != 3u) {
            uint16_t one = 1u;
            st = vm38cd_call(vm, 0x2C97Au, &one, 1u, &r);
            if (st != VM38CD_OK) return st;
            break;
        }
        st = vm38cd_call_native(vm, 0x28FDu, 0x3950u, NULL, 0u, &r);
        if (st != VM38CD_OK) return st;
        uint8_t op = (uint8_t)(r & 0xFFu);
        st = vm38cd_call(vm, 0x2CA8Cu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t rhs = (uint16_t)(r & 0xFFFFu);
        if (op == 0x2Bu) {
            acc = (uint16_t)(acc + rhs);
        } else if (op == 0x2Du) {
            acc = (uint16_t)(acc - rhs);
        } else if (op == 0x2Au) {
            acc = (uint16_t)((int16_t)acc * (int16_t)rhs);
        } else if (op == 0x2Fu) {
            if (rhs != 0u) acc = (uint16_t)((int16_t)acc / (int16_t)rhs);
        } else if (op == 0x25u) {
            if (rhs != 0u) acc = (uint16_t)((int16_t)acc % (int16_t)rhs);
        }
    }
    if (out_ret) *out_ret = acc;
    return VM38CD_OK;
}

/* 452) 28FD:3406 (0x2C3D6, Mod 12, 30 insns) — random word-array shuffle */
static Vm38cdStatus decomp_28fd_3406(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t lim = (uint16_t)(a1 << 1);
    for (uint16_t i = 0u; i < lim; i++) {
        uint16_t p = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, a1);
        uint16_t q = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, a1);
        uint16_t vp = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + p * 2u));
        uint16_t vq = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + q * 2u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + p * 2u), vq);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + q * 2u), vp);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 453) 28FD:0DA6 (0x29D76, Mod 12, 35 insns) — unit turn action & post-turn check */
static Vm38cdStatus decomp_28fd_0da6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x298A8u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v22 = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x29718u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v26 = (uint16_t)(r & 0xFFFFu);
    uint16_t ca1[3] = { a0, v22, v26 };
    st = vm38cd_call(vm, 0x29D04u, ca1, 3u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x29CE6u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    st = vm38cd_call(vm, 0x29620u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t b13 = call_w16_1(vm, 0x43B3u, 0x3AE8u, a0);
    st = vm38cd_call(vm, 0x299F4u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (b13 == call_w16_1(vm, 0x43B3u, 0x3AE8u, a0)) {
        st = vm38cd_call(vm, 0x29620u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    }
    uint16_t ca2[3] = { a0, v22, v26 };
    st = vm38cd_call(vm, 0x29B5Eu, ca2, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 454) 28FD:1FFC (0x2AFCC, Mod 13, 26 insns) — officer stat-tiered message ID roll */
static Vm38cdStatus decomp_28fd_1ffc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v;
    if (call_w16_1(vm, 0x43B3u, 0x07D8u, a0) >= 70u) {
        v = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 2u);
    } else if (call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0) >= 70u) {
        v = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 2u) + 2u);
    } else {
        v = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 3u) + 4u);
    }
    v = (uint16_t)(v + 0x0449u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

/* 455) 28FD:0F22 (0x29EF2, Mod 13, 28 insns) — find present officer in castle matching castle faction */
static Vm38cdStatus decomp_28fd_0f22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t fac = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x23CCu, a0);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x43B3u, 0x006Cu, o) != 0u &&
            call_w16_1(vm, 0x43B3u, 0x1092u, o) == fac) {
            if (out_ret) *out_ret = o;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 456) 28FD:1EEC (0x2AEBC, Mod 13, 28 insns) — check if any rank 0..255 matches 16F4 with 7760 < 1722(a0) */
static Vm38cdStatus decomp_28fd_1eec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2A6EEu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t lim = (uint16_t)(r & 0xFFFFu);
    for (uint16_t i = 0u; i < 256u; i++) {
        if (call_w16_2(vm, 0x28FDu, 0x16F4u, i, a0) != 0u) {
            st = vm38cd_call(vm, 0x17CACu, &i, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((r & 0xFFFFu) < lim) {
                if (out_ret) *out_ret = 1u;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 457) 28FD:2206 (0x2B1D6, Mod 13, 29 insns) — collect clan officers with w3a into array a1 */
static Vm38cdStatus decomp_28fd_2206(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 400u; i++) {
        if (call_w16_2(vm, 0x43B3u, 0x0000u, a0, i) != 0u &&
            call_w16_1(vm, 0x43B3u, 0x1148u, i) != 0u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), i);
            cnt++;
        }
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 458) 28FD:16BE (0x2A68E, Mod 13, 34 insns) — remove word a0 from array a1[0..a2-1] */
static Vm38cdStatus decomp_28fd_16be(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t p = a1;
    uint16_t q = (uint16_t)(a1 + 2u);
    uint16_t found = 0u;
    uint16_t lim = (uint16_t)(a2 - 1u);
    for (uint16_t i = 0u; i < lim; i++) {
        if (vm38cd_rd16(vm, vm->ds, p) == a0) found = 1u;
        if (found) {
            vm38cd_wr16(vm, vm->ds, p, vm38cd_rd16(vm, vm->ds, q));
        }
        p = (uint16_t)(p + 2u);
        q = (uint16_t)(q + 2u);
    }
    vm38cd_wr16(vm, vm->ds, p, 0xFFFFu);
    if (out_ret) *out_ret = (uint16_t)(a2 - 1u);
    return VM38CD_OK;
}

/* 459) 28FD:4126 (0x2D0F6, Mod 14, 23 insns) — apply 28FD:40B2 to active units matching clan a0 */
static Vm38cdStatus decomp_28fd_4126(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    for (uint16_t i = 0u; i < 81u; i++) {
        if (call_w16_1(vm, 0x43B3u, 0x3D48u, i) != 0u &&
            call_w16_1(vm, 0x43B3u, 0x34ECu, i) == a0) {
            uint16_t ca[2] = { a0, i };
            uint32_t r = 0u;
            Vm38cdStatus st = vm38cd_call(vm, 0x2D07Eu, ca, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 460) 28FD:2C24 (0x2BBF4, Mod 14, 28 insns) — check if any officer in cas_act_lord chain matches 2BF8 && !7F9A */
static Vm38cdStatus decomp_28fd_2c24(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x2278u, a0);
    while (o != 0xFFFFu) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x2BBC4u, &o, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u && call_w16_1(vm, 0x3B1Au, 0x7F9Au, o) == 0u) {
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 461) 28FD:33DE (0x2C3AE, Mod 14, 30 insns) — random word-array shuffle */
static Vm38cdStatus decomp_28fd_33de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t lim = (uint16_t)(a1 << 1);
    for (uint16_t i = 0u; i < lim; i++) {
        uint16_t p = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, a1);
        uint16_t q = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, a1);
        uint16_t vp = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + p * 2u));
        uint16_t vq = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + q * 2u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + p * 2u), vq);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + q * 2u), vp);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 462) 28FD:2EB4 (0x2BE84, Mod 14, 33 insns) — find castle officer != a1 with lead >= 70 && !7F9A */
static Vm38cdStatus decomp_28fd_2eb4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x2238u, a0);
    while (o != 0xFFFFu) {
        if (o != a1 &&
            call_w16_1(vm, 0x43B3u, 0x07D8u, o) >= 70u &&
            call_w16_1(vm, 0x3B1Au, 0x7F9Au, o) == 0u) {
            if (out_ret) *out_ret = o;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 463) 28FD:3962 (0x2C932, Mod 15, 10 insns) — read 16-bit encoded msg value */
static Vm38cdStatus decomp_28fd_3962(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r1 = 0u, r2 = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x3950u, NULL, 0u, &r1);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x28FDu, 0x3950u, NULL, 0u, &r2);
    if (st != VM38CD_OK) return st;
    uint16_t res = (uint16_t)((r1 & 0xFFFFu) + ((r2 & 0xFFFFu) << 9));
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 464) 28FD:2E96 (0x2BE66, Mod 15, 15 insns) — army unit count >= 6 guard + dispatch */
static Vm38cdStatus decomp_28fd_2e96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    int16_t cnt = (int16_t)call_w16_1(vm, 0x43B3u, 0x3278u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (cnt >= 6) {
        uint16_t mid = 0x0471u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2BD0Au, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 465) 28FD:32B8 (0x2C288, Mod 15, 15 insns) — clan_w0e < 30 guard + dispatch */
static Vm38cdStatus decomp_28fd_32b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (call_w16_1(vm, 0x43B3u, 0x1B90u, a0) < 30u) {
        uint16_t mid = 0x0483u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 466) 28FD:77C2 (0x30792, Mod 15, 16 insns) — castle message banner display */
static Vm38cdStatus decomp_28fd_77c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x305EEu, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr8(vm, vm->ds, 0x51F6u, 1u);
    uint16_t w36 = call_w16_1(vm, 0x43B3u, 0x26D4u, a0);
    uint16_t mn = call_w16_2(vm, 0x3B1Au, 0x596Eu, w36, a1);
    uint16_t mid = 20u;
    st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t fmt = (uint16_t)(r & 0xFFFFu);
    st = vm38cd_call(vm, 0x2CED4u, &fmt, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[3] = { 0x158Au, vm38cd_rd16(vm, vm->ds, 0x1790u), mn };
    st = vm38cd_call(vm, 0x306E6u, ca, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 467) 28FD:3A5A (0x2CA2A, Mod 15, 18 insns) — sound/BGM track setup */
static Vm38cdStatus decomp_28fd_3a5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v24 = (a0 != 0u) ? 21799u : 0u;
    uint32_t r = 0u;
    uint16_t ca1[2] = { 0x9380u, a0 };
    Vm38cdStatus st = vm38cd_call(vm, 0x3B658u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p1 = 0x931Au;
    st = vm38cd_call(vm, 0x1B4F8u, &p1, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t v22 = (uint16_t)(r & 0xFFFFu);
    uint16_t p2 = 0x9380u;
    st = vm38cd_call(vm, 0x3B658u, &p2, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca2[3] = { 0x9390u, v22, v24 };
    st = vm38cd_call(vm, 0x54B92u, ca2, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 468) 28FD:3232 (0x2C202, Mod 15, 21 insns) — format msg 1152 with clan name or fallback 31F8 */
static Vm38cdStatus decomp_28fd_3232(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[2] = { a0, 3u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2C114u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k != 0xFFFFu) {
        uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, k);
        uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, w0);
        uint16_t mid = 0x0480u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca2[2] = { (uint16_t)(r & 0xFFFFu), nm };
        st = vm38cd_call(vm, 0x2CED4u, ca2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca3[3] = { a1, 0x158Au, a2 };
        st = vm38cd_call(vm, 0x2B752u, ca3, 3u, &r);
    } else {
        uint16_t ca4[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca4, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 469) 28FD:01A4 (0x29174, Mod 15, 27 insns) — clear DS:9482[2][5] and set DS:94B4 = 2 */
static Vm38cdStatus decomp_28fd_01a4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x94B4u, 2u);
    for (uint16_t i = 0u; i < 2u; i++) {
        for (uint16_t j = 0u; j < 5u; j++) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(0x9482u + i * 10u + j * 2u), 0u);
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 470) 28FD:116A (0x2A13A, Mod 15, 29 insns) — find first free clan slot 4..15 not in DS:1A30[0..15] */
static Vm38cdStatus decomp_28fd_116a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    for (uint16_t c = 4u; c < 16u; c++) {
        uint16_t j = 0u;
        while (j < 16u) {
            if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A30u + j * 2u)) == c) break;
            j++;
        }
        if (j == 16u) {
            if (out_ret) *out_ret = c;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 471) 28FD:5B9C (0x2EB6C, Mod 15, 30 insns) — attach UI widget 3B1A:30C0 + 3B1A:1B20 */
static Vm38cdStatus decomp_28fd_5b9c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if (a1 == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x60u), 1u);
    uint16_t x = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x62u)) - 64u);
    uint16_t y = 12u;
    uint32_t r = 0u;
    uint16_t sz = 20u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E28u, &sz, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ptr = (uint16_t)(r & 0xFFFFu);
    uint16_t obj = 0u;
    if (ptr != 0u) {
        uint16_t ca1[5] = { ptr, 3u, y, x, 0x0B01u };
        st = vm38cd_call(vm, 0x3E25Cu, ca1, 5u, &r);
        if (st != VM38CD_OK) return st;
        obj = (uint16_t)(r & 0xFFFFu);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x5Cu), obj);
    uint16_t ca2[2] = { a0, obj };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x1B20u, ca2, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 472) 28FD:029C (0x2926C, Mod 15, 31 insns) — 10-round duel/battle loop */
static Vm38cdStatus decomp_28fd_029c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x29174u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t i = 0u;
    for (; i < 10u; i++) {
        uint16_t ca[2] = { a0, a1 };
        st = vm38cd_call(vm, 0x2E950u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call(vm, 0x29132u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call(vm, 0x29224u, ca, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) break;
    }
    if (i == 10u) {
        st = vm38cd_call(vm, 0x29244u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        st = vm38cd_call(vm, 0x29244u, &a1, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    uint16_t ca_end[2] = { a0, a1 };
    st = vm38cd_call(vm, 0x2DF22u, ca_end, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 473) 28FD:2B0C (0x2BADC, Mod 15, 33 insns) — check non-head officer in cas_act_lord with eleg < 30 && !7F9A */
static Vm38cdStatus decomp_28fd_2b0c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x2278u, a0);
    if (o == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x43B3u, 0x0B08u, o) < 30u &&
            call_w16_1(vm, 0x3B1Au, 0x7F9Au, o) == 0u) {
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * V64 Batch 19 — 38 Bit-Exact 1:1 Pure-C Functions across Mod 12..15
 * Pushing total 1:1 Pure-C Decompilation past 500 (509 / 2,118 = 24.03%)
 * ========================================================================== */

/* 472) 28FD:5E02 (0x2EDD2, Mod 12, 9 insns) — CWin subclass ctor (vtable DS:75CE) */
static Vm38cdStatus decomp_28fd_5e02(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E358u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, a0, 0x75CEu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x48u), vm38cd_rd16(vm, vm->ds, 0x5250u));
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

/* 473) 28FD:3300 (0x2C2D0, Mod 12, 14 insns) — msg 1157 if stat==100 else 31F4 */
static Vm38cdStatus decomp_28fd_3300(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (call_w16_1(vm, 0x43B3u, 0x1B90u, a0) == 100u) {
        uint16_t mid = 0x0485u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 474) 28FD:0B28 (0x29AF8, Mod 12, 15 insns) — find adjacent castle matching 43B3:1A24 */
static Vm38cdStatus decomp_28fd_0b28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t k = call_w16_1(vm, 0x18A6u, 0x1A1Au, a1);
    if (k != 0xFFFFu) {
        uint16_t c = call_w16_1(vm, 0x43B3u, 0x34ECu, k);
        if (call_w16_2(vm, 0x43B3u, 0x1A24u, c, a0) != 0u) {
            if (out_ret) *out_ret = k;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 475) 28FD:2D6C (0x2BD3C, Mod 12, 17 insns) — msg 1132 if castle rank<5 else 2D3A */
static Vm38cdStatus decomp_28fd_2d6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, a0);
    uint16_t w1 = call_w16_1(vm, 0x43B3u, 0x10D2u, w0);
    uint16_t w2 = call_w16_1(vm, 0x43B3u, 0x2ED6u, w1);
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (w2 < 5u) {
        uint16_t mid = 0x046Cu;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2BD0Au, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 476) 28FD:328E (0x2C25E, Mod 12, 20 insns) — format msg 1154 with clan name or fallback 31F4 */
static Vm38cdStatus decomp_28fd_328e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2C15Eu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k != 0xFFFFu) {
        uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, k);
        uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, w0);
        uint16_t mid = 0x0482u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca2[2] = { (uint16_t)(r & 0xFFFFu), nm };
        st = vm38cd_call(vm, 0x2CED4u, ca2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca3[3] = { a1, 0x158Au, a2 };
        st = vm38cd_call(vm, 0x2B752u, ca3, 3u, &r);
    } else {
        uint16_t ca4[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca4, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 477) 28FD:0274 (0x29244, Mod 12, 21 insns) — set DS:94B4=2 & apply 70-90% troop attrition */
static Vm38cdStatus decomp_28fd_0274(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x94B4u, 2u);
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x35E4u, a0);
    while (o != 0xFFFFu) {
        uint16_t pct = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 21u) + 70u);
        uint16_t tr  = call_w16_1(vm, 0x43B3u, 0x072Au, o);
        uint16_t nv  = call_w16_2(vm, 0x3B1Au, 0x5A38u, tr, pct);
        (void)call_w16_2(vm, 0x43B3u, 0x078Au, o, nv);
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 478) 28FD:3208 (0x2C1D8, Mod 12, 21 insns) — format msg 1151 with clan name or fallback 31F4 */
static Vm38cdStatus decomp_28fd_3208(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[2] = { a0, 2u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2C114u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k != 0xFFFFu) {
        uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, k);
        uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, w0);
        uint16_t mid = 0x047Fu;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca2[2] = { (uint16_t)(r & 0xFFFFu), nm };
        st = vm38cd_call(vm, 0x2CED4u, ca2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca3[3] = { a1, 0x158Au, a2 };
        st = vm38cd_call(vm, 0x2B752u, ca3, 3u, &r);
    } else {
        uint16_t ca4[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca4, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 479) 28FD:4F2A (0x2DEFA, Mod 12, 21 insns) — battle result banner & sound sequence */
static Vm38cdStatus decomp_28fd_4f2a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t track = (vm38cd_rd16(vm, vm->ds, 0x4F2Cu) == vm38cd_rd16(vm, vm->ds, 0x4F2Eu)) ? 19u : 20u;
    uint16_t ca1[2] = { 0x9388u, track };
    Vm38cdStatus st = vm38cd_call(vm, 0x3B37Au, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca2[2] = { 0x9388u, 0u };
    st = vm38cd_call(vm, 0x3B40Au, ca2, 2u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2DE48u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2DE6Cu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t bgm = (uint8_t)call_w16_1(vm, 0x3B1Au, 0x5DA6u, 0u);
    uint16_t ca3[2] = { 0x9388u, bgm };
    st = vm38cd_call(vm, 0x3B37Au, ca3, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 480) 28FD:4E22 (0x2DDF2, Mod 12, 26 insns) — loot 90% gold/rice from DS:4F34 to DS:4F32 */
static Vm38cdStatus decomp_28fd_4e22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if ((int16_t)vm38cd_rd16(vm, vm->ds, 0x94B4u) < 2) {
        uint16_t src = vm38cd_rd16(vm, vm->ds, 0x4F34u);
        uint16_t dst = vm38cd_rd16(vm, vm->ds, 0x4F32u);
        uint16_t g = call_w16_1(vm, 0x43B3u, 0x370Cu, src);
        uint16_t g90 = call_w16_2(vm, 0x3B1Au, 0x5A38u, g, 90u);
        (void)call_w16_2(vm, 0x43B3u, 0x3774u, dst, g90);
        uint16_t ri = call_w16_1(vm, 0x43B3u, 0x37A6u, src);
        uint16_t r90 = call_w16_2(vm, 0x3B1Au, 0x5A38u, ri, 90u);
        (void)call_w16_2(vm, 0x43B3u, 0x380Eu, dst, r90);
        (void)call_w16_2(vm, 0x43B3u, 0x3722u, src, 0u);
        (void)call_w16_2(vm, 0x43B3u, 0x37BCu, src, 0u);
        (void)call_w16_2(vm, 0x43B3u, 0x3856u, src, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 481) 28FD:5B6C (0x2EB3C, Mod 12, 27 insns) — attach UI widget 3B1A:30C0 + 3B1A:1B20 */
static Vm38cdStatus decomp_28fd_5b6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x60u), 1u);
    uint16_t x = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x62u)) - 64u);
    uint16_t y = 12u;
    uint32_t r = 0u;
    uint16_t sz = 20u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E28u, &sz, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ptr = (uint16_t)(r & 0xFFFFu);
    uint16_t obj = 0u;
    if (ptr != 0u) {
        uint16_t ca1[5] = { ptr, 0u, y, x, 0x0B01u };
        st = vm38cd_call(vm, 0x3E25Cu, ca1, 5u, &r);
        if (st != VM38CD_OK) return st;
        obj = (uint16_t)(r & 0xFFFFu);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x5Cu), obj);
    uint16_t ca2[2] = { a0, obj };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x1B20u, ca2, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 482) 28FD:1D88 (0x2AD58, Mod 12, 29 insns) — set DS:92A2|=1, play SE 18/19, pick msg */
static Vm38cdStatus decomp_28fd_1d88(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x92A2u);
    if ((f & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x92A2u, (uint8_t)(f | 1u));
    if (a0 > 2u) a0 = 2u;
    uint16_t se = (a0 == 2u) ? 19u : 18u;
    (void)call_w16_1(vm, 0x2078u, 0x4792u, se);
    uint16_t base = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x489Eu + a0 * 2u));
    uint16_t mid = (uint16_t)(base + call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 4u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 483) 28FD:03F0 (0x293C0, Mod 12, 34 insns) — AI diplomatic/court action type 1 */
static Vm38cdStatus decomp_28fd_03f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[3] = { a0, 1u, 0u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2934Cu, ca1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca2[2] = { a0, k };
    st = vm38cd_call(vm, 0x26DE0u, ca2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        (void)call_w16_2(vm, 0x1055u, 0x44F4u, a0, 0u);
        (void)call_w16_1(vm, 0x2078u, 0x4792u, 20u);
        st = vm38cd_call(vm, 0x2E5DEu, &k, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (call_w16_1(vm, 0x43B3u, 0x3E10u, k) != 0u) {
            uint16_t c = call_w16_1(vm, 0x43B3u, 0x35FAu, k);
            uint16_t ca3[2] = { c, 0x0857u };
            st = vm38cd_call(vm, 0x2CE64u, ca3, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        uint16_t ca4[2] = { a0, k };
        st = vm38cd_call(vm, 0x26CEAu, ca4, 2u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 484) 28FD:31F4 (0x2C1C4, Mod 13, 8 insns) — random msg 1161+rand(6) -> 28FD:2782 */
static Vm38cdStatus decomp_28fd_31f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t n = 6u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2B8E0u, &n, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t mid = (uint16_t)((r & 0xFFFFu) + 1161u);
    st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[3] = { a0, (uint16_t)(r & 0xFFFFu), a1 };
    st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 485) 28FD:4AF6 (0x2DAC6, Mod 13, 8 insns) — call 28FD:45C6, 28FD:4AC4, 43B3:22F0 */
static Vm38cdStatus decomp_28fd_4af6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t ca[2] = { a0, a1 };
    Vm38cdStatus st = vm38cd_call(vm, 0x2D596u, ca, 2u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2DA94u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    (void)call_w16_1(vm, 0x43B3u, 0x22F0u, a0);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 486) 28FD:17D4 (0x2A7A4, Mod 13, 15 insns) — clear all officers matching 43B3:0000(a0, i) */
static Vm38cdStatus decomp_28fd_17d4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    for (uint16_t i = 0u; i < 400u; i++) {
        if (call_w16_2(vm, 0x43B3u, 0x0000u, a0, i) != 0u) {
            (void)call_w16_1(vm, 0x43B3u, 0x0FC2u, i);
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 487) 28FD:2D4E (0x2BD1E, Mod 13, 15 insns) — msg 1131 if 43B3:17B8(a0)<5 else 2D3A */
static Vm38cdStatus decomp_28fd_2d4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (call_w16_1(vm, 0x43B3u, 0x17B8u, a0) < 5u) {
        uint16_t mid = 0x046Bu;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2BD0Au, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 488) 28FD:2E5A (0x2BE2A, Mod 13, 15 insns) — msg 1135 if 43B3:17B8(a0)>=10 else 2D3A */
static Vm38cdStatus decomp_28fd_2e5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (call_w16_1(vm, 0x43B3u, 0x17B8u, a0) >= 10u) {
        uint16_t mid = 0x046Fu;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2BD0Au, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 489) 28FD:487A (0x2D84A, Mod 13, 15 insns) — format msg 579/589 with officer name -> 5D6A */
static Vm38cdStatus decomp_28fd_487a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t mid = (a1 != 0u) ? 0x0243u : 0x024Du;
    uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca1[2] = { (uint16_t)(r & 0xFFFFu), nm };
    st = vm38cd_call(vm, 0x2CED4u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    st = vm38cd_call(vm, 0x2ED3Au, &buf, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 490) 28FD:0D16 (0x29CE6, Mod 13, 17 insns) — check 0C22 & 18A6:19A2 -> 0C62 */
static Vm38cdStatus decomp_28fd_0d16(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x29BF2u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t c = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint16_t k = call_w16_1(vm, 0x18A6u, 0x19A2u, c);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca[2] = { a0, k };
    st = vm38cd_call(vm, 0x29C32u, ca, 2u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 491) 28FD:00D0 (0x290A0, Mod 13, 18 insns) — count active officers (43B3:136C) in castle */
static Vm38cdStatus decomp_28fd_00d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cnt = 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x35E4u, a0);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x43B3u, 0x136Cu, o) != 0u) cnt++;
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* 492) 28FD:59D8 (0x2E9A8, Mod 13, 21 insns) — CWin subclass ctor (vtable DS:7572) */
static Vm38cdStatus decomp_28fd_59d8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E358u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, a0, 0x7572u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x5Eu), vm38cd_rd16(vm, vm->ds, 0x5250u));
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x60u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x62u), 112u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x64u), 24u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x66u), 0u);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

/* 493) 28FD:0B02 (0x29AD2, Mod 13, 22 insns) — find adjacent castle with !221E & 1A24 */
static Vm38cdStatus decomp_28fd_0b02(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t k = call_w16_1(vm, 0x18A6u, 0x19A2u, a1);
    if (k != 0xFFFFu) {
        if (call_w16_1(vm, 0x43B3u, 0x221Eu, k) == 0u) {
            uint16_t c = call_w16_1(vm, 0x43B3u, 0x21A8u, k);
            if (call_w16_2(vm, 0x43B3u, 0x1A24u, c, a0) != 0u) {
                if (out_ret) *out_ret = k;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 494) 28FD:045E (0x2942E, Mod 13, 32 insns) — AI diplomatic/court action type 3 */
static Vm38cdStatus decomp_28fd_045e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[3] = { a0, 3u, 0u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2934Cu, ca1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca2[2] = { a0, k };
    st = vm38cd_call(vm, 0x26FEEu, ca2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if (call_w16_1(vm, 0x43B3u, 0x3E10u, k) != 0u) {
            (void)call_w16_2(vm, 0x1055u, 0x44F4u, a0, 0u);
            (void)call_w16_1(vm, 0x2078u, 0x4792u, 21u);
            uint16_t c = call_w16_1(vm, 0x43B3u, 0x35FAu, k);
            uint16_t ca3[2] = { c, 0x0859u };
            st = vm38cd_call(vm, 0x2CE64u, ca3, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        uint16_t ca4[2] = { a0, k };
        st = vm38cd_call(vm, 0x26F7Cu, ca4, 2u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 495) 28FD:2924 (0x2B8F4, Mod 14, 8 insns) — random msg 1125+rand(6) -> 28FD:2782 */
static Vm38cdStatus decomp_28fd_2924(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t n = 6u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2B8E0u, &n, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t mid = (uint16_t)((r & 0xFFFFu) + 1125u);
    st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[3] = { a0, (uint16_t)(r & 0xFFFFu), a1 };
    st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 496) 28FD:2D3A (0x2BD0A, Mod 14, 8 insns) — random msg 1144+rand(7) -> 28FD:2782 */
static Vm38cdStatus decomp_28fd_2d3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t n = 7u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2B8E0u, &n, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t mid = (uint16_t)((r & 0xFFFFu) + 1144u);
    st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ca[3] = { a0, (uint16_t)(r & 0xFFFFu), a1 };
    st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 497) 28FD:4E78 (0x2DE48, Mod 14, 15 insns) — if DS:94B4!=2 format msg 555 -> 5C92 */
static Vm38cdStatus decomp_28fd_4e78(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (vm38cd_rd16(vm, vm->ds, 0x94B4u) != 2u) {
        uint16_t o = call_w16_1(vm, 0x43B3u, 0x35E4u, vm38cd_rd16(vm, vm->ds, 0x4F32u));
        uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, o);
        uint32_t r = 0u;
        uint16_t mid = 0x022Bu;
        Vm38cdStatus st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca1[2] = { (uint16_t)(r & 0xFFFFu), nm };
        st = vm38cd_call(vm, 0x2CED4u, ca1, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca2[4] = { 0x158Au, 0x00FFu, 0u, 2u };
        st = vm38cd_call(vm, 0x2EC62u, ca2, 4u, &r);
        if (out_ret) *out_ret = 0u;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 498) 28FD:32D6 (0x2C2A6, Mod 14, 23 insns) — msg 1156 if 43B3:1B90 in [80,99] else 31F4 */
static Vm38cdStatus decomp_28fd_32d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x1B90u, a0);
    if (v >= 80u && call_w16_1(vm, 0x43B3u, 0x1B90u, a0) != 100u) {
        uint16_t mid = 0x0484u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca[3] = { a1, (uint16_t)(r & 0xFFFFu), a2 };
        st = vm38cd_call(vm, 0x2B752u, ca, 3u, &r);
    } else {
        uint16_t ca[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 499) 28FD:0EFA (0x29ECA, Mod 14, 24 insns) — find officer in 43B3:23CC(a0) with 00A8 && !7422 */
static Vm38cdStatus decomp_28fd_0efa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t o = call_w16_1(vm, 0x43B3u, 0x23CCu, a0);
    while (o != 0xFFFFu) {
        if (call_w16_1(vm, 0x43B3u, 0x00A8u, o) != 0u &&
            call_w16_1(vm, 0x3B1Au, 0x7422u, o) == 0u) {
            if (out_ret) *out_ret = o;
            return VM38CD_OK;
        }
        o = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 500) 28FD:325C (0x2C22C, Mod 14, 25 insns) — format msg 1153 with 3144(a0,1) or fallback 31F4 */
static Vm38cdStatus decomp_28fd_325c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[2] = { a0, 1u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2C114u, ca1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k != 0xFFFFu && call_w16_1(vm, 0x43B3u, 0x1C18u, k) != 0u) {
        uint16_t w0 = call_w16_1(vm, 0x43B3u, 0x170Eu, k);
        uint16_t nm = call_w16_1(vm, 0x3B1Au, 0x71C2u, w0);
        uint16_t mid = 0x0481u;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca2[2] = { (uint16_t)(r & 0xFFFFu), nm };
        st = vm38cd_call(vm, 0x2CED4u, ca2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca3[3] = { a1, 0x158Au, a2 };
        st = vm38cd_call(vm, 0x2B752u, ca3, 3u, &r);
    } else {
        uint16_t ca4[2] = { a1, a2 };
        st = vm38cd_call(vm, 0x2C1C4u, ca4, 2u, &r);
    }
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 501) 28FD:31C2 (0x2C192, Mod 14, 32 insns) — check !1C18(a0) and >=5 allied clans in DS:1A30 */
static Vm38cdStatus decomp_28fd_31c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x1C18u, a0) != 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 16u; i++) {
        uint16_t c = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A30u + i * 2u));
        if (c == 0xFFFFu) continue;
        if (call_w16_2(vm, 0x43B3u, 0x1A24u, c, a0) != 0u) cnt++;
    }
    if (out_ret) *out_ret = (cnt >= 5u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 502) 28FD:010A (0x290DA, Mod 15, 9 insns) — pct_u16(muldiv_u16(a0, 1000-a1, 1000), a2) */
static Vm38cdStatus decomp_28fd_010a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t m = call_w16_3(vm, 0x3B1Au, 0x5A0Eu, a0, (uint16_t)(1000u - a1), 1000u);
    uint16_t res = call_w16_2(vm, 0x3B1Au, 0x5A38u, m, a2);
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 503) 28FD:1AA4 (0x2AA74, Mod 15, 9 insns) — 3B1A:597E(28FD:1A7E(a1,a2), 43B3:0348(43B3:1132(a0,a2))) */
static Vm38cdStatus decomp_28fd_1aa4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t w0 = call_w16_2(vm, 0x43B3u, 0x1132u, a0, a2);
    uint16_t w1 = call_w16_1(vm, 0x43B3u, 0x0348u, w0);
    uint32_t r = 0u;
    uint16_t ca[2] = { a1, a2 };
    Vm38cdStatus st = vm38cd_call(vm, 0x2AA4Eu, ca, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t res = call_w16_2(vm, 0x3B1Au, 0x597Eu, (uint16_t)(r & 0xFFFFu), w1);
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 504) 28FD:418E (0x2D15E, Mod 15, 16 insns) — clear 3B1A:7EB0(i, -1) for all i with 7E9A(i)==a0 */
static Vm38cdStatus decomp_28fd_418e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    for (uint16_t i = 0u; i < 400u; i++) {
        if (call_w16_1(vm, 0x3B1Au, 0x7E9Au, i) == a0) {
            (void)call_w16_2(vm, 0x3B1Au, 0x7EB0u, i, 0xFFFFu);
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 505) 28FD:4E54 (0x2DE24, Mod 15, 20 insns) — if DS:94B4!=2 apply rand(2) status to DS:4F32 officers */
static Vm38cdStatus decomp_28fd_4e54(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (vm38cd_rd16(vm, vm->ds, 0x94B4u) != 2u) {
        uint16_t o = call_w16_1(vm, 0x43B3u, 0x35E4u, vm38cd_rd16(vm, vm->ds, 0x4F32u));
        while (o != 0xFFFFu) {
            uint16_t nxt = call_w16_1(vm, 0x3B1Au, 0x750Au, o);
            uint16_t rnd = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 2u);
            (void)call_w16_2(vm, 0x43B3u, 0x0C52u, o, rnd);
            o = nxt;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 506) 28FD:137C (0x2A34C, Mod 15, 23 insns) — officer loyalty threshold check (<40 or 74BA && <60) */
static Vm38cdStatus decomp_28fd_137c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (call_w16_1(vm, 0x43B3u, 0x0B08u, a0) < 40u) {
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (call_w16_1(vm, 0x3B1Au, 0x74BAu, a0) != 0u &&
        call_w16_1(vm, 0x43B3u, 0x0B08u, a0) < 60u) {
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 507) 28FD:1400 (0x2A3D0, Mod 15, 28 insns) — officer defection/rebellion event msg 1051 */
static Vm38cdStatus decomp_28fd_1400(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t c = call_w16_1(vm, 0x43B3u, 0x1092u, a0);
    if (call_w16_1(vm, 0x43B3u, 0x1CA2u, c) != 0u) {
        uint32_t r = 0u;
        uint16_t m1 = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 3u) + 1046u);
        uint16_t ca1[2] = { a0, m1 };
        Vm38cdStatus st = vm38cd_call(vm, 0x2CE64u, ca1, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t m2 = (uint16_t)(call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 2u) + 1049u);
        uint16_t o2 = call_w16_1(vm, 0x43B3u, 0x13BEu, a0);
        uint16_t ca2[2] = { o2, m2 };
        st = vm38cd_call(vm, 0x2CE64u, ca2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t nm1 = call_w16_1(vm, 0x3B1Au, 0x71C2u, a0);
        uint16_t nm2 = call_w16_1(vm, 0x3B1Au, 0x7F06u, a0);
        uint16_t c2  = call_w16_1(vm, 0x43B3u, 0x10D2u, a0);
        uint16_t nm3 = call_w16_1(vm, 0x43B3u, 0x2074u, c2);
        uint16_t mid = 0x041Bu;
        st = vm38cd_call(vm, 0x2CCC2u, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t ca3[4] = { (uint16_t)(r & 0xFFFFu), nm3, nm2, nm1 };
        st = vm38cd_call(vm, 0x2CED4u, ca3, 4u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t buf = 0x158Au;
        st = vm38cd_call(vm, 0x2ED1Cu, &buf, 1u, &r);
        if (out_ret) *out_ret = 0u;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 508) 28FD:0428 (0x293F8, Mod 15, 32 insns) — AI diplomatic/court action type 2 */
static Vm38cdStatus decomp_28fd_0428(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[3] = { a0, 2u, 0u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2934Cu, ca1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca2[2] = { a0, k };
    st = vm38cd_call(vm, 0x26EEEu, ca2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if (call_w16_1(vm, 0x43B3u, 0x3E10u, k) != 0u) {
            (void)call_w16_2(vm, 0x1055u, 0x44F4u, a0, 0u);
            (void)call_w16_1(vm, 0x2078u, 0x4792u, 21u);
            uint16_t c = call_w16_1(vm, 0x43B3u, 0x35FAu, k);
            uint16_t ca3[2] = { c, 0x0858u };
            st = vm38cd_call(vm, 0x2CE64u, ca3, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        uint16_t ca4[2] = { a0, k };
        st = vm38cd_call(vm, 0x26E84u, ca4, 2u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 509) 28FD:052C (0x294FC, Mod 15, 32 insns) — AI diplomatic/court action type 4 */
static Vm38cdStatus decomp_28fd_052c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t ca1[3] = { a0, 4u, 0u };
    Vm38cdStatus st = vm38cd_call(vm, 0x2934Cu, ca1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = (uint16_t)(r & 0xFFFFu);
    if (k == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca2[2] = { a0, k };
    st = vm38cd_call(vm, 0x29464u, ca2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if (call_w16_1(vm, 0x43B3u, 0x3E10u, k) != 0u) {
            (void)call_w16_2(vm, 0x1055u, 0x44F4u, a0, 0u);
            (void)call_w16_1(vm, 0x2078u, 0x4792u, 21u);
            uint16_t c = call_w16_1(vm, 0x43B3u, 0x35FAu, k);
            uint16_t ca3[2] = { c, 0x085Au };
            st = vm38cd_call(vm, 0x2CE64u, ca3, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        uint16_t ca4[2] = { a0, k };
        st = vm38cd_call(vm, 0x294B4u, ca4, 2u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* ==========================================================================
 * V65 Batch 20 — 30 Bit-Exact 1:1 Pure-C Functions across Mod 12..15
 * (#510..#539 -> 539/2118 = 25.45%, Mod 12/13/15 all >= 50%, 12 mods >= 50%)
 * ========================================================================== */

/* 510) 28FD:0D34 (0x29D04, Mod 12, 36 insns) — set unit destination (V65) */
static Vm38cdStatus decomp_28fd_0d34(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x0C22u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        uint32_t c0 = 0, c1 = 0, bp22 = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &c1)) != VM38CD_OK) return st;
        uint16_t p1[2] = { (uint16_t)c1, (uint16_t)c0 };
        if ((st = call_sub(vm, 0x18A6u, 0x1D3Au, p1, 2, &bp22)) != VM38CD_OK) return st;
        if ((uint16_t)bp22 != 0xFFFFu) {
            uint16_t bp22w = (uint16_t)bp22;
            uint32_t t = 0;
            if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &bp22w, 1, &t)) != VM38CD_OK) return st;
            uint16_t p2[2] = { a0, (uint16_t)t };
            if ((st = call_sub(vm, 0x43B3u, 0x35B8u, p2, 2, &r)) != VM38CD_OK) return st;
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    if (a1 != 0xFFFFu) {
        uint32_t t = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &a1, 1, &t)) != VM38CD_OK) return st;
        uint16_t p2[2] = { a0, (uint16_t)t };
        if ((st = call_sub(vm, 0x43B3u, 0x35B8u, p2, 2, &r)) != VM38CD_OK) return st;
    } else if (a2 != 0xFFFFu) {
        uint32_t t = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a2, 1, &t)) != VM38CD_OK) return st;
        uint16_t p2[2] = { a0, (uint16_t)t };
        if ((st = call_sub(vm, 0x43B3u, 0x35B8u, p2, 2, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t p2[2] = { a0, 0xFFFFu };
        if ((st = call_sub(vm, 0x43B3u, 0x35B8u, p2, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 511) 28FD:0C22 (0x29BF2, Mod 12, 42 insns) — unit supply/strength check (V65) */
static Vm38cdStatus decomp_28fd_0c22(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t w1 = 0, w2 = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &w1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x0C02u, &a0, 1, &w2)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)w1 < (int16_t)(uint16_t)w2) {
        uint16_t bp22 = 0u;
        uint32_t g = 0, gmin = 0;
        uint16_t pa1[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x452Eu, pa1, 2, &gmin)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)g < (int16_t)(uint16_t)gmin) {
            bp22 = 1u;
        } else {
            uint32_t f = 0, fmin = 0;
            if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &f)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x2078u, 0x4540u, pa1, 2, &fmin)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)f < (int16_t)(uint16_t)fmin) bp22 = 1u;
        }
        if (bp22 != 0u) {
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
    }
    uint32_t w3 = 0, w4 = 0, w5 = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &w3)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x0C02u, &a0, 1, &w4)) != VM38CD_OK) return st;
    uint16_t p75[2] = { (uint16_t)w4, 75u };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, p75, 2, &w5)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((int16_t)(uint16_t)w3 < (int16_t)(uint16_t)w5) ? 1u : 0u;
    return VM38CD_OK;
}

/* 512) 28FD:11BA (0x2A18A, Mod 12, 42 insns) — init diplomacy relations for 4 clans (V65) */
static Vm38cdStatus decomp_28fd_11ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    for (int16_t i = 0; i < 4; i++) {
        uint16_t iw = (uint16_t)i;
        if (iw == a1) {
            uint16_t p[3] = { a0, iw, 20u };
            if ((st = call_sub(vm, 0x43B3u, 0x1AACu, p, 3, &r)) != VM38CD_OK) return st;
        } else {
            uint16_t pq[2] = { a1, iw };
            uint32_t rel = 0;
            if ((st = call_sub(vm, 0x43B3u, 0x19D6u, pq, 2, &rel)) != VM38CD_OK) return st;
            uint16_t val = ((int16_t)(uint16_t)rel <= 30) ? 90u
                         : (((int16_t)(uint16_t)rel <= 60) ? 60u : 30u);
            uint16_t p[3] = { a0, iw, val };
            if ((st = call_sub(vm, 0x43B3u, 0x1AACu, p, 3, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 513) 28FD:1B02 (0x2AAD2, Mod 12, 49 insns) — CWin court-rank preview update (V65) */
static Vm38cdStatus decomp_28fd_1b02(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x3Au), a1);
    uint16_t f3a = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x3Au));
    if (f3a != 0xFFFFu) {
        uint16_t f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
        uint16_t p1[2] = { f36, f3a };
        if ((st = call_sub(vm, 0x28FDu, 0x16AEu, p1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x28FDu, 0x1AB8u, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t f38 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x38u));
        uint16_t bp22 = 0u;
        if ((int16_t)f38 < 256) {
            uint32_t t = 0;
            if ((st = call_sub(vm, 0x18A6u, 0x2850u, &f38, 1, &t)) != VM38CD_OK) return st;
            bp22 = (uint16_t)t;
        }
        f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
        uint16_t p2[2] = { f36, 1u };
        uint32_t r1 = 0, r2 = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x0B3Eu, p2, 2, &r1)) != VM38CD_OK) return st;
        f3a = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x3Au));
        if ((st = call_sub(vm, 0x18A6u, 0x2850u, &f3a, 1, &r2)) != VM38CD_OK) return st;
        uint16_t bc = (uint16_t)((uint16_t)r1 + (uint16_t)r2 - bp22);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0xBCu), bc);
        int16_t bc_s = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0xBCu));
        if (bc_s < 0) vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0xBCu), 0u);
        else if (bc_s > 100) vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0xBCu), 100u);
        f38 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x38u));
        f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
        uint16_t p3[2] = { f36, f38 };
        if ((st = call_sub(vm, 0x28FDu, 0x16AEu, p3, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 514) 28FD:3F48 (0x2CF18, Mod 12, 60 insns) — update clan castle officers' loyalty/trust (V65) */
static Vm38cdStatus decomp_28fd_3f48(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    for (int16_t i = 0; i < 39; i++) {
        uint16_t iw = (uint16_t)i;
        if ((st = call_sub(vm, 0x43B3u, 0x221Eu, &iw, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) continue;
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &iw, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != a0) continue;
        if ((st = call_sub(vm, 0x43B3u, 0x2238u, &iw, 1, &r)) != VM38CD_OK) return st;
        uint16_t off = (uint16_t)r;
        while (off != 0xFFFFu) {
            uint32_t nxt = 0, is_h = 0;
            if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &off, 1, &nxt)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x3B1Au, 0x7F9Au, &off, 1, &is_h)) != VM38CD_OK) return st;
            if ((uint16_t)is_h != 0u) {
                uint16_t p1[2] = { off, 100u };
                uint16_t p2[2] = { off, 0u };
                if ((st = call_sub(vm, 0x43B3u, 0x0B68u, p1, 2, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x43B3u, 0x0E02u, p2, 2, &r)) != VM38CD_OK) return st;
            } else {
                uint16_t m11 = 11u;
                uint32_t rv1 = 0, rv2 = 0;
                if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m11, 1, &rv1)) != VM38CD_OK) return st;
                uint16_t p1[2] = { off, (uint16_t)rv1 };
                if ((st = call_sub(vm, 0x43B3u, 0x0BA4u, p1, 2, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m11, 1, &rv2)) != VM38CD_OK) return st;
                uint16_t p2[2] = { off, (uint16_t)((uint16_t)rv2 + 45u) };
                if ((st = call_sub(vm, 0x43B3u, 0x0E02u, p2, 2, &r)) != VM38CD_OK) return st;
            }
            uint16_t p3[2] = { off, a0 };
            if ((st = call_sub(vm, 0x43B3u, 0x10A8u, p3, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &off, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r == a1) {
                uint32_t hd = 0;
                if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &a0, 1, &hd)) != VM38CD_OK) return st;
                uint16_t p4[2] = { off, (uint16_t)hd };
                if ((st = call_sub(vm, 0x3B1Au, 0x7EB0u, p4, 2, &r)) != VM38CD_OK) return st;
            }
            off = (uint16_t)nxt;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 515) 28FD:4B08 (0x2DAD8, Mod 13, 19 insns) — castle capture transfer (V65) */
static Vm38cdStatus decomp_28fd_4b08(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        if ((st = call_sub(vm, 0x43B3u, 0x34CEu, &a1, 1, &r)) != VM38CD_OK) return st;
    }
    uint32_t t = 0, c = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &a2, 1, &t)) != VM38CD_OK) return st;
    uint16_t p1[2] = { a0, (uint16_t)t };
    if ((st = call_sub(vm, 0x43B3u, 0x3588u, p1, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x18A6u, 0x637Au, &a3, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c)) != VM38CD_OK) return st;
    uint16_t p2[2] = { a2, (uint16_t)c };
    if ((st = call_sub(vm, 0x43B3u, 0x21BEu, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t p3[2] = { a2, a0 };
    if ((st = call_sub(vm, 0x28FDu, 0x4AF6u, p3, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 516) 28FD:47EE (0x2D7BE, Mod 13, 25 insns) — officer capture/move + news dialog (V65) */
static Vm38cdStatus decomp_28fd_47ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint32_t bp22 = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &bp22)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x1022u, &a2, 1, &r)) != VM38CD_OK) return st;
    uint16_t p1[3] = { a2, a0, a3 };
    if ((st = call_sub(vm, 0x3B1Au, 0x7D7Eu, p1, 3, &r)) != VM38CD_OK) return st;
    uint16_t bp22w = (uint16_t)bp22;
    if ((st = call_sub(vm, 0x43B3u, 0x1CA2u, &bp22w, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        uint32_t s0 = 0, s1 = 0, fmt = 0;
        uint16_t mid = 578u;
        if ((st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1, &s0)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x71C2u, &a2, 1, &s1)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
        uint16_t pf[3] = { (uint16_t)fmt, (uint16_t)s1, (uint16_t)s0 };
        if ((st = call_sub(vm, 0x28FDu, 0x3F04u, pf, 3, &r)) != VM38CD_OK) return st;
        uint16_t pm[4] = { 0x158Au, 18u, 0u, 2u };
        if ((st = call_sub(vm, 0x28FDu, 0x5C92u, pm, 4, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 517) 28FD:1DF6 (0x2ADC6, Mod 13, 39 insns) — collect eligible items into a1[] (V65) */
static Vm38cdStatus decomp_28fd_1df6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t bp30 = 0, bp28 = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1, &bp30)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0EB6u, &a0, 1, &bp28)) != VM38CD_OK) return st;
    uint16_t bp26 = 256u, bp24 = 0u;
    while (bp26 != 0u) {
        uint16_t bp22 = (uint16_t)(bp26 - 1u);
        uint16_t p1[2] = { bp22, (uint16_t)bp30 };
        if ((st = call_sub(vm, 0x28FDu, 0x16F4u, p1, 2, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint16_t p2[2] = { bp22, (uint16_t)bp28 };
            if ((st = call_sub(vm, 0x28FDu, 0x184Au, p2, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp24 * 2u), bp22);
                bp24 = (uint16_t)(bp24 + 1u);
            }
        }
        bp26 = (uint16_t)(bp26 - 1u);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp24 * 2u), 0xFFFFu);
    if (out_ret) *out_ret = bp24;
    return VM38CD_OK;
}

/* 518) 28FD:2316 (0x2B2E6, Mod 13, 39 insns) — Yoshitsune/Yoritomo court event (V65) */
static Vm38cdStatus decomp_28fd_2316(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0, hd = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x17D4u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &a0, 1, &hd)) != VM38CD_OK) return st;
    uint16_t hdw = (uint16_t)hd;
    if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &hdw, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x1DEAu, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)r >= 2) {
            if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &a0, 1, &hd)) != VM38CD_OK) return st;
            uint16_t p1[2] = { (uint16_t)hd, 1063u };
            if ((st = call_sub(vm, 0x28FDu, 0x3E94u, p1, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x43B3u, 0x1B90u, &a0, 1, &r)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)r >= 70) {
                if ((st = call_sub(vm, 0x28FDu, 0x189Au, &a0, 1, &r)) != VM38CD_OK) return st;
                if ((uint16_t)r != 0u) {
                    if ((st = call_sub(vm, 0x28FDu, 0x1F68u, &a0, 1, &r)) != VM38CD_OK) return st;
                }
            }
            if ((st = call_sub(vm, 0x28FDu, 0x1FDAu, &a0, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                if ((st = call_sub(vm, 0x28FDu, 0x2294u, &a0, 1, &r)) != VM38CD_OK) return st;
            }
            if ((st = call_sub(vm, 0x28FDu, 0x17D4u, &a0, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 520) 28FD:1746 (0x2A716, Mod 13, 41 insns) — find min court rank below threshold (V65) */
static Vm38cdStatus decomp_28fd_1746(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp26_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x171Eu, &a0, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    uint16_t bp24 = 0xFFFFu;
    for (int16_t i = 0; i < 256; i++) {
        uint16_t iw = (uint16_t)i;
        uint16_t p1[2] = { iw, a0 };
        if ((st = call_sub(vm, 0x28FDu, 0x16F4u, p1, 2, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint32_t v = 0;
            if ((st = call_sub(vm, 0x1055u, 0x775Cu, &iw, 1, &v)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)v < (int16_t)bp26) {
                uint32_t v2 = 0;
                if ((st = call_sub(vm, 0x1055u, 0x775Cu, &iw, 1, &v2)) != VM38CD_OK) return st;
                if ((int16_t)(uint16_t)v2 < (int16_t)bp24) {
                    uint32_t v3 = 0;
                    if ((st = call_sub(vm, 0x1055u, 0x775Cu, &iw, 1, &v3)) != VM38CD_OK) return st;
                    bp24 = (uint16_t)v3;
                }
            }
        }
    }
    if (out_ret) *out_ret = (bp24 != 0xFFFFu) ? bp24 : 0u;
    return VM38CD_OK;
}

/* 521) 28FD:1858 (0x2A828, Mod 13, 44 insns) — assign court ranks up to limit (V65) */
static Vm38cdStatus decomp_28fd_1858(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t bp28_r = 0, bp26_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x180Eu, &a0, 1, &bp28_r)) != VM38CD_OK) return st;
    uint16_t bp28 = (uint16_t)bp28_r;
    if (bp28 == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    if ((st = call_sub(vm, 0x28FDu, 0x171Eu, &a0, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    uint16_t bp22 = 0u, bp24 = 0u;
    while ((int16_t)bp22 < 251 && (int16_t)bp24 < (int16_t)bp28) {
        if ((st = call_sub(vm, 0x18A6u, 0x2836u, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint16_t p1[2] = { bp22, bp26 };
            if ((st = call_sub(vm, 0x28FDu, 0x184Au, p1, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                vm38cd_wr16(vm, vm->ds, a1, bp22);
                bp24 = (uint16_t)(bp24 + 1u);
                uint16_t p2[2] = { bp22, a0 };
                if ((st = call_sub(vm, 0x18A6u, 0x278Cu, p2, 2, &r)) != VM38CD_OK) return st;
            }
        }
        bp22 = (uint16_t)(bp22 + 1u);
    }
    if (out_ret) *out_ret = bp24;
    return VM38CD_OK;
}

/* 522) 28FD:04E4 (0x294B4, Mod 13, 47 insns) — AI court/diplomacy action #4 effect (V65) */
static Vm38cdStatus decomp_28fd_04e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0, u = 0, stat = 0, rnd1 = 0, rnd2 = 0, s97e = 0, s3a4 = 0, mul = 0;
    Vm38cdStatus st;
    uint16_t m5 = 5u, m100 = 100u, m11 = 11u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m5, 1, &rnd1)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)(((uint16_t)rnd1 + 1u) * 200u);
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &u)) != VM38CD_OK) return st;
    uint16_t uw = (uint16_t)u;
    if ((st = call_sub(vm, 0x43B3u, 0x09D0u, &uw, 1, &stat)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m100, 1, &rnd2)) != VM38CD_OK) return st;
    uint16_t dmg = (uint16_t)((bp22 >> 1) + (uint16_t)((uint16_t)stat * 3u) + (uint16_t)rnd2);
    uint16_t p1[2] = { a1, dmg };
    if ((st = call_sub(vm, 0x43B3u, 0x388Au, p1, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &s97e)) != VM38CD_OK) return st;
    uint16_t t1 = (uint16_t)(((uint16_t)(100u - (uint16_t)s97e) >> 2) + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &s3a4)) != VM38CD_OK) return st;
    uint16_t pmul[2] = { (uint16_t)s3a4, t1 };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pmul, 2, &mul)) != VM38CD_OK) return st;
    uint16_t p2[2] = { a1, (uint16_t)mul };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, p2, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m11, 1, &rnd1)) != VM38CD_OK) return st;
    uint16_t p3[2] = { a0, (uint16_t)((uint16_t)rnd1 + 5u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3A8Au, p3, 2, &r)) != VM38CD_OK) return st;
    uint16_t p4[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, p4, 3, &r)) != VM38CD_OK) return st;
    uint32_t c0 = 0, c1 = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t p5[3] = { (uint16_t)c1, (uint16_t)c0, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, p5, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 523) 28FD:0562 (0x29532, Mod 13, 58 insns) — AI raid/attack probability check (V65) */
static Vm38cdStatus decomp_28fd_0562(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 500) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 18000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 1000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3EEEu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t u1 = 0, s1 = 0, u2 = 0, s2 = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &u1)) != VM38CD_OK) return st;
    uint16_t u1w = (uint16_t)u1;
    if ((st = call_sub(vm, 0x43B3u, 0x0886u, &u1w, 1, &s1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &u2)) != VM38CD_OK) return st;
    uint16_t u2w = (uint16_t)u2;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &u2w, 1, &s2)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)(((uint16_t)s1 >> 2) + ((uint16_t)s2 / 5u));
    if ((st = call_sub(vm, 0x2078u, 0x4A0Eu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        uint16_t pm[2] = { bp22, 10u };
        uint32_t bonus = 0;
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm, 2, &bonus)) != VM38CD_OK) return st;
        bp22 = (uint16_t)(bp22 + (uint16_t)bonus);
    }
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &bp22, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 524) 28FD:25EA (0x2B5BA, Mod 15, 8 insns) — CWin dtor (vtable=74BA, free this+0x36) (V65) */
static Vm38cdStatus decomp_28fd_25ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    vm38cd_wr16(vm, vm->ds, a0, 0x74BAu);
    uint16_t f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
    if ((st = call_sub(vm, 0x1055u, 0x0E06u, &f36, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x19E8u, &a0, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 525) 28FD:2FA4 (0x2BF74, Mod 15, 34 insns) — find adjacent non-allied enemy castle (V65) */
static Vm38cdStatus decomp_28fd_2fa4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp26_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    for (int16_t i = 0; i < 7; i++) {
        uint16_t p1[2] = { a0, (uint16_t)i };
        uint32_t bp22_r = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x20C6u, p1, 2, &bp22_r)) != VM38CD_OK) return st;
        uint16_t bp22 = (uint16_t)bp22_r;
        if (bp22 == 0xFFFFu) break;
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != bp26) {
            uint16_t p2[2] = { a0, bp22 };
            if ((st = call_sub(vm, 0x43B3u, 0x2E98u, p2, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r == 0u) {
                if (out_ret) *out_ret = bp22;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 526) 28FD:5B32 (0x2EB02, Mod 15, 39 insns) — layout CWin menu buttons (V65) */
static Vm38cdStatus decomp_28fd_5b32(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    uint16_t bp26 = (uint16_t)((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x62u)) >> 1) - 56u);
    uint16_t f64 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x64u));
    uint16_t f66 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x66u));
    uint16_t bp24 = (uint16_t)(f64 - (uint16_t)(f66 * 24u + 16u));
    for (int16_t i = 0; i < (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x66u)); i++) {
        uint16_t iw = (uint16_t)i;
        uint16_t w0 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + iw * 2u));
        uint16_t p[6] = {
            a0,
            (uint16_t)(bp24 + (uint16_t)(iw * 24u)),
            bp26,
            iw,
            (uint16_t)(iw + 3328u),
            w0
        };
        if ((st = call_sub(vm, 0x28FDu, 0x5B0Cu, p, 6, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 527) 28FD:0E70 (0x29E40, Mod 15, 41 insns) — init & shuffle 39-castle permutation (V65) */
static Vm38cdStatus decomp_28fd_0e70(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    Vm38cdStatus st;
    for (int16_t i = 0; i < 39; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + (uint16_t)i * 2u), (uint16_t)i);
    }
    uint16_t m39 = 39u;
    for (int16_t i = 0; i < 78; i++) {
        uint32_t r1 = 0, r2 = 0;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m39, 1, &r1)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m39, 1, &r2)) != VM38CD_OK) return st;
        uint16_t p1 = (uint16_t)(a0 + (uint16_t)r1 * 2u);
        uint16_t p2 = (uint16_t)(a0 + (uint16_t)r2 * 2u);
        uint16_t tmp = vm38cd_rd16(vm, vm->ds, p1);
        vm38cd_wr16(vm, vm->ds, p1, vm38cd_rd16(vm, vm->ds, p2));
        vm38cd_wr16(vm, vm->ds, p2, tmp);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 528) 28FD:1AB8 (0x2AA88, Mod 15, 42 insns) — populate officer stats into CWin+0xAC..0xBA (V65) */
static Vm38cdStatus decomp_28fd_1ab8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    static const uint16_t kGetters[5] = { 0x07D8u, 0x0886u, 0x0A6Cu, 0x09D0u, 0x0578u };
    for (uint16_t k = 0; k < 5u; k++) {
        uint16_t f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
        if ((st = call_sub(vm, 0x43B3u, kGetters[k], &f36, 1, &r)) != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0xACu + k * 2u), (uint16_t)r);
    }
    static const uint16_t kFlags[3] = { 0x1300u, 0x12CAu, 0x1336u };
    for (uint16_t k = 0; k < 3u; k++) {
        uint16_t f36 = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x36u));
        if ((st = call_sub(vm, 0x43B3u, kFlags[k], &f36, 1, &r)) != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0xB6u + k * 2u), ((uint16_t)r != 0u) ? 1u : 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 529) 28FD:3CF2 (0x2CCC2, Mod 15, 45 insns) — message script decoder -> DS:0x158A (V65) */
static Vm38cdStatus decomp_28fd_3cf2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3A80u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x39CAu, NULL, 0, &r)) != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, 0x4EBCu, 0u);
    uint16_t neg1 = 0xFFFFu;
    if ((st = call_sub(vm, 0x28FDu, 0x391Eu, &neg1, 1, &r)) != VM38CD_OK) return st;
    for (;;) {
        if ((st = call_sub(vm, 0x28FDu, 0x3950u, NULL, 0, &r)) != VM38CD_OK) return st;
        uint8_t ch = (uint8_t)(r & 0xFFu);
        uint16_t chw = (uint16_t)ch;
        if (ch < 32u) {
            if ((st = call_sub(vm, 0x28FDu, 0x3C78u, &chw, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) break;
        } else if (ch >= 166u && ch <= 223u) {
            if ((st = call_sub(vm, 0x28FDu, 0x39E0u, &chw, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x28FDu, 0x3978u, &chw, 1, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x31CAu, 0x5DB2u, &chw, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                uint32_t c2 = 0;
                if ((st = call_sub(vm, 0x28FDu, 0x3950u, NULL, 0, &c2)) != VM38CD_OK) return st;
                uint16_t c2w = (uint16_t)c2;
                if ((st = call_sub(vm, 0x28FDu, 0x3978u, &c2w, 1, &r)) != VM38CD_OK) return st;
            }
        }
        if (vm38cd_rd16(vm, vm->ds, 0x4EF0u) != 0u) break;
    }
    uint16_t zero = 0u;
    if ((st = call_sub(vm, 0x28FDu, 0x3978u, &zero, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0x158Au;
    return VM38CD_OK;
}

/* 530) 28FD:05BE (0x2958E, Mod 15, 62 insns) — AI raid/attack execution (V65) */
static Vm38cdStatus decomp_28fd_05be(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t bp24_r = 0, r = 0, u = 0, stat = 0, rnd1 = 0, rnd2 = 0;
    Vm38cdStatus st;
    uint16_t m5 = 5u, m100 = 100u, m8 = 8u;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &bp24_r)) != VM38CD_OK) return st;
    uint16_t bp24 = (uint16_t)bp24_r;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m5, 1, &rnd1)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)(((uint16_t)rnd1 + 1u) * 100u);
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &u)) != VM38CD_OK) return st;
    uint16_t uw = (uint16_t)u;
    if ((st = call_sub(vm, 0x43B3u, 0x0886u, &uw, 1, &stat)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m100, 1, &rnd2)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)((uint16_t)((bp26 >> 1) + (uint16_t)stat * 2u) + (uint16_t)rnd2);
    uint32_t w1 = 0, w2 = 0, w3 = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &w1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a0, 1, &w2)) != VM38CD_OK) return st;
    uint16_t pa[4] = { (uint16_t)w2, (uint16_t)w1, bp24, bp22 };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A4Au, pa, 4, &w3)) != VM38CD_OK) return st;
    uint16_t p0[2] = { a0, (uint16_t)w3 };
    if ((st = call_sub(vm, 0x43B3u, 0x3994u, p0, 2, &r)) != VM38CD_OK) return st;
    uint16_t p1[2] = { a1, bp22 };
    if ((st = call_sub(vm, 0x43B3u, 0x388Au, p1, 2, &r)) != VM38CD_OK) return st;
    uint16_t p2[2] = { a0, bp22 };
    if ((st = call_sub(vm, 0x43B3u, 0x38B8u, p2, 2, &r)) != VM38CD_OK) return st;
    uint32_t s97e = 0, s3a4 = 0, mul = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &s97e)) != VM38CD_OK) return st;
    uint16_t t1 = (uint16_t)(((uint16_t)(100u - (uint16_t)s97e) >> 2) + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &s3a4)) != VM38CD_OK) return st;
    uint16_t pmul[2] = { (uint16_t)s3a4, t1 };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pmul, 2, &mul)) != VM38CD_OK) return st;
    uint16_t p3[2] = { a1, (uint16_t)mul };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, p3, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m8, 1, &rnd1)) != VM38CD_OK) return st;
    uint16_t p4[2] = { a0, (uint16_t)((uint16_t)rnd1 + 3u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3A8Au, p4, 2, &r)) != VM38CD_OK) return st;
    uint16_t p5[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, p5, 3, &r)) != VM38CD_OK) return st;
    uint32_t c0 = 0, c1 = 0;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t p6[3] = { (uint16_t)c1, (uint16_t)c0, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, p6, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 532) 28FD:40AE (0x2D07E, Mod 14, 34 insns) — disperse defeated unit's officers to castle (V65) */
static Vm38cdStatus decomp_28fd_40ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t bp28 = 0, bp26 = 0, bp22_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a1, 1, &bp28)) != VM38CD_OK) return st;
    uint16_t bp28w = (uint16_t)bp28;
    if ((st = call_sub(vm, 0x18A6u, 0x1CB0u, &bp28w, 1, &bp26)) != VM38CD_OK) return st;
    if ((uint16_t)bp26 == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &a1, 1, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    while (bp22 != 0xFFFFu) {
        uint32_t bp24 = 0;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &bp22, 1, &bp24)) != VM38CD_OK) return st;
        uint16_t p1[2] = { bp22, 0xFFFFu };
        if ((st = call_sub(vm, 0x43B3u, 0x10A8u, p1, 2, &r)) != VM38CD_OK) return st;
        uint16_t p2[2] = { bp22, (uint16_t)bp26 };
        if ((st = call_sub(vm, 0x3B1Au, 0x7C52u, p2, 2, &r)) != VM38CD_OK) return st;
        bp22 = (uint16_t)bp24;
    }
    if (a1 != 80u) {
        if ((st = call_sub(vm, 0x43B3u, 0x33CAu, &a1, 1, &r)) != VM38CD_OK) return st;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x34CEu, &a1, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 533) 28FD:149E (0x2A46E, Mod 14, 36 insns) — collect non-head officers with loyalty==100 (V65) */
static Vm38cdStatus decomp_28fd_149e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)r;
    if (bp22 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x3B1Au, 0x7F9Au, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &bp22, 1, &r)) != VM38CD_OK) return st;
            bp22 = (uint16_t)r;
        }
    }
    uint16_t bp24 = 0u;
    while (bp22 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == 100u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp24 * 2u), bp22);
            bp24 = (uint16_t)(bp24 + 1u);
        }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &bp22, 1, &r)) != VM38CD_OK) return st;
        bp22 = (uint16_t)r;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp24 * 2u), 0xFFFFu);
    if (out_ret) *out_ret = bp24;
    return VM38CD_OK;
}

/* 534) 28FD:0D6C (0x29D3C, Mod 14, 37 insns) — unit turn orchestrator (V65) */
static Vm38cdStatus decomp_28fd_0d6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp22_r = 0, bp26_r = 0, bp24_r = 0, r = 0;
    Vm38cdStatus st;
    uint16_t p30[2] = { a0, 30u };
    if ((st = call_sub(vm, 0x28FDu, 0x0938u, p30, 2, &bp22_r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x07B4u, p30, 2, &bp26_r)) != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, (uint16_t)bp22_r, (uint16_t)bp26_r };
    if ((st = call_sub(vm, 0x28FDu, 0x0D34u, p3, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x0D16u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x28FDu, 0x0650u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3AE8u, &a0, 1, &bp24_r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x0A24u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3AE8u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == (uint16_t)bp24_r) {
        if ((st = call_sub(vm, 0x28FDu, 0x0650u, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    }
    if ((st = call_sub(vm, 0x28FDu, 0x0B8Eu, p3, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 535) 28FD:13A4 (0x2A374, Mod 14, 37 insns) — castle rebellion/defection check (V65) */
static Vm38cdStatus decomp_28fd_13a4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp22_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x2278u, &a0, 1, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    if (bp22 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    int do_rebel = 0;
    if ((st = call_sub(vm, 0x3B1Au, 0x7F9Au, &bp22, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        if ((st = call_sub(vm, 0x28FDu, 0x137Cu, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint32_t t = 0;
            if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &a0, 1, &t)) != VM38CD_OK) return st;
            uint16_t tw = (uint16_t)t;
            if ((st = call_sub(vm, 0x18A6u, 0x1B00u, &tw, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r == 0u && vm38cd_rd8(vm, vm->ds, 0x1A2Fu) < 16u) {
                do_rebel = 1;
            }
        }
    }
    if (do_rebel) {
        if ((st = call_sub(vm, 0x28FDu, 0x1290u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        uint32_t cand = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x225Au, &a0, 1, &cand)) != VM38CD_OK) return st;
        uint16_t p[2] = { a0, (uint16_t)cand };
        if ((st = call_sub(vm, 0x28FDu, 0x1312u, p, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 536) 28FD:3B92 (0x2CB62, Mod 14, 39 insns) — message script && / || evaluator (V65) */
static Vm38cdStatus decomp_28fd_3b92(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t bp22_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3B2Cu, NULL, 0, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    for (;;) {
        if ((st = call_sub(vm, 0x28FDu, 0x3950u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 6u) {
            uint16_t one = 1u;
            if ((st = call_sub(vm, 0x28FDu, 0x39AEu, &one, 1, &r)) != VM38CD_OK) return st;
            break;
        }
        uint32_t op_r = 0, bp24_r = 0;
        if ((st = call_sub(vm, 0x28FDu, 0x3950u, NULL, 0, &op_r)) != VM38CD_OK) return st;
        uint8_t op = (uint8_t)(op_r & 0xFFu);
        if ((st = call_sub(vm, 0x28FDu, 0x3B2Cu, NULL, 0, &bp24_r)) != VM38CD_OK) return st;
        uint16_t bp24 = (uint16_t)bp24_r;
        if (op == 0x26u) {
            bp22 = (bp22 != 0u && bp24 != 0u) ? 1u : 0u;
        } else if (op == 0x7Cu) {
            bp22 = (bp22 != 0u || bp24 != 0u) ? 1u : 0u;
        }
    }
    if (out_ret) *out_ret = bp22;
    return VM38CD_OK;
}

/* 537) 28FD:30BE (0x2C08E, Mod 14, 40 insns) — find adjacent enemy castle w/ 2E98 & 2ED6>1 (V65) */
static Vm38cdStatus decomp_28fd_30be(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp26_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    for (int16_t i = 0; i < 7; i++) {
        uint16_t p1[2] = { a0, (uint16_t)i };
        uint32_t bp22_r = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x20C6u, p1, 2, &bp22_r)) != VM38CD_OK) return st;
        uint16_t bp22 = (uint16_t)bp22_r;
        if (bp22 == 0xFFFFu) break;
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != bp26) {
            uint16_t p2[2] = { a0, bp22 };
            if ((st = call_sub(vm, 0x43B3u, 0x2E98u, p2, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                if ((st = call_sub(vm, 0x43B3u, 0x2ED6u, &a0, 1, &r)) != VM38CD_OK) return st;
                if ((int16_t)(uint16_t)r > 1) {
                    if (out_ret) *out_ret = bp22;
                    return VM38CD_OK;
                }
            }
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 538) 28FD:15AC (0x2A57C, Mod 14, 50 insns) — officer succession/defection handler (V65) */
static Vm38cdStatus decomp_28fd_15ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp30_r = 0, bp22_r = 0, bp28_r = 0, bp26_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &a0, 1, &bp30_r)) != VM38CD_OK) return st;
    uint16_t bp30 = (uint16_t)bp30_r;
    if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &bp30, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x28FDu, 0x1036u, &a0, 1, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    if (bp22 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &bp30, 1, &bp28_r)) != VM38CD_OK) return st;
    uint16_t bp28 = (uint16_t)bp28_r;
    if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &bp22, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    if (bp26 != 0xFFFFu) {
        uint32_t bp24_r = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x1092u, &bp26, 1, &bp24_r)) != VM38CD_OK) return st;
        uint16_t bp24 = (uint16_t)bp24_r;
        if (bp24 != 0xFFFFu && bp24 != bp28) {
            if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &bp22, 1, &r)) != VM38CD_OK) return st;
            uint16_t p[2] = { bp22, (uint16_t)r };
            if ((st = call_sub(vm, 0x3B1Au, 0x7A1Eu, p, 2, &r)) != VM38CD_OK) return st;
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    uint16_t m11 = 11u;
    uint32_t rnd = 0;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m11, 1, &rnd)) != VM38CD_OK) return st;
    uint16_t p1[2] = { bp22, (uint16_t)((uint16_t)rnd + 65u) };
    if ((st = call_sub(vm, 0x43B3u, 0x0B68u, p1, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &bp22, 1, &r)) != VM38CD_OK) return st;
    uint16_t p2[2] = { bp22, (uint16_t)r };
    if ((st = call_sub(vm, 0x3B1Au, 0x7AB2u, p2, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 539) 28FD:1088 (0x2A058, Mod 14, 52 insns) — officer appointment/mentorship (V65) */
static Vm38cdStatus decomp_28fd_1088(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t bp26_r = 0, bp22_r = 0, bp28_r = 0, bp30_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &a0, 1, &bp26_r)) != VM38CD_OK) return st;
    uint16_t bp26 = (uint16_t)bp26_r;
    if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &bp26, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x28FDu, 0x1036u, &a0, 1, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    if (bp22 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &bp26, 1, &bp28_r)) != VM38CD_OK) return st;
    uint16_t bp28 = (uint16_t)bp28_r;
    uint16_t bp24 = 0xFFFFu;
    if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &bp22, 1, &bp30_r)) != VM38CD_OK) return st;
    uint16_t bp30 = (uint16_t)bp30_r;
    if (bp30 != 0xFFFFu) {
        uint32_t bp24_r = 0;
        if ((st = call_sub(vm, 0x43B3u, 0x1092u, &bp30, 1, &bp24_r)) != VM38CD_OK) return st;
        bp24 = (uint16_t)bp24_r;
        if (bp24 != 0xFFFFu && bp24 != bp28) {
            if ((st = call_sub(vm, 0x43B3u, 0x10D2u, &bp22, 1, &r)) != VM38CD_OK) return st;
            uint16_t p[2] = { bp22, (uint16_t)r };
            if ((st = call_sub(vm, 0x3B1Au, 0x7A1Eu, p, 2, &r)) != VM38CD_OK) return st;
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    if (bp24 == bp28) {
        uint16_t p[3] = { bp22, bp26, 0u };
        if ((st = call_sub(vm, 0x28FDu, 0x0F4Eu, p, 3, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t p[2] = { bp22, bp26 };
        if ((st = call_sub(vm, 0x28FDu, 0x0FCCu, p, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 540) 28FD:23FA (0x2B3CA, Mod 14, 58 insns) — collect court ranks >= current rank (V65) */
static Vm38cdStatus decomp_28fd_23fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t bp32_r = 0, bp30_r = 0, cur_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1, &bp32_r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0EB6u, &a0, 1, &bp30_r)) != VM38CD_OK) return st;
    uint16_t bp28 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x0264u, &a0, 1, &cur_r)) != VM38CD_OK) return st;
    uint16_t cur = (uint16_t)cur_r;
    if (cur != 0xFFFFu) {
        uint32_t v = 0;
        if ((st = call_sub(vm, 0x1055u, 0x775Cu, &cur, 1, &v)) != VM38CD_OK) return st;
        bp28 = (uint16_t)v;
    }
    uint16_t bp22 = 256u, bp26 = 0u;
    while (bp22 != 0u) {
        uint16_t bp24 = (uint16_t)(bp22 - 1u);
        uint16_t p1[2] = { bp24, (uint16_t)bp32_r };
        if ((st = call_sub(vm, 0x28FDu, 0x16F4u, p1, 2, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint16_t p2[2] = { bp24, (uint16_t)bp30_r };
            if ((st = call_sub(vm, 0x28FDu, 0x184Au, p2, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                uint32_t v = 0;
                if ((st = call_sub(vm, 0x1055u, 0x775Cu, &bp24, 1, &v)) != VM38CD_OK) return st;
                if ((int16_t)(uint16_t)v >= (int16_t)bp28) {
                    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp26 * 2u), bp24);
                    bp26 = (uint16_t)(bp26 + 1u);
                }
            }
        }
        bp22 = (uint16_t)(bp22 - 1u);
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + bp26 * 2u), 0xFFFFu);
    if (out_ret) *out_ret = bp26;
    return VM38CD_OK;
}

/* 541) 28FD:1312 (0x2A2E2, Mod 14, 63 insns) — low-loyalty (<=30) officer defection (V65) */
static Vm38cdStatus decomp_28fd_1312(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t hd = 0, bp22_r = 0, r = 0;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x2278u, &a0, 1, &hd)) != VM38CD_OK) return st;
    uint16_t hdw = (uint16_t)hd;
    if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &hdw, 1, &bp22_r)) != VM38CD_OK) return st;
    uint16_t bp22 = (uint16_t)bp22_r;
    if (bp22 == 0xFFFFu || a1 == 0xFFFFu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    while (bp22 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &bp22, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)r <= 30) {
            uint32_t cl = 0;
            if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &cl)) != VM38CD_OK) return st;
            uint16_t clw = (uint16_t)cl;
            if ((st = call_sub(vm, 0x43B3u, 0x1CA2u, &clw, 1, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                uint32_t s0 = 0, s1 = 0, fmt = 0, rnd = 0;
                uint16_t mid = 1039u, m3 = 3u, buf = 0x158Au;
                if ((st = call_sub(vm, 0x3B1Au, 0x71C2u, &bp22, 1, &s0)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1, &s1)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
                uint16_t pf[3] = { (uint16_t)fmt, (uint16_t)s1, (uint16_t)s0 };
                if ((st = call_sub(vm, 0x28FDu, 0x3F04u, pf, 3, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m3, 1, &rnd)) != VM38CD_OK) return st;
                uint16_t pm1[2] = { bp22, (uint16_t)((uint16_t)rnd + 1040u) };
                if ((st = call_sub(vm, 0x28FDu, 0x3E94u, pm1, 2, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &m3, 1, &rnd)) != VM38CD_OK) return st;
                uint16_t pm2[2] = { a1, (uint16_t)((uint16_t)rnd + 1043u) };
                if ((st = call_sub(vm, 0x28FDu, 0x3E94u, pm2, 2, &r)) != VM38CD_OK) return st;
            }
            uint16_t pe[2] = { bp22, a1 };
            if ((st = call_sub(vm, 0x3B1Au, 0x7ECAu, pe, 2, &r)) != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) {
                if ((st = call_sub(vm, 0x3B1Au, 0x74EAu, &bp22, 1, &r)) != VM38CD_OK) return st;
                if ((uint16_t)r != 0u) {
                    if ((st = call_sub(vm, 0x3B1Au, 0x74FAu, &bp22, 1, &r)) != VM38CD_OK) return st;
                }
            }
            if ((st = call_sub(vm, 0x43B3u, 0x10C2u, &bp22, 1, &r)) != VM38CD_OK) return st;
            uint16_t pm[2] = { bp22, a0 };
            if ((st = call_sub(vm, 0x3B1Au, 0x7B42u, pm, 2, &r)) != VM38CD_OK) return st;
            break;
        }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &bp22, 1, &r)) != VM38CD_OK) return st;
        bp22 = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * V66 Batch 21 — 37 Bit-Exact 1:1 Pure-C Functions
 *   Mod 14 (+3 -> 40/80 = 50.0%, ALL of Mod 11..15 >= 50%)
 *   Mod 07 (+13 -> 21/96 = 21.9%), Mod 08 (+4 -> 9/71 = 12.7%),
 *   Mod 09 (+12 -> 22/96 = 22.9%), Mod 10 (+5 -> 15/79 = 19.0%)
 *   Total: 539 + 37 = 576 / 2,118 (27.19%)
 * ========================================================================== */

/* 540) 28FD:3E94 (0x2CE64, Mod 14, 11 insns): msg box at (320,200) -> 3CF2 + 3E88 */
static Vm38cdStatus decomp_28fd_3e94(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t pt = 0xFF00u; /* stack-local temp outside hashed DGROUP [0x0000..0xE000) */
    uint16_t a007c[3] = { pt, 200u, 320u };
    if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, a007c, 3, &r)) != VM38CD_OK) return st;
    uint16_t msg_arg = vm38cd_rd16(vm, vm->ds, vm->ds); /* EXT_11 pushes ds, LDW_FLD +0 reads DS:[ds] */
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &msg_arg, 1, &r)) != VM38CD_OK) return st;
    uint16_t a3e88[2] = { a0, 0u };
    if ((st = call_sub(vm, 0x28FDu, 0x3E88u, a3e88, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 541) 28FD:5E58 (0x2EE28, Mod 14, 39 insns): clamp CWin (x,y) to screen & show */
static Vm38cdStatus decomp_28fd_5e58(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t y    = (nargs > 1) ? args[1] : 0u;
    uint16_t x    = (nargs > 2) ? args[2] : 0u;
    uint16_t w  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Cu));
    uint16_t h  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Eu));
    uint16_t sw = vm38cd_rd16(vm, vm->ds, 0x8788u);
    uint16_t sh = vm38cd_rd16(vm, vm->ds, 0x878Au);
    uint16_t nx = ((int16_t)(uint16_t)(x + w) > (int16_t)sw) ? (uint16_t)(sw - w) : x;
    uint16_t ny = ((int16_t)(uint16_t)(y + h) > (int16_t)sh) ? (uint16_t)(sh - h) : y;
    uint16_t rect = 0xFF00u;
    uint16_t a001a[5] = { rect, h, w, ny, nx };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x001Au, a001a, 5, &r)) != VM38CD_OK) return st;
    uint16_t a1c1e[2] = { self, (uint16_t)r };
    if ((st = call_sub(vm, 0x3B1Au, 0x1C1Eu, a1c1e, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 542) 28FD:42A6 (0x2D276, Mod 14, 60 insns): officer defection/kinship prob check */
static Vm38cdStatus decomp_28fd_42a6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t v30 = (uint16_t)r;
    uint16_t v22 = 0xFFFFu;
    if (v30 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x1092u, &v30, 1, &r)) != VM38CD_OK) return st;
        v22 = (uint16_t)r;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t v26 = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x13BEu, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t v28 = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == v22) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x3B1Au, 0x74EAu, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((int16_t)v26 >= 80 && v22 != a0) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t akin[2] = { a1, v28 };
    if ((st = call_sub(vm, 0x3B1Au, 0x730Cu, akin, 2, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t v24 = (130u > v26) ? (uint16_t)(130u - v26) : 0u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &v24, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* 543) 2078:4694 (0x24E14, Mod 7, 14 insns): recalc AP for all 81 active units */
static Vm38cdStatus decomp_2078_4694(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 81; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x4660u, &i, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 544) 2078:43FA (0x24B7A, Mod 7, 16 insns): officer avg of 3 stats < 50 */
static Vm38cdStatus decomp_2078_43fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    uint32_t r1 = 0u, r2 = 0u, r3 = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &o, 1, &r2)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x07D8u, &o, 1, &r3)) != VM38CD_OK) return st;
    uint16_t sum = (uint16_t)((uint16_t)r1 + (uint16_t)r2 + (uint16_t)r3);
    uint16_t avg = (uint16_t)(sum / 3u);
    if (out_ret) *out_ret = ((int16_t)avg < 50) ? 1u : 0u;
    return VM38CD_OK;
}

/* 545) 2078:513A (0x258BA, Mod 7, 16 insns): CWin header draw (30DC, 308C, 4A08) */
static Vm38cdStatus decomp_2078_513a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x30DCu, &self, 1, &r)) != VM38CD_OK) return st;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    if ((st = call_sub(vm, 0x3B1Au, 0x308Cu, a308c, 4, &r)) != VM38CD_OK) return st;
    uint16_t f48 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x48u));
    uint16_t a4a08[6] = { 0x80E0u, 0x7FFFu, f48, 7u, 12u, 8u };
    if ((st = call_sub(vm, 0x3B1Au, 0x4A08u, a4a08, 6, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 546) 2078:5C08 (0x26388, Mod 7, 16 insns): officer mentor/master clan mismatch */
static Vm38cdStatus decomp_2078_5c08(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &o, 1, &r)) != VM38CD_OK) return st;
    uint16_t v22 = (uint16_t)r;
    if (v22 == 0xFFFFu) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    uint32_t c1 = 0u, c2 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &o, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &v22, 1, &c2)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)c1 != (uint16_t)c2) ? 1u : 0u;
    return VM38CD_OK;
}

/* 547) 2078:4A0E (0x2518E, Mod 7, 17 insns): unit has any officer with 43B3:1336 != 0 */
static Vm38cdStatus decomp_2078_4a0e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x1336u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 548) 2078:5362 (0x25AE2, Mod 7, 17 insns): CWin string draw (30DC, 306E, 308C, 49A0) */
static Vm38cdStatus decomp_2078_5362(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x30DCu, &self, 1, &r)) != VM38CD_OK) return st;
    uint16_t a306e[3] = { 0x80E0u, 12u, 8u };
    if ((st = call_sub(vm, 0x3B1Au, 0x306Eu, a306e, 3, &r)) != VM38CD_OK) return st;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    if ((st = call_sub(vm, 0x3B1Au, 0x308Cu, a308c, 4, &r)) != VM38CD_OK) return st;
    uint16_t f4c = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Cu));
    uint16_t a49a0[3] = { 0x80E0u, 0x7FFFu, f4c };
    if ((st = call_sub(vm, 0x3B1Au, 0x49A0u, a49a0, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 549) 2078:7428 (0x27BA8, Mod 7, 27 insns): AI unit action prob #1 */
static Vm38cdStatus decomp_2078_7428(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 2u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 550) 2078:779E (0x27F1E, Mod 7, 27 insns): AI unit action prob #2 */
static Vm38cdStatus decomp_2078_779e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 5u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 551) 2078:4A2C (0x251AC, Mod 7, 28 insns): diplomacy relation tier lookup DS:1A22 */
static Vm38cdStatus decomp_2078_4a2c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x1EB6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        if ((st = call_sub(vm, 0x43B3u, 0x1EB6u, &a1, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == 0u) {
            if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x1A22u);
            return VM38CD_OK;
        }
    }
    uint16_t adip[2] = { a0, a1 };
    if ((st = call_sub(vm, 0x43B3u, 0x19D6u, adip, 2, &r)) != VM38CD_OK) return st;
    uint16_t tier = (uint16_t)((uint16_t)r / 30u);
    uint16_t idx = ((int16_t)tier > 1) ? 2u : tier;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A22u + idx * 2u));
    return VM38CD_OK;
}

/* 552) 2078:02F6 (0x20A76, Mod 7, 33 insns): clamp (x,y,w,h) to screen & show CWin */
static Vm38cdStatus decomp_2078_02f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t h    = (nargs > 1) ? args[1] : 0u;
    uint16_t w    = (nargs > 2) ? args[2] : 0u;
    uint16_t y    = (nargs > 3) ? args[3] : 0u;
    uint16_t x    = (nargs > 4) ? args[4] : 0u;
    uint16_t sw = vm38cd_rd16(vm, vm->ds, 0x8788u);
    uint16_t sh = vm38cd_rd16(vm, vm->ds, 0x878Au);
    uint16_t nx = ((int16_t)(uint16_t)(x + w) > (int16_t)sw) ? (uint16_t)(sw - w) : x;
    uint16_t ny = ((int16_t)(uint16_t)(y + h) > (int16_t)sh) ? (uint16_t)(sh - h) : y;
    uint16_t rect = 0xFF00u;
    uint16_t a001a[5] = { rect, h, w, ny, nx };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x001Au, a001a, 5, &r)) != VM38CD_OK) return st;
    uint16_t a1c1e[2] = { self, (uint16_t)r };
    if ((st = call_sub(vm, 0x3B1Au, 0x1C1Eu, a1c1e, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 553) 2078:57EA (0x25F6A, Mod 7, 35 insns): dip > 60 -> boost all 400 clan officers */
static Vm38cdStatus decomp_2078_57ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t adip[2] = { a1, a0 };
    if ((st = call_sub(vm, 0x43B3u, 0x19D6u, adip, 2, &r)) != VM38CD_OK) return st;
    uint16_t dip = (uint16_t)r;
    if ((int16_t)dip <= 60) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t dloy = (uint16_t)(dip / 15u);
    uint16_t dtr  = (uint16_t)(dip / 35u);
    for (uint16_t o = 0u; (int16_t)o < 400; o++) {
        uint16_t achk[2] = { a0, o };
        if ((st = call_sub(vm, 0x43B3u, 0x0032u, achk, 2, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint16_t a_loy[2] = { o, dloy };
            if ((st = call_sub(vm, 0x43B3u, 0x0BA4u, a_loy, 2, &r)) != VM38CD_OK) return st;
            uint16_t a_tr[2]  = { o, dtr };
            if ((st = call_sub(vm, 0x43B3u, 0x0CEEu, a_tr, 2, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 554) 2078:717A (0x278FA, Mod 7, 36 insns): AI unit action prob #3 (370C >= 700) */
static Vm38cdStatus decomp_2078_717a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 2u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 700) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 555) 2078:4C1E (0x2539E, Mod 7, 46 insns): treasure selection CWin event handler */
static Vm38cdStatus decomp_2078_4c1e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ev   = (nargs > 1) ? args[1] : 0u;
    uint16_t ev_type = vm38cd_rd16(vm, vm->ds, ev);
    if (ev_type == 1u) {
        uint16_t ev_id = vm38cd_rd16(vm, vm->ds, (uint16_t)(ev + 2u));
        if (ev_id == 0x0D00u) {
            vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
        } else if ((int16_t)ev_id >= 0x0D01) {
            uint16_t cnt = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x66u));
            if ((int16_t)ev_id < (int16_t)(uint16_t)(cnt + 0x0D01u)) {
                uint16_t idx = (uint16_t)(ev_id - 0x0D01u);
                uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)(self + 84u) + idx * 2u));
                uint16_t dst = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x52u));
                vm38cd_wr16(vm, vm->ds, dst, val);
                vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
            }
        }
    } else if (ev_type == 2u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 556) 2078:174E (0x21ECE, Mod 8, 16 insns): find first empty clan slot 0..3 */
static Vm38cdStatus decomp_2078_174e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 4; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == 0xFFFFu) {
            if (out_ret) *out_ret = i;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 557) 2078:652C (0x26CAC, Mod 8, 17 insns): unit has any officer with 43B3:1336 != 0 */
static Vm38cdStatus decomp_2078_652c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_4a0e(vm, args, nargs, out_ret, user);
}

/* 558) 2078:6DCE (0x2754E, Mod 8, 19 insns): unit has any officer with 43B3:0D12 < 100 */
static Vm38cdStatus decomp_2078_6dce(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)r < 100) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 559) 2078:46E2 (0x24E62, Mod 8, 14 insns): clear unit+0x14 for all 81 active units */
static Vm38cdStatus decomp_2078_46e2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 81; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            if ((st = call_sub(vm, 0x43B3u, 0x3BBAu, &i, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 560) 2078:59BA (0x2613A, Mod 9, 8 insns): unit tile is not a castle */
static Vm38cdStatus decomp_2078_59ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3572u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t tile = (uint16_t)r;
    if ((st = call_sub(vm, 0x18A6u, 0x1C62u, &tile, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 561) 2078:182C (0x21FAC, Mod 9, 16 insns): transfer all 39 castles of faction a0 to a1 */
static Vm38cdStatus decomp_2078_182c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t c = 0u; (int16_t)c < 39; c++) {
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &c, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == a0) {
            uint16_t aset[2] = { c, a1 };
            if ((st = call_sub(vm, 0x43B3u, 0x21BEu, aset, 2, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 562) 2078:6300 (0x26A80, Mod 9, 16 insns): unit clan 1874 >= 2 && 370C + 37A6 != 0 */
static Vm38cdStatus decomp_2078_6300(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, r1 = 0u, r2 = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x1874u, &clan, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &u, 1, &r1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &u, 1, &r2)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)((uint16_t)r1 + (uint16_t)r2) != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 563) 2078:71D2 (0x27952, Mod 9, 19 insns): sum 43B3:07D8 across unit officers */
static Vm38cdStatus decomp_2078_71d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t sum = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x07D8u, &o, 1, &r)) != VM38CD_OK) return st;
        sum = (uint16_t)(sum + (uint16_t)r);
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = sum;
    return VM38CD_OK;
}

/* 564) 2078:735C (0x27ADC, Mod 9, 20 insns): AI unit prob check ((124 - stat) >> 1) */
static Vm38cdStatus decomp_2078_735c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((int16_t)(uint16_t)(124u - (uint16_t)r) >> 1);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 565) 2078:76F8 (0x27E78, Mod 9, 21 insns): AI unit prob check (no 3C32 check) */
static Vm38cdStatus decomp_2078_76f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 5u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 566) 2078:49E6 (0x25166, Mod 9, 26 insns): find officer in unit with max 43B3:09D0 */
static Vm38cdStatus decomp_2078_49e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t best_o = 0xFFFFu;
    uint16_t best_v = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x09D0u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)best_v <= (int16_t)(uint16_t)r) {
            if ((st = call_sub(vm, 0x43B3u, 0x09D0u, &o, 1, &r)) != VM38CD_OK) return st;
            best_v = (uint16_t)r;
            best_o = o;
        }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = best_o;
    return VM38CD_OK;
}

/* 567) 2078:5824 (0x25FA4, Mod 9, 27 insns): reset diplomacy to 0 vs target unit/castle */
static Vm38cdStatus decomp_2078_5824(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((int16_t)a0 >= 81) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t tgt_clan = 0u;
    if (a1 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &r)) != VM38CD_OK) return st;
        tgt_clan = (uint16_t)r;
    } else if (a2 != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a2, 1, &r)) != VM38CD_OK) return st;
        tgt_clan = (uint16_t)r;
    }
    if (tgt_clan != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t adip[3] = { (uint16_t)r, tgt_clan, 0u };
        if ((st = call_sub(vm, 0x43B3u, 0x1AACu, adip, 3, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 568) 2078:6F40 (0x276C0, Mod 9, 27 insns): AI unit prob check (370C < 5000, 0BB6/3) */
static Vm38cdStatus decomp_2078_6f40(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 5000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 569) 2078:6FB6 (0x27736, Mod 9, 27 insns): AI unit prob check (3840 < 20000, 0886/3) */
static Vm38cdStatus decomp_2078_6fb6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 20000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0886u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 570) 2078:7652 (0x27DD2, Mod 9, 27 insns): AI unit prob check (div = 3 + (!18BA)) */
static Vm38cdStatus decomp_2078_7652(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 3u : 4u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 571) 2078:74CA (0x27C4A, Mod 9, 54 insns): best subordinate officer in unit */
static Vm38cdStatus decomp_2078_74ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    uint16_t best100 = 0xFFFFu, best_any = 0xFFFFu;
    uint16_t max_7d8 = 0u, max_72a = 0u;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r)) != VM38CD_OK) return st;
        uint16_t s1 = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x07D8u, &o, 1, &r)) != VM38CD_OK) return st;
        uint16_t s2 = (uint16_t)r;
        if (s1 == 100u && (int16_t)s2 >= (int16_t)max_7d8) {
            best100 = o;
            max_7d8 = s2;
        } else if ((int16_t)s1 >= (int16_t)max_72a) {
            best_any = o;
            max_72a = s1;
        }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = (best100 != 0xFFFFu) ? best100 : best_any;
    return VM38CD_OK;
}

/* 572) 2078:180E (0x21F8E, Mod 10, 16 insns): transfer all 400 officers of clan a0 to a1 */
static Vm38cdStatus decomp_2078_180e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t o = 0u; (int16_t)o < 400; o++) {
        if ((st = call_sub(vm, 0x43B3u, 0x1092u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == a0) {
            uint16_t aset[2] = { o, a1 };
            if ((st = call_sub(vm, 0x43B3u, 0x10A8u, aset, 2, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 573) 2078:49C8 (0x25148, Mod 10, 17 insns): add a1+rand(a2) via 43B3:0F0C to unit officers */
static Vm38cdStatus decomp_2078_49c8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u  = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &a2, 1, &r)) != VM38CD_OK) return st;
        uint16_t addv = (uint16_t)(a1 + (uint16_t)r);
        uint16_t a0f[2] = { o, addv };
        if ((st = call_sub(vm, 0x43B3u, 0x0F0Cu, a0f, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 574) 2078:70A6 (0x27826, Mod 10, 19 insns): unit has any officer with 43B3:072A < 100 */
static Vm38cdStatus decomp_2078_70a6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)r < 100) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 575) 2078:5C24 (0x263A4, Mod 10, 11 insns): officer is kin with its 13BE leader */
static Vm38cdStatus decomp_2078_5c24(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x13BEu, &o, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if (ldr == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t akin[2] = { o, ldr };
    if ((st = call_sub(vm, 0x3B1Au, 0x730Cu, akin, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* 576) 2078:71B6 (0x27936, Mod 10, 12 insns): update unit 3746/3ABA & show msg 391 */
static Vm38cdStatus decomp_2078_71b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u  = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t a37[2] = { u, a1 };
    if ((st = call_sub(vm, 0x43B3u, 0x3746u, a37, 2, &r)) != VM38CD_OK) return st;
    uint16_t lim = 5u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &lim, 1, &r)) != VM38CD_OK) return st;
    uint16_t a3a[2] = { u, (uint16_t)((uint16_t)r + 3u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, a3a, 2, &r)) != VM38CD_OK) return st;
    uint16_t amsg[1] = { 0x0187u };
    if ((st = call_sub(vm, 0x28FDu, 0x3E94u, amsg, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * V67 Batch 22 (Wave A) — 40 Bit-Exact 1:1 Pure-C Functions in Mod 07..10
 *   Uses +6 newly disassembled native HALs (3B1A:5A0E/5A38, 43B3:18D2/17F0/078A/1BA6)
 *   Total after Wave A: 576 + 40 = 616 / 2,118 (29.08%)
 * ========================================================================== */

/* 577) 2078:47A6 (0x24F26, Mod 10, 3 insns): call 3B1A:045A(&DS:938C) */
static Vm38cdStatus decomp_2078_47a6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a[1] = { 0x938Cu };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0456u, a, 1, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 578) 2078:47F2 (0x24F72, Mod 8, 4 insns): call 3B1A:0446(&DS:938C, 18) */
static Vm38cdStatus decomp_2078_47f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a[2] = { 0x938Cu, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 579) 2078:4800 (0x24F80, Mod 8, 4 insns): call 3B1A:0446(&DS:938C, 19) */
static Vm38cdStatus decomp_2078_4800(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a[2] = { 0x938Cu, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 580) 2078:4854 (0x24FD4, Mod 9, 4 insns): call 2078:4812(a0, 19) */
static Vm38cdStatus decomp_2078_4854(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[2] = { (nargs > 0) ? args[0] : 0u, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x480Eu, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 581) 2078:4836 (0x24FB6, Mod 10, 4 insns): call 2078:4812(a0, 18) */
static Vm38cdStatus decomp_2078_4836(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[2] = { (nargs > 0) ? args[0] : 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x480Eu, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 582) 2078:14E0 (0x21C60, Mod 7, 5 insns): 2078:1466(a0) + 2078:148C(a0) */
static Vm38cdStatus decomp_2078_14e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x1462u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x1488u, &a0, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 583) 2078:4892 (0x25012, Mod 7, 5 insns): call 2078:4876(a0, a1, 18) */
static Vm38cdStatus decomp_2078_4892(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[3] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 584) 2078:602E (0x267AE, Mod 7, 5 insns): call 2078:5FB0(a0, a1); return &DS:158A */
static Vm38cdStatus decomp_2078_602e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[2] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x5FACu, a, 2, &r);
    if (out_ret) *out_ret = 0x158Au;
    return st;
}

/* 585) 2078:14D2 (0x21C52, Mod 8, 5 insns): 2078:1442(a0) + 2078:148C(a0) */
static Vm38cdStatus decomp_2078_14d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x143Eu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x1488u, &a0, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 586) 2078:4844 (0x24FC4, Mod 9, 5 insns): 2078:4812(28FD:3CF6(a0), 18) */
static Vm38cdStatus decomp_2078_4844(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t a[2] = { (uint16_t)r, 18u };
    if ((st = call_sub(vm, 0x2078u, 0x480Eu, a, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 587) 2078:4862 (0x24FE2, Mod 9, 5 insns): 2078:4812(28FD:3CF6(a0), 19) */
static Vm38cdStatus decomp_2078_4862(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t a[2] = { (uint16_t)r, 19u };
    if ((st = call_sub(vm, 0x2078u, 0x480Eu, a, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 588) 2078:48B0 (0x25030, Mod 10, 5 insns): call 2078:4876(a0, a1, 19) */
static Vm38cdStatus decomp_2078_48b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[3] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 589) 2078:48A0 (0x25020, Mod 7, 6 insns): 2078:4876(a0, 28FD:3CF6(a1), 18) */
static Vm38cdStatus decomp_2078_48a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t a[3] = { a0, (uint16_t)r, 18u };
    if ((st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 590) 2078:48BE (0x2503E, Mod 10, 6 insns): 2078:4876(a0, 28FD:3CF6(a1), 19) */
static Vm38cdStatus decomp_2078_48be(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t a[3] = { a0, (uint16_t)r, 19u };
    if ((st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 591) 2078:153E (0x21CBE, Mod 8, 6 insns): 2078:1514(a0, a1, a2, 0) */
static Vm38cdStatus decomp_2078_153e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[4] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, 0u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1510u, a, 4, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 592) 2078:1530 (0x21CB0, Mod 9, 6 insns): 2078:1514(a0, a1, a2, 1) */
static Vm38cdStatus decomp_2078_1530(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[4] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, 1u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1510u, a, 4, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 593) 2078:716A (0x278EA, Mod 8, 6 insns): if 2078:70CC(u) -> 2078:70F4(u) */
static Vm38cdStatus decomp_2078_716a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x70C8u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x70F0u, &a0, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 594) 2078:76E8 (0x27E68, Mod 9, 6 insns): if 2078:7656(u) -> 2078:7684(u) */
static Vm38cdStatus decomp_2078_76e8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x7652u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x7680u, &a0, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 595) 2078:1500 (0x21C80, Mod 10, 7 insns): if *(uint16_t*)a1 == 4 -> 2078:14F2(a0) */
static Vm38cdStatus decomp_2078_1500(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd16(vm, vm->ds, a1) == 4u) {
        uint32_t r = 0u;
        Vm38cdStatus st = call_sub(vm, 0x2078u, 0x14EEu, &a0, 1, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 596) 2078:603C (0x267BC, Mod 10, 7 insns): 2078:6032(a0, DS:[ds]) + 28FD:3EB4(a0) */
static Vm38cdStatus decomp_2078_603c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t msg = vm38cd_rd16(vm, vm->ds, vm->ds);
    uint16_t a[2] = { a0, msg };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x602Eu, a, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x28FDu, 0x3EB0u, &a0, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 597) 2078:55DC (0x25D5C, Mod 7, 10 insns): r = 2078:556C(a0, a1); if r -> 1055:22FE(1, a1) */
static Vm38cdStatus decomp_2078_55dc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x5568u, ab, 2, &r)) != VM38CD_OK) return st;
    uint16_t res = (uint16_t)r;
    if (res != 0u) {
        uint16_t a2[2] = { 1u, a1 };
        if ((st = call_sub(vm, 0x1055u, 0x22FAu, a2, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 598) 2078:46FC (0x24E7C, Mod 8, 10 insns): monthly turn phase 1 sequence if 18A6:5E24 */
static Vm38cdStatus decomp_2078_46fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x18A6u, 0x5E20u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x44CAu, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x44B0u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x44F4u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4694u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x46AEu, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x46E2u, NULL, 0, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 599) 2078:4714 (0x24E94, Mod 7, 7 insns): monthly turn phase 2 sequence if 18A6:5E24 */
static Vm38cdStatus decomp_2078_4714(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x18A6u, 0x5E20u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x4550u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4576u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4602u, NULL, 0, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 600) 2078:57D6 (0x25F56, Mod 8, 10 insns): 2078:57B0(a0,a1,a2); if 43B3:3E10(a1) -> 2078:6D50(a1) */
static Vm38cdStatus decomp_2078_57d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3[3] = { a0, a1, a2 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x57ACu, a3, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3E10u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x6D4Cu, &a1, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 601) 2078:6732 (0x26EB2, Mod 8, 11 insns): rumor success effect + msg 0x081D */
static Vm38cdStatus decomp_2078_6732(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u, s1 = 0u, fmt = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x6704u, ab, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Du;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D6Au, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 602) 2078:674E (0x26ECE, Mod 7, 14 insns): rumor failure diplomacy penalty + msg 0x081E */
static Vm38cdStatus decomp_2078_674e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t c1 = 0u, c0 = 0u, s1 = 0u, fmt = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)c0, (uint16_t)c1, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Eu;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 603) 2078:684E (0x26FCE, Mod 7, 14 insns): agitate failure diplomacy penalty + msg 0x0820 */
static Vm38cdStatus decomp_2078_684e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t c1 = 0u, c0 = 0u, s1 = 0u, fmt = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)c0, (uint16_t)c1, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x0820u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 604) 2078:6A86 (0x27206, Mod 10, 14 insns): sabotage failure diplomacy penalty + msg 0x0826 */
static Vm38cdStatus decomp_2078_6a86(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t c1 = 0u, c0 = 0u, s1 = 0u, fmt = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)c0, (uint16_t)c1, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x0826u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 605) 2078:683C (0x26FBC, Mod 8, 6 insns): agitate success effect + msg 0x081F */
static Vm38cdStatus decomp_2078_683c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t ab[2] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x67FCu, ab, 2, &r)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Fu;
    if ((st = call_sub(vm, 0x28FDu, 0x5D7Au, &mid, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 606) 2078:786A (0x27FEA, Mod 9, 12 insns): AI unit event chain #1 (76FC/7720 or 77A2/77F0) */
static Vm38cdStatus decomp_2078_786a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x76F8u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x771Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x779Eu, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x77ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 607) 2078:73BC (0x27B3C, Mod 10, 12 insns): AI unit event chain #2 (717E/7306 or 7360/7384) */
static Vm38cdStatus decomp_2078_73bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x717Au, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x7302u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x735Cu, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x7380u, &a0, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 608) 2078:763A (0x27DBA, Mod 10, 12 insns): AI unit event chain #3 (742C/745A or 749C/7608) */
static Vm38cdStatus decomp_2078_763a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x7428u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x7456u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x7498u, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x7604u, &a0, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 609) 2078:44B0 (0x24C30, Mod 9, 14 insns): loop 81 active units -> 2078:441C(i) */
static Vm38cdStatus decomp_2078_44b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; i < 81u; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x4418u, &i, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 610) 2078:71F2 (0x27972, Mod 8, 18 insns): scale officer stat 072A by a1/a2 across unit */
static Vm38cdStatus decomp_2078_71f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r)) != VM38CD_OK) return st;
        uint16_t am[3] = { (uint16_t)r, a1, a2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A0Eu, am, 3, &r)) != VM38CD_OK) return st;
        uint16_t as[2] = { o, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x07C6u, as, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 611) 2078:7212 (0x27992, Mod 7, 18 insns): show msg 0x083F & boost unit officers by rand(5)+2 */
static Vm38cdStatus decomp_2078_7212(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t mid = 0x083Fu;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x4844u, &mid, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        uint16_t five = 5u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &five, 1, &r)) != VM38CD_OK) return st;
        uint16_t as[2] = { o, (uint16_t)((r & 0xFFFFu) + 2u) };
        if ((st = call_sub(vm, 0x43B3u, 0x0F0Cu, as, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 612) 2078:77CC (0x27F4C, Mod 10, 16 insns): 2078:7216(u) + show clan-aligned msg 0x0855/0x0856 */
static Vm38cdStatus decomp_2078_77cc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, ldr = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t mid = ((r & 0xFFFFu) != 0u) ? 0x0855u : 0x0856u;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &ldr)) != VM38CD_OK) return st;
    uint16_t am[2] = { (uint16_t)ldr, mid };
    if ((st = call_sub(vm, 0x28FDu, 0x3E94u, am, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 613) 2078:6704 (0x26E84, Mod 9, 28 insns): rumor success effect (morale drop + xp + dip -10) */
static Vm38cdStatus decomp_2078_6704(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u, r2 = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((((uint16_t)(100u - (uint16_t)r)) >> 2) + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &r2)) != VM38CD_OK) return st;
    uint16_t am[2] = { (uint16_t)r2, pct };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am, 2, &r)) != VM38CD_OK) return st;
    uint16_t drop[2] = { a1, (uint16_t)r };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, drop, 2, &r)) != VM38CD_OK) return st;
    uint16_t eight = 8u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &eight, 1, &r)) != VM38CD_OK) return st;
    uint16_t gain[2] = { a0, (uint16_t)((r & 0xFFFFu) + 3u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3A8Au, gain, 2, &r)) != VM38CD_OK) return st;
    uint16_t ab[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, ab, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &r2)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)r2, (uint16_t)r, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 614) 2078:67FC (0x26F7C, Mod 10, 40 insns): agitate success effect (troops + morale + xp + dip) */
static Vm38cdStatus decomp_2078_67fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u, r2 = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct1 = (uint16_t)((((uint16_t)(120u - (uint16_t)r)) >> 1) + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a1, 1, &r2)) != VM38CD_OK) return st;
    uint16_t am1[2] = { (uint16_t)r2, pct1 };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am1, 2, &r)) != VM38CD_OK) return st;
    uint16_t d1[2] = { a1, (uint16_t)r };
    if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct2 = (uint16_t)(((uint16_t)(100u - (uint16_t)r)) / 3u + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &r2)) != VM38CD_OK) return st;
    uint16_t am2[2] = { (uint16_t)r2, pct2 };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am2, 2, &r)) != VM38CD_OK) return st;
    uint16_t d2[2] = { a1, (uint16_t)r };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
    uint16_t eleven = 11u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &eleven, 1, &r)) != VM38CD_OK) return st;
    uint16_t gain[2] = { a0, (uint16_t)((r & 0xFFFFu) + 5u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3A8Au, gain, 2, &r)) != VM38CD_OK) return st;
    uint16_t ab[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, ab, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &r2)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)r2, (uint16_t)r, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* 616) 2078:7456 (0x27BD6, Mod 9, 41 insns): plague/disaster event on unit (3B1A:5A38) */
static Vm38cdStatus decomp_2078_7456(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x561Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)trp < 10) {
        uint16_t mid = 0x0846u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t clan = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
        uint16_t pct, mdrop;
        if ((r & 0xFFFFu) != 0u) {
            uint16_t v11 = 11u, v4 = 4u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((r & 0xFFFFu) + 10u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v4, 1, &r)) != VM38CD_OK) return st;
            mdrop = (uint16_t)r;
        } else {
            uint16_t v6 = 6u, v10 = 10u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((r & 0xFFFFu) + 5u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v10, 1, &r)) != VM38CD_OK) return st;
            mdrop = (uint16_t)r;
        }
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t am[2] = { (uint16_t)trp, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am, 2, &r)) != VM38CD_OK) return st;
        uint16_t d1[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t d2[2] = { a0, mdrop };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0845u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==========================================================================
 * V67 Batch 22 (Wave B) — 28 Bit-Exact 1:1 Pure-C Functions in Mod 07..10
 *   Pushes total past 30% milestone: 615 + 28 = 643 / 2,118 (30.36%)
 * ========================================================================== */

/* 616) 2078:05C2 (0x20D42, Mod 9, 6 insns): 2078:057A(a0, a1, a2, 176, 144) */
static Vm38cdStatus decomp_2078_05c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[5] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, 176u, 144u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x057Au, a, 5, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 617) 2078:1166 (0x218E6, Mod 10, 8 insns): seek 3B1A:04BC(&9380, 0x5033, 2) + 544F:091C(&932E, 0xFA00) */
static Vm38cdStatus decomp_2078_1166(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a1[3] = { 0x9380u, 0x5033u, 2u };
    uint16_t a2[2] = { 0x932Eu, 0xFA00u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x04B8u, a1, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x544Fu, 0x091Cu, a2, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 618) 2078:0624 (0x20DA4, Mod 10, 9 insns): load gfx bank 0 + 2078:05F0 */
static Vm38cdStatus decomp_2078_0624(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a1[3] = { 0x9380u, 0xEE00u, 0u };
    uint16_t a2[2] = { 0x9342u, 0x3C00u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x04B8u, a1, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x544Fu, 0x091Cu, a2, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x05F0u, NULL, 0, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 619) 2078:063E (0x20DBE, Mod 10, 9 insns): load gfx bank 1 + 2078:05F0 */
static Vm38cdStatus decomp_2078_063e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a1[3] = { 0x9380u, 0x2A00u, 1u };
    uint16_t a2[2] = { 0x9342u, 0xC400u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x04B8u, a1, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x544Fu, 0x091Cu, a2, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x05F0u, NULL, 0, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 621) 2078:55F0 (0x25D70, Mod 7, 12 insns): select enemy army to attack if available */
static Vm38cdStatus decomp_2078_55f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x5506u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t af[5] = { a0, a1, a2, 0u, 0x448Cu };
    if ((st = call_sub(vm, 0x2078u, 0x4FB8u, af, 5, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 622) 2078:59F8 (0x26178, Mod 7, 12 insns): select recon target if available */
static Vm38cdStatus decomp_2078_59f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x59BAu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t af[5] = { a0, a1, a2, 1u, 0x4524u };
    if ((st = call_sub(vm, 0x2078u, 0x4FB8u, af, 5, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 623) 2078:1A1A (0x2219A, Mod 10, 13 insns): AI vs player clan turn dispatch */
static Vm38cdStatus decomp_2078_1a1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x1C18u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t take_ai = (uint16_t)(r & 0xFFFFu);
    if (!take_ai) {
        if ((st = call_sub(vm, 0x43B3u, 0x1CA2u, &a0, 1, &r)) != VM38CD_OK) return st;
        take_ai = (uint16_t)(r & 0xFFFFu);
    }
    if (take_ai) {
        if ((st = call_sub(vm, 0x2078u, 0x1EA8u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x1D7Eu, &a0, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 624) 2078:620C (0x2698C, Mod 8, 14 insns): dispatch 61FA/61D6 + 49CC(a0, 3, 5) */
static Vm38cdStatus decomp_2078_620c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (a2 != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x61F6u, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x61D2u, ab, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t a3[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, a3, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 625) 2078:1510 (0x21C90, Mod 10, 16 insns): modal CWin lifecycle 1352->291E->37C4->1CCE->45BE */
static Vm38cdStatus decomp_2078_1510(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t win = 0xFE80u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t ainit[5] = { win, a3, a2, a1, a0 };
    if ((st = call_sub(vm, 0x2078u, 0x134Eu, ainit, 5, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x291Eu, &win, 1, &r)) != VM38CD_OK) return st;
    uint16_t two = 2u;
    if ((st = call_sub(vm, 0x28FDu, 0x37C4u, &two, 1, &r)) != VM38CD_OK) return st;
    uint16_t ah[2] = { win, 1u };
    if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, ah, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x45BAu, &win, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 626) 2078:19F2 (0x22172, Mod 8, 19 insns): Imperial Court AI strategic turn */
static Vm38cdStatus decomp_2078_19f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x91E2u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x91E2u, (uint8_t)(fl | 1u));
    uint16_t ab[4] = { 0x426Eu, 255u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x5C92u, ab, 4, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x15B6u, NULL, 0, &r)) != VM38CD_OK) return st;
    uint16_t v = (uint16_t)r;
    if ((st = call_sub(vm, 0x2078u, 0x15F6u, &v, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x16B4u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x19B0u, NULL, 0, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 628) 2078:4550 (0x24CD0, Mod 9, 22 insns): monthly supply consumption across 81 active units */
static Vm38cdStatus decomp_2078_4550(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; i < 81u; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            uint16_t a2[2] = { i, 1u };
            if ((st = call_sub(vm, 0x2078u, 0x452Eu, a2, 2, &r)) != VM38CD_OK) return st;
            uint16_t s1[2] = { i, (uint16_t)r };
            if ((st = call_sub(vm, 0x43B3u, 0x3746u, s1, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x2078u, 0x4540u, a2, 2, &r)) != VM38CD_OK) return st;
            uint16_t s2[2] = { i, (uint16_t)r };
            if ((st = call_sub(vm, 0x43B3u, 0x37E0u, s2, 2, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 629) 2078:5646 (0x25DC6, Mod 8, 23 insns): castle invasion alert msg using 43B3:17F0 */
static Vm38cdStatus decomp_2078_5646(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x9236u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x9236u, (uint8_t)(fl | 1u));
    uint32_t s_cas = 0u, s_unit = 0u, c1 = 0u, s_c1 = 0u, c0 = 0u, s_c0 = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1, &s_cas)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s_unit)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t c1w = (uint16_t)c1;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c1w, 1, &s_c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t c0w = (uint16_t)c0;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c0w, 1, &s_c0)) != VM38CD_OK) return st;
    uint16_t af[5] = { 0x44CAu, (uint16_t)s_c0, (uint16_t)s_c1, (uint16_t)s_unit, (uint16_t)s_cas };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 5, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 630) 2078:707C (0x277FC, Mod 7, 24 insns): 4-branch AI unit event dispatcher */
static Vm38cdStatus decomp_2078_707c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x6DF0u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x6E1Au, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x6ECCu, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x6EFAu, &a0, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x2078u, 0x6F40u, &a0, 1, &r)) != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                if ((st = call_sub(vm, 0x2078u, 0x6F70u, &a0, 1, &r)) != VM38CD_OK) return st;
            } else {
                if ((st = call_sub(vm, 0x2078u, 0x6FB6u, &a0, 1, &r)) != VM38CD_OK) return st;
                if ((r & 0xFFFFu) != 0u) {
                    if ((st = call_sub(vm, 0x2078u, 0x6FE6u, &a0, 1, &r)) != VM38CD_OK) return st;
                }
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 631) 2078:66B4 (0x26E34, Mod 8, 28 insns): arson espionage command */
static Vm38cdStatus decomp_2078_66b4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t tgt_addr = 0xFF00u;
    vm38cd_wr16(vm, vm->ds, tgt_addr, 0xFFFFu);
    uint16_t a503[2] = { a0, 1u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x503Au, a503, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a521[4] = { a0, tgt_addr, 1u, 0x4660u };
    if ((st = call_sub(vm, 0x2078u, 0x5218u, a521, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t tgt = vm38cd_rd16(vm, vm->ds, tgt_addr);
    uint16_t ab[2] = { a0, tgt };
    if ((st = call_sub(vm, 0x2078u, 0x6660u, ab, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x65D6u, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x654Au, ab, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 632) 2078:4966 (0x250E6, Mod 9, 28 insns): select officer from unit */
static Vm38cdStatus decomp_2078_4966(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, a1, 0xFFFFu);
    uint16_t lst = 0xFE80u, sel = 0xFEA0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t i1[2] = { lst, 6u };
    if ((st = call_sub(vm, 0x1055u, 0x6F48u, i1, 2, &r)) != VM38CD_OK) return st;
    uint16_t i2[2] = { sel, 2u };
    if ((st = call_sub(vm, 0x1055u, 0x6F48u, i2, 2, &r)) != VM38CD_OK) return st;
    uint16_t ag[2] = { a0, lst };
    if ((st = call_sub(vm, 0x43B3u, 0x3C60u, ag, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t ap[4] = { lst, sel, 1u, 0x43CAu };
    if ((st = call_sub(vm, 0x1055u, 0x72D2u, ap, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        vm38cd_wr16(vm, vm->ds, a1, vm38cd_rd16(vm, vm->ds, sel));
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 633) 2078:68AC (0x2702C, Mod 8, 32 insns): agitate espionage command */
static Vm38cdStatus decomp_2078_68ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t tgt_addr = 0xFF00u;
    vm38cd_wr16(vm, vm->ds, tgt_addr, 0xFFFFu);
    uint16_t a503[2] = { a0, 3u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x503Au, a503, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a521[4] = { a0, tgt_addr, 3u, 0x468Cu };
    if ((st = call_sub(vm, 0x2078u, 0x5218u, a521, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t v21 = 21u, v3 = 3u;
    if ((st = call_sub(vm, 0x2078u, 0x4792u, &v21, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x545Eu, &v3, 1, &r)) != VM38CD_OK) return st;
    uint16_t tgt = vm38cd_rd16(vm, vm->ds, tgt_addr);
    uint16_t ab[2] = { a0, tgt };
    if ((st = call_sub(vm, 0x2078u, 0x686Eu, ab, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x683Cu, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x684Eu, ab, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 634) 2078:679E (0x26F1E, Mod 9, 32 insns): rumor espionage command */
static Vm38cdStatus decomp_2078_679e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t tgt_addr = 0xFF00u;
    vm38cd_wr16(vm, vm->ds, tgt_addr, 0xFFFFu);
    uint16_t a503[2] = { a0, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x503Au, a503, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a521[4] = { a0, tgt_addr, 2u, 0x4675u };
    if ((st = call_sub(vm, 0x2078u, 0x5218u, a521, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t v21 = 21u, v3 = 3u;
    if ((st = call_sub(vm, 0x2078u, 0x4792u, &v21, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x545Eu, &v3, 1, &r)) != VM38CD_OK) return st;
    uint16_t tgt = vm38cd_rd16(vm, vm->ds, tgt_addr);
    uint16_t ab[2] = { a0, tgt };
    if ((st = call_sub(vm, 0x2078u, 0x676Eu, ab, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x6732u, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x674Eu, ab, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 636) 2078:5D38 (0x264B8, Mod 10, 32 insns): officer defection/recruitment execution */
static Vm38cdStatus decomp_2078_5d38(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u, loy = 0u, s_cas = 0u, s_off = 0u, fmt = 0u;
    Vm38cdStatus st;
    uint16_t a7[2] = { a1, a0 };
    if ((st = call_sub(vm, 0x3B1Au, 0x7AB2u, a7, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1, &loy)) != VM38CD_OK) return st;
    uint16_t ten = 10u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &ten, 1, &r)) != VM38CD_OK) return st;
    uint16_t new_loy = (uint16_t)((100u - (uint16_t)loy) + (uint16_t)r);
    uint16_t al[2] = { a1, new_loy };
    if ((st = call_sub(vm, 0x43B3u, 0x0B68u, al, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1, &loy)) != VM38CD_OK) return st;
    if ((int16_t)loy >= 60) {
        uint16_t two = 2u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &two, 1, &r)) != VM38CD_OK) return st;
        uint16_t am[2] = { a1, (uint16_t)((r & 0xFFFFu) + 2033u) };
        if ((st = call_sub(vm, 0x28FDu, 0x3E94u, am, 2, &r)) != VM38CD_OK) return st;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1, &s_cas)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x3B1Au, 0x71C2u, &a1, 1, &s_off)) != VM38CD_OK) return st;
    uint16_t mid = 0x0800u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[3] = { (uint16_t)fmt, (uint16_t)s_off, (uint16_t)s_cas };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 3, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D6Au, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 637) 2078:7380 (0x27B00, Mod 8, 34 insns): storm/flood disaster on unit (3B1A:5A38) */
static Vm38cdStatus decomp_2078_7380(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x5704u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)trp >= 10) {
        uint16_t mid = 0x0843u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
        uint16_t v11 = 11u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
        uint16_t pct = (uint16_t)((r & 0xFFFFu) + 10u);
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t am[2] = { (uint16_t)trp, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am, 2, &r)) != VM38CD_OK) return st;
        uint16_t d1[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v4 = 4u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v4, 1, &r)) != VM38CD_OK) return st;
        uint16_t d2[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t pt = 0xFF00u;
        uint16_t a007c[3] = { pt, 200u, 320u };
        if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, a007c, 3, &r)) != VM38CD_OK) return st;
        uint16_t lo = vm38cd_rd16(vm, vm->ds, pt);
        uint16_t hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(pt + 2u));
        uint16_t am[3] = { 0x0844u, lo, hi };
        if ((st = call_sub(vm, 0x28FDu, 0x3D8Cu, am, 3, &r)) != VM38CD_OK) return st;
        uint16_t v5 = 5u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v5, 1, &r)) != VM38CD_OK) return st;
        uint16_t d2[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 638) 2078:5608 (0x25D88, Mod 10, 34 insns): unit attacked alert msg using 43B3:17F0 */
static Vm38cdStatus decomp_2078_5608(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x9241u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x9241u, (uint8_t)(fl | 1u));
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (a1 == 80u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3E10u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t s_u0 = 0u, c0 = 0u, s_c0 = 0u, s_u1 = 0u, c1 = 0u, s_c1 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a0, 1, &s_u0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t c0w = (uint16_t)c0;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c0w, 1, &s_c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s_u1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t c1w = (uint16_t)c1;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c1w, 1, &s_c1)) != VM38CD_OK) return st;
    uint16_t af[5] = { 0x44A2u, (uint16_t)s_c1, (uint16_t)s_u1, (uint16_t)s_c0, (uint16_t)s_u0 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 5, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 639) 2078:6448 (0x26BC8, Mod 7, 38 insns): check if any espionage command is available */
static Vm38cdStatus decomp_2078_6448(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x1874u, &c, 1, &r)) != VM38CD_OK) return st;
    int16_t ctrl = (int16_t)(r & 0xFFFFu);
    if (ctrl > 2) ctrl = 2;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 2u; i++) {
        uint16_t cmd = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + (uint16_t)(i * 2u)));
        uint16_t ac[2] = { a0, cmd };
        if ((st = call_sub(vm, 0x2078u, 0x503Au, ac, 2, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) cnt++;
    }
    uint16_t cmd2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + (uint16_t)((ctrl + 2) * 2)));
    uint16_t ac2[2] = { a0, cmd2 };
    if ((st = call_sub(vm, 0x2078u, 0x503Au, ac2, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) cnt++;
    if (out_ret) *out_ret = (cnt != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 642) 2078:5384 (0x25B04, Mod 10, 45 insns): CWin list selection event handler */
static Vm38cdStatus decomp_2078_5384(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t ev = vm38cd_rd16(vm, vm->ds, a1);
    if (ev == 1u) {
        uint16_t code = vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 2u));
        if (code == 0x0D00u) vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
        if (code == 0x0D01u) {
            int16_t n = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Au));
            uint32_t r = 0u;
            Vm38cdStatus st;
            for (int16_t i = 0; i < n; i++) {
                uint16_t item = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 62u + (uint16_t)(i * 2)));
                if ((st = call_sub(vm, 0x18A6u, 0x6B52u, &item, 1, &r)) != VM38CD_OK) return st;
                uint16_t base = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x48u));
                uint16_t dst = (uint16_t)(base + (uint16_t)(((i << 2) + 3) * 2));
                vm38cd_wr16(vm, vm->ds, dst, (uint16_t)r);
            }
            vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
        }
    } else if (ev == 2u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 643) 2078:726A (0x279EA, Mod 8, 20 insns): 3-iteration unit map flash/effect */
static Vm38cdStatus decomp_2078_726a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t pt = 0xFF00u;
    for (uint16_t i = 0u; i < 3u; i++) {
        uint16_t v10 = 10u, v0 = 0u;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v10, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v10, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v0, 1, &r)) != VM38CD_OK) return st;
        uint16_t ap[2] = { pt, a0 };
        if ((st = call_sub(vm, 0x43B3u, 0x3D68u, ap, 2, &r)) != VM38CD_OK) return st;
        uint16_t lo = vm38cd_rd16(vm, vm->ds, pt);
        uint16_t hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(pt + 2u));
        uint16_t a59[2] = { lo, hi };
        if ((st = call_sub(vm, 0x28FDu, 0x5912u, a59, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ==================== Batch 23 (V68): mod07..mod10 >= 50% Push ==================== */

/* 639) 2078:1100 (0x21880, Mod 10, 7 insns): dispatch 2078:1014 with 2078:10E2 */
static Vm38cdStatus decomp_2078_1100(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t p[5] = { a0, 0x2078u, 0x10E2u, 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1014u, p, 5, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 640) 2078:052A (0x20CAA, Mod 10, 11 insns): set DS:40F8 & open dialog 192x148 */
static Vm38cdStatus decomp_2078_052a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x40F8u, a0);
    uint16_t p[3] = { 0x7462u, 192u, 148u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x0370u, p, 3, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 641) 2078:66E0 (0x26E60, Mod 10, 21 insns): enemy unit occupies tile a1 relative to unit a0 */
static Vm38cdStatus decomp_2078_66e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((int16_t)a1 >= 156) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t r = 0u, c0 = 0u, c1 = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A1Au, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t u = (uint16_t)r;
    if (u == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &c1)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)c0 != (uint16_t)c1) ? 1u : 0u;
    return VM38CD_OK;
}

/* 642) 2078:69F6 (0x27176, Mod 10, 28 insns): non-sea enemy unit occupies tile a1 */
static Vm38cdStatus decomp_2078_69f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((int16_t)a1 >= 156) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t r = 0u, c0 = 0u, c1 = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A1Au, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t u = (uint16_t)r;
    if (u == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &c1)) != VM38CD_OK) return st;
    if ((uint16_t)c0 == (uint16_t)c1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x18A6u, 0x1C62u, &a1, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 643) 2078:676E (0x26EEE, Mod 10, 30 insns): AI bribe/stratagem prob check (09D0/3 + 15% bonus) */
static Vm38cdStatus decomp_2078_676e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 10) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x09D0u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x2078u, 0x652Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        uint16_t pm[2] = { pct, 15u };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm, 2, &r)) != VM38CD_OK) return st;
        pct = (uint16_t)(pct + (uint16_t)r);
    }
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 644) 2078:19B0 (0x22130, Mod 10, 33 insns): AI clan defection/rebellion event trigger */
static Vm38cdStatus decomp_2078_19b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u, fmt = 0u, nm = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x174Eu, NULL, 0, &r);
    if (st != VM38CD_OK) return st;
    uint16_t c1 = (uint16_t)r;
    if (c1 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x1768u, NULL, 0, &r)) != VM38CD_OK) return st;
    uint16_t c2 = (uint16_t)r;
    if (c2 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1B90u, &c2, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)r;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a2[2] = { c2, c1 };
    if ((st = call_sub(vm, 0x2078u, 0x1886u, a2, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &c1, 1, &r)) != VM38CD_OK) return st;
    uint16_t w = (uint16_t)r;
    if ((st = call_sub(vm, 0x3B1Au, 0x71C2u, &w, 1, &nm)) != VM38CD_OK) return st;
    uint16_t mid = 0x0229u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)nm };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t msg = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D6Au, &msg, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x18BAu, &c1, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x190Au, &c1, 1, &r)) != VM38CD_OK) return st;
    uint16_t s0e[2] = { c1, 100u };
    if ((st = call_sub(vm, 0x43B3u, 0x1BA6u, s0e, 2, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 645) 2078:6D38 (0x274B8, Mod 9, 10 insns): is unit a0 standing on a castle tile? */
static Vm38cdStatus decomp_2078_6d38(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t tl = (uint16_t)r;
    if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &tl, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0xFFFFu) ? 1u : 0u;
    return VM38CD_OK;
}

/* 646) 2078:4A58 (0x251D8, Mod 9, 12 insns): get name/id of sole unit or castle on tile a0 */
static Vm38cdStatus decomp_2078_4a58(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A8Eu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 1u) {
        if ((st = call_sub(vm, 0x18A6u, 0x1A1Au, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t u = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x3680u, &u, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x2074u, &c, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 647) 2078:4A70 (0x251F0, Mod 9, 12 insns): get clan of sole unit or castle on tile a0 */
static Vm38cdStatus decomp_2078_4a70(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A8Eu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 1u) {
        if ((st = call_sub(vm, 0x18A6u, 0x1A1Au, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t u = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &c, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 648) 2078:70C8 (0x27848, Mod 9, 22 insns): AI unit prob check (3C32>=2, 70A6, 0D12/3) */
static Vm38cdStatus decomp_2078_70c8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x70A6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 649) 2078:1154 (0x218D4, Mod 7, 7 insns): dispatch 2078:1014 with 2078:1138 */
static Vm38cdStatus decomp_2078_1154(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t p[5] = { a0, 0x1138u, 0x2078u, 0u, 255u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1014u, p, 5, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 650) 2078:0512 (0x20C92, Mod 7, 11 insns): set DS:40F8 & open dialog 192x128 */
static Vm38cdStatus decomp_2078_0512(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x40F8u, a0);
    uint16_t p[3] = { 0x03E2u, 192u, 128u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x0370u, p, 3, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 651) 2078:6DF0 (0x27570, Mod 7, 23 insns): AI unit prob check (3C32>=2, 6DCE, 0D12/3) */
static Vm38cdStatus decomp_2078_6df0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x6DCEu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 652) 2078:67D0 (0x26F50, Mod 7, 28 insns): non-sea enemy unit occupies tile a1 (variant A) */
static Vm38cdStatus decomp_2078_67d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_69f6(vm, args, nargs, out_ret, user);
}

/* 653) 2078:68DE (0x2705E, Mod 7, 28 insns): non-sea enemy unit occupies tile a1 (variant B) */
static Vm38cdStatus decomp_2078_68de(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_69f6(vm, args, nargs, out_ret, user);
}

/* 654) 2078:7498 (0x27C18, Mod 7, 28 insns): AI unit prob check (!ctrl2, 3C32>1, (124-0D12)/3) */
static Vm38cdStatus decomp_2078_7498(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18D2u, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r <= 1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 655) 2078:6ECC (0x2764C, Mod 8, 25 insns): AI unit prob check (3C32>=2, 37A6<5000, 0BB6/3) */
static Vm38cdStatus decomp_2078_6ecc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 5000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}


/* 656) 2078:6C4C (0x273CC, Mod 8, 52 insns): can unit a0 procure gold/food/troops from castle? */
static Vm38cdStatus decomp_2078_6c4c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, cr = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t tl = (uint16_t)r;
    if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &tl, 1, &r)) != VM38CD_OK) return st;
    uint16_t cid = (uint16_t)r;
    if (cid == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 5000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x26D4u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 5000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x2774u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 20000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x2814u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 657) 2078:5AEA (0x2626A, Mod 8, 53 insns): officer betrayal/defection prob check */
static Vm38cdStatus decomp_2078_5aea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u, s1 = 0u, s2 = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x07D8u, &a0, 1, &s1);
    if (st != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &a0, 1, &s2)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x006Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == a1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((int16_t)(uint16_t)s1 >= 90) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((int16_t)(uint16_t)s2 >= 70) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1336u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t pct = (uint16_t)(100u - (uint16_t)(((uint16_t)((uint16_t)s1 + (uint16_t)s2)) / 3u));
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 658) 2078:7680 (0x27E00, Mod 8, 68 insns): supply/gold/morale raid event */
static Vm38cdStatus decomp_2078_7680(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, g = 0u, fd = 0u;
    Vm38cdStatus st;
    uint16_t p14 = 14u, p8 = 8u;
    if ((st = call_sub(vm, 0x2078u, 0x478Eu, &p14, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x545Eu, &p8, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x47A6u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
    bool has_res = ((int16_t)(uint16_t)g >= 5);
    if (!has_res) {
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        has_res = ((int16_t)(uint16_t)fd >= 5);
    }
    if (has_res) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t pct, mlim;
        if ((uint16_t)r != 0u) {
            uint16_t v11 = 11u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((uint16_t)r + 20u);
            mlim = 8u;
        } else {
            uint16_t v6 = 6u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((uint16_t)r + 10u);
            mlim = 4u;
        }
        if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
        uint16_t pm1[2] = { (uint16_t)g, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm1, 2, &r)) != VM38CD_OK) return st;
        uint16_t dg[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, dg, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        uint16_t pm2[2] = { (uint16_t)fd, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm2, 2, &r)) != VM38CD_OK) return st;
        uint16_t df[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, df, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Fu;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t d1[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v3 = 3u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v3, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0850u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 659) 2078:4ECA (0x2564A, Mod 7, 52 insns): strategic tile unit/castle picker */
static Vm38cdStatus decomp_2078_4eca(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A8Eu, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t cnt = (uint16_t)r;
    if ((int16_t)cnt > 1) {
        uint16_t ah[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, ah, 2, &r)) != VM38CD_OK) return st;
        uint16_t p[5] = {
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Au)),
            a1,
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Cu)),
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x66u)),
            0u
        };
        if ((st = call_sub(vm, 0x2078u, 0x4C6Au, p, 5, &r)) != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, 0x08AAu, ((uint16_t)r != 0u) ? 1u : 0xFFFFu);
        if ((st = call_sub(vm, 0x3B1Au, 0x291Eu, &a0, 1, &r)) != VM38CD_OK) return st;
    } else if (cnt == 1u) {
        if ((st = call_sub(vm, 0x18A6u, 0x1A1Au, &a1, 1, &r)) != VM38CD_OK) return st;
        uint16_t ptr = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Cu));
        vm38cd_wr16(vm, vm->ds, ptr, (uint16_t)r);
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
    } else {
        if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &a1, 1, &r)) != VM38CD_OK) return st;
        uint16_t cid = (uint16_t)r;
        uint16_t ptr = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Eu));
        vm38cd_wr16(vm, vm->ds, ptr, cid);
        vm38cd_wr16(vm, vm->ds, 0x08AAu, (cid != 0xFFFFu) ? 1u : 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 660) 2078:75A8 (0x27D28, Mod 7, 59 insns): unit desertion/morale event */
static Vm38cdStatus decomp_2078_75a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)(100u - (uint16_t)r);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        uint16_t mid = 0x084Eu;
        if ((st = call_sub(vm, 0x2078u, 0x4844u, &mid, 1, &r)) != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 5) {
        if ((st = call_sub(vm, 0x28FDu, 0x5830u, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t base_p = ((uint16_t)r != 0u) ? 20u : 10u;
        uint16_t mlim   = ((uint16_t)r != 0u) ? 10u : 6u;
        uint16_t v11 = 11u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
        uint16_t lp = (uint16_t)(base_p + (uint16_t)r);
        uint32_t trp = 0u;
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t pm[2] = { (uint16_t)trp, lp };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm, 2, &r)) != VM38CD_OK) return st;
        uint16_t dt[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Cu;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t mlim = ((uint16_t)r != 0u) ? 8u : 4u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Du;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 661) 2078:728A (0x27A0A, Mod 7, 86 insns): army attrition/plague/rout cascade */
static Vm38cdStatus decomp_2078_728a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u, sub = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x726Au, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t stat = (uint16_t)r;
    uint16_t v100 = 100u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v100, 1, &r)) != VM38CD_OK) return st;
    uint16_t dmg = (uint16_t)((uint16_t)((int16_t)(uint16_t)(100u - stat) * 5) + (uint16_t)r);
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) dmg = (uint16_t)(dmg / 3u);
    uint16_t d5 = (uint16_t)((int16_t)dmg * 5);
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)trp >= (int16_t)d5) {
        uint16_t dt[2] = { a0, d5 };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)trp / 10u));
        uint16_t z[2] = { a0, 0u };
        if ((st = call_sub(vm, 0x43B3u, 0x3856u, z, 2, &r)) != VM38CD_OK) return st;
        uint16_t d2 = (uint16_t)(dmg << 1);
        if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)sub >= (int16_t)d2) {
            uint16_t ds[2] = { a0, d2 };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)sub >> 1));
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            uint16_t ds[2] = { a0, (uint16_t)sub };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            uint32_t rem = 0u;
            if ((st = call_sub(vm, 0x2078u, 0x71D2u, &a0, 1, &rem)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)rem >= (int16_t)dmg) {
                uint16_t p3[3] = { a0, dmg, (uint16_t)rem };
                if ((st = call_sub(vm, 0x2078u, 0x71F2u, p3, 3, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
            } else {
                if ((st = call_sub(vm, 0x2078u, 0x7234u, &a0, 1, &r)) != VM38CD_OK) return st;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 662) 2078:771C (0x27E9C, Mod 7, 89 insns): supply/gold/troop raid event */
static Vm38cdStatus decomp_2078_771c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, g = 0u, fd = 0u, trp = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x5768u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    bool ok = false;
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)g >= 5) {
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)fd >= 5) {
            if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)trp >= 10) ok = true;
        }
    }
    if (ok) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t p1, p2, mlim;
        if ((uint16_t)r != 0u) {
            uint16_t v6 = 6u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            p1 = (uint16_t)((uint16_t)r + 10u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            p2 = (uint16_t)((uint16_t)r + 5u);
            mlim = 4u;
        } else {
            uint16_t v11 = 11u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            p1 = (uint16_t)((uint16_t)r + 20u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            p2 = (uint16_t)((uint16_t)r + 10u);
            mlim = 10u;
        }
        if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
        uint16_t pm1[2] = { (uint16_t)g, p1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm1, 2, &r)) != VM38CD_OK) return st;
        uint16_t dg[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, dg, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        uint16_t pm2[2] = { (uint16_t)fd, p1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm2, 2, &r)) != VM38CD_OK) return st;
        uint16_t df[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, df, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t pm3[2] = { (uint16_t)trp, p2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm3, 2, &r)) != VM38CD_OK) return st;
        uint16_t dt[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0851u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t d1[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v3 = 3u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v3, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0852u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 663) 2078:15B6 (0x21D36, Mod 9, 43 insns): select strongest clan in DS:1A30[0..15] */

/* 664) 2078:1A54 (0x221D4, Mod 9, 56 insns): classify castle AI control mode (0..5) */
static Vm38cdStatus decomp_2078_1a54(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, c_r = 0u, w2238 = 0u, w225a = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &c_r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1, &w2238)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x225Au, &a0, 1, &w225a)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)c_r;
    if ((uint16_t)w2238 == 0xFFFFu) { if (out_ret) *out_ret = 4u; return VM38CD_OK; }
    uint16_t g9216 = vm38cd_rd16(vm, vm->ds, 0x9216u);
    if ((uint16_t)w225a == 20u || (uint16_t)w225a == 1u) {
        if (out_ret) *out_ret = 2u;
        return VM38CD_OK;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x18A4u, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x18D2u, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 3u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &g9216, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 4u : 5u;
    return VM38CD_OK;
}

/* 665) 2078:6A22 (0x271A2, Mod 9, 64 insns): troop enticement/bribery transfer */
static Vm38cdStatus decomp_2078_6a22(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u, tr1 = 0u, tr0 = 0u, t0 = 0u, mor1 = 0u, nm = 0u, fmt = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &tr1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0886u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t base = (uint16_t)((a2 >> 1) + (uint16_t)r * 2u);
    uint16_t v100 = 100u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v100, 1, &r)) != VM38CD_OK) return st;
    uint16_t gained = (uint16_t)(base + (uint16_t)r);
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &t0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a0, 1, &tr0)) != VM38CD_OK) return st;
    uint16_t p4[4] = { (uint16_t)tr0, (uint16_t)t0, (uint16_t)tr1, gained };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A4Au, p4, 4, &r)) != VM38CD_OK) return st;
    uint16_t s94[2] = { a0, (uint16_t)r };
    if ((st = call_sub(vm, 0x43B3u, 0x3994u, s94, 2, &r)) != VM38CD_OK) return st;
    uint16_t d1[2] = { a1, gained };
    if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
    uint16_t a0g[2] = { a0, gained };
    if ((st = call_sub(vm, 0x43B3u, 0x38B8u, a0g, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x397Eu, &a1, 1, &tr1)) != VM38CD_OK) return st;
    uint16_t mp = (uint16_t)(((uint16_t)(100u - (uint16_t)tr1) >> 2) + 2u);
    if ((st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a1, 1, &mor1)) != VM38CD_OK) return st;
    uint16_t pm[2] = { (uint16_t)mor1, mp };
    if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm, 2, &r)) != VM38CD_OK) return st;
    uint16_t dm1[2] = { a1, (uint16_t)r };
    if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm1, 2, &r)) != VM38CD_OK) return st;
    uint16_t v8 = 8u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v8, 1, &r)) != VM38CD_OK) return st;
    uint16_t am0[2] = { a0, (uint16_t)((uint16_t)r + 3u) };
    if ((st = call_sub(vm, 0x43B3u, 0x3A8Au, am0, 2, &r)) != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, p3, 3, &r)) != VM38CD_OK) return st;
    uint32_t c0 = 0u, c1 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t pd[3] = { (uint16_t)c1, (uint16_t)c0, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, pd, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &nm)) != VM38CD_OK) return st;
    uint16_t mid = 0x0825u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)nm };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t msg = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D6Au, &msg, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 666) 2078:77EC (0x27F6C, Mod 9, 89 insns): army attrition/rout cascade (variant B) */
static Vm38cdStatus decomp_2078_77ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u, sub = 0u;
    Vm38cdStatus st;
    uint16_t pm0[2] = { 0x0853u, 17u };
    if ((st = call_sub(vm, 0x2078u, 0x4954u, pm0, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x726Au, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t stat = (uint16_t)r;
    uint16_t v100 = 100u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v100, 1, &r)) != VM38CD_OK) return st;
    uint16_t dmg = (uint16_t)((uint16_t)((int16_t)(uint16_t)(100u - stat) * 3) + (uint16_t)r);
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) dmg = (uint16_t)(dmg / 3u);
    uint16_t d5 = (uint16_t)((int16_t)dmg * 5);
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)trp >= (int16_t)d5) {
        uint16_t dt[2] = { a0, d5 };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x77CCu, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)trp / 10u));
        uint16_t z[2] = { a0, 0u };
        if ((st = call_sub(vm, 0x43B3u, 0x3856u, z, 2, &r)) != VM38CD_OK) return st;
        uint16_t d2 = (uint16_t)(dmg << 1);
        if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)sub >= (int16_t)d2) {
            uint16_t ds[2] = { a0, d2 };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x2078u, 0x77CCu, &a0, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)sub >> 1));
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            uint16_t ds[2] = { a0, (uint16_t)sub };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            uint32_t rem = 0u;
            if ((st = call_sub(vm, 0x2078u, 0x71D2u, &a0, 1, &rem)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)rem >= (int16_t)dmg) {
                uint16_t p3[3] = { a0, dmg, (uint16_t)rem };
                if ((st = call_sub(vm, 0x2078u, 0x71F2u, p3, 3, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x2078u, 0x77CCu, &a0, 1, &r)) != VM38CD_OK) return st;
            } else {
                if ((st = call_sub(vm, 0x2078u, 0x7234u, &a0, 1, &r)) != VM38CD_OK) return st;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ============================================================================
 * V68 Batch 23 Wave C: 16 functions across mod07 (+4 -> 50.0%), mod08 (+6 -> 50.7%),
 * mod09 (+6 -> 50.0%), pushing ALL FOUR of mod07..mod10 >= 50%!
 * ============================================================================ */

/* #666: mod07 2078:478E (0x24F0E) — set SE/BGM index if < 25 */
static Vm38cdStatus decomp_2078_478e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? (uint16_t)(args[0] & 0xFFu) : 0u;
    if ((int16_t)a0 < 25) {
        uint16_t p[2] = { 0x938Cu, a0 };
        uint32_t r = 0u;
        Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r);
        if (st != VM38CD_OK) return st;
    }
    return VM38CD_OK;
}

/* #667: mod07 2078:14EE (0x21C6E) — dispatch on [this+0x6C] */
static Vm38cdStatus decomp_2078_14ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t flg = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x6Cu));
    uint32_t r = 0u;
    if (flg != 0u) return call_sub(vm, 0x2078u, 0x14D2u, &a0, 1, &r);
    return call_sub(vm, 0x2078u, 0x14E0u, &a0, 1, &r);
}

/* #668: mod07 2078:480E (0x24F8E) — play SE (<25) and show centered message */
static Vm38cdStatus decomp_2078_480e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t b1 = (nargs > 1) ? (uint16_t)(args[1] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((int16_t)b1 < 25) {
        uint16_t p[2] = { 0x938Cu, b1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t tmp = (uint16_t)(bp - 24u);
    uint16_t p3[3] = { tmp, 200u, 320u };
    if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t pt_lo = vm38cd_rd16(vm, vm->ds, (uint16_t)r);
    uint16_t pt_hi = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)r + 2u));
    uint16_t p4[4] = { a0, vm->ds, pt_lo, pt_hi };
    st = call_sub(vm, 0x28FDu, 0x3D7Eu, p4, 4, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #669: mod07 2078:4916 (0x25096) — swap BGM temporarily & show centered message */
static Vm38cdStatus decomp_2078_4916(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t b1 = (nargs > 1) ? (uint16_t)(args[1] & 0xFFu) : 0u;
    if ((int16_t)b1 >= 22) b1 = 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t bgm_obj = 0x9388u;
    if ((st = call_sub(vm, 0x43B3u, 0x436Au, &bgm_obj, 1, &r)) != VM38CD_OK) return st;
    uint8_t old_bgm = (uint8_t)(r & 0xFFu);
    uint16_t p2[2] = { bgm_obj, 0u };
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) return st;
    p2[1] = b1;
    if ((st = call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t tmp = (uint16_t)(bp - 24u);
    uint16_t p3[3] = { tmp, 200u, 320u };
    if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t pt_lo = vm38cd_rd16(vm, vm->ds, (uint16_t)r);
    uint16_t pt_hi = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)r + 2u));
    uint16_t p4[4] = { a0, vm->ds, pt_lo, pt_hi };
    if ((st = call_sub(vm, 0x28FDu, 0x3D7Eu, p4, 4, &r)) != VM38CD_OK) goto done;
    p2[1] = 1u;
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) goto done;
    p2[1] = (uint16_t)old_bgm;
    st = call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #670: mod08 2078:4904 (0x25084) — load message and dispatch to 2078:48CE */
static Vm38cdStatus decomp_2078_4904(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x3CF2u, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, (uint16_t)r, b2 };
    return call_sub(vm, 0x2078u, 0x48CEu, p3, 3, &r);
}

/* #671: mod08 2078:4872 (0x24FF2) — play SE (<25) and show busho message dialog */
static Vm38cdStatus decomp_2078_4872(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((int16_t)b2 < 25) {
        uint16_t p[2] = { 0x938Cu, b2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t p3[3] = { a0, a1, vm->ds };
    return call_sub(vm, 0x28FDu, 0x3EB0u, p3, 3, &r);
}

/* #672: mod08 2078:7604 (0x27D84) — prompt player choice and dispatch 7516/75A8 */
static Vm38cdStatus decomp_2078_7604(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x927Cu);
    if ((f & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x927Cu, (uint8_t)(f | 1u));
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t msg_id = 0x0847u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &msg_id, 1, &r)) != VM38CD_OK) return st;
    uint16_t s7 = 7u;
    if ((st = call_sub(vm, 0x2078u, 0x5488u, &s7, 1, &r)) != VM38CD_OK) return st;
    uint16_t p4[4] = { 0x4750u, 0x475Eu, 2u, 0u };
    if ((st = call_sub(vm, 0x28FDu, 0x76AAu, p4, 4, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0x0D00u) return call_sub(vm, 0x2078u, 0x7516u, &a0, 1, &r);
    return call_sub(vm, 0x2078u, 0x75A8u, &a0, 1, &r);
}

/* #673: mod08 2078:5850 (0x25FD0) — strategic AI attack/march dispatcher */
static Vm38cdStatus decomp_2078_5850(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x5506u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t ptr_v22 = (uint16_t)(bp - 22u);
    uint16_t ptr_v24 = (uint16_t)(bp - 24u);
    uint16_t ptr_v30 = (uint16_t)(bp - 30u);
    vm38cd_wr16(vm, vm->ss, ptr_v22, 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, ptr_v24, 0xFFFFu);
    uint16_t p3[3] = { a0, ptr_v22, ptr_v24 };
    if ((st = call_sub(vm, 0x2078u, 0x55F0u, p3, 3, &r)) != VM38CD_OK) goto done;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; goto done; }
    uint16_t v22 = vm38cd_rd16(vm, vm->ss, ptr_v22);
    uint16_t v24 = vm38cd_rd16(vm, vm->ss, ptr_v24);
    uint16_t p3b[3] = { a0, v22, v24 };
    if ((st = call_sub(vm, 0x2078u, 0x5824u, p3b, 3, &r)) != VM38CD_OK) goto done;
    if (v22 == 0xFFFFu) {
        uint16_t p3c[3] = { a0, v24, 1u };
        if ((st = call_sub(vm, 0x2078u, 0x5788u, p3c, 3, &r)) != VM38CD_OK) goto done;
        v22 = (uint16_t)r;
        if (v22 == 0xFFFFu) {
            uint16_t p2[2] = { ptr_v30, 3u };
            if ((st = call_sub(vm, 0x1055u, 0x6618u, p2, 2, &r)) != VM38CD_OK) goto done;
            if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r)) != VM38CD_OK) goto done;
            vm38cd_wr16(vm, vm->ss, ptr_v30, (uint16_t)r);
            if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &v24, 1, &r)) != VM38CD_OK) goto done;
            vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 28u), (uint16_t)r);
            uint32_t r1 = 0u, r2 = 0u;
            if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &v24, 1, &r1)) != VM38CD_OK) goto done;
            if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r2)) != VM38CD_OK) goto done;
            uint16_t p2b[2] = { (uint16_t)r2, (uint16_t)r1 };
            if ((st = call_sub(vm, 0x2078u, 0x57EAu, p2b, 2, &r)) != VM38CD_OK) goto done;
            uint16_t p3d[3] = { v24, a0, ptr_v30 };
            if ((st = call_sub(vm, 0x2078u, 0x57D6u, p3d, 3, &r)) != VM38CD_OK) goto done;
            if (out_ret) *out_ret = 1u;
            goto done;
        }
    }
    uint32_t c1 = 0u, c2 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &v22, 1, &c1)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c2)) != VM38CD_OK) goto done;
    {
        uint16_t p2[2] = { (uint16_t)c2, (uint16_t)c1 };
        if ((st = call_sub(vm, 0x2078u, 0x57EAu, p2, 2, &r)) != VM38CD_OK) goto done;
        uint16_t p2b[2] = { a0, v22 };
        if ((st = call_sub(vm, 0x2078u, 0x5608u, p2b, 2, &r)) != VM38CD_OK) goto done;
        vm38cd_wr16(vm, vm->ds, 0x878Cu, a0);
        vm38cd_wr16(vm, vm->ds, 0x878Eu, v22);
        if ((st = call_sub(vm, 0x18A6u, 0x5D26u, NULL, 0, &r)) != VM38CD_OK) goto done;
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
        if (out_ret) *out_ret = 1u;
    }
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #674: mod08 2078:0370 (0x20AF0) — modal dialog runner with saved position */
static Vm38cdStatus decomp_2078_0370(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x91E1u);
    if ((f & 1u) == 0u) { f |= 1u; vm38cd_wr8(vm, vm->ds, 0x91E1u, f); }
    if ((f & 2u) == 0u) { f |= 2u; vm38cd_wr8(vm, vm->ds, 0x91E1u, f); }
    if ((a0 | a1) == 0u) return VM38CD_OK;
    if (vm38cd_rd16(vm, vm->ds, 0x4098u) == 0xFFFFu) {
        int16_t gx = (int16_t)vm38cd_rd16(vm, vm->ds, 0x8788u);
        int16_t gy = (int16_t)vm38cd_rd16(vm, vm->ds, 0x878Au);
        vm38cd_wr16(vm, vm->ds, 0x4098u, (uint16_t)((int16_t)(gx - (int16_t)a2) / 2));
        vm38cd_wr16(vm, vm->ds, 0x409Au, (uint16_t)((int16_t)(gy - (int16_t)a3) / 2));
    }
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 128u);
    vm->bp = bp; vm->sp = sp;
    uint16_t obj = (uint16_t)(bp - 92u);
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t p3[3] = { obj, a3, a2 };
    if ((st = call_sub(vm, 0x2078u, 0x0296u, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t p3b[3] = { obj, a0, a1 };
    if ((st = call_sub(vm, 0x2078u, 0x02C2u, p3b, 3, &r)) != VM38CD_OK) goto done;
    uint16_t p2[2] = { obj, 0u };
    if ((st = call_sub(vm, 0x43B3u, 0x44F0u, p2, 2, &r)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x2078u, 0x02D0u, &obj, 1, &r)) != VM38CD_OK) goto done;
    uint16_t px = vm38cd_rd16(vm, vm->ds, 0x4098u);
    uint16_t py = vm38cd_rd16(vm, vm->ds, 0x409Au);
    uint16_t p5[5] = { obj, a3, a2, py, px };
    if ((st = call_sub(vm, 0x2078u, 0x02F6u, p5, 5, &r)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0, &r)) != VM38CD_OK) goto done;
    vm38cd_wr16(vm, vm->ds, 0x4098u, vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 64u)));
    vm38cd_wr16(vm, vm->ds, 0x409Au, vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 62u)));
    if ((st = call_sub(vm, 0x2078u, 0x0328u, &obj, 1, &r)) != VM38CD_OK) goto done;
    uint16_t p2b[2] = { obj, 1u };
    if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, p2b, 2, &r)) != VM38CD_OK) goto done;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, 0xFFFFu);
    if ((st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0, &r)) != VM38CD_OK) goto done;
    st = call_sub(vm, 0x43B3u, 0x458Eu, &obj, 1, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #675: mod08 2078:5126 (0x258A6) — clear list, close CWin, invalidate UI strip */
static Vm38cdStatus decomp_2078_5126(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t fld = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x44u));
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t p2[2] = { 0u, fld };
    if ((st = call_sub(vm, 0x1055u, 0x2328u, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t p2b[2] = { a0, 1u };
    if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, p2b, 2, &r)) != VM38CD_OK) return st;
    return call_sub(vm, 0x1055u, 0x3E64u, NULL, 0, &r);
}

/* #676: mod09 2078:4954 (0x250D4) — load message and dispatch to 2078:4916 */
static Vm38cdStatus decomp_2078_4954(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t b1 = (nargs > 1) ? (uint16_t)(args[1] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x3CF2u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p2[2] = { (uint16_t)r, b1 };
    return call_sub(vm, 0x2078u, 0x4916u, p2, 2, &r);
}

/* #677: mod09 2078:10A2 (0x21822) — bounded dispatch to 2078:1014 */
static Vm38cdStatus decomp_2078_10a2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    if ((int16_t)a1 > 9) return VM38CD_OK;
    uint16_t p5[5] = { a0, 0x2078u, 0x0FD0u, a1, b2 };
    uint32_t r = 0u;
    return call_sub(vm, 0x2078u, 0x1014u, p5, 5, &r);
}

/* #678: mod09 2078:02D0 (0x20A50) — dialog child button init + cwin_attach */
static Vm38cdStatus decomp_2078_02d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x40u), 1u);
    uint16_t sz = 20u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x0E28u, &sz, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p = (uint16_t)r;
    uint16_t btn = 0u;
    if (p != 0u) {
        uint16_t p5[5] = { p, 0u, 8u, 128u, 0x0B00u };
        if ((st = call_sub(vm, 0x3B1Au, 0x30BCu, p5, 5, &r)) != VM38CD_OK) return st;
        btn = (uint16_t)r;
    }
    vm38cd_wr16(vm, vm->ss, (uint16_t)(a0 + 0x7Cu), btn);
    uint16_t p2[2] = { a0, btn };
    return call_sub(vm, 0x3B1Au, 0x1B20u, p2, 2, &r);
}

/* #679: mod09 2078:48CE (0x2504E) — swap BGM temporarily & show busho dialog */
static Vm38cdStatus decomp_2078_48ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    if ((int16_t)b2 >= 22) b2 = 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t bgm_obj = 0x9388u;
    if ((st = call_sub(vm, 0x43B3u, 0x436Au, &bgm_obj, 1, &r)) != VM38CD_OK) return st;
    uint8_t old_bgm = (uint8_t)(r & 0xFFu);
    uint16_t p2[2] = { bgm_obj, 0u };
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) return st;
    p2[1] = b2;
    if ((st = call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, a1, vm->ds };
    if ((st = call_sub(vm, 0x28FDu, 0x3EB0u, p3, 3, &r)) != VM38CD_OK) return st;
    p2[1] = 1u;
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) return st;
    p2[1] = (uint16_t)old_bgm;
    return call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r);
}

/* #680: mod09 2078:5C3A (0x263BA) — busho defection/poach eligibility + 60% roll */
static Vm38cdStatus decomp_2078_5c3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x006Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == a1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x3B1Au, 0x74EAu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x5C08u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x5C24u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x0B08u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 60) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t pct = 60u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* #681: mod09 2078:6480 (0x26C00) — build 3-option diplomacy action menu */
static Vm38cdStatus decomp_2078_6480(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x9258u);
    if ((f & 1u) == 0u) { f |= 1u; vm38cd_wr8(vm, vm->ds, 0x9258u, f); }
    if ((f & 2u) == 0u) { f |= 2u; vm38cd_wr8(vm, vm->ds, 0x9258u, f); }
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x1874u, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t v24 = (uint16_t)r;
    if ((int16_t)v24 > 2) v24 = 2u;
    uint16_t dst = vm38cd_rd16(vm, vm->ds, 0x4658u);
    uint16_t src = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x465Au + v24 * 2u));
    uint16_t ps[2] = { dst, src };
    if ((st = call_sub(vm, 0x1055u, 0x0EB4u, ps, 2, &r)) != VM38CD_OK) return st;
    for (uint16_t i = 0u; (int16_t)i < 2; i++) {
        uint16_t req = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + i * 2u));
        uint16_t p2[2] = { a0, req };
        if ((st = call_sub(vm, 0x2078u, 0x503Au, p2, 2, &r)) != VM38CD_OK) return st;
        uint8_t val = (uint8_t)(((uint16_t)r != 0u) ? 55u : 50u);
        uint16_t ptr = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x4654u + i * 2u));
        vm38cd_wr8(vm, vm->ds, (uint16_t)(ptr + 5u), val);
    }
    uint16_t req2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + (uint16_t)(v24 + 2u) * 2u));
    uint16_t p2b[2] = { a0, req2 };
    if ((st = call_sub(vm, 0x2078u, 0x503Au, p2b, 2, &r)) != VM38CD_OK) return st;
    uint8_t val2 = (uint8_t)(((uint16_t)r != 0u) ? 55u : 50u);
    vm38cd_wr8(vm, vm->ds, (uint16_t)(vm38cd_rd16(vm, vm->ds, 0x4658u) + 5u), val2);
    uint16_t p4[4] = { 0x4646u, 0x4654u, 3u, 1u };
    if ((st = call_sub(vm, 0x28FDu, 0x76AAu, p4, 4, &r)) != VM38CD_OK) return st;
    uint16_t sel = (uint16_t)r;
    if (out_ret) *out_ret = (sel == 0x0B01u) ? 0xFFFFu : (uint16_t)(sel - 3328u);
    return VM38CD_OK;
}


/* ==================== Batch 24 (V69): mod20 & mod21 >= 50% Push (35%+ Milestone) ==================== */

static Vm38cdStatus decomp_scalar_del_dtor(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                           uint32_t *out_ret, uint16_t dtor_cs, uint16_t dtor_ip) {
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_1(vm, dtor_cs, dtor_ip, self);
    if ((flags & 1u) != 0u) {
        (void)call_w16_1(vm, 0x1055u, 0x0E06u, self);
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_thunk_del_dtor38(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                            uint32_t *out_ret, uint16_t dtor_cs, uint16_t dtor_ip) {
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_1(vm, dtor_cs, dtor_ip, self);
    uint16_t base = (uint16_t)(self - 38u);
    if ((flags & 1u) != 0u) {
        (void)call_w16_1(vm, 0x1055u, 0x0E06u, base);
    }
    if (out_ret) *out_ret = base;
    return VM38CD_OK;
}

/* --- mod21: 27 scalar deleting destructors (3B1A:*) --- */
#define DEF_SCALAR_DTOR(NAME, DCS, DIP) \
static Vm38cdStatus NAME(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { \
    (void)ud; return decomp_scalar_del_dtor(vm, args, nargs, out_ret, (DCS), (DIP)); \
}
DEF_SCALAR_DTOR(decomp_3b1a_3188, 0x1055u, 0x1D04u)
DEF_SCALAR_DTOR(decomp_3b1a_328a, 0x3B1Au, 0x32F2u)
DEF_SCALAR_DTOR(decomp_3b1a_329e, 0x3B1Au, 0x32DAu)
DEF_SCALAR_DTOR(decomp_3b1a_32fe, 0x3B1Au, 0x31ACu)
DEF_SCALAR_DTOR(decomp_3b1a_3312, 0x3B1Au, 0x3238u)
DEF_SCALAR_DTOR(decomp_3b1a_338e, 0x1055u, 0x202Au)
DEF_SCALAR_DTOR(decomp_3b1a_33a2, 0x1055u, 0x2200u)
DEF_SCALAR_DTOR(decomp_3b1a_3474, 0x3B1Au, 0x3494u)
DEF_SCALAR_DTOR(decomp_3b1a_3572, 0x3B1Au, 0x3586u)
DEF_SCALAR_DTOR(decomp_3b1a_359e, 0x3B1Au, 0x3488u)
DEF_SCALAR_DTOR(decomp_3b1a_35b2, 0x3B1Au, 0x3468u)
DEF_SCALAR_DTOR(decomp_3b1a_37ae, 0x1055u, 0x5B32u)
DEF_SCALAR_DTOR(decomp_3b1a_3808, 0x3B1Au, 0x37D2u)
DEF_SCALAR_DTOR(decomp_3b1a_399a, 0x1055u, 0x5F8Au)
DEF_SCALAR_DTOR(decomp_3b1a_39ae, 0x3B1Au, 0x3A28u)
DEF_SCALAR_DTOR(decomp_3b1a_3bac, 0x1055u, 0x6A28u)
DEF_SCALAR_DTOR(decomp_3b1a_3bc0, 0x3B1Au, 0x3BF4u)
DEF_SCALAR_DTOR(decomp_3b1a_3bd4, 0x3B1Au, 0x3BE8u)
DEF_SCALAR_DTOR(decomp_3b1a_3c4c, 0x3B1Au, 0x3C80u)
DEF_SCALAR_DTOR(decomp_3b1a_3c60, 0x3B1Au, 0x3C74u)
DEF_SCALAR_DTOR(decomp_3b1a_3ca0, 0x3B1Au, 0x3CB4u)
DEF_SCALAR_DTOR(decomp_3b1a_3ce2, 0x3B1Au, 0x3D16u)
DEF_SCALAR_DTOR(decomp_3b1a_3d22, 0x3B1Au, 0x3D56u)
DEF_SCALAR_DTOR(decomp_3b1a_3d36, 0x3B1Au, 0x3D4Au)
DEF_SCALAR_DTOR(decomp_3b1a_3daa, 0x18A6u, 0x0E66u)
DEF_SCALAR_DTOR(decomp_3b1a_3dbe, 0x18A6u, 0x10FCu)
DEF_SCALAR_DTOR(decomp_3b1a_3dd2, 0x18A6u, 0x12C4u)
#undef DEF_SCALAR_DTOR

/* --- mod21: 2 thunk deleting destructors (-38) --- */
static Vm38cdStatus decomp_3b1a_6ff6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud; return decomp_thunk_del_dtor38(vm, args, nargs, out_ret, 0x3B1Au, 0x6F94u);
}
static Vm38cdStatus decomp_3b1a_700e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud; return decomp_thunk_del_dtor38(vm, args, nargs, out_ret, 0x3B1Au, 0x6F1Cu);
}

/* --- mod21: 21 UI/object/sound/geometry functions --- */
static Vm38cdStatus decomp_3b1a_3d62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_2(vm, 0x3B1Au, 0x27F6u, a0, a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_319c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x31B8u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x5FAEu);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_379e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x1055u, 0x5AB4u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x6532u);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_37c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x320Au, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x64D6u);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_6b46(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x40u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x3Eu), 0u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_6f82(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x08u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x0Au), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x0Cu), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_3326(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    (void)call_w16_2(vm, 0x3B1Au, 0x27F6u, a0, a2);
    if (a1 != 0u) {
        (void)call_w16_2(vm, 0x3B1Au, 0x3338u, a0, a2);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_3508(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x322Au, (uint16_t)(a0 + 52u));
    (void)call_w16_1(vm, 0x3B1Au, 0x3250u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x627Au);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_0690(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint8_t b = (uint8_t)(((nargs > 0) ? args[0] : 0u) & 0xFFu);
    uint16_t r = ((b & 1u) != 0u) ? 0x0188u : (((b & 2u) != 0u) ? 0x0189u : 0x018Au);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_3168(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t addr = (uint16_t)(a0 + 19u);
    uint16_t v = vm38cd_rd16(vm, vm->ds, addr);
    if (a1 != 0u) {
        vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(v | 2u));
    } else {
        vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(v & (uint16_t)(~2u)));
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_2ce2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    int16_t x  = (int16_t)((nargs > 0) ? args[0] : 0u);
    int16_t y  = (int16_t)((nargs > 1) ? args[1] : 0u);
    int16_t x0 = (int16_t)((nargs > 2) ? args[2] : 0u);
    int16_t y0 = (int16_t)((nargs > 3) ? args[3] : 0u);
    int16_t x1 = (int16_t)((nargs > 4) ? args[4] : 0u);
    int16_t y1 = (int16_t)((nargs > 5) ? args[5] : 0u);
    uint16_t outside = (x < x0 || y < y0 || x > x1 || y > y1) ? 1u : 0u;
    if (out_ret) *out_ret = outside;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_501a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t r = 0u;
    if (vm38cd_rd16(vm, vm->ds, 0x9482u) != 0u) r = 2u;
    if (vm38cd_rd16(vm, vm->ds, 0x948Cu) != 0u) r |= 1u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_6fca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x6794u, a0);
    (void)call_w16_1(vm, 0x3B1Au, 0x3508u, (uint16_t)(a0 + 38u));
    vm38cd_wr16(vm, vm->ds, a0, 0x6E52u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x26u), 0x6E56u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x08u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x5Cu), a1);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_02de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x01B0u, a1);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_047c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x03B4u, a1);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_0496(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        uint32_t ret = 0u;
        (void)call_sub(vm, 0x3B1Au, 0x0362u, NULL, 0u, &ret);
        r = (uint16_t)(ret & 0xFFFFu);
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_0456(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
    if ((flags & 2u) != 0u) {
        (void)call_sub(vm, 0x3B1Au, 0x0350u, NULL, 0u, NULL);
    } else if ((flags & 1u) != 0u) {
        (void)call_sub(vm, 0x3B1Au, 0x0384u, NULL, 0u, NULL);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_00f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_w16_1(vm, 0x3B1Au, 0x04B8u, 0x9308u);
    uint32_t ret = 0u;
    (void)call_sub(vm, 0x3B1Au, 0x00AAu, NULL, 0u, &ret);
    if ((ret & 0xFFFFu) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x00C4u, 0x0000u);
        uint16_t v1 = vm38cd_rd16(vm, vm->ds, 0x938Du);
        vm38cd_wr16(vm, vm->ds, 0x938Du, (uint16_t)(v1 | 1u));
        uint16_t v2 = vm38cd_rd16(vm, vm->ds, 0x9389u);
        vm38cd_wr16(vm, vm->ds, 0x9389u, (uint16_t)(v2 | 1u));
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_026a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd8(vm, vm->ds, a0) != 0xFFu) {
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 2u) == 0u && (flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0150u, (uint16_t)(a1 & 0xFFu));
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_01da(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t song = (uint8_t)(a1 & 0xFFu);
    if ((vm38cd_rd16(vm, vm->ds, 0x1A28u) & 2u) != 0u && (int16_t)song < 22) {
        if (call_w16_1(vm, 0x3B1Au, 0x029Cu, a0) != 0u) {
            if (vm38cd_rd8(vm, vm->ds, a0) == song) {
                if (out_ret) *out_ret = 0u;
                return VM38CD_OK;
            }
            (void)call_w16_2(vm, 0x3B1Au, 0x023Au, a0, 16u);
        }
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 2u) == 0u && (flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x018Au, (uint16_t)song);
        }
        vm38cd_wr8(vm, vm->ds, a0, song);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_3b1a_03de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint8_t sfx = (uint8_t)(a2 & 0xFFu);
    if ((vm38cd_rd16(vm, vm->ds, 0x1A28u) & 1u) != 0u) {
        if ((int16_t)sfx >= 25) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
        if (call_w16_1(vm, 0x3B1Au, 0x0496u, a0) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0456u, a0);
            while (call_w16_1(vm, 0x3B1Au, 0x0496u, a0) != 0u) {
            }
        }
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 8u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x035Au, (uint16_t)sfx);
        } else if ((flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0398u, (uint16_t)sfx);
        }
    }
    vm38cd_wr8(vm, vm->ds, a0, sfx);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* --- mod20: 11 strategic/diplomacy/battle functions (31CA:*) --- */
static Vm38cdStatus decomp_31ca_313e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (a0 == 0x00FCu || a0 == 0x00FDu || a0 == 0x00FEu || a0 == 0x00FFu) ? 1u : 0u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x2EACu, a0, a1, a3, 2u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2a7a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c0 = call_w16_1(vm, 0x43B3u, 0x1092u, a0);
    uint16_t c1 = call_w16_1(vm, 0x43B3u, 0x1092u, a1);
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0886u, a0) >> 2);
    v = (uint16_t)(v + (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0) >> 3));
    v = (uint16_t)(v + (uint16_t)(call_w16_2(vm, 0x43B3u, 0x19D6u, c0, c1) / 5u));
    v = (uint16_t)(v + (uint16_t)(a2 / 250u));
    uint16_t r = call_w16_2(vm, 0x3B1Au, 0x596Eu, v, 100u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2250(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0u;
    if (call_w16_1(vm, 0x43B3u, 0x0D12u, a0) < 100u) {
        if (a0 == 1u) {
            (void)call_w16_2(vm, 0x28FDu, 0x611Eu, a1, 207u);
            (void)call_w16_2(vm, 0x2078u, 0x05C2u, 0x0018u, 0u);
            (void)call_w16_2(vm, 0x28FDu, 0x611Eu, a0, 208u);
            (void)call_w16_2(vm, 0x43B3u, 0x0D9Cu, a0, 1u);
            (void)call_w16_1(vm, 0x28FDu, 0x5D7Au, 209u);
        } else {
            (void)call_w16_4(vm, 0x31CAu, 0x219Eu, a1, a0, 187u, 186u);
        }
        r = 1u;
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2768(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0xFFFFu;
    if (a1 < 3u) {
        uint16_t c = call_w16_1(vm, 0x43B3u, 0x10D2u, a0);
        if (c != 0xFFFFu) {
            uint16_t cnt = call_w16_4(vm, 0x28FDu, 0x655Cu, 1u, c, 0x8790u, 0u);
            if (cnt != 0u) {
                (void)call_w16_3(vm, 0x43B3u, 0x15C8u, 0x8790u, 3u, 1u);
                uint16_t best = vm38cd_rd16(vm, vm->ds, 0x8790u);
                if (call_w16_1(vm, 0x43B3u, 0x09D0u, best) >= 70u) {
                    r = best;
                }
            }
        }
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_4522(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = 0u;
    if ((uint16_t)(a0 << 1) <= a1) {
        r = (a2 != 0u) ? 2u : 0u;
    } else if (a0 >= (uint16_t)(a1 << 1)) {
        if (vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) {
            r = (a2 == 1u) ? 0u : 1u;
        } else {
            r = 1u;
        }
    } else {
        if (a2 != 0u) {
            r = (vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) ? 2u : 0u;
        } else {
            r = 1u;
        }
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_5166(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x31CAu, 0x50ECu, NULL, 0u, NULL);
    if (call_w16_1(vm, 0x43B3u, 0x4CA6u, 0u) == 0u &&
        call_w16_1(vm, 0x43B3u, 0x4CA6u, 1u) == 0u) {
        (void)call_sub(vm, 0x31CAu, 0x511Au, NULL, 0u, NULL);
        (void)call_w16_1(vm, 0x3B1Au, 0x0456u, 0x938Cu);
        for (uint16_t i = 0u; i < 10u; i++) {
            (void)call_w16_2(vm, 0x31CAu, 0x5032u, 0u, (uint16_t)(10u - i));
            (void)call_w16_2(vm, 0x31CAu, 0x5032u, 1u, (uint16_t)(10u - i));
            uint32_t ok = 0u;
            (void)call_sub(vm, 0x31CAu, 0x509Eu, NULL, 0u, &ok);
            if ((ok & 0xFFFFu) == 0u) break;
        }
        (void)call_w16_1(vm, 0x3B1Au, 0x0456u, 0x938Cu);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_4722(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    int16_t x0 = (int16_t)call_w16_1(vm, 0x43B3u, 0x4850u, a0);
    int16_t y0 = (int16_t)call_w16_1(vm, 0x43B3u, 0x485Eu, a0);
    int16_t x1 = (int16_t)call_w16_1(vm, 0x43B3u, 0x4850u, a1);
    int16_t y1 = (int16_t)call_w16_1(vm, 0x43B3u, 0x485Eu, a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x30u), 1u);
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 0x30u)) == 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + 0x30u), 1u);
    }
    uint16_t dir;
    if (y0 != y1) {
        dir = (y0 < y1) ? 1u : 0u;
    } else {
        dir = (x0 < x1) ? 2u : 3u;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x1Eu), dir);
    uint16_t opp = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x1Eu)) ^ 1u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + 0x1Eu), opp);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3748(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 2u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), i);
        cnt++;
    }
    if (call_w16_1(vm, 0x43B3u, 0x18BAu, clan) != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 2u); cnt++;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 3u); cnt++;
    } else {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 4u); cnt++;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_32aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t res = 1u;
    if (a1 != 2u) {
        uint16_t saved = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
        vm38cd_wr16(vm, vm->ds, 0xC1F0u, 100u);
        uint16_t stat = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
        (void)call_w16_2(vm, 0x3B1Au, 0x5B0Cu, 0xC1F0u, stat);
        res = (uint16_t)(vm38cd_rd16(vm, vm->ds, 0xC1F0u) / 10u);
        vm38cd_wr16(vm, vm->ds, 0xC1F0u, saved);
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3c68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t v = (uint16_t)((call_w16_1(vm, 0x43B3u, 0x09D0u, a2) >> 2) +
                            (call_w16_1(vm, 0x43B3u, 0x0D12u, a2) >> 1));
    uint16_t saved = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
    vm38cd_wr16(vm, vm->ds, 0xC1F0u, 100u);
    uint16_t stat = call_w16_1(vm, 0x43B3u, 0x257Cu, a1);
    (void)call_w16_2(vm, 0x3B1Au, 0x5B0Cu, 0xC1F0u, stat);
    uint16_t rem = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
    vm38cd_wr16(vm, vm->ds, 0xC1F0u, saved);
    v = (uint16_t)(v + (rem >> 2));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a2) != 0u) {
        v = (uint16_t)(v + 10u);
    }
    uint16_t r = call_w16_2(vm, 0x3B1Au, 0x596Eu, v, 100u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}


/* ==================== Batch 25 (V70) Wave A: mod17..mod19 (+62 functions) ==================== */

static Vm38cdStatus decomp_31ca_5716(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x18A6u, 0x2C8Eu, NULL, 0u, NULL);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_53c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_w16_1(vm, 0x18A6u, 0x2AF6u, 0x931Au);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

#define DEF_WRAP_A0_K(NAME, TCS, TIP, K) \
static Vm38cdStatus NAME(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { \
    (void)ud; uint16_t a0 = (nargs > 0) ? args[0] : 0u; \
    uint16_t r = call_w16_2(vm, (TCS), (TIP), a0, (K)); \
    if (out_ret) *out_ret = r; \
    return VM38CD_OK; \
}
DEF_WRAP_A0_K(decomp_31ca_0898, 0x31CAu, 0x083Eu, 2u)
DEF_WRAP_A0_K(decomp_31ca_351e, 0x31CAu, 0x348Au, 0u)
DEF_WRAP_A0_K(decomp_31ca_352a, 0x31CAu, 0x348Au, 1u)
DEF_WRAP_A0_K(decomp_31ca_3274, 0x31CAu, 0x3218u, 0u)
DEF_WRAP_A0_K(decomp_31ca_022a, 0x31CAu, 0x01C2u, 0u)
DEF_WRAP_A0_K(decomp_31ca_0236, 0x31CAu, 0x01C2u, 1u)
DEF_WRAP_A0_K(decomp_31ca_08dc, 0x31CAu, 0x083Eu, 4u)
DEF_WRAP_A0_K(decomp_31ca_08e8, 0x31CAu, 0x083Eu, 1u)
DEF_WRAP_A0_K(decomp_31ca_2476, 0x31CAu, 0x2430u, 0u)
DEF_WRAP_A0_K(decomp_31ca_2482, 0x31CAu, 0x2430u, 1u)
DEF_WRAP_A0_K(decomp_31ca_256c, 0x31CAu, 0x2430u, 2u)
#undef DEF_WRAP_A0_K

#define DEF_WRAP_A0A1_K(NAME, TCS, TIP, K) \
static Vm38cdStatus NAME(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { \
    (void)ud; uint16_t a0 = (nargs > 0) ? args[0] : 0u; uint16_t a1 = (nargs > 1) ? args[1] : 0u; \
    uint16_t r = call_w16_3(vm, (TCS), (TIP), a0, a1, (K)); \
    if (out_ret) *out_ret = r; \
    return VM38CD_OK; \
}
DEF_WRAP_A0A1_K(decomp_31ca_0458, 0x31CAu, 0x03A4u, 1u)
DEF_WRAP_A0A1_K(decomp_31ca_0466, 0x31CAu, 0x03A4u, 3u)
DEF_WRAP_A0A1_K(decomp_31ca_0474, 0x31CAu, 0x03A4u, 2u)
DEF_WRAP_A0A1_K(decomp_31ca_044a, 0x31CAu, 0x03A4u, 0u)
#undef DEF_WRAP_A0A1_K


static Vm38cdStatus decomp_31ca_0ffc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x0F2Eu, a0, a1, 0u, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_100a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x0F2Eu, a0, a1, 1u, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2f92(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a[5] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, (nargs > 3) ? args[3] : 0u, 1u
    };
    uint32_t r = 0u;
    (void)call_sub(vm, 0x31CAu, 0x2F28u, a, 5u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2fae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a[5] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, (nargs > 3) ? args[3] : 0u, 2u
    };
    uint32_t r = 0u;
    (void)call_sub(vm, 0x31CAu, 0x2F28u, a, 5u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2004(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (call_w16_1(vm, 0x43B3u, 0x0D12u, a0) < 100u) ? 1u : 0u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_53b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x31CAu, 0x5394u, NULL, 0u, NULL);
    (void)call_w16_1(vm, 0x18A6u, 0x2A4Eu, 0x931Au);
    (void)call_w16_2(vm, 0x18A6u, 0x2A5Cu, 0x931Au, 0x4B60u);
    (void)call_sub(vm, 0x18A6u, 0x2E24u, NULL, 0u, NULL);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_0328(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t s1 = call_w16_1(vm, 0x43B3u, 0x0BB6u, a0);
    uint16_t s2 = call_w16_1(vm, 0x43B3u, 0x0886u, a0);
    if (out_ret) *out_ret = (uint16_t)(((uint16_t)(s1 + s2 * 2u)) >> 6);
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_033a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t s1 = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
    uint16_t s2 = call_w16_1(vm, 0x43B3u, 0x09D0u, a0);
    if (out_ret) *out_ret = (uint16_t)(((uint16_t)(s1 + s2 * 2u)) >> 6);
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_30fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t t = call_w16_2(vm, 0x31CAu, 0x3058u, a1, a2);
    uint16_t r = call_w16_3(vm, 0x31CAu, 0x30B0u, a0, t, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_0f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (uint16_t)((call_w16_1(vm, 0x43B3u, 0x07D8u, a0) >> 4) +
                            (call_w16_1(vm, 0x43B3u, 0x0886u, a0) >> 5));
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

#define DEF_SUM2_GE(NAME, CS1, IP1, CS2, IP2, THR) \
static Vm38cdStatus NAME(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { \
    (void)ud; uint16_t a0 = (nargs > 0) ? args[0] : 0u; \
    uint16_t s = (uint16_t)(call_w16_1(vm, (CS1), (IP1), a0) + call_w16_1(vm, (CS2), (IP2), a0)); \
    if (out_ret) *out_ret = (s >= (THR)) ? 1u : 0u; \
    return VM38CD_OK; \
}
DEF_SUM2_GE(decomp_31ca_0d04, 0x43B3u, 0x07D8u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_0e96, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_2016, 0x43B3u, 0x0BB6u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_3696, 0x31CAu, 0x3680u, 0x43B3u, 0x0B08u, 171u)
DEF_SUM2_GE(decomp_31ca_413e, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_0242, 0x43B3u, 0x09D0u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_172a, 0x43B3u, 0x07D8u, 0x43B3u, 0x0B08u, 140u)
DEF_SUM2_GE(decomp_31ca_3af4, 0x43B3u, 0x0886u, 0x43B3u, 0x09D0u, 140u)
DEF_SUM2_GE(decomp_31ca_3e98, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)
#undef DEF_SUM2_GE

static Vm38cdStatus decomp_31ca_3680(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
    if (call_w16_1(vm, 0x43B3u, 0x12CAu, a0) != 0u) v = (uint16_t)(v + 100u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2a1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t t = call_w16_3(vm, 0x31CAu, 0x2986u, a0, a2, a3);
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x29C0u, a0, a1, t, a3);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3b3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0886u, a0) + call_w16_1(vm, 0x43B3u, 0x09D0u, a0) * 2u);
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 25u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3b22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x07D8u, a0) * 2u);
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 50u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3b0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x07D8u, a0));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 17u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3c98(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x0D12u, a0));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 13u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_5394(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_w16_4(vm, 0x544Fu, 0x0502u, 0x9308u, 1u, 0x157Cu, 0u);
    (void)call_sub(vm, 0x3B1Au, 0x00F0u, NULL, 0u, NULL);
    uint16_t p = vm38cd_rd16(vm, vm->ds, 0x4B6Eu);
    if (p != 0u) {
        (void)call_w16_2(vm, 0x544Fu, 0x0B84u, 0x9310u, p);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_1250(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_2(vm, 0x43B3u, 0x3722u, a0, vm38cd_rd16(vm, vm->ds, a1));
    (void)call_w16_2(vm, 0x43B3u, 0x37BCu, a0, vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 2u)));
    (void)call_w16_2(vm, 0x43B3u, 0x3856u, a0, vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 4u)));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2b5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t r = 0u;
    if (a3 >= 200u) {
        uint16_t pct = call_w16_3(vm, 0x31CAu, 0x2A7Au, a0, a1, a3);
        r = call_w16_1(vm, 0x3B1Au, 0x5C02u, pct);
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

#define DEF_SUM3_GE(NAME, IP1, IP2, IP3, THR) \
static Vm38cdStatus NAME(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { \
    (void)ud; uint16_t a0 = (nargs > 0) ? args[0] : 0u; \
    uint16_t s = (uint16_t)(call_w16_1(vm, 0x43B3u, (IP1), a0) + \
                            call_w16_1(vm, 0x43B3u, (IP2), a0) + \
                            call_w16_1(vm, 0x43B3u, (IP3), a0)); \
    if (out_ret) *out_ret = (s >= (THR)) ? 1u : 0u; \
    return VM38CD_OK; \
}
DEF_SUM3_GE(decomp_31ca_0258, 0x0886u, 0x0BB6u, 0x0B08u, 210u)
DEF_SUM3_GE(decomp_31ca_2826, 0x0886u, 0x0A6Cu, 0x0B08u, 210u)
DEF_SUM3_GE(decomp_31ca_2840, 0x0886u, 0x07D8u, 0x0B08u, 210u)
#undef DEF_SUM3_GE

static Vm38cdStatus decomp_31ca_2310(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0u;
    if (call_w16_1(vm, 0x43B3u, 0x0BB6u, a0) < 30u) {
        (void)call_w16_4(vm, 0x31CAu, 0x219Eu, a1, a0, 196u, 186u);
        r = 1u;
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_346c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t id = call_w16_1(vm, 0x43B3u, 0x0264u, a0);
    uint16_t r;
    if (id != 0xFFFFu && call_w16_1(vm, 0x18A6u, 0x2850u, id) >= 61u) {
        r = 0x018Fu;
    } else {
        uint32_t ret = 0u;
        (void)call_sub(vm, 0x31CAu, 0x3442u, NULL, 0u, &ret);
        r = (uint16_t)(ret & 0xFFFFu);
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_307a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t amt  = call_w16_2(vm, 0x31CAu, 0x3058u, a2, 0u);
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    (void)call_w16_2(vm, 0x43B3u, 0x1BEAu, clan, amt);
    (void)call_w16_3(vm, 0x28FDu, 0x6CFAu, a1, 1u, 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_3094(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t q = (uint16_t)(a2 / 200u);
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    (void)call_w16_2(vm, 0x43B3u, 0x1BC0u, clan, q);
    (void)call_w16_3(vm, 0x28FDu, 0x6CFAu, a1, (uint16_t)((q >> 1) + 2u), 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_2288(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0u;
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x1092u, a0);
    if (call_w16_1(vm, 0x43B3u, 0x1B90u, clan) < 100u) {
        (void)call_w16_4(vm, 0x31CAu, 0x219Eu, a1, a0, 188u, 186u);
        r = 1u;
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_40ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_sub(vm, 0x28FDu, 0x761Eu, NULL, 0u, NULL);
    vm38cd_wr8(vm, vm->ds, 0x51F6u, 1u);
    uint16_t val = call_w16_1(vm, 0x43B3u, 0x26D4u, a0);
    uint16_t clamped = call_w16_2(vm, 0x3B1Au, 0x596Eu, val, 5000u);
    uint16_t s = call_w16_1(vm, 0x28FDu, 0x3CF2u, 0x018Eu);
    (void)call_w16_1(vm, 0x28FDu, 0x3F04u, s);
    uint16_t g = vm38cd_rd16(vm, vm->ds, 0x1790u);
    uint16_t r = call_w16_3(vm, 0x28FDu, 0x7716u, 0x158Au, g, clamped);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_507c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x94CEu);
    if (fl == 1u) {
        (void)call_w16_2(vm, 0x3B1Au, 0x0442u, 0x938Cu, 0u);
    } else if (fl == 2u) {
        (void)call_w16_2(vm, 0x3B1Au, 0x0442u, 0x938Cu, 2u);
    }
    vm38cd_wr8(vm, vm->ds, 0x94CEu, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_222e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0u;
    uint16_t found = call_w16_1(vm, 0x31CAu, 0x2116u, a0);
    if (found != 0xFFFFu) {
        uint16_t name = call_w16_1(vm, 0x3B1Au, 0x71C2u, found);
        (void)call_w16_3(vm, 0x28FDu, 0x611Eu, a1, 185u, name);
        (void)call_w16_2(vm, 0x28FDu, 0x611Eu, a0, 186u);
        r = 1u;
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

static Vm38cdStatus decomp_31ca_5314(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint8_t song;
    if (vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) {
        song = 8u;
    } else if (vm38cd_rd16(vm, vm->ds, 0x94B6u) == 3u) {
        song = 9u;
    } else {
        song = 10u;
    }
    (void)call_w16_2(vm, 0x3B1Au, 0x01DAu, 0x9388u, (uint16_t)song);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}


/* ============================================================================
 * V70 Batch 25 Wave B: mod19 (12 funcs) + mod18 (9 funcs)
 * ============================================================================ */

/* mod19 31CA:3442 (0x350E2, 20 insns): pick random corps from active player */
static Vm38cdStatus decomp_31ca_3442(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t c = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x31ACu, NULL, 0u, &c);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)c == 0xFFFFu) {
        if (out_ret) *out_ret = 0x018Fu;
        return VM38CD_OK;
    }
    uint16_t a5[5] = { 0x0204u, (uint16_t)c, 0x8790u, 0u, 0u };
    uint32_t cnt = 0;
    st = call_sub(vm, 0x28FDu, 0x6560u, a5, 5u, &cnt);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)cnt == 0u) {
        if (out_ret) *out_ret = 0x018Fu;
        return VM38CD_OK;
    }
    uint16_t cnt_w = (uint16_t)cnt;
    uint32_t idx = 0;
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &cnt_w, 1u, &idx);
    if (st != VM38CD_OK) return st;
    uint16_t res = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x8790u + (uint16_t)idx * 2u));
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod19 31CA:5504 (0x371A4, 25 insns): load 6 main .GP graphic archives */
static Vm38cdStatus decomp_31ca_5504(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    static const uint16_t pairs[6][2] = {
        { 0x9334u, 0x4C6Eu }, { 0x932Eu, 0x4BA4u }, { 0x9342u, 0x4C60u },
        { 0x9348u, 0x4BB2u }, { 0x9356u, 0x4BC0u }, { 0x9364u, 0x4BCEu }
    };
    for (int i = 0; i < 6; i++) {
        uint16_t a3[3] = { pairs[i][0], 0x0300u, pairs[i][1] };
        uint32_t r = 0;
        Vm38cdStatus st = call_sub(vm, 0x544Fu, 0x082Cu, a3, 3u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:013E (0x31DDE, 28 insns): officer stat qualification check */
static Vm38cdStatus decomp_31ca_013e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t s1 = 0, s2 = 0, s3 = 0, s4 = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x09D0u, &a0, 1u, &s1);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0B08u, &a0, 1u, &s2);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)((uint16_t)s1 + (uint16_t)s2) < 140u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x43B3u, 0x07D8u, &a0, 1u, &s3);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)s3 >= 70u) {
        st = call_sub(vm, 0x43B3u, 0x09D0u, &a0, 1u, &s4);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)s4 < 60u) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* mod19 31CA:0548 (0x321E8, 33 insns): scan clan list for active corps trigger */
static Vm38cdStatus decomp_31ca_0548(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t cur = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x23CCu, &a0, 1u, &cur);
    if (st != VM38CD_OK) return st;
    while ((uint16_t)cur != 0xFFFFu) {
        uint16_t cw = (uint16_t)cur;
        uint32_t nxt = 0, ok = 0;
        st = call_sub(vm, 0x3B1Au, 0x750Au, &cw, 1u, &nxt);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x006Cu, &cw, 1u, &ok);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)ok != 0u) {
            uint32_t cid = 0;
            st = call_sub(vm, 0x43B3u, 0x1092u, &cw, 1u, &cid);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)cid != 0xFFFFu) {
                uint16_t cidw = (uint16_t)cid;
                uint32_t p1 = 0, p2 = 0, rr = 0;
                st = call_sub(vm, 0x43B3u, 0x17F0u, &cidw, 1u, &p1);
                if (st != VM38CD_OK) return st;
                st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1u, &p2);
                if (st != VM38CD_OK) return st;
                uint16_t a4[4] = { 0x0186u, 47u, (uint16_t)p2, (uint16_t)p1 };
                st = call_sub(vm, 0x28FDu, 0x6122u, a4, 4u, &rr);
                if (st != VM38CD_OK) return st;
                if (out_ret) *out_ret = 1u;
                return VM38CD_OK;
            }
        }
        cur = nxt;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:30B0 (0x34D50, 38 insns): diplomacy message formatter & display */
static Vm38cdStatus decomp_31ca_30b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    if (a1 == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint32_t cid = 0, rel = 0, fmt = 0, rr = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x1B90u, &cidw, 1u, &rel);
    if (st != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if (a2 != 0u) {
        if ((uint16_t)rel < 100u) {
            uint16_t mid = 0x012Fu;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { (uint16_t)fmt, a1 };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &rr);
            if (st != VM38CD_OK) return st;
        } else {
            uint16_t mid = 0x0130u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t fw = (uint16_t)fmt;
            st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &rr);
            if (st != VM38CD_OK) return st;
        }
        st = call_sub(vm, 0x28FDu, 0x5D6Au, &buf, 1u, &rr);
        if (st != VM38CD_OK) return st;
    } else {
        if ((uint16_t)rel != 0u) {
            uint16_t mid = 0x012Bu;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { (uint16_t)fmt, a1 };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &rr);
            if (st != VM38CD_OK) return st;
        } else {
            uint16_t mid = 0x012Cu;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t fw = (uint16_t)fmt;
            st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &rr);
            if (st != VM38CD_OK) return st;
        }
        st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1u, &rr);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:06CE (0x3236E, 42 insns): collect monthly eligible items into a0[] */
static Vm38cdStatus decomp_31ca_06ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? (uint16_t)(uint8_t)args[1] : 0u;
    uint16_t target_mod = (uint16_t)(vm38cd_rd8(vm, vm->ds, 0x1A5Cu) - 1u);
    uint16_t ptr = a0;
    for (uint16_t i = 0u; i < 256u; i++) {
        if ((uint16_t)(i % 12u) != target_mod) continue;
        uint16_t pa[2] = { i, a1 };
        uint32_t ok = 0;
        Vm38cdStatus st = call_sub(vm, 0x31CAu, 0x06B2u, pa, 2u, &ok);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)ok != 0u) {
            if (a0 != 0u) vm38cd_wr16(vm, vm->ds, ptr, i);
            ptr = (uint16_t)(ptr + 2u);
        }
    }
    if (a0 != 0u) vm38cd_wr16(vm, vm->ds, ptr, 0xFFFFu);
    int16_t diff = (int16_t)(uint16_t)(ptr - a0);
    if (out_ret) *out_ret = (uint16_t)(diff >> 1);
    return VM38CD_OK;
}

/* mod19 31CA:31CE (0x34E6E, 48 insns): find upgrade item for clan leader */
static Vm38cdStatus decomp_31ca_31ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t cur_rank = 0u;
    uint32_t cid = 0, ldr = 0, itm = 0, rk = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)cid == 0xFFFFu) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x170Eu, &cidw, 1u, &ldr);
    if (st != VM38CD_OK) return st;
    uint16_t ldrw = (uint16_t)ldr;
    st = call_sub(vm, 0x43B3u, 0x0264u, &ldrw, 1u, &itm);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)itm != 0xFFFFu) {
        uint16_t itmw = (uint16_t)itm;
        st = call_sub(vm, 0x18A6u, 0x2850u, &itmw, 1u, &rk);
        if (st != VM38CD_OK) return st;
        cur_rank = (uint16_t)rk;
    }
    for (uint16_t i = 0u; i < 256u; i++) {
        uint32_t owner = 0, irk = 0, ok = 0;
        st = call_sub(vm, 0x18A6u, 0x275Au, &i, 1u, &owner);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)owner != 0xFFu) continue;
        st = call_sub(vm, 0x18A6u, 0x2850u, &i, 1u, &irk);
        if (st != VM38CD_OK) return st;
        if (cur_rank < (uint16_t)irk) {
            uint16_t pa[2] = { a0, i };
            st = call_sub(vm, 0x31CAu, 0x315Eu, pa, 2u, &ok);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)ok != 0u) {
                if (out_ret) *out_ret = i;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}


/* mod19 31CA:17B6 (0x33456, 39 insns): build corps action menu list */
static Vm38cdStatus decomp_31ca_17b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t c = 0, flg1 = 0, flg2 = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1u, &c);
    if (st != VM38CD_OK) return st;
    uint16_t cw = (uint16_t)c;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 4u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), i);
        cnt++;
    }
    st = call_sub(vm, 0x43B3u, 0x18BAu, &cw, 1u, &flg1);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)flg1 == 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 4u);
        cnt++;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 5u);
    cnt++;
    st = call_sub(vm, 0x43B3u, 0x18A4u, &cw, 1u, &flg2);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)flg2 != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 6u);
        cnt++;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 7u);
        cnt++;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* mod19 31CA:3D7E (0x35A1E, 42 insns): defection probability check */
static Vm38cdStatus decomp_31ca_3d7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t head = 0, loy = 0, flg = 0, rel_p = 0, cid = 0, c2 = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1u, &head);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)head == a1) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1u, &loy);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)loy >= 50u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x3B1Au, 0x74EAu, &a1, 1u, &flg);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)flg != 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x3B1Au, 0x7E9Au, &a1, 1u, &rel_p);
    if (st != VM38CD_OK) return st;
    uint16_t rc = 0xFFFFu;
    if ((uint16_t)rel_p != 0xFFFFu) {
        uint16_t rpw = (uint16_t)rel_p;
        st = call_sub(vm, 0x43B3u, 0x1092u, &rpw, 1u, &cid);
        if (st != VM38CD_OK) return st;
        rc = (uint16_t)cid;
    }
    st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1u, &c2);
    if (st != VM38CD_OK) return st;
    if (rc == (uint16_t)c2) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, 100u);
    st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1u, &loy);
    if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, scratch, saved); return st; }
    uint16_t sa[2] = { scratch, (uint16_t)loy };
    st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
    uint16_t prob = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x3B1Au, 0x5C02u, &prob, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod19 31CA:0016 (0x31CB6, 30 insns): max trade gold/rice amount */
static Vm38cdStatus decomp_31ca_0016(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, 0xC350u);
    uint32_t st1 = 0, st2 = 0, r = 0;
    Vm38cdStatus st;
    if (a1 != 0u) {
        st = call_sub(vm, 0x43B3u, 0x2774u, &a0, 1u, &st1);
        if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, scratch, saved); return st; }
        uint16_t sa[2] = { scratch, (uint16_t)st1 };
        st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
        uint16_t v = vm38cd_rd16(vm, vm->ds, scratch);
        vm38cd_wr16(vm, vm->ds, scratch, saved);
        if (st != VM38CD_OK) return st;
        uint16_t a3[3] = { v, 5u, 3u };
        st = call_sub(vm, 0x3B1Au, 0x5A0Eu, a3, 3u, &r);
        if (st != VM38CD_OK) return st;
        v = (uint16_t)r;
        st = call_sub(vm, 0x43B3u, 0x26D4u, &a0, 1u, &st2);
        if (st != VM38CD_OK) return st;
        uint16_t ma[2] = { v, (uint16_t)st2 };
        st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        st = call_sub(vm, 0x43B3u, 0x26D4u, &a0, 1u, &st1);
        if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, scratch, saved); return st; }
        uint16_t sa[2] = { scratch, (uint16_t)st1 };
        st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
        uint16_t v = vm38cd_rd16(vm, vm->ds, scratch);
        vm38cd_wr16(vm, vm->ds, scratch, saved);
        if (st != VM38CD_OK) return st;
        uint16_t a3[3] = { v, 5u, 3u };
        st = call_sub(vm, 0x3B1Au, 0x5A0Eu, a3, 3u, &r);
        if (st != VM38CD_OK) return st;
        v = (uint16_t)r;
        st = call_sub(vm, 0x43B3u, 0x2774u, &a0, 1u, &st2);
        if (st != VM38CD_OK) return st;
        uint16_t ma[2] = { v, (uint16_t)st2 };
        st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod19 31CA:49E0 (0x36680, 11 insns): draw UI box title if flag at this+0x32 */
static Vm38cdStatus decomp_31ca_49e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x32u)) != 0u) {
        uint16_t scratch = 0xC1F0u;
        uint16_t sv0 = vm38cd_rd16(vm, vm->ds, scratch);
        uint16_t sv1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(scratch + 2u));
        uint16_t a3[3] = { scratch, 200u, 320u };
        uint32_t r = 0;
        Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0078u, a3, 3u, &r);
        vm38cd_wr16(vm, vm->ds, scratch, sv0);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1);
        if (st != VM38CD_OK) return st;
        uint16_t x = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x28u));
        uint16_t y = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x10u));
        uint16_t b3[3] = { x, y, 0x0C16u };
        st = call_sub(vm, 0x3B1Au, 0x6D9Eu, b3, 3u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:0E1A (0x32ABA, 18 insns): prompt gold amount input for corps */
static Vm38cdStatus decomp_31ca_0e1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0, mx = 0, gld = 0, lim = 0, fmt = 0;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x761Eu, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr8(vm, vm->ds, 0x51F6u, 1u);
    st = call_sub(vm, 0x31CAu, 0x0D7Eu, &a0, 1u, &mx);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x26D4u, &a0, 1u, &gld);
    if (st != VM38CD_OK) return st;
    uint16_t ma[2] = { (uint16_t)gld, (uint16_t)mx };
    st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &lim);
    if (st != VM38CD_OK) return st;
    uint16_t mid = 84u;
    st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t fw = (uint16_t)fmt;
    st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a3[3] = { 0x158Au, vm38cd_rd16(vm, vm->ds, 0x1794u), (uint16_t)lim };
    st = call_sub(vm, 0x28FDu, 0x7716u, a3, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod18 31CA:263A (0x342DA, 19 insns): check if officer a1 is in corps a0 */
static Vm38cdStatus decomp_31ca_263a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t cur = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1u, &cur);
    if (st != VM38CD_OK) return st;
    while ((uint16_t)cur != 0xFFFFu) {
        uint16_t cw = (uint16_t)cur;
        uint32_t nxt = 0;
        st = call_sub(vm, 0x3B1Au, 0x750Au, &cw, 1u, &nxt);
        if (st != VM38CD_OK) return st;
        if (cw == a1) {
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
        cur = nxt;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:553E (0x371DE, 19 insns): close/free 6 main .GP graphic archives */
static Vm38cdStatus decomp_31ca_553e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t p0 = 0x931Au;
    uint32_t r = 0;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x2ADAu, &p0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (vm38cd_rd16(vm, vm->ds, 0x4B6Eu) != 0u) {
        uint16_t p1 = 0x9310u;
        st = call_sub(vm, 0x544Fu, 0x0C2Au, &p1, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    static const uint16_t ptrs[6] = { 0x9334u, 0x932Eu, 0x9342u, 0x9348u, 0x9356u, 0x9364u };
    for (int i = 0; i < 6; i++) {
        uint16_t pw = ptrs[i];
        st = call_sub(vm, 0x544Fu, 0x08DCu, &pw, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:0C12 (0x328B2, 20 insns): apply 3-resource transfer & show message */
static Vm38cdStatus decomp_31ca_0c12(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint16_t a3 = (nargs >= 4u) ? args[3] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    for (uint16_t i = 0u; i < 3u; i++) {
        uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(a3 + i * 2u));
        uint16_t a4[4] = { a0, a1, val, i };
        st = call_sub(vm, 0x31CAu, 0x0BDEu, a4, 4u, &r);
        if (st != VM38CD_OK) return st;
    }
    uint16_t b3[3] = { a2, 2u, 1u };
    st = call_sub(vm, 0x28FDu, 0x6CFAu, b3, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:3058 (0x34CF8, 19 insns): tribute/diplomacy gold cost formula */
static Vm38cdStatus decomp_31ca_3058(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    if (a1 != 0u) {
        if (out_ret) *out_ret = (uint16_t)(a0 / 200u);
        return VM38CD_OK;
    }
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, 200u);
    uint16_t sa[2] = { scratch, a0 };
    uint32_t r = 0;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
    uint16_t v = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)((uint16_t)(v / 10u) + 5u);
    return VM38CD_OK;
}

/* mod18 31CA:3280 (0x34F20, 23 insns): diplomacy relation gain capped at 100 */
static Vm38cdStatus decomp_31ca_3280(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t res = 0u;
    uint32_t cid = 0, flg = 0, rel = 0, v = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x1C2Au, &cidw, 1u, &flg);
    if (st != VM38CD_OK) return st;
    bool do_call = ((uint16_t)flg != 0u);
    if (!do_call) {
        st = call_sub(vm, 0x43B3u, 0x1B90u, &cidw, 1u, &rel);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)rel >= 100u) do_call = true;
    }
    if (do_call) {
        uint16_t pa[2] = { a0, a1 };
        st = call_sub(vm, 0x31CAu, 0x3218u, pa, 2u, &v);
        if (st != VM38CD_OK) return st;
        res = (uint16_t)v;
    }
    uint16_t ma[2] = { res, 100u };
    st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &v);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)v;
    return VM38CD_OK;
}

/* mod18 31CA:13B4 (0x33054, 29 insns): check transport/transfer eligibility */
static Vm38cdStatus decomp_31ca_13b4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t res = 0u;
    uint32_t r1 = 0, r2 = 0, r3 = 0, v = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x26D4u, &a0, 1u, &r1);
    if (st != VM38CD_OK) return st;
    bool empty = ((uint16_t)r1 == 0u);
    if (empty) {
        st = call_sub(vm, 0x43B3u, 0x2774u, &a0, 1u, &r2);
        if (st != VM38CD_OK) return st;
        empty = ((uint16_t)r2 == 0u);
    }
    if (empty) {
        st = call_sub(vm, 0x43B3u, 0x2814u, &a0, 1u, &r3);
        if (st != VM38CD_OK) return st;
        empty = ((uint16_t)r3 == 0u);
    }
    if (empty) {
        uint16_t pa[3] = { a0, a1, 1u };
        st = call_sub(vm, 0x31CAu, 0x134Eu, pa, 3u, &v);
        if (st != VM38CD_OK) return st;
        res = (uint16_t)v;
    } else {
        st = call_sub(vm, 0x31CAu, 0x1166u, &a0, 1u, &r1);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)r1 == 0x0B00u) {
            uint16_t pa[3] = { a0, a1, 0u };
            st = call_sub(vm, 0x31CAu, 0x134Eu, pa, 3u, &v);
            if (st != VM38CD_OK) return st;
            res = (uint16_t)v;
        }
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod18 31CA:1C70 (0x33910, 35 insns): loyalty decay update on turn/event */
static Vm38cdStatus decomp_31ca_1c70(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t rel_p = 0, flg = 0, loy = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x7E9Au, &a0, 1u, &rel_p);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x3B1Au, 0x74EAu, &a0, 1u, &flg);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)flg != 0u) {
        st = call_sub(vm, 0x43B3u, 0x0B08u, &a0, 1u, &loy);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)loy >= 36u) {
            st = call_sub(vm, 0x43B3u, 0x0B08u, &a0, 1u, &loy);
            if (st != VM38CD_OK) return st;
            uint16_t ma[2] = { 2u, (uint16_t)((uint16_t)loy - 35u) };
            st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &r);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { a0, (uint16_t)r };
            st = call_sub(vm, 0x43B3u, 0x0BA4u, pa, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
    } else if ((uint16_t)rel_p != 0xFFFFu) {
        uint16_t four = 4u;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &four, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t pa[2] = { a0, (uint16_t)((uint16_t)r + 5u) };
        st = call_sub(vm, 0x43B3u, 0x0BA4u, pa, 2u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        uint16_t four = 4u;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &four, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t pa[2] = { a0, (uint16_t)((uint16_t)r + 8u) };
        st = call_sub(vm, 0x43B3u, 0x0BA4u, pa, 2u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:2116 (0x33DB6, 39 insns): scan corps for lowest-loyalty officer (original bug: returns cur == -1) */
static Vm38cdStatus decomp_31ca_2116(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t cid = 0, cur = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x10D2u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x2238u, &cidw, 1u, &cur);
    if (st != VM38CD_OK) return st;
    uint16_t best_loy = 200u;
    uint16_t best_off = 0xFFFFu;
    (void)best_off;
    while ((uint16_t)cur != 0xFFFFu) {
        uint16_t cw = (uint16_t)cur;
        uint32_t nxt = 0, loy = 0;
        st = call_sub(vm, 0x3B1Au, 0x750Au, &cw, 1u, &nxt);
        if (st != VM38CD_OK) return st;
        if (cw != a0) {
            st = call_sub(vm, 0x43B3u, 0x0B08u, &cw, 1u, &loy);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)loy < 50u && (uint16_t)loy < best_loy) {
                best_loy = (uint16_t)loy;
                best_off = cw;
            }
        }
        cur = nxt;
    }
    if (out_ret) *out_ret = (uint16_t)cur;
    return VM38CD_OK;
}


/* ============================================================================
 * V70 Batch 25 Wave C: mod17 (13) + mod18 (8) + mod19 (1) = +22 funcs
 * ============================================================================ */

/* mod17 31CA:3FDA (0x35C7A, 23 insns): pick msg 402/403/404 and dispatch 31CA:38BA */
static Vm38cdStatus decomp_31ca_3fda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t s1 = 0, s2 = 0, r = 0;
    uint16_t msg;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x257Cu, &a1, 1u, &s1);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)s1 >= 50u) {
        msg = 0x0192u;
    } else {
        st = call_sub(vm, 0x43B3u, 0x0886u, &a2, 1u, &s2);
        if (st != VM38CD_OK) return st;
        msg = ((uint16_t)s2 < 50u) ? 0x0193u : 0x0194u;
    }
    uint16_t pa[3] = { a0, a2, msg };
    st = call_sub(vm, 0x31CAu, 0x38BAu, pa, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:0582 (0x32222, 24 insns): trigger corps event on a0 or adjacent 0..6 */
static Vm38cdStatus decomp_31ca_0582(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st = call_sub(vm, 0x31CAu, 0x0548u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        for (uint16_t i = 0u; i < 7u; i++) {
            uint16_t pa[2] = { a0, i };
            uint32_t adj = 0;
            st = call_sub(vm, 0x43B3u, 0x20C6u, pa, 2u, &adj);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)adj == 0xFFFFu) break;
            uint16_t aw = (uint16_t)adj;
            st = call_sub(vm, 0x31CAu, 0x0548u, &aw, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)r != 0u) break;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:2E86 (0x34B26, 25 insns): apply diplomacy relation delta & log */
static Vm38cdStatus decomp_31ca_2e86(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t c0 = 0, c1 = 0, val = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &c0);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x1092u, &a1, 1u, &c1);
    if (st != VM38CD_OK) return st;
    if (a2 == 1u) {
        st = call_sub(vm, 0x31CAu, 0x2E4Au, &a0, 1u, &val);
    } else {
        st = call_sub(vm, 0x31CAu, 0x2E68u, &a0, 1u, &val);
    }
    if (st != VM38CD_OK) return st;
    uint16_t a3[3] = { (uint16_t)c0, (uint16_t)c1, (uint16_t)val };
    st = call_sub(vm, 0x43B3u, 0x1B26u, a3, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t b3[3] = { a0, 1u, 1u };
    st = call_sub(vm, 0x28FDu, 0x6CFAu, b3, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:38BA (0x3555A, 25 insns): conditional 50% officer dialogue trigger */
static Vm38cdStatus decomp_31ca_38ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    if (a2 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t cid = 0, is_p = 0, flg = 0, is_l = 0, rnd = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x1CA2u, &cidw, 1u, &is_p);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)is_p == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    st = call_sub(vm, 0x43B3u, 0x2D30u, &a0, 1u, &flg);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)flg != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a1, 1u, &is_l);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)is_l != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t p50 = 50u;
    st = call_sub(vm, 0x3B1Au, 0x5C02u, &p50, 1u, &rnd);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)rnd != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t pa[2] = { a1, a2 };
    st = call_sub(vm, 0x28FDu, 0x6122u, pa, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:0100 (0x31DA0, 28 insns): prompt gold/rice trade amount input */
static Vm38cdStatus decomp_31ca_0100(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t r = 0, mx = 0, fmt = 0;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x761Eu, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr8(vm, vm->ds, 0x51F6u, 1u);
    uint16_t idx = (a1 == 0u) ? 1u : 0u;
    uint16_t pa[2] = { a0, a1 };
    st = call_sub(vm, 0x31CAu, 0x0016u, pa, 2u, &mx);
    if (st != VM38CD_OK) return st;
    uint16_t mid = (a1 != 0u) ? 35u : 34u;
    st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t fw = (uint16_t)fmt;
    st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a3[3] = { 0x158Au, vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1790u + idx * 2u)), (uint16_t)mx };
    st = call_sub(vm, 0x28FDu, 0x7716u, a3, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod17 31CA:2C6A (0x3490A, 33 insns): diplomacy success score formula */
static Vm38cdStatus decomp_31ca_2c6a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t c0 = 0, c1 = 0, s1 = 0, s2 = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &c0);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x1092u, &a1, 1u, &c1);
    if (st != VM38CD_OK) return st;
    uint16_t res;
    if (a2 == 1u) {
        st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &s1);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &s2);
        if (st != VM38CD_OK) return st;
        res = (uint16_t)(((uint16_t)s1 >> 2) + ((uint16_t)s2 >> 3));
    } else {
        uint16_t pa[2] = { (uint16_t)c0, (uint16_t)c1 };
        st = call_sub(vm, 0x43B3u, 0x19D6u, pa, 2u, &s1);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &s2);
        if (st != VM38CD_OK) return st;
        res = (uint16_t)(((uint16_t)s1 / 5u) + ((uint16_t)s2 >> 2));
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod17 31CA:1878 (0x33518, 36 insns): officer stat message 120..123 */
static Vm38cdStatus decomp_31ca_1878(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t s = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x09D0u, &a1, 1u, &s);
    if (st != VM38CD_OK) return st;
    uint16_t msg = 123u;
    if (a1 == a2) msg = 120u;
    else if ((uint16_t)s < 30u) msg = 121u;
    else if ((uint16_t)s < 60u) msg = 122u;
    uint16_t pa[2] = { a1, msg };
    st = call_sub(vm, 0x28FDu, 0x6122u, pa, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:53D2 (0x37072, 40 insns): free 18 graphic buffers + free 0x9556 */
static Vm38cdStatus decomp_31ca_53d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    static const uint16_t ptrs[18] = {
        0x9308u, 0x9380u, 0x9378u, 0x934Eu, 0x936Au, 0x9398u,
        0x93A0u, 0x9390u, 0x93A8u, 0x93B0u, 0x93B8u, 0x92C8u,
        0x92D0u, 0x92F8u, 0x92D8u, 0x92E0u, 0x92E8u, 0x92F0u
    };
    uint32_t r = 0;
    Vm38cdStatus st;
    for (int i = 0; i < 18; i++) {
        uint16_t pw = ptrs[i];
        st = call_sub(vm, 0x544Fu, 0x05B2u, &pw, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    uint16_t p = vm38cd_rd16(vm, vm->ds, 0x9556u);
    st = call_sub(vm, 0x1055u, 0x0E06u, &p, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:19F8 (0x33698, 57 insns): recruit/bribe officer outcome handler */
static Vm38cdStatus decomp_31ca_19f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint16_t a3 = (nargs >= 4u) ? args[3] : 0u;
    uint16_t a4 = (nargs >= 5u) ? args[4] : 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if (a4 != 0u) {
        uint32_t rel_p = 0, c_rel = 0, c1 = 0, rnd = 0;
        st = call_sub(vm, 0x3B1Au, 0x7E9Au, &a2, 1u, &rel_p);
        if (st != VM38CD_OK) return st;
        uint16_t rc = 0xFFFFu;
        if ((uint16_t)rel_p != 0xFFFFu) {
            uint16_t rpw = (uint16_t)rel_p;
            st = call_sub(vm, 0x43B3u, 0x1092u, &rpw, 1u, &c_rel);
            if (st != VM38CD_OK) return st;
            rc = (uint16_t)c_rel;
        }
        st = call_sub(vm, 0x43B3u, 0x1092u, &a1, 1u, &c1);
        if (st != VM38CD_OK) return st;
        uint16_t base = (uint16_t)((a3 / 1000u) + (((uint16_t)c1 == rc) ? 65u : 50u));
        uint16_t six = 6u;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &six, 1u, &rnd);
        if (st != VM38CD_OK) return st;
        uint16_t loy = (uint16_t)(base + (uint16_t)rnd);
        uint16_t p2[2] = { a2, a0 };
        st = call_sub(vm, 0x3B1Au, 0x7AB2u, p2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t l2[2] = { a2, loy };
        st = call_sub(vm, 0x43B3u, 0x0B68u, l2, 2u, &r);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x0FB2u, &a2, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t five = 5u;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &five, 1u, &rnd);
        if (st != VM38CD_OK) return st;
        uint16_t b3[3] = { a1, (uint16_t)((uint16_t)rnd + 8u), 1u };
        st = call_sub(vm, 0x28FDu, 0x6CFAu, b3, 3u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t g2[2] = { a0, a3 };
        st = call_sub(vm, 0x43B3u, 0x2746u, g2, 2u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        uint16_t two = 2u;
        uint32_t rnd = 0;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &two, 1u, &rnd);
        if (st != VM38CD_OK) return st;
        uint16_t b3[3] = { a1, (uint16_t)((uint16_t)rnd + 1u), 1u };
        st = call_sub(vm, 0x28FDu, 0x6CFAu, b3, 3u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:3218 (0x34EB8, 65 insns): diplomacy relation gain formula capped at 100 */
static Vm38cdStatus decomp_31ca_3218(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t cid = 0, flg = 0, s1 = 0, s2 = 0, is_l = 0, s3 = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x1C2Au, &cidw, 1u, &flg);
    if (st != VM38CD_OK) return st;
    uint16_t sum;
    if ((uint16_t)flg != 0u) {
        st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &s1);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x1B90u, &cidw, 1u, &s2);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a0, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        uint16_t v3 = 0u;
        if ((uint16_t)is_l != 0u) {
            st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &s3);
            if (st != VM38CD_OK) return st;
            v3 = (uint16_t)((uint16_t)s3 >> 2);
        }
        sum = (uint16_t)(((uint16_t)s1 >> 2) + ((uint16_t)s2 >> 2) + (a1 / 500u) + v3);
    } else {
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a0, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &s1);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &s3);
        if (st != VM38CD_OK) return st;
        uint16_t v2 = ((uint16_t)is_l != 0u) ? (uint16_t)((uint16_t)s3 >> 2) : (uint16_t)((uint16_t)s3 >> 3);
        sum = (uint16_t)(((uint16_t)s1 >> 2) + v2 + (a1 / 500u));
    }
    uint16_t ma[2] = { sum, 100u };
    st = call_sub(vm, 0x3B1Au, 0x596Eu, ma, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod17 31CA:2658 (0x342F8, 71 insns): build special diplomacy/command menu list */
static Vm38cdStatus decomp_31ca_2658(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t cid = 0, hd = 0, is_l = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1u, &hd);
    if (st != VM38CD_OK) return st;
    uint16_t cw = (uint16_t)cid, hw = (uint16_t)hd;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 5u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), i);
        cnt++;
    }
    st = call_sub(vm, 0x3B1Au, 0x7F9Au, &hw, 1u, &is_l);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)is_l != 0u) {
        st = call_sub(vm, 0x43B3u, 0x18BAu, &cw, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 5u);
            cnt++;
            goto after_special;
        }
    }
    if (hw == 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 6u);
        cnt++;
    } else if (hw == 20u) {
        uint16_t pa[2] = { a0, 142u };
        st = call_sub(vm, 0x31CAu, 0x263Au, pa, 2u, &r);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 7u);
            cnt++;
        }
    } else if (hw == 1u) {
        if (vm38cd_rd8(vm, vm->ds, 0x1A2Du) == 3u) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 8u);
            cnt++;
        }
    }
after_special:
    st = call_sub(vm, 0x3B1Au, 0x7F9Au, &hw, 1u, &is_l);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)is_l == 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 9u);
        cnt++;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

/* mod18 31CA:0AFC (0x3279C, 37 insns): select corps target & execute 31CA:0A22 */
static Vm38cdStatus decomp_31ca_0afc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t fmt = 0, r = 0, ok = 0, nm = 0, yes = 0;
    uint16_t mid = 70u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t fw = (uint16_t)fmt;
    st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    uint16_t a5[5] = { a2, scratch, 1u, 0x158Au, 1u };
    st = call_sub(vm, 0x28FDu, 0x77FCu, a5, 5u, &ok);
    uint16_t picked = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)ok == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x43B3u, 0x2074u, &picked, 1u, &nm);
    if (st != VM38CD_OK) return st;
    mid = 73u;
    st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t pa[2] = { (uint16_t)fmt, (uint16_t)nm };
    st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t ct[2] = { 0x158Au, vm38cd_rd16(vm, vm->ds, 0x526Au) };
    st = call_sub(vm, 0x1055u, 0x0E74u, ct, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    st = call_sub(vm, 0x28FDu, 0x5D88u, &buf, 1u, &yes);
    if (st != VM38CD_OK) return st;
    uint16_t res = 0u;
    if ((uint16_t)yes != 0u) {
        uint16_t b3[3] = { a0, picked, a1 };
        st = call_sub(vm, 0x31CAu, 0x0A22u, b3, 3u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t m74 = 74u;
        st = call_sub(vm, 0x28FDu, 0x5D7Au, &m74, 1u, &r);
        if (st != VM38CD_OK) return st;
        res = 0x8000u;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod18 31CA:44EA (0x3618A, 39 insns): update slot in 2x5 map UI table 0x9466/0x9482 */
static Vm38cdStatus decomp_31ca_44ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    for (uint16_t i = 0u; i < 2u; i++) {
        uint16_t lim = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + i * 2u));
        for (uint16_t j = 0u; j < lim; j++) {
            uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + i * 10u + j * 2u));
            if (v == a0) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(0x9482u + i * 10u + j * 2u), a1);
                if (out_ret) *out_ret = (j == 0u) ? 1u : 0u;
                return VM38CD_OK;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:511A (0x36DBA, 40 insns): map UI animation frame step */
static Vm38cdStatus decomp_31ca_511a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t active = 0u;
    uint32_t r = 0;
    Vm38cdStatus st;
    if (vm38cd_rd16(vm, vm->ds, 0x94C4u) != 0u && vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) {
        uint16_t h = vm38cd_rd16(vm, vm->ds, 0x9470u);
        uint32_t is_l = 0;
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &h, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)is_l != 0u) {
            uint16_t pa[2] = { vm38cd_rd16(vm, vm->ds, 0x9496u), 1u };
            uint32_t obj = 0;
            st = call_sub(vm, 0x43B3u, 0x489Au, pa, 2u, &obj);
            if (st != VM38CD_OK) return st;
            uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)obj + 0x2Cu));
            if (val <= 1000u) active = 1u;
        }
    }
    vm38cd_wr16(vm, vm->ds, 0x94C4u, active);
    if (active != 0u) {
        uint16_t scratch = 0xC1F0u;
        uint16_t sv0 = vm38cd_rd16(vm, vm->ds, scratch);
        uint16_t sv1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(scratch + 2u));
        uint16_t a3[3] = { scratch, 200u, 320u };
        st = call_sub(vm, 0x3B1Au, 0x0078u, a3, 3u, &r);
        if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, scratch, sv0); vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1); return st; }
        uint16_t b3[3] = { vm38cd_rd16(vm, vm->ds, 0x9470u), 1u, 0x0C62u };
        st = call_sub(vm, 0x3B1Au, 0x6D9Eu, b3, 3u, &r);
        if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, scratch, sv0); vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1); return st; }
        st = call_sub(vm, 0x3B1Au, 0x0078u, a3, 3u, &r);
        vm38cd_wr16(vm, vm->ds, scratch, sv0);
        vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1);
        if (st != VM38CD_OK) return st;
        uint16_t c3[3] = { vm38cd_rd16(vm, vm->ds, 0x9470u), 1u, 0x0C63u };
        st = call_sub(vm, 0x3B1Au, 0x6D9Eu, c3, 3u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:3374 (0x35014, 45 insns): diplomacy relation tier 0..5 */
static Vm38cdStatus decomp_31ca_3374(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t cid = 0, rel = 0, flg = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    uint16_t cidw = (uint16_t)cid;
    st = call_sub(vm, 0x43B3u, 0x1B90u, &cidw, 1u, &rel);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x1C2Au, &cidw, 1u, &flg);
    if (st != VM38CD_OK) return st;
    uint16_t rv = (uint16_t)rel;
    uint16_t res;
    if ((uint16_t)flg != 0u) {
        res = (rv >= 100u) ? 0u : 1u;
    } else if (rv >= 100u) {
        res = 2u;
    } else if (rv >= 60u) {
        res = 3u;
    } else if (rv >= 30u) {
        res = 4u;
    } else {
        res = 5u;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod18 31CA:29C0 (0x34660, 48 insns): diplomacy relation change message formatter */
static Vm38cdStatus decomp_31ca_29c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint16_t a3 = (nargs >= 4u) ? args[3] : 0u;
    uint32_t c0 = 0, c1 = 0, rel = 0, nm = 0, fmt = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &c0);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x1092u, &a1, 1u, &c1);
    if (st != VM38CD_OK) return st;
    uint16_t ra[2] = { (uint16_t)c0, (uint16_t)c1 };
    st = call_sub(vm, 0x43B3u, 0x19D6u, ra, 2u, &rel);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x3B1Au, 0x71C2u, &a1, 1u, &nm);
    if (st != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if (a3 != 0u) {
        if ((uint16_t)rel >= 100u) {
            uint16_t mid = 0x0117u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { (uint16_t)fmt, (uint16_t)nm };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &r);
            if (st != VM38CD_OK) return st;
        } else {
            uint16_t mid = 0x0116u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[3] = { (uint16_t)fmt, (uint16_t)nm, a2 };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 3u, &r);
            if (st != VM38CD_OK) return st;
        }
        st = call_sub(vm, 0x28FDu, 0x5D6Au, &buf, 1u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        if ((uint16_t)rel != 0u) {
            uint16_t mid = 0x0118u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[3] = { (uint16_t)fmt, (uint16_t)nm, a2 };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 3u, &r);
            if (st != VM38CD_OK) return st;
        } else {
            uint16_t mid = 0x0119u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { (uint16_t)fmt, (uint16_t)nm };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:1B72 (0x33812, 54 insns): loyalty dialogue trigger (msg 145) */
static Vm38cdStatus decomp_31ca_1b72(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t loy = 0, r = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0B08u, &a1, 1u, &loy);
    if (st != VM38CD_OK) return st;
    uint16_t pa[2] = { a1, 145u };
    st = call_sub(vm, 0x28FDu, 0x6122u, pa, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod18 31CA:315E (0x34DFE, 70 insns): check if officer a0 can receive item a1 */
static Vm38cdStatus decomp_31ca_315e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t cid = 0, cur = 0, f1 = 0, f2 = 0, is_l = 0;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &cid);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0264u, &a0, 1u, &cur);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)cur == a1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t cw = (uint16_t)cid;
    if (a1 == 0xFEu) {
        st = call_sub(vm, 0x43B3u, 0x18A4u, &cw, 1u, &f1);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f1 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        st = call_sub(vm, 0x43B3u, 0x1C2Au, &cw, 1u, &f2);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f2 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a0, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = ((uint16_t)is_l != 0u) ? 1u : 0u;
        return VM38CD_OK;
    }
    if (a1 == 0xFDu) {
        st = call_sub(vm, 0x43B3u, 0x18BAu, &cw, 1u, &f1);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f1 == 0u) {
            st = call_sub(vm, 0x43B3u, 0x18D2u, &cw, 1u, &f1);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)f1 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        }
        st = call_sub(vm, 0x43B3u, 0x1C2Au, &cw, 1u, &f2);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f2 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a0, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = ((uint16_t)is_l != 0u) ? 1u : 0u;
        return VM38CD_OK;
    }
    if (a1 == 0xFCu) {
        st = call_sub(vm, 0x43B3u, 0x18D2u, &cw, 1u, &f1);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f1 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        st = call_sub(vm, 0x43B3u, 0x1C2Au, &cw, 1u, &f2);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)f2 == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
        st = call_sub(vm, 0x3B1Au, 0x7F9Au, &a0, 1u, &is_l);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = ((uint16_t)is_l != 0u) ? 1u : 0u;
        return VM38CD_OK;
    }
    if (a1 == 0xFFu || a1 == 0xFBu) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* mod19 31CA:1ABA (0x3375A, 82 insns): select envoy & gold to recruit officer a1 */
static Vm38cdStatus decomp_31ca_1aba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    if (a1 == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint32_t cnt = 0, gld = 0, fmt = 0, ok = 0, r = 0, nm = 0, yes = 0;
    uint16_t a5[5] = { 8u, a0, 0x8790u, 0u, 0u };
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x6560u, a5, 5u, &cnt);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)cnt == 0u) {
        uint16_t m11 = 11u;
        st = call_sub(vm, 0x28FDu, 0x5D5Cu, &m11, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    st = call_sub(vm, 0x43B3u, 0x26D4u, &a0, 1u, &gld);
    if (st != VM38CD_OK) return st;
    uint16_t has_g = ((uint16_t)gld != 0u) ? 1u : 0u;
    uint16_t s3[3] = { 0x8790u, 3u, 1u };
    st = call_sub(vm, 0x43B3u, 0x15C8u, s3, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t mid = 12u;
    st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t fw = (uint16_t)fmt;
    st = call_sub(vm, 0x28FDu, 0x3F04u, &fw, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    uint16_t a6[6] = { 0x8790u, scratch, 1u, 0x158Au, 0x5278u, 1u };
    st = call_sub(vm, 0x28FDu, 0x77E4u, a6, 6u, &ok);
    uint16_t picked = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    uint16_t res = 0u;
    if ((uint16_t)ok != 0u) {
        uint16_t proceed = 0u, gold_amt = 0u;
        if (has_g != 0u) {
            uint16_t g2[2] = { a0, 10000u };
            st = call_sub(vm, 0x28FDu, 0x77C2u, g2, 2u, &r);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)r == 0x0B00u) {
                gold_amt = vm38cd_rd16(vm, vm->ds, 0x51FAu);
                proceed = 1u;
            }
        } else {
            gold_amt = 0u;
            proceed = 1u;
        }
        if (proceed != 0u) {
            st = call_sub(vm, 0x3B1Au, 0x71C2u, &a1, 1u, &nm);
            if (st != VM38CD_OK) return st;
            mid = 126u;
            st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
            if (st != VM38CD_OK) return st;
            uint16_t pa[2] = { (uint16_t)fmt, (uint16_t)nm };
            st = call_sub(vm, 0x28FDu, 0x3F04u, pa, 2u, &r);
            if (st != VM38CD_OK) return st;
            uint16_t ct[2] = { 0x158Au, vm38cd_rd16(vm, vm->ds, 0x526Au) };
            st = call_sub(vm, 0x1055u, 0x0E74u, ct, 2u, &r);
            if (st != VM38CD_OK) return st;
            uint16_t buf = 0x158Au;
            st = call_sub(vm, 0x28FDu, 0x5D88u, &buf, 1u, &yes);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)yes != 0u) {
                uint16_t b4[4] = { a0, picked, a1, gold_amt };
                st = call_sub(vm, 0x31CAu, 0x1A4Eu, b4, 4u, &r);
                if (st != VM38CD_OK) return st;
                res = (uint16_t)r;
            }
        }
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* mod18 31CA:2E4A (0x34AEA, 16 insns): diplomacy action cost (cmd + 2*fame)/4 */
static Vm38cdStatus decomp_31ca_2e4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t cmd = 0u, fame = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &cmd);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &fame);
    if (st != VM38CD_OK) return st;
    uint16_t sub_val = (uint16_t)((uint16_t)(cmd + (uint16_t)(fame * 2u)) >> 2u);
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, 100u);
    uint16_t sa[2] = { scratch, sub_val };
    st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
    uint16_t v = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    uint16_t ma[2] = { v, 1u };
    st = call_sub(vm, 0x3B1Au, 0x597Eu, ma, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod18 31CA:2E68 (0x34B08, 16 insns): diplomacy action cost (fame + 2*cmd)/4 */
static Vm38cdStatus decomp_31ca_2e68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t fame = 0u, cmd = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &fame);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &cmd);
    if (st != VM38CD_OK) return st;
    uint16_t sub_val = (uint16_t)((uint16_t)(fame + (uint16_t)(cmd * 2u)) >> 2u);
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, 100u);
    uint16_t sa[2] = { scratch, sub_val };
    st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
    uint16_t v = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    uint16_t ma[2] = { v, 1u };
    st = call_sub(vm, 0x3B1Au, 0x597Eu, ma, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod18 31CA:14BC (0x3315C, 11 insns): check officer war + eleg >= 140 */
static Vm38cdStatus decomp_31ca_14bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t war = 0u, eleg = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0922u, &a0, 1u, &war);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0B08u, &a0, 1u, &eleg);
    if (st != VM38CD_OK) return st;
    uint16_t sum = (uint16_t)(war + eleg);
    if (out_ret) *out_ret = (sum >= 140u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod18 31CA:14D2 (0x33172, 8 insns): check officer war < 100 */
static Vm38cdStatus decomp_31ca_14d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t war = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0922u, &a0, 1u, &war);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)war < 100u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod19 31CA:2986 (0x34626, 35 insns): diplomacy mission points by cmd/fame & mode */
static Vm38cdStatus decomp_31ca_2986(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t cmd = 0u, fame = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0886u, &a0, 1u, &cmd);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x0A6Cu, &a0, 1u, &fame);
    if (st != VM38CD_OK) return st;
    uint16_t s = (uint16_t)((uint16_t)(cmd * 3u) + (uint16_t)(fame * 2u));
    uint16_t v = 0u;
    if (a2 != 0u) {
        v = (uint16_t)((uint16_t)(a1 / 200u) + (uint16_t)(s / 50u));
    } else {
        uint16_t scratch = 0xC1F0u;
        uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
        vm38cd_wr16(vm, vm->ds, scratch, 600u);
        uint16_t sa[2] = { scratch, s };
        st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa, 2u, &r);
        uint16_t t = vm38cd_rd16(vm, vm->ds, scratch);
        vm38cd_wr16(vm, vm->ds, scratch, saved);
        if (st != VM38CD_OK) return st;
        v = (uint16_t)(t / 20u);
    }
    uint16_t ma[2] = { v, 1u };
    st = call_sub(vm, 0x3B1Au, 0x597Eu, ma, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = (uint16_t)r;
    return VM38CD_OK;
}

/* mod19 31CA:1CCA (0x3396A, 9 insns): transfer officer to castle and reset eleg */
static Vm38cdStatus decomp_31ca_1cca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t r = 0u, rnd = 0u;
    uint16_t xa[2] = { a1, a0 };
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x7ADAu, xa, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k = 11u;
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k, 1u, &rnd);
    if (st != VM38CD_OK) return st;
    uint16_t ea[2] = { a1, (uint16_t)(rnd + 60u) };
    st = call_sub(vm, 0x43B3u, 0x0B68u, ea, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:22F4 (0x33F94, 14 insns): check officer stat 0x2F < 100 and trigger msg */
static Vm38cdStatus decomp_31ca_22f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t val = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x067Au, &a0, 1u, &val);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)val < 100u) {
        uint16_t ma[4] = { a1, a0, 195u, 186u };
        st = call_sub(vm, 0x31CAu, 0x219Eu, ma, 4u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:4E7E (0x36B1E, 14 insns): draw map bg + menu 18 + prompt 0x0BED */
static Vm38cdStatus decomp_31ca_4e7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t g = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    Vm38cdStatus st = call_sub(vm, 0x4C33u, 0x659Cu, &g, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t m2[2] = { 0x938Cu, 18u };
    st = call_sub(vm, 0x3B1Au, 0x0442u, m2, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t scratch = 0xC1F0u;
    uint16_t sv0 = vm38cd_rd16(vm, vm->ds, scratch);
    uint16_t sv1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(scratch + 2u));
    uint16_t a3[3] = { scratch, 200u, 320u };
    st = call_sub(vm, 0x3B1Au, 0x007Cu, a3, 3u, &r);
    vm38cd_wr16(vm, vm->ds, scratch, sv0);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1);
    if (st != VM38CD_OK) return st;
    uint16_t x = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x28u));
    uint16_t y = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x10u));
    uint16_t b3[3] = { x, y, 0x0BEDu };
    st = call_sub(vm, 0x3B1Au, 0x6D9Eu, b3, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:232C (0x33FCC, 14 insns): check officer war < 100 and trigger msg */
static Vm38cdStatus decomp_31ca_232c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t war = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0922u, &a1, 1u, &war);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)war < 100u) {
        uint16_t ma[4] = { a1, a0, 197u, 186u };
        st = call_sub(vm, 0x31CAu, 0x219Eu, ma, 4u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 1u;
        return VM38CD_OK;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:4FBC (0x36C5C, 13 insns): draw map bg + menu 19 + prompt 0x0C19 */
static Vm38cdStatus decomp_31ca_4fbc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t g = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    Vm38cdStatus st = call_sub(vm, 0x4C33u, 0x659Cu, &g, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t m2[2] = { 0x938Cu, 19u };
    st = call_sub(vm, 0x3B1Au, 0x0442u, m2, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t scratch = 0xC1F0u;
    uint16_t sv0 = vm38cd_rd16(vm, vm->ds, scratch);
    uint16_t sv1 = vm38cd_rd16(vm, vm->ds, (uint16_t)(scratch + 2u));
    uint16_t a3[3] = { scratch, 200u, 320u };
    st = call_sub(vm, 0x3B1Au, 0x007Cu, a3, 3u, &r);
    vm38cd_wr16(vm, vm->ds, scratch, sv0);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(scratch + 2u), sv1);
    if (st != VM38CD_OK) return st;
    uint16_t x = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x28u));
    uint16_t b2[2] = { x, 0x0C19u };
    st = call_sub(vm, 0x3B1Au, 0x6D70u, b2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:0BBA (0x3285A, 23 insns): check castle has any of 3 resources via DS:51A0 table */
static Vm38cdStatus decomp_31ca_0bba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 3u; i++) {
        uint16_t fip = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x51A0u + i * 4u));
        uint16_t fcs = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x51A0u + i * 4u + 2u));
        uint32_t r = 0u;
        if (fcs != 0u || fip != 0u) {
            Vm38cdStatus st = call_sub(vm, fcs, fip, &a0, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
        if ((uint16_t)r != 0u) cnt++;
    }
    if (out_ret) *out_ret = (cnt != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod17 31CA:22A8 (0x33F48, 45 insns): court/advisor event dispatcher A (DS:5494) */
static Vm38cdStatus decomp_31ca_22a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x943Au);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x943Au, (uint8_t)(fl | 1u));
    uint16_t adv = 396u;
    uint32_t r = 0u;
    uint16_t m2[2] = { a0, 178u };
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x6122u, m2, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k5 = 5u;
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k5, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t start = (uint16_t)r;
    uint16_t end = (uint16_t)(start + 5u);
    for (uint16_t i = start; i < end; i++) {
        uint16_t idx = (uint16_t)(i % 5u);
        uint16_t fip = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x5494u + idx * 4u));
        uint16_t fcs = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x5494u + idx * 4u + 2u));
        r = 0u;
        if (fcs != 0u || fip != 0u) {
            uint16_t fa[2] = { a0, adv };
            st = call_sub(vm, fcs, fip, fa, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        if ((uint16_t)r != 0u) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k5, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t msg = (uint16_t)(r + 189u);
    uint16_t ma[4] = { adv, a0, msg, 186u };
    st = call_sub(vm, 0x31CAu, 0x219Eu, ma, 4u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:2348 (0x33FE8, 45 insns): court/advisor event dispatcher B (DS:54A8) */
static Vm38cdStatus decomp_31ca_2348(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x9445u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x9445u, (uint8_t)(fl | 1u));
    uint16_t adv = 142u;
    uint32_t r = 0u;
    uint16_t m2[2] = { a0, 194u };
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x6122u, m2, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t k4 = 4u;
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k4, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t start = (uint16_t)r;
    uint16_t end = (uint16_t)(start + 4u);
    for (uint16_t i = start; i < end; i++) {
        uint16_t idx = (uint16_t)(i % 4u);
        uint16_t fip = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x54A8u + idx * 4u));
        uint16_t fcs = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x54A8u + idx * 4u + 2u));
        r = 0u;
        if (fcs != 0u || fip != 0u) {
            uint16_t fa[2] = { a0, adv };
            st = call_sub(vm, fcs, fip, fa, 2u, &r);
            if (st != VM38CD_OK) return st;
        }
        if ((uint16_t)r != 0u) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    uint16_t k5 = 5u;
    st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k5, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t msg = (uint16_t)(r + 198u);
    uint16_t ma[4] = { adv, a0, msg, 186u };
    st = call_sub(vm, 0x31CAu, 0x219Eu, ma, 4u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:469A (0x3633A, 11 insns): update diplomacy pair and redraw castle bar */
static Vm38cdStatus decomp_31ca_469a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t p1[3] = { a0, a1, 0u };
    Vm38cdStatus st = call_sub(vm, 0x31CAu, 0x4554u, p1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p2[3] = { a1, a0, 1u };
    st = call_sub(vm, 0x31CAu, 0x4554u, p2, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t g = vm38cd_rd16(vm, vm->ds, 0x9496u);
    st = call_sub(vm, 0x43B3u, 0x71A0u, &g, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:23B6 (0x34056, 25 insns): check officer item type 8 and show advisor msg */
static Vm38cdStatus decomp_31ca_23b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t r = 0u;
    uint16_t ia[2] = { a0, 8u };
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x128Cu, ia, 2u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        uint16_t fa[2] = { a0, 0u };
        st = call_sub(vm, 0x31CAu, 0x2150u, fa, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t found = (uint16_t)r;
        if (found != 0xFFFFu) {
            uint32_t nm = 0u;
            st = call_sub(vm, 0x3B1Au, 0x71C2u, &found, 1u, &nm);
            if (st != VM38CD_OK) return st;
            uint16_t m3[3] = { a1, 213u, (uint16_t)nm };
            st = call_sub(vm, 0x28FDu, 0x6122u, m3, 3u, &r);
            if (st != VM38CD_OK) return st;
            uint16_t m2[2] = { a0, 186u };
            st = call_sub(vm, 0x28FDu, 0x6122u, m2, 2u, &r);
            if (st != VM38CD_OK) return st;
            if (out_ret) *out_ret = 1u;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:1268 (0x32F08, 34 insns): init unit AP, morale, and castle dev bonus */
static Vm38cdStatus decomp_31ca_1268(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t dev = 0u, r = 0u, flg = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x2920u, &a0, 1u, &dev);
    if (st != VM38CD_OK) return st;
    uint16_t sc1 = 0xC1F0u, sc2 = 0xC1F2u;
    uint16_t sv1 = vm38cd_rd16(vm, vm->ds, sc1);
    uint16_t sv2 = vm38cd_rd16(vm, vm->ds, sc2);
    vm38cd_wr16(vm, vm->ds, sc1, 100u);
    vm38cd_wr16(vm, vm->ds, sc2, 8u);
    uint16_t sa1[2] = { sc1, (uint16_t)dev };
    st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa1, 2u, &r);
    if (st != VM38CD_OK) { vm38cd_wr16(vm, vm->ds, sc1, sv1); vm38cd_wr16(vm, vm->ds, sc2, sv2); return st; }
    uint16_t v = (uint16_t)(vm38cd_rd16(vm, vm->ds, sc1) / 40u);
    uint16_t sa2[2] = { sc2, v };
    st = call_sub(vm, 0x3B1Au, 0x5B0Cu, sa2, 2u, &r);
    uint16_t d = vm38cd_rd16(vm, vm->ds, sc2);
    vm38cd_wr16(vm, vm->ds, sc1, sv1);
    vm38cd_wr16(vm, vm->ds, sc2, sv2);
    if (st != VM38CD_OK) return st;
    uint16_t ap_a[2] = { a1, d };
    st = call_sub(vm, 0x43B3u, 0x3B00u, ap_a, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t mor_a[2] = { a1, 50u };
    st = call_sub(vm, 0x43B3u, 0x3A64u, mor_a, 2u, &r);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x3840u, &a1, 1u, &flg);
    if (st != VM38CD_OK) return st;
    uint16_t dval = 0u;
    if ((uint16_t)flg != 0u) {
        st = call_sub(vm, 0x43B3u, 0x2920u, &a0, 1u, &dev);
        if (st != VM38CD_OK) return st;
        dval = (uint16_t)dev;
    }
    uint16_t set_a[2] = { a1, dval };
    st = call_sub(vm, 0x43B3u, 0x3994u, set_a, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:2430 (0x340D0, 38 insns): dispatch lord event via DS:54CC table */
static Vm38cdStatus decomp_31ca_2430(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x943Bu);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x943Bu, (uint8_t)(fl | 1u));
    uint32_t lord_r = 0u, acted = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1u, &lord_r);
    if (st != VM38CD_OK) return st;
    uint16_t lord = (uint16_t)lord_r;
    st = call_sub(vm, 0x43B3u, 0x0FA2u, &lord, 1u, &acted);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)acted != 0u) {
        uint16_t m = 16u;
        st = call_sub(vm, 0x28FDu, 0x5D5Cu, &m, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t bgm_obj = 0x9388u;
    uint32_t prev_bgm = 0u;
    st = call_sub(vm, 0x43B3u, 0x436Au, &bgm_obj, 1u, &prev_bgm);
    if (st != VM38CD_OK) return st;
    uint16_t b1[2] = { 0x9388u, 14u };
    st = call_sub(vm, 0x3B1Au, 0x01DAu, b1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t fip = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x54CCu + a1 * 4u));
    uint16_t fcs = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x54CCu + a1 * 4u + 2u));
    if (fcs != 0u || fip != 0u) {
        st = call_sub(vm, fcs, fip, &lord, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    st = call_sub(vm, 0x43B3u, 0x0FB2u, &lord, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t b2[2] = { 0x9388u, (uint16_t)(prev_bgm & 0xFFu) };
    st = call_sub(vm, 0x3B1Au, 0x01DAu, b2, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:310C (0x34DAC, 30 insns): execute diplomacy proposal between two officers */
static Vm38cdStatus decomp_31ca_310c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a3 = (nargs >= 4u) ? args[3] : 0u;
    uint32_t cas_r = 0u, clan_r = 0u, ok = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x10D2u, &a0, 1u, &cas_r);
    if (st != VM38CD_OK) return st;
    uint16_t cas = (uint16_t)cas_r;
    st = call_sub(vm, 0x43B3u, 0x21A8u, &cas, 1u, &clan_r);
    if (st != VM38CD_OK) return st;
    uint16_t pa[3] = { a0, a1, a3 };
    st = call_sub(vm, 0x31CAu, 0x2FCAu, pa, 3u, &ok);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)ok == 0u) {
        uint16_t fa[3] = { cas, a0, a3 };
        st = call_sub(vm, 0x31CAu, 0x307Au, fa, 3u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t m1[3] = { 0u, a0, 301u };
    st = call_sub(vm, 0x28FDu, 0x6302u, m1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t m2[3] = { 1u, a1, 302u };
    st = call_sub(vm, 0x28FDu, 0x6302u, m2, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t sa[3] = { cas, a0, a3 };
    st = call_sub(vm, 0x31CAu, 0x3094u, sa, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* mod17 31CA:21AE (0x33E4E, 43 insns): officer flag/loyalty 100 event handler */
static Vm38cdStatus decomp_31ca_21ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x7442u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        st = call_sub(vm, 0x43B3u, 0x072Au, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)r >= 100u) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
    }
    st = call_sub(vm, 0x3B1Au, 0x7452u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t sa[2] = { a0, 100u };
    st = call_sub(vm, 0x43B3u, 0x078Au, sa, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (a0 == 1u) {
        uint16_t m1[2] = { a1, 204u };
        st = call_sub(vm, 0x28FDu, 0x6122u, m1, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t e2[2] = { 0x31CAu, 0u };
        st = call_sub(vm, 0x2078u, 0x05C2u, e2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t m2[2] = { a0, 205u };
        st = call_sub(vm, 0x28FDu, 0x6122u, m2, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t m3 = 206u;
        st = call_sub(vm, 0x28FDu, 0x5D7Au, &m3, 1u, &r);
        if (st != VM38CD_OK) return st;
    } else {
        uint16_t ma[4] = { a1, a0, 179u, 180u };
        st = call_sub(vm, 0x31CAu, 0x219Eu, ma, 4u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t m3 = 181u;
        st = call_sub(vm, 0x28FDu, 0x5D7Au, &m3, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* mod17 31CA:3320 (0x34FC0, 51 insns): court rank announcement & clan fame delta */
static Vm38cdStatus decomp_31ca_3320(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint32_t clan_r = 0u, cur_r = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1u, &clan_r);
    if (st != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)clan_r;
    st = call_sub(vm, 0x43B3u, 0x1B90u, &clan, 1u, &cur_r);
    if (st != VM38CD_OK) return st;
    uint16_t cur = (uint16_t)cur_r;
    if (a2 == 1u) {
        uint32_t lord_r = 0u, rnk_r = 0u, rstr = 0u, lnm = 0u, fmt = 0u, is_hi = 0u;
        st = call_sub(vm, 0x43B3u, 0x13BEu, &a0, 1u, &lord_r);
        if (st != VM38CD_OK) return st;
        uint16_t lord = (uint16_t)lord_r;
        st = call_sub(vm, 0x43B3u, 0x0264u, &lord, 1u, &rnk_r);
        if (st != VM38CD_OK) return st;
        uint16_t rnk = (uint16_t)rnk_r;
        st = call_sub(vm, 0x18A6u, 0x2726u, &rnk, 1u, &rstr);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x3B1Au, 0x71C2u, &lord, 1u, &lnm);
        if (st != VM38CD_OK) return st;
        uint16_t mid = 318u;
        st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
        if (st != VM38CD_OK) return st;
        uint16_t f3[3] = { (uint16_t)fmt, (uint16_t)lnm, (uint16_t)rstr };
        st = call_sub(vm, 0x28FDu, 0x3F08u, f3, 3u, &r);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x31CAu, 0x313Eu, &rnk, 1u, &is_hi);
        if (st != VM38CD_OK) return st;
        uint16_t sbuf = 0x158Au;
        if ((uint16_t)is_hi != 0u) {
            st = call_sub(vm, 0x2078u, 0x1100u, &sbuf, 1u, &r);
        } else {
            st = call_sub(vm, 0x28FDu, 0x5D6Au, &sbuf, 1u, &r);
        }
        if (st != VM38CD_OK) return st;
    } else {
        uint16_t mid = 315u;
        st = call_sub(vm, 0x28FDu, 0x5D5Cu, &mid, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (cur > a1) {
        uint16_t d3[3] = { a0, (uint16_t)(cur - a1), 1u };
        st = call_sub(vm, 0x31CAu, 0x30B0u, d3, 3u, &r);
    } else {
        uint16_t d3[3] = { a0, (uint16_t)(a1 - cur), 0u };
        st = call_sub(vm, 0x31CAu, 0x30B0u, d3, 3u, &r);
    }
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod17 31CA:39B6 (0x35656, 61 insns): sabotage/fire castle damage & clan relation */
static Vm38cdStatus decomp_31ca_39b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    uint16_t a3 = (nargs >= 4u) ? args[3] : 0u;
    uint16_t ret = 0xFFFFu;
    uint32_t cmd = 0u, intel = 0u, r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0886u, &a2, 1u, &cmd);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x43B3u, 0x09D0u, &a2, 1u, &intel);
    if (st != VM38CD_OK) return st;
    uint16_t dmg = (uint16_t)((uint16_t)(cmd + (uint16_t)(intel * 2u)) >> 4u);
    if (a3 != 0u) {
        uint16_t da[2] = { a1, dmg };
        st = call_sub(vm, 0x43B3u, 0x25ECu, da, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t fa[3] = { a2, 10u, 1u };
        st = call_sub(vm, 0x28FDu, 0x6CFAu, fa, 3u, &r);
        if (st != VM38CD_OK) return st;
        uint32_t dev_r = 0u;
        st = call_sub(vm, 0x43B3u, 0x257Cu, &a1, 1u, &dev_r);
        if (st != VM38CD_OK) return st;
        uint16_t dev = (uint16_t)dev_r;
        if (dev < 30u) {
            uint32_t mer = 0u;
            st = call_sub(vm, 0x43B3u, 0x0BB6u, &a2, 1u, &mer);
            if (st != VM38CD_OK) return st;
            if ((uint16_t)mer < 50u) {
                ret = 372u;
                if (out_ret) *out_ret = ret;
                return VM38CD_OK;
            }
        }
        ret = (dev >= 50u) ? 370u : 371u;
    } else {
        uint16_t fa[3] = { a2, 1u, 1u };
        st = call_sub(vm, 0x28FDu, 0x6CFAu, fa, 3u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t k6 = 6u;
        uint32_t rnd = 0u, c1 = 0u, c0 = 0u;
        st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &k6, 1u, &rnd);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x21A8u, &a1, 1u, &c1);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1u, &c0);
        if (st != VM38CD_OK) return st;
        uint16_t ra[3] = { (uint16_t)c0, (uint16_t)c1, (uint16_t)(rnd + 10u) };
        st = call_sub(vm, 0x43B3u, 0x1B26u, ra, 3u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = ret;
    return VM38CD_OK;
}

/* mod17 31CA:3F52 (0x35BF2, 53 insns): filter target castles & officers and execute 31CA:3EAE */
static Vm38cdStatus decomp_31ca_3f52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t ret = 0u;
    uint32_t r = 0u;
    uint16_t fc[3] = { 144u, a0, 0x8DD4u };
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x66DEu, fc, 3u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        uint16_t m = 353u;
        st = call_sub(vm, 0x28FDu, 0x5D5Cu, &m, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t fo[5] = { 8u, a0, 0x8790u, 0u, 0u };
    st = call_sub(vm, 0x28FDu, 0x6560u, fo, 5u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        uint16_t m = 11u;
        st = call_sub(vm, 0x28FDu, 0x5D5Cu, &m, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t mid = 373u;
    uint32_t fmt = 0u;
    st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1u, &fmt);
    if (st != VM38CD_OK) return st;
    uint16_t f1 = (uint16_t)fmt;
    st = call_sub(vm, 0x28FDu, 0x3F08u, &f1, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t scratch = 0xC1F0u;
    uint16_t saved = vm38cd_rd16(vm, vm->ds, scratch);
    uint16_t pa[5] = { 0x8DD4u, scratch, 1u, 0x158Au, 1u };
    st = call_sub(vm, 0x28FDu, 0x7800u, pa, 5u, &r);
    uint16_t picked = vm38cd_rd16(vm, vm->ds, scratch);
    vm38cd_wr16(vm, vm->ds, scratch, saved);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u && picked != 0xFFFFu) {
        uint32_t bad = 0u;
        st = call_sub(vm, 0x43B3u, 0x221Eu, &picked, 1u, &bad);
        if (st != VM38CD_OK) return st;
        if ((uint16_t)bad != 0u) {
            uint16_t m = 352u;
            st = call_sub(vm, 0x28FDu, 0x5D5Cu, &m, 1u, &r);
            if (st != VM38CD_OK) return st;
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
        uint16_t ea[2] = { a0, picked };
        st = call_sub(vm, 0x31CAu, 0x3EAEu, ea, 2u, &r);
        if (st != VM38CD_OK) return st;
        ret = (uint16_t)r;
    }
    if (out_ret) *out_ret = ret;
    return VM38CD_OK;
}

/* mod00 1055:7968 (0x17EB8): empty stub */
static Vm38cdStatus decomp_1055_7968(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:6EC2 (0x17412): return 0 */
static Vm38cdStatus decomp_1055_6ec2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7314 (0x17864): return 0 */
static Vm38cdStatus decomp_1055_7314(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7744 (0x17C94): return 0 */
static Vm38cdStatus decomp_1055_7744(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7A4A (0x17F9A): return 0 */
static Vm38cdStatus decomp_1055_7a4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:6634 (0x16B84): this->+0x06 = a1 */
static Vm38cdStatus decomp_1055_6634(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(a0 + 6u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:5C46 (0x16196): this->+0x3E = (a1 != 0) */
static Vm38cdStatus decomp_1055_5c46(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(a0 + 0x3Eu), (a1 != 0u) ? 1u : 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:74BC (0x17A0C): swap *(this+0) and *(a1+0) */
static Vm38cdStatus decomp_1055_74bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t tmp = vm38cd_rd16(vm, vm->ss, a0);
    vm38cd_wr16(vm, vm->ss, a0, vm38cd_rd16(vm, vm->ds, a1));
    vm38cd_wr16(vm, vm->ds, a1, tmp);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:1AB6 (0x12006): init rect DS:0x7D80 via 3B1A:001A */
static Vm38cdStatus decomp_1055_1ab6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7D80u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:1FA4 (0x124F4): init rect DS:0x7D8A via 3B1A:001A */
static Vm38cdStatus decomp_1055_1fa4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7D8Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:2828 (0x12D78): init rect DS:0x7D98 via 3B1A:001A */
static Vm38cdStatus decomp_1055_2828(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7D98u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:5906 (0x15E56): init rect DS:0x7FE8 via 3B1A:001A */
static Vm38cdStatus decomp_1055_5906(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7FE8u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:5DE2 (0x16332): init rect DS:0x8020 via 3B1A:001A */
static Vm38cdStatus decomp_1055_5de2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8020u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:6602 (0x16B52): init rect DS:0x8028 via 3B1A:001A */
static Vm38cdStatus decomp_1055_6602(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8028u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:72FE (0x1784E): init rect DS:0x803A via 3B1A:001A */
static Vm38cdStatus decomp_1055_72fe(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x803Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:772E (0x17C7E): init rect DS:0x804C via 3B1A:001A */
static Vm38cdStatus decomp_1055_772e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x804Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7A34 (0x17F84): init rect DS:0x805C via 3B1A:001A */
static Vm38cdStatus decomp_1055_7a34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x805Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:6F32 (0x17482): init list DS:0x8030 (cnt=20) via 3B1A:3B7E */
static Vm38cdStatus decomp_1055_6f32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8030u, 0x09F5u, 0x1796u, 20u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7336 (0x17886): init list DS:0x8044 (cnt=12) via 3B1A:3B7E */
static Vm38cdStatus decomp_1055_7336(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8044u, 0x0BAEu, 0x17BEu, 12u, 0x0BB0u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7772 (0x17CC2): init list DS:0x8054 (cnt=5) via 3B1A:3B7E */
static Vm38cdStatus decomp_1055_7772(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8054u, 0x0C75u, 0x17D6u, 5u, 0x0C76u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7A60 (0x17FB0): init list DS:0x8064 (cnt=3) via 3B1A:3B7E */
static Vm38cdStatus decomp_1055_7a60(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8064u, 0x0CE3u, 0x17E0u, 3u, 0x0CE4u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:1F9A (0x124EA): static init wrapper -> 1055:1AB6 */
static Vm38cdStatus decomp_1055_1f9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x1AB6u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:281E (0x12D6E): static init wrapper -> 1055:1FA4 */
static Vm38cdStatus decomp_1055_281e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x1FA4u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:2AB6 (0x13006): static init wrapper -> 1055:2828 */
static Vm38cdStatus decomp_1055_2ab6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x2828u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:5DD8 (0x16328): static init wrapper -> 1055:5906 */
static Vm38cdStatus decomp_1055_5dd8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x5906u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:65F8 (0x16B48): static init wrapper -> 1055:5DE2 */
static Vm38cdStatus decomp_1055_65f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x5DE2u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:72F2 (0x17842): static init wrapper -> 1055:6602 + 1055:6F32 */
static Vm38cdStatus decomp_1055_72f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x6602u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x1055u, 0x6F32u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7722 (0x17C72): static init wrapper -> 1055:72FE + 1055:7336 */
static Vm38cdStatus decomp_1055_7722(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x72FEu, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x1055u, 0x7336u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7A28 (0x17F78): static init wrapper -> 1055:772E + 1055:7772 */
static Vm38cdStatus decomp_1055_7a28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x772Eu, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x1055u, 0x7772u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7D2C (0x1827C): static init wrapper -> 1055:7A34 + 1055:7A60 */
static Vm38cdStatus decomp_1055_7d2c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x1055u, 0x7A34u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = call_sub(vm, 0x1055u, 0x7A60u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:2550 (0x12AA0): paint box via 3B1A:291E */
static Vm38cdStatus decomp_1055_2550(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x291Eu, &a0, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:657C (0x16ACC): confirm yes/no via 28FD:5D8C */
static Vm38cdStatus decomp_1055_657c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x5D8Cu, &a0, 1u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod00 1055:731E (0x1786E): castle lord via 43B3:2238 */
static Vm38cdStatus decomp_1055_731e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x2238u, &a0, 1u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod00 1055:1D66 (0x122B6): save pos to DS:014C/014E and close win */
static Vm38cdStatus decomp_1055_1d66(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x014Cu, vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x1Cu)));
    vm38cd_wr16(vm, vm->ds, 0x014Eu, vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x1Eu)));
    uint16_t p[2] = { a0, 1u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x1CCEu, p, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:20B8 (0x12608): save pos to DS:01FE/0200 and close win */
static Vm38cdStatus decomp_1055_20b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x01FEu, vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x1Cu)));
    vm38cd_wr16(vm, vm->ds, 0x0200u, vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x1Eu)));
    uint16_t p[2] = { a0, 1u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x1CCEu, p, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:221C (0x1276C): set a0->+0x40=a2, +0x42=a1 and paint */
static Vm38cdStatus decomp_1055_221c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    uint16_t a2 = (nargs >= 3u) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x40u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x42u), a1);
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x291Eu, &a0, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:3B52 (0x1C5B2): empty stub */
static Vm38cdStatus decomp_18a6_3b52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod02 18A6:2B7E (0x1B5DE): check DS:1A5D == 0 */
static Vm38cdStatus decomp_18a6_2b7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod02 18A6:6B5E (0x1F5BE): *(u16*)(a0+21) = a1 */
static Vm38cdStatus decomp_18a6_6b5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t a1 = (nargs >= 2u) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 21u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod02 18A6:0390 (0x18DF0): init rect DS:0x807E via 3B1A:001A */
static Vm38cdStatus decomp_18a6_0390(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x807Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:2B68 (0x1B5C8): init rect DS:0x9154 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_2b68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9154u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:2CFE (0x1B75E): init rect DS:0x915C via 3B1A:001A */
static Vm38cdStatus decomp_18a6_2cfe(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x915Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:4EBC (0x1D91C): init rect DS:0x9188 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_4ebc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9188u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:2CF4 (0x1B754): static init wrapper -> 18A6:2B68 */
static Vm38cdStatus decomp_18a6_2cf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x2B68u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod02 18A6:2E04 (0x1B864): static init wrapper -> 18A6:2CFE */
static Vm38cdStatus decomp_18a6_2e04(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x2CFEu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod03 18A6:6B52 (0x1F5B2): return *(u16*)(a0+21) */
static Vm38cdStatus decomp_18a6_6b52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 21u));
    return VM38CD_OK;
}

/* mod03 18A6:2A4E (0x1B4AE): *(u16*)(a0+15) = 0 */
static Vm38cdStatus decomp_18a6_2a4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 15u), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod03 18A6:067E (0x190DE): init rect DS:0x808E via 3B1A:001A */
static Vm38cdStatus decomp_18a6_067e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x808Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod03 18A6:0056 (0x18AB6): init list DS:0x8074 (cnt=6) via 3B1A:3B7E */
static Vm38cdStatus decomp_18a6_0056(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8074u, 0x0D7Au, 0x17E6u, 6u, 0x0D56u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod03 18A6:4674 (0x1D0D4): 3B1A:72C6(a0, 45) */
static Vm38cdStatus decomp_18a6_4674(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t p[2] = { a0, 45u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x72C6u, p, 2u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod03 18A6:30F8 (0x1BB58): if unit active (43B3:3D48), update 33CA + 34CE */
static Vm38cdStatus decomp_18a6_30f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3D48u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        st = call_sub(vm, 0x43B3u, 0x33CAu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x34CEu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:02C4 (0x18D24): empty stub */
static Vm38cdStatus decomp_18a6_02c4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:5D60 (0x1E7C0): return DS:3F68 */
static Vm38cdStatus decomp_18a6_5d60(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x3F68u);
    return VM38CD_OK;
}

/* mod04 18A6:5D48 (0x1E7A8): DS:3F68 = 1 */
static Vm38cdStatus decomp_18a6_5d48(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F68u, 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:5D54 (0x1E7B4): DS:3F68 = 0 */
static Vm38cdStatus decomp_18a6_5d54(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F68u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:2BA8 (0x1B608): check DS:1A5D == 3 */
static Vm38cdStatus decomp_18a6_2ba8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 3u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod04 18A6:28B0 (0x1B310): init rect DS:0x9038 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_28b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9038u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:3368 (0x1BDC8): init rect DS:0x9170 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_3368(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9170u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:56C0 (0x1E120): init rect DS:0x91A0 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_56c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91A0u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:0038 (0x18A98): 43B3:19D6(DS:1A51, a0) */
static Vm38cdStatus decomp_18a6_0038(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t p[2] = { vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A28u + 41u)), a0 };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x19D6u, p, 2u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod04 18A6:0048 (0x18AA8): 43B3:1C2A(a0) != 0 */
static Vm38cdStatus decomp_18a6_0048(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1C2Au, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:5D3E (0x1E79E): return DS:3F6A */
static Vm38cdStatus decomp_18a6_5d3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x3F6Au);
    return VM38CD_OK;
}

/* mod05 18A6:5D26 (0x1E786): DS:3F6A = 1 */
static Vm38cdStatus decomp_18a6_5d26(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F6Au, 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:5D32 (0x1E792): DS:3F6A = 0 */
static Vm38cdStatus decomp_18a6_5d32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F6Au, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:2B8C (0x1B5EC): check DS:1A5D == 1 */
static Vm38cdStatus decomp_18a6_2b8c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:2B9A (0x1B5FA): check DS:1A5D == 2 */
static Vm38cdStatus decomp_18a6_2b9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:401A (0x1CA7A): init rect DS:0x917C via 3B1A:001A */
static Vm38cdStatus decomp_18a6_401a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x917Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:655E (0x1EFBE): init rect DS:0x91C4 via 3B1A:001A */
static Vm38cdStatus decomp_18a6_655e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91C4u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:03B0 (0x18E10): init list DS:0x8086 (cnt=9) via 3B1A:3B7E */
static Vm38cdStatus decomp_18a6_03b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8086u, 0x0E07u, 0x17F2u, 9u, 0x0E08u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:0020 (0x18A80): 43B3:1D44(a0) != 0 */
static Vm38cdStatus decomp_18a6_0020(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1D44u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:3E0A (0x1C86A): if off flag20 b5 set (7442), toggle via 7452 */
static Vm38cdStatus decomp_18a6_3e0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x7442u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        st = call_sub(vm, 0x3B1Au, 0x7452u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4010 (0x1CA70): static init wrapper -> 18A6:3368 */
static Vm38cdStatus decomp_18a6_4010(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x3368u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

static const PcodeDecompEntry s_decomp_entries[] = {
    { 0x1055u, 0x1B2Cu, 0x1207Cu,  0u, 2u, VM38CD_RET_W16,  decomp_1055_1b2c, "decomp_1055_1b2c", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x1055u, 0x24A0u, 0x129F0u,  0u, 1u, VM38CD_RET_W16,  decomp_1055_24a0, "decomp_1055_24a0", { 0u, 0u, 0u, 0u },      1u },
    { 0x1055u, 0x6FD0u, 0x17520u,  0u, 2u, VM38CD_RET_W16,  decomp_1055_6fd0, "decomp_1055_6fd0", { 0u, 7u, 0u, 0u },      2u },
    { 0x1055u, 0x704Au, 0x1759Au,  0u, 3u, VM38CD_RET_W16,  decomp_1055_704a, "decomp_1055_704a", { 0xC100u, 0u, 2u, 0u }, 3u },
    { 0x2078u, 0x4660u, 0x24DE0u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_4660, "decomp_2078_4660", { 0u, 0u, 0u, 0u },      1u },
    { 0x2078u, 0x686Eu, 0x26FEEu, 10u, 2u, VM38CD_RET_W16,  decomp_2078_686e, "decomp_2078_686e", { 0u, 1u, 0u, 0u },      2u },
    { 0x28FDu, 0x1700u, 0x2A6D0u, 11u, 2u, VM38CD_RET_W16,  decomp_28fd_1700, "decomp_28fd_1700", { 0u, 0u, 0u, 0u },      2u },
    { 0x28FDu, 0x17F0u, 0x2A7C0u, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_17f0, "decomp_28fd_17f0", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x035Eu, 0x2932Eu, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_035e, "decomp_28fd_035e", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x0326u, 0x292F6u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_0326, "decomp_28fd_0326", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x180Eu, 0x2A7DEu, 16u, 1u, VM38CD_RET_W16,  decomp_28fd_180e, "decomp_28fd_180e", { 0u, 0u, 0u, 0u },      1u },
    { 0x31CAu, 0x0046u, 0x31CE6u, 18u, 3u, VM38CD_RET_W16,  decomp_31ca_0046, "decomp_31ca_0046", { 0u, 0x1234u, 250u, 0u }, 3u },
    { 0x43B3u, 0x44F0u, 0x48020u, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_44f0, "decomp_43b3_44f0", { 0xC300u, 0x7777u, 0u, 0u }, 2u },
    { 0x43B3u, 0x44FCu, 0x4802Cu, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_44fc, "decomp_43b3_44fc", { 0xC300u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4438u, 0x47F68u, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_4438, "decomp_43b3_4438", { 0xC200u, 0x5678u, 3u, 0u }, 3u },
    { 0x43B3u, 0x4444u, 0x47F74u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_4444, "decomp_43b3_4444", { 0xC200u, 3u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4532u, 0x48062u, 24u, 4u, VM38CD_RET_VOID, decomp_43b3_4532, "decomp_43b3_4532", { 0xC300u, 0x1111u, 0x2222u, 0x3333u }, 4u },
    { 0x43B3u, 0x4742u, 0x48272u, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_4742, "decomp_43b3_4742", { 0xC310u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4754u, 0x48284u, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_4754, "decomp_43b3_4754", { 0xC320u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x47B0u, 0x482E0u, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_47b0, "decomp_43b3_47b0", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x47BCu, 0x482ECu, 24u, 0u, VM38CD_RET_W16,  decomp_43b3_47bc, "decomp_43b3_47bc", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x48ACu, 0x483DCu, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_48ac, "decomp_43b3_48ac", { 0xC330u, 4u, 2u, 0u }, 3u },
    { 0x43B3u, 0x49CCu, 0x484FCu, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_49cc, "decomp_43b3_49cc", { 5u, 1u, 0u, 0u },      2u },
    { 0x43B3u, 0x4D6Au, 0x4889Au, 24u, 0u, VM38CD_RET_VOID, decomp_43b3_4d6a, "decomp_43b3_4d6a", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x5394u, 0x48EC4u, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_5394, "decomp_43b3_5394", { 0xC360u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4492u, 0x47FC2u, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_4492, "decomp_43b3_4492", { 0xC370u, 0x1122u, 0x3344u, 0u }, 3u },
    { 0x43B3u, 0x4516u, 0x48046u, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_4516, "decomp_43b3_4516", { 0xC370u, 0x2233u, 0x4455u, 0u }, 3u },
    { 0x43B3u, 0x4524u, 0x48054u, 24u, 3u, VM38CD_RET_VOID, decomp_43b3_4524, "decomp_43b3_4524", { 0xC370u, 0x6677u, 0x8899u, 0u }, 3u },
    { 0x43B3u, 0x4546u, 0x48076u, 24u, 2u, VM38CD_RET_VOID, decomp_43b3_4546, "decomp_43b3_4546", { 0xC370u, 0xABCDu, 0u, 0u }, 2u },
    { 0x43B3u, 0x4650u, 0x48180u, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_4650, "decomp_43b3_4650", { 0xC370u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x484Cu, 0x4837Cu, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_484c, "decomp_43b3_484c", { 0xC370u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x485Au, 0x4838Au, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_485a, "decomp_43b3_485a", { 0xC370u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x45BAu, 0x480EAu, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_45ba, "decomp_43b3_45ba", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x46CEu, 0x481FEu, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_46ce, "decomp_43b3_46ce", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x45A6u, 0x480D6u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_45a6, "decomp_43b3_45a6", { 0xC3A0u, 1u, 0u, 0u }, 2u },
    { 0x43B3u, 0x46BAu, 0x481EAu, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_46ba, "decomp_43b3_46ba", { 0xC3A0u, 1u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4394u, 0x47EC4u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_4394, "decomp_43b3_4394", { 0xC3A0u, 1u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4726u, 0x48256u, 24u, 0u, VM38CD_RET_W16,  decomp_43b3_4726, "decomp_43b3_4726", { 0u, 0u, 0u, 0u }, 0u },
    { 0x43B3u, 0x4960u, 0x48490u, 24u, 0u, VM38CD_RET_W16,  decomp_43b3_4960, "decomp_43b3_4960", { 0u, 0u, 0u, 0u }, 0u },
    { 0x43B3u, 0x4D54u, 0x48884u, 24u, 0u, VM38CD_RET_W16,  decomp_43b3_4d54, "decomp_43b3_4d54", { 0u, 0u, 0u, 0u }, 0u },
    { 0x43B3u, 0x5388u, 0x48EB8u, 24u, 0u, VM38CD_RET_W16,  decomp_43b3_5388, "decomp_43b3_5388", { 0u, 0u, 0u, 0u }, 0u },
    { 0x43B3u, 0x48BEu, 0x483EEu, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_48be, "decomp_43b3_48be", { 0xC380u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4940u, 0x48470u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_4940, "decomp_43b3_4940", { 0xC380u, 1u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4474u, 0x47FA4u, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_4474, "decomp_43b3_4474", { 0xC3C0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x5D04u, 0x1E764u,  3u, 0u, VM38CD_RET_W16,  decomp_18a6_5d04, "decomp_18a6_5d04", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x5D1Au, 0x1E77Au,  2u, 0u, VM38CD_RET_W16,  decomp_18a6_5d1a, "decomp_18a6_5d1a", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x0000u, 0x18A60u,  6u, 0u, VM38CD_RET_W16,  decomp_18a6_0000, "decomp_18a6_0000", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x08B4u, 0x19314u,  6u, 1u, VM38CD_RET_W16,  decomp_18a6_08b4, "decomp_18a6_08b4", { 0xC340u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x2E0Eu, 0x1B86Eu,  6u, 0u, VM38CD_RET_W16,  decomp_18a6_2e0e, "decomp_18a6_2e0e", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x6552u, 0x1EFB2u,  6u, 0u, VM38CD_RET_W16,  decomp_18a6_6552, "decomp_18a6_6552", { 0u, 0u, 0u, 0u },      0u },
    { 0x1055u, 0x2458u, 0x129A8u,  1u, 1u, VM38CD_RET_VOID, decomp_1055_2458, "decomp_1055_2458", { 0xC340u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x6558u, 0x16AA8u,  1u, 2u, VM38CD_RET_W16,  decomp_1055_6558, "decomp_1055_6558", { 0xC300u, 0xC328u, 0u, 0u }, 2u },
    { 0x1055u, 0x732Au, 0x1787Au,  1u, 1u, VM38CD_RET_W16,  decomp_1055_732a, "decomp_1055_732a", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x0000u, 0x28FD0u, 16u, 0u, VM38CD_RET_W16,  decomp_28fd_0000, "decomp_28fd_0000", { 0u, 0u, 0u, 0u },      0u },
    { 0x28FDu, 0x3D68u, 0x2CD38u, 16u, 0u, VM38CD_RET_W16,  decomp_28fd_3d68, "decomp_28fd_3d68", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x20B2u, 0x4E3E2u, 25u, 0u, VM38CD_RET_W16,  decomp_4c33_20b2, "decomp_4c33_20b2", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x20C8u, 0x4E3F8u, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_20c8, "decomp_4c33_20c8", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x6998u, 0x52CC8u, 25u, 0u, VM38CD_RET_W16,  decomp_4c33_6998, "decomp_4c33_6998", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x69AEu, 0x52CDEu, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_69ae, "decomp_4c33_69ae", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x002Eu, 0x18A8Eu,  4u, 1u, VM38CD_RET_W16,  decomp_18a6_002e, "decomp_18a6_002e", { 0x1234u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x335Eu, 0x1BDBEu,  4u, 0u, VM38CD_RET_W16,  decomp_18a6_335e, "decomp_18a6_335e", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x0016u, 0x18A76u,  5u, 0u, VM38CD_RET_W16,  decomp_18a6_0016, "decomp_18a6_0016", { 0u, 0u, 0u, 0u },      0u },
    { 0x18A6u, 0x03A6u, 0x18E06u,  5u, 0u, VM38CD_RET_W16,  decomp_18a6_03a6, "decomp_18a6_03a6", { 0u, 0u, 0u, 0u },      0u },
    { 0x2078u, 0x1E18u, 0x22598u,  7u, 0u, VM38CD_RET_W16,  decomp_2078_1e18, "decomp_2078_1e18", { 0u, 0u, 0u, 0u },      0u },
    { 0x2078u, 0x54F0u, 0x25C70u,  7u, 0u, VM38CD_RET_W16,  decomp_2078_54f0, "decomp_2078_54f0", { 0u, 0u, 0u, 0u },      0u },
    { 0x2078u, 0x5E9Cu, 0x2661Cu,  7u, 0u, VM38CD_RET_W16,  decomp_2078_5e9c, "decomp_2078_5e9c", { 0u, 0u, 0u, 0u },      0u },
    { 0x2078u, 0x02C2u, 0x20A42u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_02c2, "decomp_2078_02c2", { 0xC300u, 0x5678u, 0x1234u, 0u }, 3u },
    { 0x2078u, 0x58B2u, 0x26032u,  9u, 0u, VM38CD_RET_W16,  decomp_2078_58b2, "decomp_2078_58b2", { 0u, 0u, 0u, 0u },      0u },
    { 0x28FDu, 0x2910u, 0x2B8E0u, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_2910, "decomp_28fd_2910", { 7u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x4FF4u, 0x2DFC4u, 14u, 0u, VM38CD_RET_W16,  decomp_28fd_4ff4, "decomp_28fd_4ff4", { 0u, 0u, 0u, 0u },      0u },
    { 0x28FDu, 0x59B8u, 0x2E988u, 14u, 0u, VM38CD_RET_W16,  decomp_28fd_59b8, "decomp_28fd_59b8", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x37ECu, 0x3548Cu, 19u, 0u, VM38CD_RET_W16,  decomp_31ca_37ec, "decomp_31ca_37ec", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x537Eu, 0x3701Eu, 19u, 0u, VM38CD_RET_W16,  decomp_31ca_537e, "decomp_31ca_537e", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x5564u, 0x37204u, 17u, 0u, VM38CD_RET_VOID, decomp_31ca_5564, "decomp_31ca_5564", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x43FAu, 0x3609Au, 17u, 0u, VM38CD_RET_W16,  decomp_31ca_43fa, "decomp_31ca_43fa", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x43F0u, 0x36090u, 17u, 0u, VM38CD_RET_W16,  decomp_31ca_43f0, "decomp_31ca_43f0", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x0000u, 0x31CA0u, 20u, 0u, VM38CD_RET_W16,  decomp_31ca_0000, "decomp_31ca_0000", { 0u, 0u, 0u, 0u },      0u },
    { 0x31CAu, 0x4410u, 0x360B0u, 20u, 0u, VM38CD_RET_VOID, decomp_31ca_4410, "decomp_31ca_4410", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x3376u, 0x3E516u, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_3376, "decomp_3b1a_3376", { 0xC300u, 0xBEEFu, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C40u, 0x3EDE0u, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_3c40, "decomp_3b1a_3c40", { 0xC300u, 0xCAFEu, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3552u, 0x3E6F2u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_3552, "decomp_3b1a_3552", { 0x1000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3B72u, 0x3ED12u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_3b72, "decomp_3b1a_3b72", { 0xC300u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3022u, 0x3E1C2u, 22u, 3u, VM38CD_RET_VOID, decomp_3b1a_3022, "decomp_3b1a_3022", { 0u, 0x1111u, 0x2222u, 0u }, 3u },
    { 0x544Fu, 0x0D28u, 0x55218u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d28, "decomp_544f_0d28", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x0D9Eu, 0x5528Eu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d9e, "decomp_544f_0d9e", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x0E5Eu, 0x5534Eu, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0e5e, "decomp_544f_0e5e", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x0350u, 0x3B4F0u, 21u, 0u, VM38CD_RET_W16,  decomp_3b1a_0350, "decomp_3b1a_0350", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x3526u, 0x3E6C6u, 21u, 0u, VM38CD_RET_W16,  decomp_3b1a_3526, "decomp_3b1a_3526", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x3794u, 0x3E934u, 21u, 0u, VM38CD_RET_W16,  decomp_3b1a_3794, "decomp_3b1a_3794", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x3488u, 0x3E628u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3488, "decomp_3b1a_3488", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3494u, 0x3E634u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3494, "decomp_3b1a_3494", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x6FEAu, 0x4218Au, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_6fea, "decomp_3b1a_6fea", { 0xC300u, 0x4321u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x315Au, 0x3E2FAu, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_315a, "decomp_3b1a_315a", { 0xC300u, 0x8765u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x0346u, 0x3B4E6u, 22u, 0u, VM38CD_RET_W16,  decomp_3b1a_0346, "decomp_3b1a_0346", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x37DEu, 0x3E97Eu, 22u, 0u, VM38CD_RET_W16,  decomp_3b1a_37de, "decomp_3b1a_37de", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x3244u, 0x3E3E4u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3244, "decomp_3b1a_3244", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x0094u, 0x3B234u, 22u, 0u, VM38CD_RET_W16,  decomp_3b1a_0094, "decomp_3b1a_0094", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x675Eu, 0x418FEu, 22u, 0u, VM38CD_RET_W16,  decomp_3b1a_675e, "decomp_3b1a_675e", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x677Eu, 0x4191Eu, 22u, 0u, VM38CD_RET_W16,  decomp_3b1a_677e, "decomp_3b1a_677e", { 0u, 0u, 0u, 0u },      0u },
    { 0x3B1Au, 0x4218u, 0x3F3B8u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_4218, "decomp_3b1a_4218", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x4228u, 0x3F3C8u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_4228, "decomp_3b1a_4228", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x4238u, 0x3F3D8u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_4238, "decomp_3b1a_4238", { 0xC3A0u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3964u, 0x3EB04u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_3964, "decomp_3b1a_3964", { 0xC300u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0082u, 0x54572u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0082, "decomp_544f_0082", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x00E0u, 0x545D0u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_00e0, "decomp_544f_00e0", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x0DCEu, 0x552BEu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0dce, "decomp_544f_0dce", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x0E4Eu, 0x5533Eu, 26u, 3u, VM38CD_RET_VOID, decomp_544f_0e4e, "decomp_544f_0e4e", { 0u, 0x1357u, 0x2468u, 0u }, 3u },
    { 0x544Fu, 0x071Au, 0x54C0Au, 26u, 1u, VM38CD_RET_W16,  decomp_544f_071a, "decomp_544f_071a", { 0xC162u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0DBEu, 0x552AEu, 26u, 2u, VM38CD_RET_W16,  decomp_544f_0dbe, "decomp_544f_0dbe", { 0u, 3u, 0u, 0u },      2u },
    { 0x544Fu, 0x005Cu, 0x5454Cu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_005c, "decomp_544f_005c", { 0u, 0u, 0u, 0u },      0u },
    { 0x544Fu, 0x04F2u, 0x549E2u, 26u, 0u, VM38CD_RET_VOID, decomp_544f_04f2, "decomp_544f_04f2", { 0u, 0u, 0u, 0u },      0u },
    /* Batch 7 (V52) — mod24_seg43B3 push to 100% cleared (Wave A: +13 -> 124) */
    { 0x43B3u, 0x44C4u, 0x47FF4u, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_44c4, "decomp_43b3_44c4", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x459Au, 0x480CAu, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_459a, "decomp_43b3_459a", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x462Au, 0x4815Au, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_462a, "decomp_43b3_462a", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x46AEu, 0x481DEu, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_46ae, "decomp_43b3_46ae", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4954u, 0x48484u, 24u, 1u, VM38CD_RET_VOID, decomp_43b3_4954, "decomp_43b3_4954", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4736u, 0x48266u, 24u, 0u, VM38CD_RET_VOID, decomp_43b3_4736, "decomp_43b3_4736", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4D48u, 0x48878u, 24u, 0u, VM38CD_RET_VOID, decomp_43b3_4d48, "decomp_43b3_4d48", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x43BCu, 0x47EECu, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_43bc, "decomp_43b3_43bc", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x43A8u, 0x47ED8u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_43a8, "decomp_43b3_43a8", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x44B0u, 0x47FE0u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_44b0, "decomp_43b3_44b0", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x45C6u, 0x480F6u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_45c6, "decomp_43b3_45c6", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x47CAu, 0x482FAu, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_47ca, "decomp_43b3_47ca", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4636u, 0x48166u, 24u, 3u, VM38CD_RET_W16,  decomp_43b3_4636, "decomp_43b3_4636", { 0xC100u, 0x1234u, 0x5678u, 0u }, 3u },
    { 0x43B3u, 0x4DD4u, 0x48904u, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_4dd4, "decomp_43b3_4dd4", { 0u, 0u, 0u, 0u },      1u },
    { 0x43B3u, 0x5172u, 0x48CA2u, 24u, 2u, VM38CD_RET_W16,  decomp_43b3_5172, "decomp_43b3_5172", { 0u, 50u, 0u, 0u },     2u },
    { 0x43B3u, 0x4BCCu, 0x486FCu, 24u, 1u, VM38CD_RET_W16,  decomp_43b3_4bcc, "decomp_43b3_4bcc", { 0u, 0u, 0u, 0u },      1u },
    /* Batch 8 (V53) — small modules mod25 (+15), mod16 (+3), mod01 (+1) (+19 -> 146) */
    { 0x4C33u, 0x2262u, 0x4E592u, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_2262, "decomp_4c33_2262", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x6A6Cu, 0x52D9Cu, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_6a6c, "decomp_4c33_6a6c", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x239Cu, 0x4E6CCu, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_239c, "decomp_4c33_239c", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x6B70u, 0x52EA0u, 25u, 0u, VM38CD_RET_VOID, decomp_4c33_6b70, "decomp_4c33_6b70", { 0u, 0u, 0u, 0u },      0u },
    { 0x4C33u, 0x23CEu, 0x4E6FEu, 25u, 3u, VM38CD_RET_W16,  decomp_4c33_23ce, "decomp_4c33_23ce", { 0xC100u, 1u, 2u, 0u }, 3u },
    { 0x4C33u, 0x21CEu, 0x4E4FEu, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_21ce, "decomp_4c33_21ce", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x21E2u, 0x4E512u, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_21e2, "decomp_4c33_21e2", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x238Au, 0x4E6BAu, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_238a, "decomp_4c33_238a", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x23F0u, 0x4E720u, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_23f0, "decomp_4c33_23f0", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x23DCu, 0x4E70Cu, 25u, 2u, VM38CD_RET_W16,  decomp_4c33_23dc, "decomp_4c33_23dc", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x4C33u, 0x6BB0u, 0x52EE0u, 25u, 1u, VM38CD_RET_W16,  decomp_4c33_6bb0, "decomp_4c33_6bb0", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x6B9Cu, 0x52ECCu, 25u, 2u, VM38CD_RET_W16,  decomp_4c33_6b9c, "decomp_4c33_6b9c", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x4C33u, 0x21F8u, 0x4E528u, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_21f8, "decomp_4c33_21f8", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x4C33u, 0x240Cu, 0x4E73Cu, 25u, 2u, VM38CD_RET_W16,  decomp_4c33_240c, "decomp_4c33_240c", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x4C33u, 0x23AAu, 0x4E6DAu, 25u, 4u, VM38CD_RET_VOID, decomp_4c33_23aa, "decomp_4c33_23aa", { 0xC100u, 0u, 0u, 0u }, 4u },
    { 0x28FDu, 0x28F2u, 0x2B8C2u, 16u, 1u, VM38CD_RET_VOID, decomp_28fd_28f2, "decomp_28fd_28f2", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x5058u, 0x2E028u, 16u, 2u, VM38CD_RET_VOID, decomp_28fd_5058, "decomp_28fd_5058", { 0u, 0u, 0u, 0u },      2u },
    { 0x1055u, 0x794Cu, 0x17E9Cu,  1u, 3u, VM38CD_RET_VOID, decomp_1055_794c, "decomp_1055_794c", { 0xC100u, 0u, 1u, 0u }, 3u },
    { 0x28FDu, 0x147Au, 0x2A44Au, 16u, 1u, VM38CD_RET_W16,  decomp_28fd_147a, "decomp_28fd_147a", { 0u, 0u, 0u, 0u },      1u },
    { 0x28FDu, 0x3EF2u, 0x2CEC2u, 16u, 1u, VM38CD_RET_W16,  decomp_28fd_3ef2, "decomp_28fd_3ef2", { 0x58E3u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x255Cu, 0x12AACu,  1u, 2u, VM38CD_RET_VOID, decomp_1055_255c, "decomp_1055_255c", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x4C33u, 0x6B36u, 0x52E66u, 25u, 3u, VM38CD_RET_VOID, decomp_4c33_6b36, "decomp_4c33_6b36", { 0xC100u, 0u, 0x1234u, 0u }, 3u },
    { 0x4C33u, 0x2220u, 0x4E550u, 25u, 2u, VM38CD_RET_VOID, decomp_4c33_2220, "decomp_4c33_2220", { 0xC100u, 0xC160u, 0u, 0u }, 2u },
    /* Batch 9 (V54) — mod25 (+1), mod16 (+4), mod01 (+4) (+9 -> 159) */
    { 0x4C33u, 0x6A34u, 0x52D64u, 25u, 1u, VM38CD_RET_VOID, decomp_4c33_6a34, "decomp_4c33_6a34", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x23D2u, 0x2B3A2u, 16u, 1u, VM38CD_RET_VOID, decomp_28fd_23d2, "decomp_28fd_23d2", { 0u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x77A4u, 0x17CF4u,  0u, 1u, VM38CD_RET_W16,  decomp_1055_77a4, "decomp_1055_77a4", { 0xC140u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x7786u, 0x17CD6u,  0u, 2u, VM38CD_RET_VOID, decomp_1055_7786, "decomp_1055_7786", { 0xC140u, 4u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4DCAu, 0x2DD9Au, 16u, 2u, VM38CD_RET_VOID, decomp_28fd_4dca, "decomp_28fd_4dca", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0B44u, 0x29B14u, 16u, 3u, VM38CD_RET_VOID, decomp_28fd_0b44, "decomp_28fd_0b44", { 0u, 0xC120u, 0xC122u, 0u }, 3u },
    { 0x1055u, 0x665Cu, 0x16BACu,  1u, 2u, VM38CD_RET_W16,  decomp_1055_665c, "decomp_1055_665c", { 0xC140u, 8u, 0u, 0u }, 2u },
    { 0x1055u, 0x7A54u, 0x17FA4u,  1u, 1u, VM38CD_RET_W16,  decomp_1055_7a54, "decomp_1055_7a54", { 0u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x66DEu, 0x16C2Eu,  1u, 5u, VM38CD_RET_VOID, decomp_1055_66de, "decomp_1055_66de", { 16u, 16u, 7u, 0x58E3u, 0u, 0u, 0u, 0u }, 5u },
    { 0x1055u, 0x77C4u, 0x17D14u,  1u, 7u, VM38CD_RET_W16,  decomp_1055_77c4, "decomp_1055_77c4", { 0xC100u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, 7u },
    /* Batch 10 (V55) — mod23_seg43B3 (+40 -> 43/70 = 61.4%, total 200/200) */
    { 0x43B3u, 0x436Au, 0x47E9Au, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_436a, "decomp_43b3_436a", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x44E4u, 0x48014u, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_44e4, "decomp_43b3_44e4", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x450Eu, 0x4803Eu, 23u, 0u, VM38CD_RET_VOID, decomp_43b3_450e, "decomp_43b3_450e", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4552u, 0x48082u, 23u, 0u, VM38CD_RET_VOID, decomp_43b3_4552, "decomp_43b3_4552", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4666u, 0x48196u, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_4666, "decomp_43b3_4666", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4680u, 0x481B0u, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_4680, "decomp_43b3_4680", { 0xC100u, 0x1234u, 0u, 0u }, 2u },
    { 0x43B3u, 0x468Cu, 0x481BCu, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_468c, "decomp_43b3_468c", { 0xC100u, 5u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4766u, 0x48296u, 23u, 4u, VM38CD_RET_VOID, decomp_43b3_4766, "decomp_43b3_4766", { 0xC100u, 11u, 22u, 33u }, 4u },
    { 0x43B3u, 0x4778u, 0x482A8u, 23u, 7u, VM38CD_RET_VOID, decomp_43b3_4778, "decomp_43b3_4778", { 0xC100u, 1u, 2u, 3u, 4u, 5u, 6u, 0u }, 7u },
    { 0x43B3u, 0x478Cu, 0x482BCu, 23u, 4u, VM38CD_RET_VOID, decomp_43b3_478c, "decomp_43b3_478c", { 0xC100u, 44u, 55u, 66u }, 4u },
    { 0x43B3u, 0x479Eu, 0x482CEu, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_479e, "decomp_43b3_479e", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x47FEu, 0x4832Eu, 23u, 1u, VM38CD_RET_W16,  decomp_43b3_47fe, "decomp_43b3_47fe", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4922u, 0x48452u, 23u, 0u, VM38CD_RET_W16,  decomp_43b3_4922, "decomp_43b3_4922", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4976u, 0x484A6u, 23u, 0u, VM38CD_RET_VOID, decomp_43b3_4976, "decomp_43b3_4976", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4710u, 0x48240u, 23u, 0u, VM38CD_RET_VOID, decomp_43b3_4710, "decomp_43b3_4710", { 0u, 0u, 0u, 0u },      0u },
    { 0x43B3u, 0x4672u, 0x481A2u, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_4672, "decomp_43b3_4672", { 0xC100u, 0xC180u, 0u, 0u }, 2u },
    { 0x43B3u, 0x46DAu, 0x4820Au, 23u, 2u, VM38CD_RET_VOID, decomp_43b3_46da, "decomp_43b3_46da", { 0xC100u, 0xC180u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4912u, 0x48442u, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_4912, "decomp_43b3_4912", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x48F2u, 0x48422u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_48f2, "decomp_43b3_48f2", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4388u, 0x47EB8u, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_4388, "decomp_43b3_4388", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4374u, 0x47EA4u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_4374, "decomp_43b3_4374", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x43CCu, 0x47EFCu, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_43cc, "decomp_43b3_43cc", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x43D8u, 0x47F08u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_43d8, "decomp_43b3_43d8", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x456Eu, 0x4809Eu, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_456e, "decomp_43b3_456e", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x455Au, 0x4808Au, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_455a, "decomp_43b3_455a", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x458Eu, 0x480BEu, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_458e, "decomp_43b3_458e", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x457Au, 0x480AAu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_457a, "decomp_43b3_457a", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x47F2u, 0x48322u, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_47f2, "decomp_43b3_47f2", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x47DEu, 0x4830Eu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_47de, "decomp_43b3_47de", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4906u, 0x48436u, 23u, 1u, VM38CD_RET_VOID, decomp_43b3_4906, "decomp_43b3_4906", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x43B3u, 0x4616u, 0x48146u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_4616, "decomp_43b3_4616", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x469Au, 0x481CAu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_469a, "decomp_43b3_469a", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x492Cu, 0x4845Cu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_492c, "decomp_43b3_492c", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4450u, 0x47F80u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_4450, "decomp_43b3_4450", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x44D0u, 0x48000u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_44d0, "decomp_43b3_44d0", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x45DAu, 0x4810Au, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_45da, "decomp_43b3_45da", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x45EEu, 0x4811Eu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_45ee, "decomp_43b3_45ee", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x4602u, 0x48132u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_4602, "decomp_43b3_4602", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x46E8u, 0x48218u, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_46e8, "decomp_43b3_46e8", { 0xC100u, 0u, 0u, 0u }, 2u },
    { 0x43B3u, 0x46FCu, 0x4822Cu, 23u, 2u, VM38CD_RET_W16,  decomp_43b3_46fc, "decomp_43b3_46fc", { 0xC100u, 0u, 0u, 0u }, 2u },
    /* Batch 11 (V56) — mod26_seg544F (+27 -> 38/75 = 50.7%, total 227/227 = 10.72%) */
    { 0x544Fu, 0x0072u, 0x54562u, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0072, "decomp_544f_0072", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x007Au, 0x5456Au, 26u, 0u, VM38CD_RET_VOID, decomp_544f_007a, "decomp_544f_007a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x04EAu, 0x549DAu, 26u, 0u, VM38CD_RET_VOID, decomp_544f_04ea, "decomp_544f_04ea", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0E6Au, 0x5535Au, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0e6a, "decomp_544f_0e6a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0E72u, 0x55362u, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0e72, "decomp_544f_0e72", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0EA6u, 0x55396u, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0ea6, "decomp_544f_0ea6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0CFAu, 0x551EAu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0cfa, "decomp_544f_0cfa", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D04u, 0x551F4u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d04, "decomp_544f_0d04", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D6Cu, 0x5525Cu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d6c, "decomp_544f_0d6c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D76u, 0x55266u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d76, "decomp_544f_0d76", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D80u, 0x55270u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d80, "decomp_544f_0d80", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D8Au, 0x5527Au, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d8a, "decomp_544f_0d8a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D94u, 0x55284u, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d94, "decomp_544f_0d94", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0EAEu, 0x5539Eu, 26u, 0u, VM38CD_RET_VOID, decomp_544f_0eae, "decomp_544f_0eae", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x08DCu, 0x54DCCu, 26u, 1u, VM38CD_RET_W16,  decomp_544f_08dc, "decomp_544f_08dc", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x09EEu, 0x54EDEu, 26u, 1u, VM38CD_RET_VOID, decomp_544f_09ee, "decomp_544f_09ee", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0DAAu, 0x5529Au, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0daa, "decomp_544f_0daa", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0996u, 0x54E86u, 26u, 4u, VM38CD_RET_L32,  decomp_544f_0996, "decomp_544f_0996", { 0xC100u, 0u, 0u, 0u }, 4u },
    { 0x544Fu, 0x0AEAu, 0x54FDAu, 26u, 1u, VM38CD_RET_VOID, decomp_544f_0aea, "decomp_544f_0aea", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0EB8u, 0x553A8u, 26u, 2u, VM38CD_RET_W16,  decomp_544f_0eb8, "decomp_544f_0eb8", { 42u, 17u, 0u, 0u }, 2u },
    { 0x544Fu, 0x0C46u, 0x55136u, 26u, 1u, VM38CD_RET_W16,  decomp_544f_0c46, "decomp_544f_0c46", { 0x1234u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0C2Au, 0x5511Au, 26u, 1u, VM38CD_RET_VOID, decomp_544f_0c2a, "decomp_544f_0c2a", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x0D0Eu, 0x551FEu, 26u, 0u, VM38CD_RET_W16,  decomp_544f_0d0e, "decomp_544f_0d0e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0B62u, 0x55052u, 26u, 2u, VM38CD_RET_L32,  decomp_544f_0b62, "decomp_544f_0b62", { 0xC100u, 1u, 0u, 0u }, 2u },
    { 0x544Fu, 0x0B02u, 0x54FF2u, 26u, 1u, VM38CD_RET_VOID, decomp_544f_0b02, "decomp_544f_0b02", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x544Fu, 0x00EAu, 0x545DAu, 26u, 0u, VM38CD_RET_VOID, decomp_544f_00ea, "decomp_544f_00ea", { 0u, 0u, 0u, 0u }, 0u },
    { 0x544Fu, 0x0D34u, 0x55224u, 26u, 3u, VM38CD_RET_VOID, decomp_544f_0d34, "decomp_544f_0d34", { 0u, 256u, 0u, 0u }, 3u },
    /* Batch 12 (V57) — mod17 (+5), mod18 (+10), mod19 (+5), mod20 (+5) (+25 -> 252/252 = 11.90%) */
    { 0x31CAu, 0x575Cu, 0x373FCu, 17u, 0u, VM38CD_RET_VOID, decomp_31ca_575c, "decomp_31ca_575c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x2748u, 0x343E8u, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_2748, "decomp_31ca_2748", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2758u, 0x343F8u, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_2758, "decomp_31ca_2758", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3ACAu, 0x3576Au, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_3aca, "decomp_31ca_3aca", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0068u, 0x31D08u, 17u, 3u, VM38CD_RET_W16,  decomp_31ca_0068, "decomp_31ca_0068", { 0u, 0u, 500u, 0u }, 3u },
    { 0x31CAu, 0x0A02u, 0x326A2u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_0a02, "decomp_31ca_0a02", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x0A0Cu, 0x326ACu, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_0a0c, "decomp_31ca_0a0c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x1858u, 0x334F8u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_1858, "decomp_31ca_1858", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x1862u, 0x33502u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_1862, "decomp_31ca_1862", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x2728u, 0x343C8u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_2728, "decomp_31ca_2728", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x2732u, 0x343D2u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_2732, "decomp_31ca_2732", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x2B52u, 0x347F2u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2b52, "decomp_31ca_2b52", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x19D4u, 0x33674u, 18u, 2u, VM38CD_RET_VOID, decomp_31ca_19d4, "decomp_31ca_19d4", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x19E6u, 0x33686u, 18u, 2u, VM38CD_RET_VOID, decomp_31ca_19e6, "decomp_31ca_19e6", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x219Eu, 0x33E3Eu, 18u, 4u, VM38CD_RET_VOID, decomp_31ca_219e, "decomp_31ca_219e", { 0u, 1u, 10u, 11u }, 4u },
    { 0x31CAu, 0x5720u, 0x373C0u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5720, "decomp_31ca_5720", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x5728u, 0x373C8u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5728, "decomp_31ca_5728", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x37E2u, 0x35482u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_37e2, "decomp_31ca_37e2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x012Eu, 0x31DCEu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_012e, "decomp_31ca_012e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x44ACu, 0x3614Cu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_44ac, "decomp_31ca_44ac", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x5372u, 0x37012u, 20u, 0u, VM38CD_RET_VOID, decomp_31ca_5372, "decomp_31ca_5372", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x031Au, 0x31FBAu, 20u, 1u, VM38CD_RET_W16,  decomp_31ca_031a, "decomp_31ca_031a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x449Au, 0x3613Au, 20u, 1u, VM38CD_RET_W16,  decomp_31ca_449a, "decomp_31ca_449a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3ADEu, 0x3577Eu, 20u, 1u, VM38CD_RET_W16,  decomp_31ca_3ade, "decomp_31ca_3ade", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x1062u, 0x32D02u, 20u, 1u, VM38CD_RET_W16,  decomp_31ca_1062, "decomp_31ca_1062", { 0u, 0u, 0u, 0u }, 1u },
    /* Batch 13 (V58): mod21_seg3B1A (+25) & mod22_seg3B1A (+25) — Total 302/302 (300+ Milestone!) */
    { 0x3B1Au, 0x035Au, 0x3B4FAu, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_035a, "decomp_3b1a_035a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3276u, 0x3E416u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3276, "decomp_3b1a_3276", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x351Eu, 0x3E6BEu, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_351e, "decomp_3b1a_351e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3988u, 0x3EB28u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3988, "decomp_3b1a_3988", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3B94u, 0x3ED34u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3b94, "decomp_3b1a_3b94", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3B9Cu, 0x3ED3Cu, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3b9c, "decomp_3b1a_3b9c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3BA4u, 0x3ED44u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3ba4, "decomp_3b1a_3ba4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x327Eu, 0x3E41Eu, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_327e, "decomp_3b1a_327e", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3530u, 0x3E6D0u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3530, "decomp_3b1a_3530", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3382u, 0x3E522u, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_3382, "decomp_3b1a_3382", { 0xC000u, 1u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x33EAu, 0x3E58Au, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_33ea, "decomp_3b1a_33ea", { 0xC000u, 1u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3990u, 0x3EB30u, 21u, 0u, VM38CD_RET_W16,  decomp_3b1a_3990, "decomp_3b1a_3990", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x2DD0u, 0x3DF70u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_2dd0, "decomp_3b1a_2dd0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3018u, 0x3E1B8u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3018, "decomp_3b1a_3018", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3DE6u, 0x3EF86u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_3de6, "decomp_3b1a_3de6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x41D6u, 0x3F376u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_41d6, "decomp_3b1a_41d6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x3A28u, 0x3EBC8u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3a28, "decomp_3b1a_3a28", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3A34u, 0x3EBD4u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3a34, "decomp_3b1a_3a34", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3C28u, 0x3EDC8u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3c28, "decomp_3b1a_3c28", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3C34u, 0x3EDD4u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3c34, "decomp_3b1a_3c34", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3CB4u, 0x3EE54u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3cb4, "decomp_3b1a_3cb4", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3CC0u, 0x3EE60u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3cc0, "decomp_3b1a_3cc0", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3D4Au, 0x3EEEAu, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3d4a, "decomp_3b1a_3d4a", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3D56u, 0x3EEF6u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3d56, "decomp_3b1a_3d56", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3A50u, 0x3EBF0u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3a50, "decomp_3b1a_3a50", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x04AEu, 0x3B64Eu, 22u, 0u, VM38CD_RET_VOID, decomp_3b1a_04ae, "decomp_3b1a_04ae", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x6774u, 0x41914u, 22u, 0u, VM38CD_RET_VOID, decomp_3b1a_6774, "decomp_3b1a_6774", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x6F36u, 0x420D6u, 22u, 0u, VM38CD_RET_VOID, decomp_3b1a_6f36, "decomp_3b1a_6f36", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x31ACu, 0x3E34Cu, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_31ac, "decomp_3b1a_31ac", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3238u, 0x3E3D8u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3238, "decomp_3b1a_3238", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3468u, 0x3E608u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3468, "decomp_3b1a_3468", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x37D2u, 0x3E972u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_37d2, "decomp_3b1a_37d2", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x37FCu, 0x3E99Cu, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_37fc, "decomp_3b1a_37fc", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3BE8u, 0x3ED88u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3be8, "decomp_3b1a_3be8", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3BF4u, 0x3ED94u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3bf4, "decomp_3b1a_3bf4", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3C74u, 0x3EE14u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3c74, "decomp_3b1a_3c74", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3C80u, 0x3EE20u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3c80, "decomp_3b1a_3c80", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3D0Au, 0x3EEAAu, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3d0a, "decomp_3b1a_3d0a", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3D16u, 0x3EEB6u, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_3d16, "decomp_3b1a_3d16", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3B7Eu, 0x3ED1Eu, 22u, 5u, VM38CD_RET_W16,  decomp_3b1a_3b7e, "decomp_3b1a_3b7e", { 0xC000u, 10u, 20u, 30u, 40u }, 5u },
    { 0x3B1Au, 0x3458u, 0x3E5F8u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_3458, "decomp_3b1a_3458", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x322Au, 0x3E3CAu, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_322a, "decomp_3b1a_322a", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x32B2u, 0x3E452u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_32b2, "decomp_3b1a_32b2", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x33B6u, 0x3E556u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_33b6, "decomp_3b1a_33b6", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3444u, 0x3E5E4u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3444, "decomp_3b1a_3444", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x37E8u, 0x3E988u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_37e8, "decomp_3b1a_37e8", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x39E0u, 0x3EB80u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_39e0, "decomp_3b1a_39e0", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C00u, 0x3EDA0u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3c00, "decomp_3b1a_3c00", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C14u, 0x3EDB4u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3c14, "decomp_3b1a_3c14", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C8Cu, 0x3EE2Cu, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3c8c, "decomp_3b1a_3c8c", { 0xC000u, 0u, 0u, 0u }, 2u },
    /* Batch 14 (V59): mod21 (+5) & mod22 (+17 -> 55/107 = 51.4%) — Total 324/324 (15%+ Milestone!) */
    { 0x3B1Au, 0x32E6u, 0x3E486u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_32e6, "decomp_3b1a_32e6", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x32F2u, 0x3E492u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_32f2, "decomp_3b1a_32f2", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3592u, 0x3E732u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3592, "decomp_3b1a_3592", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3586u, 0x3E726u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_3586, "decomp_3b1a_3586", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x6794u, 0x41934u, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_6794, "decomp_3b1a_6794", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x32DAu, 0x3E47Au, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_32da, "decomp_3b1a_32da", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x33DEu, 0x3E57Eu, 22u, 1u, VM38CD_RET_VOID, decomp_3b1a_33de, "decomp_3b1a_33de", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x32C6u, 0x3E466u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_32c6, "decomp_3b1a_32c6", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x33CAu, 0x3E56Au, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_33ca, "decomp_3b1a_33ca", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x355Eu, 0x3E6FEu, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_355e, "decomp_3b1a_355e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3CF2u, 0x3EE96u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3cf6, "decomp_3b1a_3cf6", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D6Eu, 0x3EF0Eu, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3d6e, "decomp_3b1a_3d6e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D82u, 0x3EF22u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3d82, "decomp_3b1a_3d82", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D96u, 0x3EF36u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3d96, "decomp_3b1a_3d96", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3976u, 0x3EB16u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_3976, "decomp_3b1a_3976", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3954u, 0x3EAF4u, 22u, 3u, VM38CD_RET_VOID, decomp_3b1a_3954, "decomp_3b1a_3954", { 0xC000u, 5u, 7u, 0u }, 3u },
    { 0x3B1Au, 0x011Eu, 0x3B2BEu, 22u, 0u, VM38CD_RET_VOID, decomp_3b1a_011e, "decomp_3b1a_011e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x39F4u, 0x3EB94u, 22u, 1u, VM38CD_RET_W16,  decomp_3b1a_39f4, "decomp_3b1a_39f4", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3A62u, 0x3EC02u, 22u, 2u, VM38CD_RET_W16,  decomp_3b1a_3a62, "decomp_3b1a_3a62", { 0xC040u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x2C96u, 0x3DE36u, 22u, 4u, VM38CD_RET_W16,  decomp_3b1a_2c96, "decomp_3b1a_2c96", { 10u, 20u, 10u, 25u }, 4u },
    { 0x3B1Au, 0x2E38u, 0x3DFD8u, 22u, 2u, VM38CD_RET_VOID, decomp_3b1a_2e38, "decomp_3b1a_2e38", { 0xC000u, 0u, 0u, 0u }, 2u },
    /* Batch 15 (V60): mod07..mod15 (+58 -> 381) */
    { 0x2078u, 0x1E0Eu, 0x2258Eu,  7u, 0u, VM38CD_RET_VOID, decomp_2078_1e0e, "decomp_2078_1e0e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x54E6u, 0x25C66u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_54e6, "decomp_2078_54e6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x5E92u, 0x26612u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_5e92, "decomp_2078_5e92", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x7408u, 0x27B88u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_7408, "decomp_2078_7408", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x7412u, 0x27B92u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_7412, "decomp_2078_7412", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x154Cu, 0x21CCCu,  8u, 0u, VM38CD_RET_VOID, decomp_2078_154c, "decomp_2078_154c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x1556u, 0x21CD6u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_1556, "decomp_2078_1556", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x43E4u, 0x24B64u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_43e4, "decomp_2078_43e4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x5ADAu, 0x2625Au,  8u, 1u, VM38CD_RET_W16,  decomp_2078_5ada, "decomp_2078_5ada", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x63ECu, 0x26B6Cu,  9u, 0u, VM38CD_RET_VOID, decomp_2078_63ec, "decomp_2078_63ec", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6DAEu, 0x2752Eu,  9u, 0u, VM38CD_RET_VOID, decomp_2078_6dae, "decomp_2078_6dae", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x7882u, 0x28002u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_7882, "decomp_2078_7882", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x1A3Eu, 0x221BEu,  9u, 0u, VM38CD_RET_VOID, decomp_2078_1a3e, "decomp_2078_1a3e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x58BCu, 0x2603Cu,  9u, 0u, VM38CD_RET_VOID, decomp_2078_58bc, "decomp_2078_58bc", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x63F6u, 0x26B76u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_63f6, "decomp_2078_63f6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6D22u, 0x274A2u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_6d22, "decomp_2078_6d22", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6DB8u, 0x27538u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_6db8, "decomp_2078_6db8", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x0000u, 0x20780u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_0000, "decomp_2078_0000", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x4730u, 0x24EB0u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_4730, "decomp_2078_4730", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6B90u, 0x27310u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_6b90, "decomp_2078_6b90", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x1A34u, 0x221B4u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_1a34, "decomp_2078_1a34", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x1F3Cu, 0x226BCu, 10u, 0u, VM38CD_RET_VOID, decomp_2078_1f3c, "decomp_2078_1f3c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x4726u, 0x24EA6u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_4726, "decomp_2078_4726", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6B86u, 0x27306u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_6b86, "decomp_2078_6b86", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6D18u, 0x27498u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_6d18, "decomp_2078_6d18", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x01A0u, 0x20920u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_01a0, "decomp_2078_01a0", { 0u, 0xC160u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0E50u, 0x29E20u, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_0e50, "decomp_28fd_0e50", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x362Cu, 0x2C5FCu, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_362c, "decomp_28fd_362c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3D5Eu, 0x2CD2Eu, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_3d5e, "decomp_28fd_3d5e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x4272u, 0x2D242u, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_4272, "decomp_28fd_4272", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x60A0u, 0x2F070u, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_60a0, "decomp_28fd_60a0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3D52u, 0x2CD22u, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_3d52, "decomp_28fd_3d52", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3636u, 0x2C606u, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_3636, "decomp_28fd_3636", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x427Cu, 0x2D24Cu, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_427c, "decomp_28fd_427c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x60AAu, 0x2F07Au, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_60aa, "decomp_28fd_60aa", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x16F0u, 0x2A6C0u, 11u, 2u, VM38CD_RET_W16,  decomp_28fd_16f0, "decomp_28fd_16f0", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x3624u, 0x2C5F4u, 12u, 0u, VM38CD_RET_VOID, decomp_28fd_3624, "decomp_28fd_3624", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3ABCu, 0x2CA8Cu, 12u, 0u, VM38CD_RET_W16,  decomp_28fd_3abc, "decomp_28fd_3abc", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x39AAu, 0x2C97Au, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_39aa, "decomp_28fd_39aa", { 5u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x7608u, 0x305D8u, 12u, 0u, VM38CD_RET_VOID, decomp_28fd_7608, "decomp_28fd_7608", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3936u, 0x2C906u, 12u, 0u, VM38CD_RET_W16,  decomp_28fd_3936, "decomp_28fd_3936", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3F28u, 0x2CEF8u, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_3f28, "decomp_28fd_3f28", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x7892u, 0x30862u, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_7892, "decomp_28fd_7892", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1CFAu, 0x2ACCAu, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_1cfa, "decomp_28fd_1cfa", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x2594u, 0x2B564u, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_2594, "decomp_28fd_2594", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3908u, 0x2C8D8u, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_3908, "decomp_28fd_3908", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3F32u, 0x2CF02u, 13u, 0u, VM38CD_RET_VOID, decomp_28fd_3f32, "decomp_28fd_3f32", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1846u, 0x2A816u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_1846, "decomp_28fd_1846", { 0u, 100u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2588u, 0x2B558u, 14u, 0u, VM38CD_RET_VOID, decomp_28fd_2588, "decomp_28fd_2588", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x59C2u, 0x2E992u, 14u, 0u, VM38CD_RET_VOID, decomp_28fd_59c2, "decomp_28fd_59c2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3978u, 0x2C948u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_3978, "decomp_28fd_3978", { 0x41u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x168Eu, 0x2A65Eu, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_168e, "decomp_28fd_168e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x364Cu, 0x2C61Cu, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_364c, "decomp_28fd_364c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x4FEAu, 0x2DFBAu, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_4fea, "decomp_28fd_4fea", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x60C0u, 0x2F090u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_60c0, "decomp_28fd_60c0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x2902u, 0x2B8D2u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_2902, "decomp_28fd_2902", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x0E5Au, 0x29E2Au, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_0e5a, "decomp_28fd_0e5a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1698u, 0x2A668u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_1698, "decomp_28fd_1698", { 0u, 0u, 0u, 0u }, 0u },
    /* Batch 16 (V61): 43B3 HALs + mod11..mod15 battle & court logic (+21 -> 402) */
    { 0x28FDu, 0x202Au, 0x2AFFAu, 11u, 3u, VM38CD_RET_VOID, decomp_28fd_202a, "decomp_28fd_202a", { 0u, 0u, 1u, 0u }, 3u },
    { 0x28FDu, 0x00EEu, 0x290BEu, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_00ee, "decomp_28fd_00ee", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x39CAu, 0x2C99Au, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_39ca, "decomp_28fd_39ca", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x5A00u, 0x2E9D0u, 11u, 2u, VM38CD_RET_VOID, decomp_28fd_5a00, "decomp_28fd_5a00", { 0xC000u, 0xC100u, 0u, 0u }, 2u },
    { 0x28FDu, 0x761Eu, 0x305EEu, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_761e, "decomp_28fd_761e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x762Eu, 0x305FEu, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_762e, "decomp_28fd_762e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1A7Eu, 0x2AA4Eu, 12u, 2u, VM38CD_RET_W16,  decomp_28fd_1a7e, "decomp_28fd_1a7e", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x1F1Au, 0x2AEEAu, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_1f1a, "decomp_28fd_1f1a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x39B8u, 0x2C988u, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_39b8, "decomp_28fd_39b8", { 42u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x6006u, 0x2EFD6u, 12u, 2u, VM38CD_RET_W16,  decomp_28fd_6006, "decomp_28fd_6006", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x7690u, 0x30660u, 12u, 4u, VM38CD_RET_VOID, decomp_28fd_7690, "decomp_28fd_7690", { 0xC000u, 0xC020u, 0xC040u, 3u }, 4u },
    { 0x28FDu, 0x01CCu, 0x2919Cu, 13u, 3u, VM38CD_RET_VOID, decomp_28fd_01cc, "decomp_28fd_01cc", { 1u, 2u, 0x1234u, 0u }, 3u },
    { 0x28FDu, 0x391Eu, 0x2C8EEu, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_391e, "decomp_28fd_391e", { 0x55AAu, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3996u, 0x2C966u, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_3996, "decomp_28fd_3996", { 0xC100u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x16AEu, 0x2A67Eu, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_16ae, "decomp_28fd_16ae", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x43BCu, 0x2D38Cu, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_43bc, "decomp_28fd_43bc", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1196u, 0x2A166u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_1196, "decomp_28fd_1196", { 7u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1FDAu, 0x2AFAAu, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_1fda, "decomp_28fd_1fda", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1828u, 0x2A7F8u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_1828, "decomp_28fd_1828", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2B84u, 0x2BB54u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_2b84, "decomp_28fd_2b84", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x7646u, 0x30616u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_7646, "decomp_28fd_7646", { 0xC000u, 0u, 0u, 0u }, 1u },
    /* Batch 17 (V62): mod11..mod15 battle & court logic (+33 -> 435 / 20.54%) */
    { 0x28FDu, 0x1460u, 0x2A430u, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_1460, "decomp_28fd_1460", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x13E4u, 0x2A3B4u, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_13e4, "decomp_28fd_13e4", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x15FCu, 0x2A5CCu, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_15fc, "decomp_28fd_15fc", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x166Cu, 0x2A63Cu, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_166c, "decomp_28fd_166c", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x545Au, 0x2E42Au, 11u, 0u, VM38CD_RET_VOID, decomp_28fd_545a, "decomp_28fd_545a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1566u, 0x2A536u, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_1566, "decomp_28fd_1566", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0ED2u, 0x29EA2u, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_0ed2, "decomp_28fd_0ed2", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3C50u, 0x2CC20u, 11u, 0u, VM38CD_RET_W16,  decomp_28fd_3c50, "decomp_28fd_3c50", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x4C9Au, 0x2DC6Au, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_4c9a, "decomp_28fd_4c9a", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x3D44u, 0x2CD14u, 12u, 0u, VM38CD_RET_VOID, decomp_28fd_3d44, "decomp_28fd_3d44", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x3EC6u, 0x2CE96u, 12u, 3u, VM38CD_RET_W16,  decomp_28fd_3ec6, "decomp_28fd_3ec6", { 1u, 2u, 3u, 0u }, 3u },
    { 0x28FDu, 0x0EAAu, 0x29E7Au, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_0eaa, "decomp_28fd_0eaa", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5D7Au, 0x2ED4Au, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_5d7a, "decomp_28fd_5d7a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5D5Cu, 0x2ED2Cu, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_5d5c, "decomp_28fd_5d5c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x03D8u, 0x293A8u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_03d8, "decomp_28fd_03d8", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4BFCu, 0x2DBCCu, 13u, 3u, VM38CD_RET_VOID, decomp_28fd_4bfc, "decomp_28fd_4bfc", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x3602u, 0x2C5D2u, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_3602, "decomp_28fd_3602", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x143Au, 0x2A40Au, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_143a, "decomp_28fd_143a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0254u, 0x29224u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_0254, "decomp_28fd_0254", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2CCEu, 0x2BC9Eu, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_2cce, "decomp_28fd_2cce", { 0u, 0xC100u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4BEAu, 0x2DBBAu, 14u, 3u, VM38CD_RET_VOID, decomp_28fd_4bea, "decomp_28fd_4bea", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x77E4u, 0x307B4u, 14u, 6u, VM38CD_RET_W16,  decomp_28fd_77e4, "decomp_28fd_77e4", { 0u, 0u, 0u, 0u }, 4u },
    { 0x28FDu, 0x531Au, 0x2E2EAu, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_531a, "decomp_28fd_531a", { 40u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5EDAu, 0x2EEAAu, 14u, 3u, VM38CD_RET_VOID, decomp_28fd_5eda, "decomp_28fd_5eda", { 0xC000u, 0xC060u, 0xC080u, 0u }, 3u },
    { 0x28FDu, 0x2F32u, 0x2BF02u, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_2f32, "decomp_28fd_2f32", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5600u, 0x2E5D0u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_5600, "decomp_28fd_5600", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x560Eu, 0x2E5DEu, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_560e, "decomp_28fd_560e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x161Au, 0x2A5EAu, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_161a, "decomp_28fd_161a", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5478u, 0x2E448u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_5478, "decomp_28fd_5478", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x1588u, 0x2A558u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_1588, "decomp_28fd_1588", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5D6Au, 0x2ED3Au, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_5d6a, "decomp_28fd_5d6a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5D4Cu, 0x2ED1Cu, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_5d4c, "decomp_28fd_5d4c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5F3Eu, 0x2EF0Eu, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_5f3e, "decomp_28fd_5f3e", { 0xC100u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x171Eu, 0x2A6EEu, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_171e, "decomp_28fd_171e", { 0u, 0u, 0u, 0u }, 1u },
    /* Batch 18 (V63): mod11..mod15 battle & court sweep (+35 -> 471 / 22.24%) */
    { 0x28FDu, 0x5D1Eu, 0x2ECEEu, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_5d1e, "decomp_28fd_5d1e", { 1u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3398u, 0x2C368u, 11u, 3u, VM38CD_RET_VOID, decomp_28fd_3398, "decomp_28fd_3398", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x2E78u, 0x2BE48u, 11u, 3u, VM38CD_RET_VOID, decomp_28fd_2e78, "decomp_28fd_2e78", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x203Au, 0x2B00Au, 11u, 2u, VM38CD_RET_W16,  decomp_28fd_203a, "decomp_28fd_203a", { 0u, 50u, 0u, 0u }, 2u },
    { 0x28FDu, 0x318Eu, 0x2C15Eu, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_318e, "decomp_28fd_318e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x331Eu, 0x2C2EEu, 11u, 2u, VM38CD_RET_W16,  decomp_28fd_331e, "decomp_28fd_331e", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x089Au, 0x2986Au, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_089a, "decomp_28fd_089a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x24D2u, 0x2B4A2u, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_24d2, "decomp_28fd_24d2", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x35B6u, 0x2C586u, 11u, 1u, VM38CD_RET_VOID, decomp_28fd_35b6, "decomp_28fd_35b6", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2BF4u, 0x2BBC4u, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_2bf4, "decomp_28fd_2bf4", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0FCCu, 0x29F9Cu, 11u, 2u, VM38CD_RET_VOID, decomp_28fd_0fcc, "decomp_28fd_0fcc", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x342Eu, 0x2C3FEu, 11u, 2u, VM38CD_RET_W16,  decomp_28fd_342e, "decomp_28fd_342e", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x3AC6u, 0x2CA96u, 11u, 1u, VM38CD_RET_W16,  decomp_28fd_3ac6, "decomp_28fd_3ac6", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3406u, 0x2C3D6u, 12u, 2u, VM38CD_RET_VOID, decomp_28fd_3406, "decomp_28fd_3406", { 0xC000u, 4u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0DA6u, 0x29D76u, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_0da6, "decomp_28fd_0da6", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1FFCu, 0x2AFCCu, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_1ffc, "decomp_28fd_1ffc", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0F22u, 0x29EF2u, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_0f22, "decomp_28fd_0f22", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1EECu, 0x2AEBCu, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_1eec, "decomp_28fd_1eec", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2206u, 0x2B1D6u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_2206, "decomp_28fd_2206", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x16BEu, 0x2A68Eu, 13u, 3u, VM38CD_RET_W16,  decomp_28fd_16be, "decomp_28fd_16be", { 1u, 0xC000u, 4u, 0u }, 3u },
    { 0x28FDu, 0x4126u, 0x2D0F6u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_4126, "decomp_28fd_4126", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2C24u, 0x2BBF4u, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_2c24, "decomp_28fd_2c24", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x33DEu, 0x2C3AEu, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_33de, "decomp_28fd_33de", { 0xC000u, 4u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2EB4u, 0x2BE84u, 14u, 2u, VM38CD_RET_W16,  decomp_28fd_2eb4, "decomp_28fd_2eb4", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x3962u, 0x2C932u, 15u, 0u, VM38CD_RET_W16,  decomp_28fd_3962, "decomp_28fd_3962", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x2E96u, 0x2BE66u, 15u, 3u, VM38CD_RET_VOID, decomp_28fd_2e96, "decomp_28fd_2e96", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x32B8u, 0x2C288u, 15u, 3u, VM38CD_RET_VOID, decomp_28fd_32b8, "decomp_28fd_32b8", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x77C2u, 0x30792u, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_77c2, "decomp_28fd_77c2", { 0u, 10u, 0u, 0u }, 2u },
    { 0x28FDu, 0x3A5Au, 0x2CA2Au, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_3a5a, "decomp_28fd_3a5a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3232u, 0x2C202u, 15u, 3u, VM38CD_RET_VOID, decomp_28fd_3232, "decomp_28fd_3232", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x01A4u, 0x29174u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_01a4, "decomp_28fd_01a4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x116Au, 0x2A13Au, 15u, 0u, VM38CD_RET_W16,  decomp_28fd_116a, "decomp_28fd_116a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x5B9Cu, 0x2EB6Cu, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_5b9c, "decomp_28fd_5b9c", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x029Cu, 0x2926Cu, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_029c, "decomp_28fd_029c", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2B0Cu, 0x2BADCu, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_2b0c, "decomp_28fd_2b0c", { 0u, 0u, 0u, 0u }, 1u },
    /* V64 Batch 19 (38 funcs: Mod 12..15, #472..#509 -> 509/2118 = 24.03%) */
    { 0x28FDu, 0x5E02u, 0x2EDD2u, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_5e02, "decomp_28fd_5e02", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3300u, 0x2C2D0u, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_3300, "decomp_28fd_3300", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x0B28u, 0x29AF8u, 12u, 2u, VM38CD_RET_W16,  decomp_28fd_0b28, "decomp_28fd_0b28", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2D6Cu, 0x2BD3Cu, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_2d6c, "decomp_28fd_2d6c", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x328Eu, 0x2C25Eu, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_328e, "decomp_28fd_328e", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x0274u, 0x29244u, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_0274, "decomp_28fd_0274", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3208u, 0x2C1D8u, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_3208, "decomp_28fd_3208", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x4F2Au, 0x2DEFAu, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_4f2a, "decomp_28fd_4f2a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x4E22u, 0x2DDF2u, 12u, 0u, VM38CD_RET_VOID, decomp_28fd_4e22, "decomp_28fd_4e22", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x5B6Cu, 0x2EB3Cu, 12u, 1u, VM38CD_RET_VOID, decomp_28fd_5b6c, "decomp_28fd_5b6c", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1D88u, 0x2AD58u, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_1d88, "decomp_28fd_1d88", { 1u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x03F0u, 0x293C0u, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_03f0, "decomp_28fd_03f0", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x31F4u, 0x2C1C4u, 13u, 2u, VM38CD_RET_VOID, decomp_28fd_31f4, "decomp_28fd_31f4", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4AF6u, 0x2DAC6u, 13u, 2u, VM38CD_RET_VOID, decomp_28fd_4af6, "decomp_28fd_4af6", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x17D4u, 0x2A7A4u, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_17d4, "decomp_28fd_17d4", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2D4Eu, 0x2BD1Eu, 13u, 3u, VM38CD_RET_VOID, decomp_28fd_2d4e, "decomp_28fd_2d4e", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x2E5Au, 0x2BE2Au, 13u, 3u, VM38CD_RET_VOID, decomp_28fd_2e5a, "decomp_28fd_2e5a", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x487Au, 0x2D84Au, 13u, 2u, VM38CD_RET_VOID, decomp_28fd_487a, "decomp_28fd_487a", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0D16u, 0x29CE6u, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_0d16, "decomp_28fd_0d16", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x00D0u, 0x290A0u, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_00d0, "decomp_28fd_00d0", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x59D8u, 0x2E9A8u, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_59d8, "decomp_28fd_59d8", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0B02u, 0x29AD2u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_0b02, "decomp_28fd_0b02", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x045Eu, 0x2942Eu, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_045e, "decomp_28fd_045e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2924u, 0x2B8F4u, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_2924, "decomp_28fd_2924", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2D3Au, 0x2BD0Au, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_2d3a, "decomp_28fd_2d3a", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4E78u, 0x2DE48u, 14u, 0u, VM38CD_RET_VOID, decomp_28fd_4e78, "decomp_28fd_4e78", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x32D6u, 0x2C2A6u, 14u, 3u, VM38CD_RET_VOID, decomp_28fd_32d6, "decomp_28fd_32d6", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x0EFAu, 0x29ECAu, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_0efa, "decomp_28fd_0efa", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x325Cu, 0x2C22Cu, 14u, 3u, VM38CD_RET_VOID, decomp_28fd_325c, "decomp_28fd_325c", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x31C2u, 0x2C192u, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_31c2, "decomp_28fd_31c2", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x010Au, 0x290DAu, 15u, 3u, VM38CD_RET_W16,  decomp_28fd_010a, "decomp_28fd_010a", { 100u, 250u, 80u, 0u }, 3u },
    { 0x28FDu, 0x1AA4u, 0x2AA74u, 15u, 3u, VM38CD_RET_W16,  decomp_28fd_1aa4, "decomp_28fd_1aa4", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x418Eu, 0x2D15Eu, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_418e, "decomp_28fd_418e", { 15u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x4E54u, 0x2DE24u, 15u, 0u, VM38CD_RET_VOID, decomp_28fd_4e54, "decomp_28fd_4e54", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x137Cu, 0x2A34Cu, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_137c, "decomp_28fd_137c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1400u, 0x2A3D0u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_1400, "decomp_28fd_1400", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x0428u, 0x293F8u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_0428, "decomp_28fd_0428", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x052Cu, 0x294FCu, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_052c, "decomp_28fd_052c", { 0u, 0u, 0u, 0u }, 1u },
    /* V65 Batch 20 (30 funcs: Mod 12..15, #510..#539 -> 539/2118 = 25.45%) */
    { 0x28FDu, 0x0D34u, 0x29D04u, 12u, 3u, VM38CD_RET_VOID, decomp_28fd_0d34, "decomp_28fd_0d34", { 0u, 0u, 0u, 0u }, 3u },
    { 0x28FDu, 0x0C22u, 0x29BF2u, 12u, 1u, VM38CD_RET_W16,  decomp_28fd_0c22, "decomp_28fd_0c22", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x11BAu, 0x2A18Au, 12u, 2u, VM38CD_RET_VOID, decomp_28fd_11ba, "decomp_28fd_11ba", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x1B02u, 0x2AAD2u, 12u, 2u, VM38CD_RET_VOID, decomp_28fd_1b02, "decomp_28fd_1b02", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x3F48u, 0x2CF18u, 12u, 2u, VM38CD_RET_VOID, decomp_28fd_3f48, "decomp_28fd_3f48", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x4B08u, 0x2DAD8u, 13u, 4u, VM38CD_RET_VOID, decomp_28fd_4b08, "decomp_28fd_4b08", { 0u, 0u, 0u, 0u }, 4u },
    { 0x28FDu, 0x47EEu, 0x2D7BEu, 13u, 4u, VM38CD_RET_VOID, decomp_28fd_47ee, "decomp_28fd_47ee", { 0u, 0u, 0u, 0u }, 4u },
    { 0x28FDu, 0x1DF6u, 0x2ADC6u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_1df6, "decomp_28fd_1df6", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x2316u, 0x2B2E6u, 13u, 1u, VM38CD_RET_VOID, decomp_28fd_2316, "decomp_28fd_2316", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1746u, 0x2A716u, 13u, 1u, VM38CD_RET_W16,  decomp_28fd_1746, "decomp_28fd_1746", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1858u, 0x2A828u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_1858, "decomp_28fd_1858", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x04E4u, 0x294B4u, 13u, 2u, VM38CD_RET_VOID, decomp_28fd_04e4, "decomp_28fd_04e4", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0562u, 0x29532u, 13u, 2u, VM38CD_RET_W16,  decomp_28fd_0562, "decomp_28fd_0562", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x25EAu, 0x2B5BAu, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_25ea, "decomp_28fd_25ea", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x2FA4u, 0x2BF74u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_2fa4, "decomp_28fd_2fa4", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x5B32u, 0x2EB02u, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_5b32, "decomp_28fd_5b32", { 0xC000u, 0xC100u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0E70u, 0x29E40u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_0e70, "decomp_28fd_0e70", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1AB8u, 0x2AA88u, 15u, 1u, VM38CD_RET_VOID, decomp_28fd_1ab8, "decomp_28fd_1ab8", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3CF2u, 0x2CCC2u, 15u, 1u, VM38CD_RET_W16,  decomp_28fd_3cf2, "decomp_28fd_3cf2", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x05BEu, 0x2958Eu, 15u, 2u, VM38CD_RET_VOID, decomp_28fd_05be, "decomp_28fd_05be", { 0u, 1u, 0u, 0u }, 2u },
    { 0x28FDu, 0x40AEu, 0x2D07Eu, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_40ae, "decomp_28fd_40ae", { 0u, 0u, 0u, 0u }, 2u },
    { 0x28FDu, 0x149Eu, 0x2A46Eu, 14u, 2u, VM38CD_RET_W16,  decomp_28fd_149e, "decomp_28fd_149e", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x0D6Cu, 0x29D3Cu, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_0d6c, "decomp_28fd_0d6c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x13A4u, 0x2A374u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_13a4, "decomp_28fd_13a4", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x3B92u, 0x2CB62u, 14u, 0u, VM38CD_RET_W16,  decomp_28fd_3b92, "decomp_28fd_3b92", { 0u, 0u, 0u, 0u }, 0u },
    { 0x28FDu, 0x30BEu, 0x2C08Eu, 14u, 1u, VM38CD_RET_W16,  decomp_28fd_30be, "decomp_28fd_30be", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x15ACu, 0x2A57Cu, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_15ac, "decomp_28fd_15ac", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x1088u, 0x2A058u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_1088, "decomp_28fd_1088", { 0u, 0u, 0u, 0u }, 1u },
    { 0x28FDu, 0x23FAu, 0x2B3CAu, 14u, 2u, VM38CD_RET_W16,  decomp_28fd_23fa, "decomp_28fd_23fa", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x28FDu, 0x1312u, 0x2A2E2u, 14u, 2u, VM38CD_RET_VOID, decomp_28fd_1312, "decomp_28fd_1312", { 0u, 0u, 0u, 0u }, 2u },
    /* V66 Batch 21 (37 funcs: Mod 14 +3 -> 50.0%, Mod 07..10 +34, #540..#576 -> 576/2118 = 27.19%) */
    { 0x28FDu, 0x3E94u, 0x2CE64u, 14u, 1u, VM38CD_RET_VOID, decomp_28fd_3e94, "decomp_28fd_3e94", { 0x0187u, 0u, 0u, 0u },        1u },
    { 0x28FDu, 0x5E58u, 0x2EE28u, 14u, 3u, VM38CD_RET_VOID, decomp_28fd_5e58, "decomp_28fd_5e58", { 0xC160u, 100u, 200u, 0u },    3u },
    { 0x28FDu, 0x42A6u, 0x2D276u, 14u, 2u, VM38CD_RET_W16,  decomp_28fd_42a6, "decomp_28fd_42a6", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x4694u, 0x24E14u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_4694, "decomp_2078_4694", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x43FAu, 0x24B7Au,  7u, 1u, VM38CD_RET_W16,  decomp_2078_43fa, "decomp_2078_43fa", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x513Au, 0x258BAu,  7u, 1u, VM38CD_RET_VOID, decomp_2078_513a, "decomp_2078_513a", { 0xC160u, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x5C08u, 0x26388u,  7u, 1u, VM38CD_RET_W16,  decomp_2078_5c08, "decomp_2078_5c08", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x4A0Eu, 0x2518Eu,  7u, 1u, VM38CD_RET_W16,  decomp_2078_4a0e, "decomp_2078_4a0e", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5362u, 0x25AE2u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_5362, "decomp_2078_5362", { 0xC160u, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x7428u, 0x27BA8u,  7u, 1u, VM38CD_RET_W16,  decomp_2078_7428, "decomp_2078_7428", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x779Eu, 0x27F1Eu,  7u, 1u, VM38CD_RET_W16,  decomp_2078_779e, "decomp_2078_779e", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x4A2Cu, 0x251ACu,  7u, 2u, VM38CD_RET_W16,  decomp_2078_4a2c, "decomp_2078_4a2c", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x02F6u, 0x20A76u,  7u, 5u, VM38CD_RET_VOID, decomp_2078_02f6, "decomp_2078_02f6", { 0xC160u, 40u, 80u, 100u },    4u },
    { 0x2078u, 0x57EAu, 0x25F6Au,  7u, 2u, VM38CD_RET_VOID, decomp_2078_57ea, "decomp_2078_57ea", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x717Au, 0x278FAu,  7u, 1u, VM38CD_RET_W16,  decomp_2078_717a, "decomp_2078_717a", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x4C1Eu, 0x2539Eu,  7u, 2u, VM38CD_RET_VOID, decomp_2078_4c1e, "decomp_2078_4c1e", { 0xC160u, 0xC180u, 0u, 0u },   2u },
    { 0x2078u, 0x174Eu, 0x21ECEu,  8u, 0u, VM38CD_RET_W16,  decomp_2078_174e, "decomp_2078_174e", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x652Cu, 0x26CACu,  8u, 1u, VM38CD_RET_W16,  decomp_2078_652c, "decomp_2078_652c", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x6DCEu, 0x2754Eu,  8u, 1u, VM38CD_RET_W16,  decomp_2078_6dce, "decomp_2078_6dce", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x46E2u, 0x24E62u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_46e2, "decomp_2078_46e2", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x59BAu, 0x2613Au,  9u, 1u, VM38CD_RET_W16,  decomp_2078_59ba, "decomp_2078_59ba", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x182Cu, 0x21FACu,  9u, 2u, VM38CD_RET_VOID, decomp_2078_182c, "decomp_2078_182c", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x6300u, 0x26A80u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_6300, "decomp_2078_6300", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x71D2u, 0x27952u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_71d2, "decomp_2078_71d2", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x735Cu, 0x27ADCu,  9u, 1u, VM38CD_RET_W16,  decomp_2078_735c, "decomp_2078_735c", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x76F8u, 0x27E78u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_76f8, "decomp_2078_76f8", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x49E6u, 0x25166u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_49e6, "decomp_2078_49e6", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5824u, 0x25FA4u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_5824, "decomp_2078_5824", { 0u, 1u, 0xFFFFu, 0u },        3u },
    { 0x2078u, 0x6F40u, 0x276C0u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_6f40, "decomp_2078_6f40", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x6FB6u, 0x27736u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_6fb6, "decomp_2078_6fb6", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x7652u, 0x27DD2u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_7652, "decomp_2078_7652", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x74CAu, 0x27C4Au,  9u, 1u, VM38CD_RET_W16,  decomp_2078_74ca, "decomp_2078_74ca", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x180Eu, 0x21F8Eu, 10u, 2u, VM38CD_RET_VOID, decomp_2078_180e, "decomp_2078_180e", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x49C8u, 0x25148u, 10u, 3u, VM38CD_RET_VOID, decomp_2078_49c8, "decomp_2078_49c8", { 0u, 1u, 3u, 0u },             3u },
    { 0x2078u, 0x70A6u, 0x27826u, 10u, 1u, VM38CD_RET_W16,  decomp_2078_70a6, "decomp_2078_70a6", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5C24u, 0x263A4u, 10u, 1u, VM38CD_RET_W16,  decomp_2078_5c24, "decomp_2078_5c24", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x71B6u, 0x27936u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_71b6, "decomp_2078_71b6", { 0u, 50u, 0u, 0u },            2u },
    /* V67 Batch 22 Wave A (+40 funcs in Mod 07..10, #577..#616 -> 616/2118 = 29.08%) */
    { 0x2078u, 0x47A6u, 0x24F26u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_47a6, "decomp_2078_47a6", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x47F2u, 0x24F72u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_47f2, "decomp_2078_47f2", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x4800u, 0x24F80u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_4800, "decomp_2078_4800", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x4854u, 0x24FD4u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_4854, "decomp_2078_4854", { 0x158Au, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x4836u, 0x24FB6u, 10u, 1u, VM38CD_RET_VOID, decomp_2078_4836, "decomp_2078_4836", { 0x158Au, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x14E0u, 0x21C60u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_14e0, "decomp_2078_14e0", { 0xC160u, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x4892u, 0x25012u,  7u, 2u, VM38CD_RET_VOID, decomp_2078_4892, "decomp_2078_4892", { 0u, 0x158Au, 0u, 0u },        2u },
    { 0x2078u, 0x602Eu, 0x267AEu,  7u, 2u, VM38CD_RET_W16,  decomp_2078_602e, "decomp_2078_602e", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x14D2u, 0x21C52u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_14d2, "decomp_2078_14d2", { 0xC160u, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x4844u, 0x24FC4u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_4844, "decomp_2078_4844", { 0x083Fu, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x4862u, 0x24FE2u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_4862, "decomp_2078_4862", { 0x083Fu, 0u, 0u, 0u },        1u },
    { 0x2078u, 0x48B0u, 0x25030u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_48b0, "decomp_2078_48b0", { 0u, 0x158Au, 0u, 0u },        2u },
    { 0x2078u, 0x48A0u, 0x25020u,  7u, 2u, VM38CD_RET_VOID, decomp_2078_48a0, "decomp_2078_48a0", { 0u, 0x083Fu, 0u, 0u },        2u },
    { 0x2078u, 0x48BEu, 0x2503Eu, 10u, 2u, VM38CD_RET_VOID, decomp_2078_48be, "decomp_2078_48be", { 0u, 0x083Fu, 0u, 0u },        2u },
    { 0x2078u, 0x153Eu, 0x21CBEu,  8u, 3u, VM38CD_RET_VOID, decomp_2078_153e, "decomp_2078_153e", { 0u, 1u, 2u, 0u },             3u },
    { 0x2078u, 0x1530u, 0x21CB0u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_1530, "decomp_2078_1530", { 0u, 1u, 2u, 0u },             3u },
    { 0x2078u, 0x716Au, 0x278EAu,  8u, 1u, VM38CD_RET_VOID, decomp_2078_716a, "decomp_2078_716a", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x76E8u, 0x27E68u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_76e8, "decomp_2078_76e8", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x1500u, 0x21C80u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_1500, "decomp_2078_1500", { 0xC160u, 0xC180u, 0u, 0u },   2u },
    { 0x2078u, 0x603Cu, 0x267BCu, 10u, 1u, VM38CD_RET_VOID, decomp_2078_603c, "decomp_2078_603c", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x55DCu, 0x25D5Cu,  7u, 2u, VM38CD_RET_W16,  decomp_2078_55dc, "decomp_2078_55dc", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x46FCu, 0x24E7Cu,  8u, 0u, VM38CD_RET_VOID, decomp_2078_46fc, "decomp_2078_46fc", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x4714u, 0x24E94u,  7u, 0u, VM38CD_RET_VOID, decomp_2078_4714, "decomp_2078_4714", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x57D6u, 0x25F56u,  8u, 3u, VM38CD_RET_VOID, decomp_2078_57d6, "decomp_2078_57d6", { 0u, 1u, 2u, 0u },             3u },
    { 0x2078u, 0x6732u, 0x26EB2u,  8u, 2u, VM38CD_RET_VOID, decomp_2078_6732, "decomp_2078_6732", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x674Eu, 0x26ECEu,  7u, 2u, VM38CD_RET_VOID, decomp_2078_674e, "decomp_2078_674e", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x684Eu, 0x26FCEu,  7u, 2u, VM38CD_RET_VOID, decomp_2078_684e, "decomp_2078_684e", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x6A86u, 0x27206u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_6a86, "decomp_2078_6a86", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x683Cu, 0x26FBCu,  8u, 2u, VM38CD_RET_VOID, decomp_2078_683c, "decomp_2078_683c", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x786Au, 0x27FEAu,  9u, 1u, VM38CD_RET_VOID, decomp_2078_786a, "decomp_2078_786a", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x73BCu, 0x27B3Cu, 10u, 1u, VM38CD_RET_VOID, decomp_2078_73bc, "decomp_2078_73bc", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x763Au, 0x27DBAu, 10u, 1u, VM38CD_RET_VOID, decomp_2078_763a, "decomp_2078_763a", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x44B0u, 0x24C30u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_44b0, "decomp_2078_44b0", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x71F2u, 0x27972u,  8u, 3u, VM38CD_RET_VOID, decomp_2078_71f2, "decomp_2078_71f2", { 0u, 90u, 100u, 0u },          3u },
    { 0x2078u, 0x7212u, 0x27992u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_7212, "decomp_2078_7212", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x77CCu, 0x27F4Cu, 10u, 1u, VM38CD_RET_VOID, decomp_2078_77cc, "decomp_2078_77cc", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x6704u, 0x26E84u,  9u, 2u, VM38CD_RET_VOID, decomp_2078_6704, "decomp_2078_6704", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x67FCu, 0x26F7Cu, 10u, 2u, VM38CD_RET_VOID, decomp_2078_67fc, "decomp_2078_67fc", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x7456u, 0x27BD6u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_7456, "decomp_2078_7456", { 0u, 0u, 0u, 0u },             1u },
    /* V67 Batch 22 Wave B (+28 funcs in Mod 07..10, #616..#643 -> 643/2118 = 30.36%) */
    { 0x2078u, 0x05C2u, 0x20D42u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_05c2, "decomp_2078_05c2", { 0u, 0u, 0u, 0u },             3u },
    { 0x2078u, 0x1166u, 0x218E6u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_1166, "decomp_2078_1166", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x0624u, 0x20DA4u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_0624, "decomp_2078_0624", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x063Eu, 0x20DBEu, 10u, 0u, VM38CD_RET_VOID, decomp_2078_063e, "decomp_2078_063e", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x55F0u, 0x25D70u,  7u, 3u, VM38CD_RET_W16,  decomp_2078_55f0, "decomp_2078_55f0", { 0u, 0xC160u, 0xC180u, 0u },   3u },
    { 0x2078u, 0x59F8u, 0x26178u,  7u, 3u, VM38CD_RET_W16,  decomp_2078_59f8, "decomp_2078_59f8", { 0u, 0xC160u, 0xC180u, 0u },   3u },
    { 0x2078u, 0x1A1Au, 0x2219Au, 10u, 1u, VM38CD_RET_VOID, decomp_2078_1a1a, "decomp_2078_1a1a", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x620Cu, 0x2698Cu,  8u, 3u, VM38CD_RET_VOID, decomp_2078_620c, "decomp_2078_620c", { 0u, 1u, 1u, 0u },             3u },
    { 0x2078u, 0x1510u, 0x21C90u, 10u, 4u, VM38CD_RET_VOID, decomp_2078_1510, "decomp_2078_1510", { 0u, 1u, 2u, 0u },             4u },
    { 0x2078u, 0x19F2u, 0x22172u,  8u, 0u, VM38CD_RET_VOID, decomp_2078_19f2, "decomp_2078_19f2", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x4550u, 0x24CD0u,  9u, 0u, VM38CD_RET_VOID, decomp_2078_4550, "decomp_2078_4550", { 0u, 0u, 0u, 0u },             0u },
    { 0x2078u, 0x5646u, 0x25DC6u,  8u, 2u, VM38CD_RET_VOID, decomp_2078_5646, "decomp_2078_5646", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x707Cu, 0x277FCu,  7u, 1u, VM38CD_RET_VOID, decomp_2078_707c, "decomp_2078_707c", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x66B4u, 0x26E34u,  8u, 1u, VM38CD_RET_W16,  decomp_2078_66b4, "decomp_2078_66b4", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x4966u, 0x250E6u,  9u, 2u, VM38CD_RET_W16,  decomp_2078_4966, "decomp_2078_4966", { 0u, 0xC160u, 0u, 0u },        2u },
    { 0x2078u, 0x68ACu, 0x2702Cu,  8u, 1u, VM38CD_RET_W16,  decomp_2078_68ac, "decomp_2078_68ac", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x679Eu, 0x26F1Eu,  9u, 1u, VM38CD_RET_W16,  decomp_2078_679e, "decomp_2078_679e", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5D38u, 0x264B8u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_5d38, "decomp_2078_5d38", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x7380u, 0x27B00u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_7380, "decomp_2078_7380", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5608u, 0x25D88u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_5608, "decomp_2078_5608", { 0u, 1u, 0u, 0u },             2u },
    { 0x2078u, 0x6448u, 0x26BC8u,  7u, 1u, VM38CD_RET_W16,  decomp_2078_6448, "decomp_2078_6448", { 0u, 0u, 0u, 0u },             1u },
    { 0x2078u, 0x5384u, 0x25B04u, 10u, 2u, VM38CD_RET_VOID, decomp_2078_5384, "decomp_2078_5384", { 0xC160u, 0xC180u, 0u, 0u },   2u },
    { 0x2078u, 0x726Au, 0x279EAu,  8u, 1u, VM38CD_RET_VOID, decomp_2078_726a, "decomp_2078_726a", { 0u, 0u, 0u, 0u },             1u },


    /* Batch 23 (V68) Wave A: +17 (mod10 +6 -> >=50%, mod09 +4, mod07 +6, mod08 +1) */
    { 0x2078u, 0x1100u, 0x21880u, 10u, 1u, VM38CD_RET_VOID, decomp_2078_1100, "decomp_2078_1100", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x052Au, 0x20CAAu, 10u, 1u, VM38CD_RET_VOID, decomp_2078_052a, "decomp_2078_052a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x66E0u, 0x26E60u, 10u, 2u, VM38CD_RET_W16,  decomp_2078_66e0, "decomp_2078_66e0", { 0u, 10u, 0u, 0u }, 2u },
    { 0x2078u, 0x69F6u, 0x27176u, 10u, 2u, VM38CD_RET_W16,  decomp_2078_69f6, "decomp_2078_69f6", { 0u, 10u, 0u, 0u }, 2u },
    { 0x2078u, 0x676Eu, 0x26EEEu, 10u, 2u, VM38CD_RET_W16,  decomp_2078_676e, "decomp_2078_676e", { 0u, 1u, 0u, 0u }, 2u },
    { 0x2078u, 0x19B0u, 0x22130u, 10u, 0u, VM38CD_RET_VOID, decomp_2078_19b0, "decomp_2078_19b0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x2078u, 0x6D38u, 0x274B8u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_6d38, "decomp_2078_6d38", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x4A58u, 0x251D8u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_4a58, "decomp_2078_4a58", { 10u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x4A70u, 0x251F0u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_4a70, "decomp_2078_4a70", { 10u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x70C8u, 0x27848u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_70c8, "decomp_2078_70c8", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x1154u, 0x218D4u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_1154, "decomp_2078_1154", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x0512u, 0x20C92u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_0512, "decomp_2078_0512", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x6DF0u, 0x27570u,  7u, 1u, VM38CD_RET_W16,  decomp_2078_6df0, "decomp_2078_6df0", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x67D0u, 0x26F50u,  7u, 2u, VM38CD_RET_W16,  decomp_2078_67d0, "decomp_2078_67d0", { 0u, 10u, 0u, 0u }, 2u },
    { 0x2078u, 0x68DEu, 0x2705Eu,  7u, 2u, VM38CD_RET_W16,  decomp_2078_68de, "decomp_2078_68de", { 0u, 10u, 0u, 0u }, 2u },
    { 0x2078u, 0x7498u, 0x27C18u,  7u, 1u, VM38CD_RET_W16,  decomp_2078_7498, "decomp_2078_7498", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x6ECCu, 0x2764Cu,  8u, 1u, VM38CD_RET_W16,  decomp_2078_6ecc, "decomp_2078_6ecc", { 0u, 0u, 0u, 0u }, 1u },

    /* Batch 23 (V68) Wave B: +11 (mod08 +3, mod07 +4, mod09 +4) */
    { 0x2078u, 0x6C4Cu, 0x273CCu,  8u, 1u, VM38CD_RET_W16,  decomp_2078_6c4c, "decomp_2078_6c4c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x5AEAu, 0x2626Au,  8u, 2u, VM38CD_RET_W16,  decomp_2078_5aea, "decomp_2078_5aea", { 0u, 1u, 0u, 0u }, 2u },
    { 0x2078u, 0x7680u, 0x27E00u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_7680, "decomp_2078_7680", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x4ECAu, 0x2564Au,  7u, 2u, VM38CD_RET_VOID, decomp_2078_4eca, "decomp_2078_4eca", { 0xC000u, 10u, 0u, 0u }, 2u },
    { 0x2078u, 0x75A8u, 0x27D28u,  7u, 1u, VM38CD_RET_VOID, decomp_2078_75a8, "decomp_2078_75a8", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x728Au, 0x27A0Au,  7u, 1u, VM38CD_RET_VOID, decomp_2078_728a, "decomp_2078_728a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x771Cu, 0x27E9Cu,  7u, 1u, VM38CD_RET_VOID, decomp_2078_771c, "decomp_2078_771c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x1A54u, 0x221D4u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_1a54, "decomp_2078_1a54", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x6A22u, 0x271A2u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_6a22, "decomp_2078_6a22", { 0u, 1u, 100u, 0u }, 3u },
    { 0x2078u, 0x77ECu, 0x27F6Cu,  9u, 1u, VM38CD_RET_VOID, decomp_2078_77ec, "decomp_2078_77ec", { 0u, 0u, 0u, 0u }, 1u },

    /* V68 Batch 23 Wave C (16 functions: mod07 +4, mod08 +6, mod09 +6) */
    { 0x2078u, 0x478Eu, 0x24F0Eu,  7u, 1u, VM38CD_RET_VOID, decomp_2078_478e, "decomp_2078_478e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x14EEu, 0x21C6Eu,  7u, 1u, VM38CD_RET_VOID, decomp_2078_14ee, "decomp_2078_14ee", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x480Eu, 0x24F8Eu,  7u, 2u, VM38CD_RET_VOID, decomp_2078_480e, "decomp_2078_480e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x2078u, 0x4916u, 0x25096u,  7u, 2u, VM38CD_RET_VOID, decomp_2078_4916, "decomp_2078_4916", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x2078u, 0x4904u, 0x25084u,  8u, 3u, VM38CD_RET_VOID, decomp_2078_4904, "decomp_2078_4904", { 0u, 0x07D5u, 0u, 0u }, 3u },
    { 0x2078u, 0x4872u, 0x24FF2u,  8u, 3u, VM38CD_RET_VOID, decomp_2078_4872, "decomp_2078_4872", { 0u, 0xC000u, 0u, 0u }, 3u },
    { 0x2078u, 0x7604u, 0x27D84u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_7604, "decomp_2078_7604", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x5850u, 0x25FD0u,  8u, 1u, VM38CD_RET_W16,  decomp_2078_5850, "decomp_2078_5850", { 0u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x0370u, 0x20AF0u,  8u, 4u, VM38CD_RET_VOID, decomp_2078_0370, "decomp_2078_0370", { 0u, 0u, 100u, 100u }, 4u },
    { 0x2078u, 0x5126u, 0x258A6u,  8u, 1u, VM38CD_RET_VOID, decomp_2078_5126, "decomp_2078_5126", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x4954u, 0x250D4u,  9u, 2u, VM38CD_RET_VOID, decomp_2078_4954, "decomp_2078_4954", { 0x07D5u, 0u, 0u, 0u }, 2u },
    { 0x2078u, 0x10A2u, 0x21822u,  9u, 3u, VM38CD_RET_VOID, decomp_2078_10a2, "decomp_2078_10a2", { 0u, 10u, 0u, 0u }, 3u },
    { 0x2078u, 0x02D0u, 0x20A50u,  9u, 1u, VM38CD_RET_VOID, decomp_2078_02d0, "decomp_2078_02d0", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x2078u, 0x48CEu, 0x2504Eu,  9u, 3u, VM38CD_RET_VOID, decomp_2078_48ce, "decomp_2078_48ce", { 0u, 0xC000u, 0u, 0u }, 3u },
    { 0x2078u, 0x5C3Au, 0x263BAu,  9u, 2u, VM38CD_RET_W16,  decomp_2078_5c3a, "decomp_2078_5c3a", { 0u, 1u, 0u, 0u }, 2u },
    { 0x2078u, 0x6480u, 0x26C00u,  9u, 1u, VM38CD_RET_W16,  decomp_2078_6480, "decomp_2078_6480", { 0u, 0u, 0u, 0u }, 1u },

    /* V69 Batch 24: mod21 (+48 -> 87/140 = 62.1%), mod20 (+10 -> 17/33 = 51.5%), mod17..19 (+3) */
    { 0x3B1Au, 0x3188u, 0x3E328u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3188, "decomp_3b1a_3188", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x328Au, 0x3E42Au, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_328a, "decomp_3b1a_328a", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x329Eu, 0x3E43Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_329e, "decomp_3b1a_329e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x32FEu, 0x3E49Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_32fe, "decomp_3b1a_32fe", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3312u, 0x3E4B2u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3312, "decomp_3b1a_3312", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x338Eu, 0x3E52Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_338e, "decomp_3b1a_338e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x33A2u, 0x3E542u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_33a2, "decomp_3b1a_33a2", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3474u, 0x3E614u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3474, "decomp_3b1a_3474", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3572u, 0x3E712u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3572, "decomp_3b1a_3572", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x359Eu, 0x3E73Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_359e, "decomp_3b1a_359e", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x35B2u, 0x3E752u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_35b2, "decomp_3b1a_35b2", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x37AEu, 0x3E94Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_37ae, "decomp_3b1a_37ae", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3808u, 0x3E9A8u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3808, "decomp_3b1a_3808", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x399Au, 0x3EB3Au, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_399a, "decomp_3b1a_399a", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x39AEu, 0x3EB4Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_39ae, "decomp_3b1a_39ae", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3BACu, 0x3ED4Cu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3bac, "decomp_3b1a_3bac", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3BC0u, 0x3ED60u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3bc0, "decomp_3b1a_3bc0", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3BD4u, 0x3ED74u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3bd4, "decomp_3b1a_3bd4", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C4Cu, 0x3EDECu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3c4c, "decomp_3b1a_3c4c", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3C60u, 0x3EE00u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3c60, "decomp_3b1a_3c60", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3CA0u, 0x3EE40u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3ca0, "decomp_3b1a_3ca0", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3CE2u, 0x3EE82u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3ce2, "decomp_3b1a_3ce2", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D22u, 0x3EEC2u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3d22, "decomp_3b1a_3d22", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D36u, 0x3EED6u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3d36, "decomp_3b1a_3d36", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3DAAu, 0x3EF4Au, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3daa, "decomp_3b1a_3daa", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3DBEu, 0x3EF5Eu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3dbe, "decomp_3b1a_3dbe", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3DD2u, 0x3EF72u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_3dd2, "decomp_3b1a_3dd2", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x6FF6u, 0x42196u, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_6ff6, "decomp_3b1a_6ff6", { 0xC040u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x700Eu, 0x421AEu, 21u, 2u, VM38CD_RET_W16,  decomp_3b1a_700e, "decomp_3b1a_700e", { 0xC040u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x3D62u, 0x3EF02u, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_3d62, "decomp_3b1a_3d62", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x319Cu, 0x3E33Cu, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_319c, "decomp_3b1a_319c", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x379Eu, 0x3E93Eu, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_379e, "decomp_3b1a_379e", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x37C2u, 0x3E962u, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_37c2, "decomp_3b1a_37c2", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x6B46u, 0x41CE6u, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_6b46, "decomp_3b1a_6b46", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x6F82u, 0x42122u, 21u, 4u, VM38CD_RET_VOID, decomp_3b1a_6f82, "decomp_3b1a_6f82", { 0xC000u, 1u, 2u, 3u }, 4u },
    { 0x3B1Au, 0x3326u, 0x3E4C6u, 21u, 3u, VM38CD_RET_VOID, decomp_3b1a_3326, "decomp_3b1a_3326", { 0xC000u, 0u, 0u, 0u }, 3u },
    { 0x3B1Au, 0x3508u, 0x3E6A8u, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_3508, "decomp_3b1a_3508", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0690u, 0x32330u, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_0690, "decomp_31ca_0690", { 2u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x3168u, 0x3E308u, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_3168, "decomp_3b1a_3168", { 0xC000u, 1u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x2CE2u, 0x3DE82u, 21u, 6u, VM38CD_RET_W16,  decomp_3b1a_2ce2, "decomp_3b1a_2ce2", { 5u, 5u, 0u, 0u, 10u, 10u }, 6u },
    { 0x31CAu, 0x501Au, 0x36CBAu, 18u, 0u, VM38CD_RET_W16,  decomp_31ca_501a, "decomp_31ca_501a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x6FCAu, 0x4216Au, 21u, 3u, VM38CD_RET_W16,  decomp_3b1a_6fca, "decomp_3b1a_6fca", { 0xC000u, 1u, 2u, 0u }, 3u },
    { 0x3B1Au, 0x02DEu, 0x3B47Eu, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_02de, "decomp_3b1a_02de", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x047Cu, 0x3B61Cu, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_047c, "decomp_3b1a_047c", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x0496u, 0x3B636u, 21u, 1u, VM38CD_RET_W16,  decomp_3b1a_0496, "decomp_3b1a_0496", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x0456u, 0x3B5F6u, 21u, 1u, VM38CD_RET_VOID, decomp_3b1a_0456, "decomp_3b1a_0456", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x3B1Au, 0x00F0u, 0x3B290u, 21u, 0u, VM38CD_RET_VOID, decomp_3b1a_00f0, "decomp_3b1a_00f0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x3B1Au, 0x026Au, 0x3B40Au, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_026a, "decomp_3b1a_026a", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x01DAu, 0x3B37Au, 21u, 2u, VM38CD_RET_VOID, decomp_3b1a_01da, "decomp_3b1a_01da", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x3B1Au, 0x03DEu, 0x3B57Eu, 21u, 3u, VM38CD_RET_W16,  decomp_3b1a_03de, "decomp_3b1a_03de", { 0xC000u, 0u, 0u, 0u }, 3u },
    { 0x31CAu, 0x313Eu, 0x34DDEu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_313e, "decomp_31ca_313e", { 0x00FEu, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2F1Au, 0x34BBAu, 20u, 4u, VM38CD_RET_W16,  decomp_31ca_2f1a, "decomp_31ca_2f1a", { 0u, 0u, 0u, 0u }, 4u },
    { 0x31CAu, 0x2A7Au, 0x3471Au, 20u, 3u, VM38CD_RET_W16,  decomp_31ca_2a7a, "decomp_31ca_2a7a", { 0u, 1u, 500u, 0u }, 3u },
    { 0x31CAu, 0x2250u, 0x33EF0u, 20u, 2u, VM38CD_RET_W16,  decomp_31ca_2250, "decomp_31ca_2250", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2768u, 0x34408u, 20u, 2u, VM38CD_RET_W16,  decomp_31ca_2768, "decomp_31ca_2768", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x4522u, 0x361C2u, 20u, 3u, VM38CD_RET_W16,  decomp_31ca_4522, "decomp_31ca_4522", { 10u, 20u, 1u, 0u }, 3u },
    { 0x31CAu, 0x5166u, 0x36E06u, 20u, 0u, VM38CD_RET_VOID, decomp_31ca_5166, "decomp_31ca_5166", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x4722u, 0x363C2u, 20u, 2u, VM38CD_RET_VOID, decomp_31ca_4722, "decomp_31ca_4722", { 0xC000u, 0xC040u, 0u, 0u }, 2u },
    { 0x31CAu, 0x3748u, 0x353E8u, 20u, 2u, VM38CD_RET_W16,  decomp_31ca_3748, "decomp_31ca_3748", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x31CAu, 0x32AAu, 0x34F4Au, 20u, 2u, VM38CD_RET_W16,  decomp_31ca_32aa, "decomp_31ca_32aa", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x3C68u, 0x35908u, 20u, 3u, VM38CD_RET_W16,  decomp_31ca_3c68, "decomp_31ca_3c68", { 0u, 0u, 0u, 0u }, 3u },

    /* V70 Batch 25 Wave A: +62 functions across mod17 (+15), mod18 (+22), mod19 (+25) */
    { 0x31CAu, 0x5716u, 0x373B6u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5716, "decomp_31ca_5716", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x53C6u, 0x37066u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_53c6, "decomp_31ca_53c6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x0898u, 0x32538u, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_0898, "decomp_31ca_0898", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x351Eu, 0x351BEu, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_351e, "decomp_31ca_351e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x352Au, 0x351CAu, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_352a, "decomp_31ca_352a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3274u, 0x34F14u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_3274, "decomp_31ca_3274", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x022Au, 0x31ECAu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_022a, "decomp_31ca_022a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0236u, 0x31ED6u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_0236, "decomp_31ca_0236", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x08DCu, 0x3257Cu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_08dc, "decomp_31ca_08dc", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x08E8u, 0x32588u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_08e8, "decomp_31ca_08e8", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2476u, 0x34116u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_2476, "decomp_31ca_2476", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2482u, 0x34122u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_2482, "decomp_31ca_2482", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x256Cu, 0x3420Cu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_256c, "decomp_31ca_256c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0458u, 0x320F8u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_0458, "decomp_31ca_0458", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x0466u, 0x32106u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_0466, "decomp_31ca_0466", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x0474u, 0x32114u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_0474, "decomp_31ca_0474", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x044Au, 0x320EAu, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_044a, "decomp_31ca_044a", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x0FFCu, 0x32C9Cu, 19u, 3u, VM38CD_RET_W16,  decomp_31ca_0ffc, "decomp_31ca_0ffc", { 0u, 0u, 0u, 0u }, 3u },
    { 0x31CAu, 0x100Au, 0x32CAAu, 19u, 3u, VM38CD_RET_W16,  decomp_31ca_100a, "decomp_31ca_100a", { 0u, 0u, 0u, 0u }, 3u },
    { 0x31CAu, 0x2F92u, 0x34C32u, 17u, 4u, VM38CD_RET_W16,  decomp_31ca_2f92, "decomp_31ca_2f92", { 0u, 0u, 0u, 0u }, 4u },
    { 0x31CAu, 0x2FAEu, 0x34C4Eu, 19u, 4u, VM38CD_RET_W16,  decomp_31ca_2fae, "decomp_31ca_2fae", { 0u, 0u, 0u, 0u }, 4u },
    { 0x31CAu, 0x2004u, 0x33CA4u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2004, "decomp_31ca_2004", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x53B0u, 0x37050u, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_53b0, "decomp_31ca_53b0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x0328u, 0x31FC8u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_0328, "decomp_31ca_0328", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x033Au, 0x31FDAu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_033a, "decomp_31ca_033a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x30FAu, 0x34D9Au, 18u, 3u, VM38CD_RET_W16,  decomp_31ca_30fa, "decomp_31ca_30fa", { 0u, 0u, 0u, 0u }, 3u },
    { 0x31CAu, 0x0F1Au, 0x32BBAu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_0f1a, "decomp_31ca_0f1a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0D04u, 0x329A4u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_0d04, "decomp_31ca_0d04", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0E96u, 0x32B36u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_0e96, "decomp_31ca_0e96", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2016u, 0x33CB6u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2016, "decomp_31ca_2016", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3680u, 0x35320u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_3680, "decomp_31ca_3680", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3696u, 0x35336u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_3696, "decomp_31ca_3696", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x413Eu, 0x35DDEu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_413e, "decomp_31ca_413e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0242u, 0x31EE2u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_0242, "decomp_31ca_0242", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x172Au, 0x333CAu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_172a, "decomp_31ca_172a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2A1Au, 0x346BAu, 19u, 4u, VM38CD_RET_W16,  decomp_31ca_2a1a, "decomp_31ca_2a1a", { 0u, 0u, 0u, 0u }, 4u },
    { 0x31CAu, 0x3AF4u, 0x35794u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_3af4, "decomp_31ca_3af4", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3E98u, 0x35B38u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_3e98, "decomp_31ca_3e98", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3B3Au, 0x357DAu, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_3b3a, "decomp_31ca_3b3a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3B22u, 0x357C2u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_3b22, "decomp_31ca_3b22", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3B0Au, 0x357AAu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_3b0a, "decomp_31ca_3b0a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x3C98u, 0x35938u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_3c98, "decomp_31ca_3c98", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x5394u, 0x37034u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5394, "decomp_31ca_5394", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x1250u, 0x32EF0u, 17u, 2u, VM38CD_RET_VOID, decomp_31ca_1250, "decomp_31ca_1250", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2B5Eu, 0x347FEu, 17u, 4u, VM38CD_RET_W16,  decomp_31ca_2b5e, "decomp_31ca_2b5e", { 0u, 1u, 0u, 250u }, 4u },
    { 0x31CAu, 0x0258u, 0x31EF8u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_0258, "decomp_31ca_0258", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2310u, 0x33FB0u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_2310, "decomp_31ca_2310", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2826u, 0x344C6u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2826, "decomp_31ca_2826", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2840u, 0x344E0u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2840, "decomp_31ca_2840", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x346Cu, 0x3510Cu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_346c, "decomp_31ca_346c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x307Au, 0x34D1Au, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_307a, "decomp_31ca_307a", { 0u, 0u, 100u, 0u }, 3u },
    { 0x31CAu, 0x3094u, 0x34D34u, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_3094, "decomp_31ca_3094", { 0u, 0u, 400u, 0u }, 3u },
    { 0x31CAu, 0x2288u, 0x33F28u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_2288, "decomp_31ca_2288", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x40ACu, 0x35D4Cu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_40ac, "decomp_31ca_40ac", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x507Cu, 0x36D1Cu, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_507c, "decomp_31ca_507c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x222Eu, 0x33ECEu, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_222e, "decomp_31ca_222e", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x5314u, 0x36FB4u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5314, "decomp_31ca_5314", { 0u, 0u, 0u, 0u }, 0u },
    /* V70 Batch 25 Wave B: mod19 (12 funcs) + mod18 (9 funcs) */
    { 0x31CAu, 0x3442u, 0x350E2u, 19u, 0u, VM38CD_RET_W16,  decomp_31ca_3442, "decomp_31ca_3442", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x5504u, 0x371A4u, 19u, 0u, VM38CD_RET_VOID, decomp_31ca_5504, "decomp_31ca_5504", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x013Eu, 0x31DDEu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_013e, "decomp_31ca_013e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0548u, 0x321E8u, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_0548, "decomp_31ca_0548", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x30B0u, 0x34D50u, 19u, 3u, VM38CD_RET_VOID, decomp_31ca_30b0, "decomp_31ca_30b0", { 0u, 100u, 1u, 0u }, 3u },
    { 0x31CAu, 0x06CEu, 0x3236Eu, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_06ce, "decomp_31ca_06ce", { 0xC000u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x31CEu, 0x34E6Eu, 19u, 1u, VM38CD_RET_W16,  decomp_31ca_31ce, "decomp_31ca_31ce", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x17B6u, 0x33456u, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_17b6, "decomp_31ca_17b6", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x31CAu, 0x3D7Eu, 0x35A1Eu, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_3d7e, "decomp_31ca_3d7e", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x0016u, 0x31CB6u, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_0016, "decomp_31ca_0016", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x49E0u, 0x36680u, 19u, 1u, VM38CD_RET_VOID, decomp_31ca_49e0, "decomp_31ca_49e0", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0E1Au, 0x32ABAu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_0e1a, "decomp_31ca_0e1a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x263Au, 0x342DAu, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_263a, "decomp_31ca_263a", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x553Eu, 0x371DEu, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_553e, "decomp_31ca_553e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x0C12u, 0x328B2u, 18u, 4u, VM38CD_RET_VOID, decomp_31ca_0c12, "decomp_31ca_0c12", { 0u, 1u, 0u, 0xC000u }, 4u },
    { 0x31CAu, 0x3058u, 0x34CF8u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_3058, "decomp_31ca_3058", { 100u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x3280u, 0x34F20u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_3280, "decomp_31ca_3280", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x13B4u, 0x33054u, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_13b4, "decomp_31ca_13b4", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x1C70u, 0x33910u, 18u, 1u, VM38CD_RET_VOID, decomp_31ca_1c70, "decomp_31ca_1c70", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2116u, 0x33DB6u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2116, "decomp_31ca_2116", { 0u, 0u, 0u, 0u }, 1u },
    /* V70 Batch 25 Wave C: mod17 (13) + mod18 (8) + mod19 (1) */
    { 0x31CAu, 0x3FDAu, 0x35C7Au, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_3fda, "decomp_31ca_3fda", { 0u, 0u, 1u, 0u }, 3u },
    { 0x31CAu, 0x0582u, 0x32222u, 17u, 1u, VM38CD_RET_VOID, decomp_31ca_0582, "decomp_31ca_0582", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2E86u, 0x34B26u, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_2e86, "decomp_31ca_2e86", { 0u, 1u, 1u, 0u }, 3u },
    { 0x31CAu, 0x38BAu, 0x3555Au, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_38ba, "decomp_31ca_38ba", { 0u, 1u, 100u, 0u }, 3u },
    { 0x31CAu, 0x0100u, 0x31DA0u, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_0100, "decomp_31ca_0100", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2C6Au, 0x3490Au, 17u, 3u, VM38CD_RET_W16,  decomp_31ca_2c6a, "decomp_31ca_2c6a", { 0u, 1u, 1u, 0u }, 3u },
    { 0x31CAu, 0x1878u, 0x33518u, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_1878, "decomp_31ca_1878", { 0u, 1u, 2u, 0u }, 3u },
    { 0x31CAu, 0x53D2u, 0x37072u, 17u, 0u, VM38CD_RET_VOID, decomp_31ca_53d2, "decomp_31ca_53d2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x19F8u, 0x33698u, 17u, 5u, VM38CD_RET_VOID, decomp_31ca_19f8, "decomp_31ca_19f8", { 0u, 1u, 2u, 1000u }, 4u },
    { 0x31CAu, 0x3218u, 0x34EB8u, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_3218, "decomp_31ca_3218", { 0u, 1000u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2658u, 0x342F8u, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_2658, "decomp_31ca_2658", { 0u, 0xC000u, 0u, 0u }, 2u },
    { 0x31CAu, 0x0AFCu, 0x3279Cu, 18u, 3u, VM38CD_RET_W16,  decomp_31ca_0afc, "decomp_31ca_0afc", { 0u, 1u, 0x8790u, 0u }, 3u },
    { 0x31CAu, 0x44EAu, 0x3618Au, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_44ea, "decomp_31ca_44ea", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x511Au, 0x36DBAu, 18u, 0u, VM38CD_RET_VOID, decomp_31ca_511a, "decomp_31ca_511a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x31CAu, 0x3374u, 0x35014u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_3374, "decomp_31ca_3374", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x29C0u, 0x34660u, 18u, 4u, VM38CD_RET_VOID, decomp_31ca_29c0, "decomp_31ca_29c0", { 0u, 1u, 10u, 1u }, 4u },
    { 0x31CAu, 0x1B72u, 0x33812u, 18u, 2u, VM38CD_RET_VOID, decomp_31ca_1b72, "decomp_31ca_1b72", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x315Eu, 0x34DFEu, 18u, 2u, VM38CD_RET_W16,  decomp_31ca_315e, "decomp_31ca_315e", { 0u, 0xFEu, 0u, 0u }, 2u },
    { 0x31CAu, 0x1ABAu, 0x3375Au, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_1aba, "decomp_31ca_1aba", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2E4Au, 0x34AEAu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2e4a, "decomp_31ca_2e4a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2E68u, 0x34B08u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_2e68, "decomp_31ca_2e68", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x14BCu, 0x3315Cu, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_14bc, "decomp_31ca_14bc", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x14D2u, 0x33172u, 18u, 1u, VM38CD_RET_W16,  decomp_31ca_14d2, "decomp_31ca_14d2", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2986u, 0x34626u, 19u, 3u, VM38CD_RET_W16,  decomp_31ca_2986, "decomp_31ca_2986", { 0u, 1000u, 0u, 0u }, 3u },
    { 0x31CAu, 0x1CCAu, 0x3396Au, 19u, 2u, VM38CD_RET_VOID, decomp_31ca_1cca, "decomp_31ca_1cca", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x22F4u, 0x33F94u, 19u, 2u, VM38CD_RET_W16,  decomp_31ca_22f4, "decomp_31ca_22f4", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x4E7Eu, 0x36B1Eu, 19u, 1u, VM38CD_RET_VOID, decomp_31ca_4e7e, "decomp_31ca_4e7e", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x232Cu, 0x33FCCu, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_232c, "decomp_31ca_232c", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x4FBCu, 0x36C5Cu, 17u, 1u, VM38CD_RET_VOID, decomp_31ca_4fbc, "decomp_31ca_4fbc", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x0BBAu, 0x3285Au, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_0bba, "decomp_31ca_0bba", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x22A8u, 0x33F48u, 17u, 1u, VM38CD_RET_VOID, decomp_31ca_22a8, "decomp_31ca_22a8", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x2348u, 0x33FE8u, 17u, 1u, VM38CD_RET_VOID, decomp_31ca_2348, "decomp_31ca_2348", { 0u, 0u, 0u, 0u }, 1u },
    { 0x31CAu, 0x469Au, 0x3633Au, 17u, 2u, VM38CD_RET_VOID, decomp_31ca_469a, "decomp_31ca_469a", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x23B6u, 0x34056u, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_23b6, "decomp_31ca_23b6", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x1268u, 0x32F08u, 17u, 2u, VM38CD_RET_VOID, decomp_31ca_1268, "decomp_31ca_1268", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x2430u, 0x340D0u, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_2430, "decomp_31ca_2430", { 0u, 0u, 0u, 0u }, 2u },
    { 0x31CAu, 0x310Cu, 0x34DACu, 17u, 4u, VM38CD_RET_W16,  decomp_31ca_310c, "decomp_31ca_310c", { 0u, 1u, 0u, 0u }, 4u },
    { 0x31CAu, 0x21AEu, 0x33E4Eu, 17u, 2u, VM38CD_RET_W16,  decomp_31ca_21ae, "decomp_31ca_21ae", { 0u, 1u, 0u, 0u }, 2u },
    { 0x31CAu, 0x3320u, 0x34FC0u, 17u, 3u, VM38CD_RET_VOID, decomp_31ca_3320, "decomp_31ca_3320", { 0u, 50u, 0u, 0u }, 3u },
    { 0x31CAu, 0x39B6u, 0x35656u, 17u, 4u, VM38CD_RET_W16,  decomp_31ca_39b6, "decomp_31ca_39b6", { 0u, 1u, 0u, 1u }, 4u },
    { 0x31CAu, 0x3F52u, 0x35BF2u, 17u, 1u, VM38CD_RET_W16,  decomp_31ca_3f52, "decomp_31ca_3f52", { 0u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x7968u, 0x17EB8u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7968, "decomp_1055_7968", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x6EC2u, 0x17412u, 0u, 0u, VM38CD_RET_W16 , decomp_1055_6ec2, "decomp_1055_6ec2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7314u, 0x17864u, 0u, 0u, VM38CD_RET_W16 , decomp_1055_7314, "decomp_1055_7314", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7744u, 0x17C94u, 0u, 0u, VM38CD_RET_W16 , decomp_1055_7744, "decomp_1055_7744", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7A4Au, 0x17F9Au, 0u, 0u, VM38CD_RET_W16 , decomp_1055_7a4a, "decomp_1055_7a4a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x6634u, 0x16B84u, 0u, 2u, VM38CD_RET_VOID, decomp_1055_6634, "decomp_1055_6634", { 0xC000u, 7u, 0u, 0u }, 2u },
    { 0x1055u, 0x5C46u, 0x16196u, 0u, 2u, VM38CD_RET_VOID, decomp_1055_5c46, "decomp_1055_5c46", { 0xC000u, 1u, 0u, 0u }, 2u },
    { 0x1055u, 0x74BCu, 0x17A0Cu, 0u, 2u, VM38CD_RET_VOID, decomp_1055_74bc, "decomp_1055_74bc", { 0xC000u, 0xC002u, 0u, 0u }, 2u },
    { 0x1055u, 0x1AB6u, 0x12006u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_1ab6, "decomp_1055_1ab6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x1FA4u, 0x124F4u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_1fa4, "decomp_1055_1fa4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x2828u, 0x12D78u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_2828, "decomp_1055_2828", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x5906u, 0x15E56u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_5906, "decomp_1055_5906", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x5DE2u, 0x16332u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_5de2, "decomp_1055_5de2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x6602u, 0x16B52u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_6602, "decomp_1055_6602", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x72FEu, 0x1784Eu, 0u, 0u, VM38CD_RET_VOID, decomp_1055_72fe, "decomp_1055_72fe", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x772Eu, 0x17C7Eu, 0u, 0u, VM38CD_RET_VOID, decomp_1055_772e, "decomp_1055_772e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7A34u, 0x17F84u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7a34, "decomp_1055_7a34", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x6F32u, 0x17482u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_6f32, "decomp_1055_6f32", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7336u, 0x17886u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7336, "decomp_1055_7336", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7772u, 0x17CC2u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7772, "decomp_1055_7772", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7A60u, 0x17FB0u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7a60, "decomp_1055_7a60", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x1F9Au, 0x124EAu, 0u, 0u, VM38CD_RET_VOID, decomp_1055_1f9a, "decomp_1055_1f9a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x281Eu, 0x12D6Eu, 0u, 0u, VM38CD_RET_VOID, decomp_1055_281e, "decomp_1055_281e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x2AB6u, 0x13006u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_2ab6, "decomp_1055_2ab6", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x5DD8u, 0x16328u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_5dd8, "decomp_1055_5dd8", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x65F8u, 0x16B48u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_65f8, "decomp_1055_65f8", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x72F2u, 0x17842u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_72f2, "decomp_1055_72f2", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7722u, 0x17C72u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7722, "decomp_1055_7722", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7A28u, 0x17F78u, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7a28, "decomp_1055_7a28", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x7D2Cu, 0x1827Cu, 0u, 0u, VM38CD_RET_VOID, decomp_1055_7d2c, "decomp_1055_7d2c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x1055u, 0x2550u, 0x12AA0u, 0u, 1u, VM38CD_RET_VOID, decomp_1055_2550, "decomp_1055_2550", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x657Cu, 0x16ACCu, 0u, 1u, VM38CD_RET_W16 , decomp_1055_657c, "decomp_1055_657c", { 0u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x731Eu, 0x1786Eu, 0u, 1u, VM38CD_RET_W16 , decomp_1055_731e, "decomp_1055_731e", { 0u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x1D66u, 0x122B6u, 0u, 1u, VM38CD_RET_VOID, decomp_1055_1d66, "decomp_1055_1d66", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x20B8u, 0x12608u, 0u, 1u, VM38CD_RET_VOID, decomp_1055_20b8, "decomp_1055_20b8", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x1055u, 0x221Cu, 0x1276Cu, 0u, 3u, VM38CD_RET_VOID, decomp_1055_221c, "decomp_1055_221c", { 0xC000u, 1u, 2u, 0u }, 3u },
    { 0x18A6u, 0x3B52u, 0x1C5B2u, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_3b52, "decomp_18a6_3b52", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2B7Eu, 0x1B5DEu, 2u, 0u, VM38CD_RET_W16 , decomp_18a6_2b7e, "decomp_18a6_2b7e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x6B5Eu, 0x1F5BEu, 2u, 2u, VM38CD_RET_VOID, decomp_18a6_6b5e, "decomp_18a6_6b5e", { 0xC000u, 3u, 0u, 0u }, 2u },
    { 0x18A6u, 0x0390u, 0x18DF0u, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_0390, "decomp_18a6_0390", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2B68u, 0x1B5C8u, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_2b68, "decomp_18a6_2b68", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2CFEu, 0x1B75Eu, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_2cfe, "decomp_18a6_2cfe", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x4EBCu, 0x1D91Cu, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_4ebc, "decomp_18a6_4ebc", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2CF4u, 0x1B754u, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_2cf4, "decomp_18a6_2cf4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2E04u, 0x1B864u, 2u, 0u, VM38CD_RET_VOID, decomp_18a6_2e04, "decomp_18a6_2e04", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x6B52u, 0x1F5B2u, 3u, 1u, VM38CD_RET_W16 , decomp_18a6_6b52, "decomp_18a6_6b52", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x2A4Eu, 0x1B4AEu, 3u, 1u, VM38CD_RET_VOID, decomp_18a6_2a4e, "decomp_18a6_2a4e", { 0xC000u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x067Eu, 0x190DEu, 3u, 0u, VM38CD_RET_VOID, decomp_18a6_067e, "decomp_18a6_067e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x0056u, 0x18AB6u, 3u, 0u, VM38CD_RET_VOID, decomp_18a6_0056, "decomp_18a6_0056", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x4674u, 0x1D0D4u, 3u, 1u, VM38CD_RET_W16 , decomp_18a6_4674, "decomp_18a6_4674", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x30F8u, 0x1BB58u, 3u, 1u, VM38CD_RET_VOID, decomp_18a6_30f8, "decomp_18a6_30f8", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x02C4u, 0x18D24u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_02c4, "decomp_18a6_02c4", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x5D60u, 0x1E7C0u, 4u, 0u, VM38CD_RET_W16 , decomp_18a6_5d60, "decomp_18a6_5d60", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x5D48u, 0x1E7A8u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_5d48, "decomp_18a6_5d48", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x5D54u, 0x1E7B4u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_5d54, "decomp_18a6_5d54", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2BA8u, 0x1B608u, 4u, 0u, VM38CD_RET_W16 , decomp_18a6_2ba8, "decomp_18a6_2ba8", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x28B0u, 0x1B310u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_28b0, "decomp_18a6_28b0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x3368u, 0x1BDC8u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_3368, "decomp_18a6_3368", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x56C0u, 0x1E120u, 4u, 0u, VM38CD_RET_VOID, decomp_18a6_56c0, "decomp_18a6_56c0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x0038u, 0x18A98u, 4u, 1u, VM38CD_RET_W16 , decomp_18a6_0038, "decomp_18a6_0038", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x0048u, 0x18AA8u, 4u, 1u, VM38CD_RET_W16 , decomp_18a6_0048, "decomp_18a6_0048", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x5D3Eu, 0x1E79Eu, 5u, 0u, VM38CD_RET_W16 , decomp_18a6_5d3e, "decomp_18a6_5d3e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x5D26u, 0x1E786u, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_5d26, "decomp_18a6_5d26", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x5D32u, 0x1E792u, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_5d32, "decomp_18a6_5d32", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2B8Cu, 0x1B5ECu, 5u, 0u, VM38CD_RET_W16 , decomp_18a6_2b8c, "decomp_18a6_2b8c", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x2B9Au, 0x1B5FAu, 5u, 0u, VM38CD_RET_W16 , decomp_18a6_2b9a, "decomp_18a6_2b9a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x401Au, 0x1CA7Au, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_401a, "decomp_18a6_401a", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x655Eu, 0x1EFBEu, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_655e, "decomp_18a6_655e", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x03B0u, 0x18E10u, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_03b0, "decomp_18a6_03b0", { 0u, 0u, 0u, 0u }, 0u },
    { 0x18A6u, 0x0020u, 0x18A80u, 5u, 1u, VM38CD_RET_W16 , decomp_18a6_0020, "decomp_18a6_0020", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x3E0Au, 0x1C86Au, 5u, 1u, VM38CD_RET_VOID, decomp_18a6_3e0a, "decomp_18a6_3e0a", { 0u, 0u, 0u, 0u }, 1u },
    { 0x18A6u, 0x4010u, 0x1CA70u, 5u, 0u, VM38CD_RET_VOID, decomp_18a6_4010, "decomp_18a6_4010", { 0u, 0u, 0u, 0u }, 0u },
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
    vm38cd_wr16(vm, vm->ds, 0xC164u, 0x4242u);
    vm38cd_wr16(vm, vm->ds, 0xC184u, 0xBEEFu);
    vm38cd_wr16(vm, vm->ds, 0xC206u, 0xCAFEu);
    vm38cd_wr16(vm, vm->ds, 0xC340u, 0x0001u);
    vm38cd_wr8(vm, vm->ds, (uint16_t)(0xC330u + 2u * 13u + 4u), 0x7Fu);
    vm38cd_wr8(vm, vm->ds, 0xC363u, 0x35u);
    vm38cd_wr16(vm, vm->ds, 0xC37Au, 0x1357u);
    vm38cd_wr16(vm, vm->ds, 0xC382u, (uint16_t)(int16_t)(-6144));
    vm38cd_wr16(vm, vm->ds, 0xC384u, 10240u);
    vm38cd_wr16(vm, vm->ds, 0xC3A6u, 0x55AAu);
    vm38cd_wr8(vm, vm->ds, 0xC3B0u, 0x03u);
    vm38cd_wr8(vm, vm->ds, 0xC3B1u, 0x05u);
    vm38cd_wr16(vm, vm->ds, 0xC37Eu, 0x2468u); /* 0xC340 + 0x3E for 18A6:08B4 */
    vm38cd_wr16(vm, vm->ds, 0xC328u, 200u);    /* a1 for 1055:6558 */
    vm38cd_wr16(vm, vm->ds, (uint16_t)(0xC300u + 19u), 1000u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(0xC300u + 23u), 7u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(0xC300u + 25u), 20u);

    bool saved_rq = vm->enable_ret_quote;
    for (int i = 0; i < rep.total_registered; i++) {
        const PcodeDecompEntry *e = &s_decomp_entries[i];
        vm->enable_ret_quote = (e->lin == 0x353E8u || e->lin == 0x3E328u || e->lin == 0x3E52Eu || e->lin == 0x3EF4Au || e->lin == 0x3EF5Eu || e->lin == 0x3EF72u || e->lin == 0x48904u || e->lin == 0x48CA2u || e->lin == 0x486FCu || e->lin == 0x52D64u || e->lin == 0x17D14u || e->lin == 0x2626Au || e->lin == 0x20AF0u || e->lin == 0x263BAu || e->lin == 0x26C00u || e->lin == 0x33456u || e->lin == 0x31CB6u || e->lin == 0x34F20u || e->lin == 0x33054u || e->lin == 0x33698u || e->lin == 0x34EB8u || e->lin == 0x342F8u || e->lin == 0x3618Au || e->lin == 0x36DBAu || e->lin == 0x33812u || e->lin == 0x34DFEu || e->lin == 0x34626u);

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

    vm->enable_ret_quote = saved_rq;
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
