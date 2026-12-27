/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod17 (50 functions) */
#include "../pcode_decomp_internal.h"

/* 74) 31CA:5564 (0x37204, Mod 17, 5 insns) — set screen dims DS:8788=640, DS:878A=400 (V50) */
Vm38cdStatus decomp_31ca_5564(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x8788u, 640u);
    vm38cd_wr16(vm, vm->ds, 0x878Au, 400u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 75) 31CA:43FA (0x3609A, Mod 17, 7 insns) — crect_4arg(&DS:94A8, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_31ca_43fa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94A8u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 76) 31CA:43F0 (0x36090, Mod 17, 2 insns) — forwarder -> 31CA:37EC (V50) */
Vm38cdStatus decomp_31ca_43f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_31ca_37ec(vm, NULL, 0u, out_ret, NULL);
}

Vm38cdStatus decomp_31ca_575c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3701Eu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 229) 31CA:2748 (0x343E8, Mod 17, 6 insns) — 43B3:0886(oid) + 43B3:0A6C(oid) (V57) */
Vm38cdStatus decomp_31ca_2748(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x0A6Cu, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 230) 31CA:2758 (0x343F8, Mod 17, 6 insns) — 43B3:0886(oid) + 43B3:07D8(oid) (V57) */
Vm38cdStatus decomp_31ca_2758(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 231) 31CA:3ACA (0x3576A, Mod 17, 9 insns) — (43B3:07D8(oid) > 43B3:09D0(oid)) ? 1 : 0 (V57) */
Vm38cdStatus decomp_31ca_3aca(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t war = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (war > pol) ? 1u : 0u;
    return VM38CD_OK;
}

/* 232) 31CA:0068 (0x31D08, Mod 17, 13 insns) — turn_castle_gold_to_rice (V43/V57) */
Vm38cdStatus decomp_31ca_0068(Vm38cd *vm, const uint16_t *args,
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

Vm38cdStatus decomp_31ca_0690(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint8_t b = (uint8_t)(((nargs > 0) ? args[0] : 0u) & 0xFFu);
    uint16_t r = ((b & 1u) != 0u) ? 0x0188u : (((b & 2u) != 0u) ? 0x0189u : 0x018Au);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

DEF_WRAP_A0_K(decomp_31ca_0898, 0x31CAu, 0x083Eu, 2u)

DEF_WRAP_A0_K(decomp_31ca_351e, 0x31CAu, 0x348Au, 0u)

DEF_WRAP_A0_K(decomp_31ca_352a, 0x31CAu, 0x348Au, 1u)

Vm38cdStatus decomp_31ca_2f92(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_3b3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0886u, a0) + call_w16_1(vm, 0x43B3u, 0x09D0u, a0) * 2u);
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 25u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1250(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_2(vm, 0x43B3u, 0x3722u, a0, vm38cd_rd16(vm, vm->ds, a1));
    (void)call_w16_2(vm, 0x43B3u, 0x37BCu, a0, vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 2u)));
    (void)call_w16_2(vm, 0x43B3u, 0x3856u, a0, vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 4u)));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2b5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_307a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_3094(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_222e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_3fda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0582(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2e86(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_38ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0100(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2c6a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_1878(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_53d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_19f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3218(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2658(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod17 31CA:232C (0x33FCC, 14 insns): check officer war < 100 and trigger msg */
Vm38cdStatus decomp_31ca_232c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_4fbc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0bba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_22a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2348(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_469a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_23b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_1268(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2430(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_310c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_21ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3320(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_39b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3f52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_2e02(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 190u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 190u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0032u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6CFAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_2E16: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_2E3E; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x2DBEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_2E2B; }
L_2E28: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_2E16;
L_2E2B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_2E3C; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x2D4Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21BEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2D40u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x531Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2E3C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2E28;
L_2E3E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x412Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3FAAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_51ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 152u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 152u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x5C82u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x5C82u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0446u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_51DA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x000Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_51E9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x08C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_51DA;
L_51E9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod17 31CA:0A22 (0x326C2) insns=162 */

Vm38cdStatus decomp_31ca_0a22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x221Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A39;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a != cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a != _b); } if (_t) goto L_0A36; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_0A36: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A3C;
L_0A39: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (sp > 0) ? stk[--sp] : 0u);
    goto L_0A3E;
L_0A3C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (sp > 0) ? stk[--sp] : 0u);
L_0A3E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2D30u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A4A;
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[--sp] : 0u);
L_0A4A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_0A4C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x755Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A60;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { int _t = 0; if (cmp_v) { _t = (cmp_a != cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a != _b); } if (_t) goto L_0A57; }
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[--sp] : 0u);
L_0A57: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F72u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (2))); }
    goto L_0A4C;
L_0A60: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
L_0A62: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_0A75; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x750Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F92u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A71;
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[--sp] : 0u);
    goto L_0A75;
L_0A71: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
    goto L_0A62;
L_0A75: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A81;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A81;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6FCCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
L_0A81: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_0A83: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x755Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A9F;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7A1Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F82u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6CFAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (2))); }
    goto L_0A83;
L_0A9F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_0AB1; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AAD;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_0AB1;
L_0AAD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_0AB1: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0AC6;
L_0AB7: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_0ABD; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_0ABD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), stk[sp - 1]);
    if (_lrsp > 0) { uint16_t _ro = _lret[--_lrsp]; switch (_ro) { case 0x0ACBu: goto L_0ACB; default: break; } } else { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AC6;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_0AF4;
L_0AC6: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AF4;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x0ACBu; goto L_0AB7; }
L_0ACB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AF4;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7F9Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0AD3;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_0AD3: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AF4;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x8000u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6560u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a <= (int16_t)_b); } if (_t) goto L_0AE5; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_0AE5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AF4;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6FCCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_0AF4; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_0AF4: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod17 31CA:12E6 (0x32F86) insns=42 */

Vm38cdStatus decomp_31ca_14e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 144u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 144u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9435u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_14F6;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9435u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x9435u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_14F6: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9435u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1502;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9435u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x9435u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_1502: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x3680u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6560u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) { uint16_t _t = stk[sp-1]; stk[sp++] = _t; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-416)), (sp > 0) ? stk[--sp] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1517;
    stk[sp++] = 0x000Bu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D60u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_152E;
L_1517: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1531;
    stk[sp++] = 0x0032u;
    stk[sp++] = 0x5421u;
    stk[sp++] = 0x000Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x28FDu, 0x5D50u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_152E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    goto L_15B0;
L_1531: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Bu;
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x15C8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0190u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-416)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x31CAu;
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6A3Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0032u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5428u;
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-826));
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x77E8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) { uint16_t _t = stk[sp-1]; stk[sp++] = _t; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-417)), (sp > 0) ? stk[--sp] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_15AF;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-826));
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6B9Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-830));
    stk[sp++] = (uint16_t)((int)vm->bp + (-826));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x145Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-414)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-414)));
    stk[sp++] = 0x3696u;
    { st = call_sub_ostk(vm, 0x2078u, 0x05C6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-414)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_15A4;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-415)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_1599; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-415)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0068u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_15A1;
L_1599: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5438u);
    stk[sp++] = 0x0007u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_15A1: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_15A9;
L_15A4: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0009u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x28FDu, 0x5D50u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_15A9: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-826));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6CBEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_15AF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_15B0: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod17 31CA:5032 (0x36CD2) insns=41 */

Vm38cdStatus decomp_31ca_5032(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x17A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    vm38cd_wr16(vm, vm->ds, 0x9464u, (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x9460u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_504A;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x0660u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_506F;
L_504A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x945Eu);
    { st = call_sub_ostk(vm, 0x4C33u, 0x6B3Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    stk[sp++] = 0x0127u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
L_505B: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0FFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_5066; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0EFCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_505B;
L_5066: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    stk[sp++] = 0x0127u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_506F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* mod23 43B3:4EBC (0x489EC) insns=166 */

/* V86 mod17 31CA:12E6 (0x32F86) fidx=0x46 bx=0x1321 insns=42 */
Vm38cdStatus decomp_31ca_12e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 204u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 204u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3502u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3278u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    /* BITF_LD nb=0 noop */
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    /* BITF_LD nb=0 noop */
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3558u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x217Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3588u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x35B8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x31CAu, 0x11C0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x1254u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x126Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x12CAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3B6Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x217Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1AFCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x12A2u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

