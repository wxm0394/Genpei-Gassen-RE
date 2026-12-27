/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod09 (57 functions) */
#include "../pcode_decomp_internal.h"

/* 67) 2078:02C2 (0x20A42, Mod 9, 4 insns) — *(u32*)DS:(arg0+0x44) = arg1_lo | (arg2_hi<<16) (V50) */
Vm38cdStatus decomp_2078_02c2(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_2078_58b2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_2078_54f0(vm, NULL, 0u, out_ret, NULL);
}

/* 333..340) mod09_seg2078 (+8 -> 10/96) */
Vm38cdStatus decomp_2078_63ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2661Cu, out_ret); }

Vm38cdStatus decomp_2078_6dae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x274A2u, out_ret); }

Vm38cdStatus decomp_2078_7882(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x27B92u, out_ret); }

Vm38cdStatus decomp_2078_1a3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x91EEu, out_ret); }

Vm38cdStatus decomp_2078_58bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9244u, out_ret); }

Vm38cdStatus decomp_2078_63f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x925Au, out_ret); }

Vm38cdStatus decomp_2078_6d22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x926Au, out_ret); }

Vm38cdStatus decomp_2078_6db8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9274u, out_ret); }

/* 560) 2078:59BA (0x2613A, Mod 9, 8 insns): unit tile is not a castle */
Vm38cdStatus decomp_2078_59ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_182c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_6300(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_71d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_735c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_76f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_49e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_5824(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_6f40(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_6fb6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_7652(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_74ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 580) 2078:4854 (0x24FD4, Mod 9, 4 insns): call 2078:4812(a0, 19) */
Vm38cdStatus decomp_2078_4854(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[2] = { (nargs > 0) ? args[0] : 0u, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x480Eu, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 586) 2078:4844 (0x24FC4, Mod 9, 5 insns): 2078:4812(28FD:3CF6(a0), 18) */
Vm38cdStatus decomp_2078_4844(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_4862(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 592) 2078:1530 (0x21CB0, Mod 9, 6 insns): 2078:1514(a0, a1, a2, 1) */
Vm38cdStatus decomp_2078_1530(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 594) 2078:76E8 (0x27E68, Mod 9, 6 insns): if 2078:7656(u) -> 2078:7684(u) */
Vm38cdStatus decomp_2078_76e8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 606) 2078:786A (0x27FEA, Mod 9, 12 insns): AI unit event chain #1 (76FC/7720 or 77A2/77F0) */
Vm38cdStatus decomp_2078_786a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 609) 2078:44B0 (0x24C30, Mod 9, 14 insns): loop 81 active units -> 2078:441C(i) */
Vm38cdStatus decomp_2078_44b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 613) 2078:6704 (0x26E84, Mod 9, 28 insns): rumor success effect (morale drop + xp + dip -10) */
Vm38cdStatus decomp_2078_6704(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 616) 2078:7456 (0x27BD6, Mod 9, 41 insns): plague/disaster event on unit (3B1A:5A38) */
Vm38cdStatus decomp_2078_7456(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_2078_05c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 628) 2078:4550 (0x24CD0, Mod 9, 22 insns): monthly supply consumption across 81 active units */
Vm38cdStatus decomp_2078_4550(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 632) 2078:4966 (0x250E6, Mod 9, 28 insns): select officer from unit */
Vm38cdStatus decomp_2078_4966(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 634) 2078:679E (0x26F1E, Mod 9, 32 insns): rumor espionage command */
Vm38cdStatus decomp_2078_679e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 645) 2078:6D38 (0x274B8, Mod 9, 10 insns): is unit a0 standing on a castle tile? */
Vm38cdStatus decomp_2078_6d38(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_4a58(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_4a70(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_70c8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* 663) 2078:15B6 (0x21D36, Mod 9, 43 insns): select strongest clan in DS:1A30[0..15] */

/* 664) 2078:1A54 (0x221D4, Mod 9, 56 insns): classify castle AI control mode (0..5) */
Vm38cdStatus decomp_2078_1a54(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_6a22(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_77ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

/* #676: mod09 2078:4954 (0x250D4) — load message and dispatch to 2078:4916 */
Vm38cdStatus decomp_2078_4954(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_10a2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_02d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_48ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_5c3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_2078_6480(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_3b1a_303e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 204u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 204u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 6; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x44BCu, _ca, 6u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_5e28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (6));
    stk[sp++] = (uint16_t)((int)vm->bp + (10));
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x934Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { st = call_sub(vm, 0x1055u, 0x7849u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0A4Fu;
    stk[sp++] = 0xDD8Bu;
    stk[sp++] = 0x8054u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xF2C6u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = 0x0067u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5E91;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
L_5E62: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_5E70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_5E76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_5E7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5E87u; } goto L_5E76; }
L_5E87: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5EAF;
L_5E91: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5E95u; } goto L_5E62; }
L_5E95: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5E9Eu; } goto L_5E70; }
L_5E9E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5EA1u; } goto L_5E70; }
L_5EA1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5EAAu; } goto L_5E7E; }
L_5EAA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5EADu; } goto L_5E70; }
L_5EAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5EAFu; } goto L_5EA1; }
L_5EAF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 28u), _v); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)), _w); }
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2110u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x9217u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5ECC;
    goto L_5F0F;
L_5ECC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x18A6u, 0x6850u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_h << 16) | _lo); }
L_5EDA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm->sp = (uint16_t)(vm->sp - 4u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5EE4;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5EE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x26E8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm->sp = (uint16_t)(vm->sp - 4u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x31B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5EFCu; } goto L_5EDA; }
L_5EFC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-40));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E06u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5F0F;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { st = call_sub(vm, 0x1055u, 0x61E8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5F0F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x55FCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-182)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5F4C;
    stk[sp++] = 0x8C03u;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDD60u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x5854u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5F7E;
L_5F27: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5F7E;
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x335Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { st = call_sub(vm, 0x3B1Au, 0x31A0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xDD8Bu;
    { st = call_sub(vm, 0x28FDu, 0x08DCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5F7E;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
L_5F4A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5F4C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) sp--;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_5F52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = 0xDD8Bu;
    { st = call_sub(vm, 0x3B1Au, 0x3650u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5F5D;
    goto L_5F52;
L_5F5D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5F63u; } goto L_5F4A; }
L_5F63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5F65u; } goto L_5F27; }
L_5F65: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5F71;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
L_5F6A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    stk[sp++] = 0x0001u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_5F7F;
L_5F71: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5F7Du; } goto L_5F6A; }
L_5F7D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5F7F;
L_5F7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_5F7F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-498)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8175u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xDD8Bu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 43u);
L_5F97: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5F9E;
    goto L_5FA3;
L_5F9E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
L_5FA3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 45u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5FA9u; } goto L_5F97; }
L_5FA9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x55FCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1731u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_60A0; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_5FCA; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (5)), _w); }
L_5FCA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 19u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 21u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 23u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = (uint32_t)(int32_t)(int16_t)_w; stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = (uint32_t)(int32_t)(int16_t)_w; stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_ah << 16) | _al) * (int32_t)(((uint32_t)_bh << 16) | _bl)); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = (uint32_t)(int32_t)(int16_t)_w; stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _l2 = ((uint32_t)_bh << 16) | _bl; if (_l2 == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_ah << 16) | _al) / (int32_t)_l2); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 25u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x006Bu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    stk[sp++] = 0x006Fu;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5FFC;
    goto L_606C;
L_5FFC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 27u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6008u; } goto L_5FFC; }
L_6008: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 31u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 43u);
L_6014: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) sp--;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 45u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x601Eu; } goto L_6014; }
L_601E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
L_6020: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_6028: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6034u; } goto L_6028; }
L_6034: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_6036: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_6040: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0005u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6049u; } goto L_6020; }
L_6049: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x604Eu; } goto L_6036; }
L_604E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6054u; } goto L_6040; }
L_6054: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_6058: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6066u; } goto L_6058; }
L_6066: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) sp--;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_606C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)), _w); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-158)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7E53u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x0006u;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-928));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_6095; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) sp--;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6095: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1FE9u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8C03u, _w); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6100; }
L_60A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 19u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 21u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_60C1; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) sp--;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_60C1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xFC08u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0002u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { st = call_sub(vm, 0x18A6u, 0x7E18u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_o + 4u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), ((uint32_t)_h << 16) | _lo); }
L_60D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
L_60DB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0xDD8Bu;
    { st = call_sub(vm, 0x3B1Au, 0x3650u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_611F;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x18A6u, 0x6850u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_o + 4u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_60FB; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    goto L_610B;
L_60FB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
L_60FC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 19u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_6100: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 21u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5E87u: goto L_5E87; case 0x5E95u: goto L_5E95; case 0x5E9Eu: goto L_5E9E; case 0x5EA1u: goto L_5EA1; case 0x5EAAu: goto L_5EAA; case 0x5EADu: goto L_5EAD; case 0x5EAFu: goto L_5EAF; case 0x5EFCu: goto L_5EFC; case 0x5F63u: goto L_5F63; case 0x5F65u: goto L_5F65; case 0x5F7Du: goto L_5F7D; case 0x5FA9u: goto L_5FA9; case 0x6008u: goto L_6008; case 0x601Eu: goto L_601E; case 0x6034u: goto L_6034; case 0x6049u: goto L_6049; case 0x604Eu: goto L_604E; case 0x6054u: goto L_6054; case 0x6066u: goto L_6066; case 0x610Au: goto L_610A; case 0x610Eu: goto L_610E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_610B; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x610Au; } goto L_60FC; }
L_610A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
L_610B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x610Eu; } goto L_60D5; }
L_610E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_611D; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD8Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 0xDD8Bu;
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_611D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_60DB;
L_611F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(_o + 4u), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x38B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), _w); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_1d52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_1D5A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_1D6B; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_1D5A;
L_1D6B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1E40u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9212u, _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2484u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9222u, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x73AEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_59cc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 242u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 242u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { st = call_sub_ostk(vm, 0x43B3u, 0x463Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1C62u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_59E2; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { st = call_sub_ostk(vm, 0x43B3u, 0x465Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    goto L_59F0;
L_59E2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x2554u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0002u;
    { st = call_sub_ostk(vm, 0x1055u, 0x22FEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4654u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { st = call_sub_ostk(vm, 0x43B3u, 0x465Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
L_59F0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod09 2078:1ACA (0x2224A) insns=98 */

Vm38cdStatus decomp_2078_1aca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 150u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 150u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0F72u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x63C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1ADC;
    goto L_1AFE;
L_1ADC: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x03E8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a < (int16_t)_b); } if (_t) goto L_1AF9; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2774u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x03E8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1AEF; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_1AEF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1AF9;
    stk[sp++] = 0x001Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B00;
L_1AF9: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2BFEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B00;
L_1AFE: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1B0D;
L_1B00: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x18A6u, 0x3D8Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1B15; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2D0Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B0F;
L_1B0D: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1B3C;
L_1B0F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2D7Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_1B58;
L_1B15: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9216u);
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1B22; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2EB8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_1B58;
L_1B22: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2ED6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a < (int16_t)_b); } if (_t) goto L_1B2F; }
    stk[sp++] = 0x0032u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B34;
L_1B2F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x33DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_1B58;
L_1B34: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Du);
    goto L_1B4C;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2A16u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B3D;
L_1B3C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1B42;
L_1B3D: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1B57u: goto L_1B57; default: break; } }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2B84u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B43;
L_1B42: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1B48;
L_1B43: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1B57u: goto L_1B57; default: break; } }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x2A6Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B4B;
L_1B48: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    goto L_1B58;
L_1B4B: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1B57u: goto L_1B57; default: break; } }
L_1B4C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1B57u;
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    vm38cd_wr8(vm, vm->ds, 0x6071u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1B57u: goto L_1B57; default: break; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1B58;
    goto L_1B4B;
L_1B57: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1B58: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod09 2078:1BC6 (0x22346) insns=37 */

Vm38cdStatus decomp_2078_1bc6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91EDu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1BD8;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91EDu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x91EDu, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_1BD8: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0F72u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x63C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1BE5;
    stk[sp++] = 0x0001u;
    goto L_1BFF;
L_1BE5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
L_1BE7: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1BFE; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x434Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)_l; stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub_ostk(vm, _fs, _fo, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } else { stk[sp++] = 0u; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1BFB;
    stk[sp++] = 0x0001u;
    goto L_1BFF;
L_1BFB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_o + 1u)); }
    goto L_1BE7;
L_1BFE: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1BFF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod09 2078:1C62 (0x223E2) insns=56 */

Vm38cdStatus decomp_2078_1c62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 230u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 230u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ECu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1C74;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ECu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x91ECu, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_1C74: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0F72u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x63C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1C81;
    stk[sp++] = 0x0001u;
    goto L_1CB6;
L_1C81: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1C8F; }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1C8F;
    stk[sp++] = 0x0000u;
    goto L_1CB6;
L_1C8F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (3)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_1C95: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1CB5; }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1CA1;
L_1C9E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_o + 1u)); }
    goto L_1C95;
L_1CA1: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x436Eu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)_l; stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub_ostk(vm, _fs, _fo, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } else { stk[sp++] = 0u; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1CB3;
    stk[sp++] = 0x0001u;
    goto L_1CB6;
L_1CB3: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1C9E;
L_1CB5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1CB6: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod09 2078:4E04 (0x25584) insns=30 */

Vm38cdStatus decomp_2078_4e04(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 228u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 228u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0072u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[--sp] : 0u);
L_4E0E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_4E32; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1618u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_l; stk[sp++] = (uint16_t)(_l >> 16); }
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), ((uint32_t)stk[sp-1] << 16) | stk[sp-2]);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x4312u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4E2D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 8u); }
    stk[sp++] = 0x0018u;
    if (sp > 0) { uint16_t _t = stk[sp-1]; stk[sp++] = _t; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x7D66u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x088Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4E2D: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (2))); }
    goto L_4E0E;
L_4E32: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* V88 mod09 2078:0A6C (0x211EC) fidx=49 bx=0x0B6E */
Vm38cdStatus decomp_2078_0a6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 162u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 162u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0;
    stk[sp++] = (uint16_t)(int16_t)(int8_t)vm38cd_rd8(vm, vm->ds, 0x91DEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_0A7E; }
    stk[sp++] = (uint16_t)(int16_t)(int8_t)vm38cd_rd8(vm, vm->ds, 0x91DEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91DEu, (uint8_t)(_w & 0xFFu)); }
L_0A7E:
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xA700u;
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x04BCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x42C0u;
    stk[sp++] = 0x9342u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 6) ? 6 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x42C0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 24), _w); }
    stk[sp++] = 0x3B40u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 32), _w); }
    stk[sp++] = 0x1E00u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 48), _w); }
    stk[sp++] = 0x2C00u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 46), _w); }
    stk[sp++] = 0x3680u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 44), _w); }
    stk[sp++] = 0x3A40u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 42), _w); }
    stk[sp++] = 0x0088u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 30), _w); }
    stk[sp++] = 0xFFF0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 28), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 22), _w); }
L_0AAD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0009u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_0B67; }
    stk[sp++] = 0x5000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 5) ? 5 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0099u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_0AD2; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 32));
    stk[sp++] = 0x41BAu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
L_0AC9:
    stk[sp++] = 0x0180u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 26), _w); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0AD9; case 2: goto L_0AE8; case 3: goto L_0AF1; case 4: goto L_0AFA; case 5: goto L_0B1E; case 6: goto L_0B2C; case 7: goto L_0B3A; case 8: goto L_0B47; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_0AD9;
L_0AD2:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 32));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] - 4);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_0AC9; }
L_0AD9:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 48));
L_0ADA:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0AD9; case 2: goto L_0AE8; case 3: goto L_0AF1; case 4: goto L_0AFA; case 5: goto L_0B1E; case 6: goto L_0B2C; case 7: goto L_0B3A; case 8: goto L_0B47; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0700u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 40), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 46));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 2; goto L_0ADA; }
L_0AE8:
    stk[sp++] = 0x0540u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 38), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 44));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 3; goto L_0ADA; }
L_0AF1:
    stk[sp++] = 0x01E0u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 36), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 42));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 4; goto L_0ADA; }
L_0AFA:
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 34), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 26));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0020u;
    stk[sp++] = 0x0018u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 28));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 30));
L_0B08:
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x00A0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 11) ? 11 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0107u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0AD9; case 2: goto L_0AE8; case 3: goto L_0AF1; case 4: goto L_0AFA; case 5: goto L_0B1E; case 6: goto L_0B2C; case 7: goto L_0B3A; case 8: goto L_0B47; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 40));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0038u;
    stk[sp++] = 0x0040u;
    stk[sp++] = 0x0048u;
    stk[sp++] = 0x0000u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 5; goto L_0B08; }
L_0B1E:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 38));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0030u;
    stk[sp++] = 0x0038u;
    stk[sp++] = 0x0030u;
    stk[sp++] = 0x0040u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 6; goto L_0B08; }
L_0B2C:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 36));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0028u;
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x0058u;
    stk[sp++] = 0x0040u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 7; goto L_0B08; }
L_0B3A:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 34));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0010u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x0090u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 8; goto L_0B08; }
L_0B47:
    stk[sp++] = 0x0008u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x00A0u;
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 8) ? 8 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x56EEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_0B5F; }
    { uint16_t _a = (uint16_t)((int)vm->bp - 30); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov - 8)); }
    { uint16_t _a = (uint16_t)((int)vm->bp - 28); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + 4)); }
L_0B5F:
    stk[sp++] = 0x000Fu;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x05D6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_0B64; }
    goto L_0B67;
L_0B64:
    { uint16_t _a = (uint16_t)((int)vm->bp - 22); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 1u)); }
    goto L_0AAD;
L_0B67:
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x37C4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    (void)cmp_v;
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

