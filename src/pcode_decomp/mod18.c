/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod18 (65 functions) */
#include "../pcode_decomp_internal.h"

/* 12) 31CA:0046 (0x31CE6, Mod 18, 18 insns) — turn_castle_rice_to_gold */
Vm38cdStatus decomp_31ca_0046(Vm38cd *vm, const uint16_t *args,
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

/* 233) 31CA:0A02 (0x326A2, Mod 18, 2 insns) — forwarder -> 31CA:0000 (crect DS:941A) (V57) */
Vm38cdStatus decomp_31ca_0a02(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x31CA0u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 234) 31CA:0A0C (0x326AC, Mod 18, 7 insns) — crect_4arg(&DS:942C, 16, 280, 376, 216) (V57) */
Vm38cdStatus decomp_31ca_0a0c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x942Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 235) 31CA:1858 (0x334F8, Mod 18, 2 insns) — forwarder -> 31CA:0A0C (crect DS:942C) (V57) */
Vm38cdStatus decomp_31ca_1858(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x326ACu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 236) 31CA:1862 (0x33502, Mod 18, 7 insns) — crect_4arg(&DS:943C, 16, 280, 376, 216) (V57) */
Vm38cdStatus decomp_31ca_1862(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x943Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 237) 31CA:2728 (0x343C8, Mod 18, 2 insns) — forwarder -> 31CA:1862 (crect DS:943C) (V57) */
Vm38cdStatus decomp_31ca_2728(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x33502u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 238) 31CA:2732 (0x343D2, Mod 18, 7 insns) — crect_4arg(&DS:944A, 16, 280, 376, 216) (V57) */
Vm38cdStatus decomp_31ca_2732(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x944Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 239) 31CA:2B52 (0x347F2, Mod 18, 3 insns) — forwarder -> 28FD:5D8C(arg0) (V57) */
Vm38cdStatus decomp_31ca_2b52(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x28FDu, 0x5D8Cu, &a0, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 240) 31CA:19D4 (0x33674, Mod 18, 7 insns) — 28FD:6122(arg1, rand(3) + 127) (V57) */
Vm38cdStatus decomp_31ca_19d4(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_31ca_19e6(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_31ca_219e(Vm38cd *vm, const uint16_t *args,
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

Vm38cdStatus decomp_31ca_501a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t r = 0u;
    if (vm38cd_rd16(vm, vm->ds, 0x9482u) != 0u) r = 2u;
    if (vm38cd_rd16(vm, vm->ds, 0x948Cu) != 0u) r |= 1u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_53c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_w16_1(vm, 0x18A6u, 0x2AF6u, 0x931Au);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

DEF_WRAP_A0_K(decomp_31ca_3274, 0x31CAu, 0x3218u, 0u)

DEF_WRAP_A0A1_K(decomp_31ca_0458, 0x31CAu, 0x03A4u, 1u)

DEF_WRAP_A0A1_K(decomp_31ca_0466, 0x31CAu, 0x03A4u, 3u)

DEF_WRAP_A0A1_K(decomp_31ca_0474, 0x31CAu, 0x03A4u, 2u)

Vm38cdStatus decomp_31ca_2004(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (call_w16_1(vm, 0x43B3u, 0x0D12u, a0) < 100u) ? 1u : 0u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_53b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x31CAu, 0x5394u, NULL, 0u, NULL);
    (void)call_w16_1(vm, 0x18A6u, 0x2A4Eu, 0x931Au);
    (void)call_w16_2(vm, 0x18A6u, 0x2A5Cu, 0x931Au, 0x4B60u);
    (void)call_sub(vm, 0x18A6u, 0x2E24u, NULL, 0u, NULL);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_30fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t t = call_w16_2(vm, 0x31CAu, 0x3058u, a1, a2);
    uint16_t r = call_w16_3(vm, 0x31CAu, 0x30B0u, a0, t, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (uint16_t)((call_w16_1(vm, 0x43B3u, 0x07D8u, a0) >> 4) +
                            (call_w16_1(vm, 0x43B3u, 0x0886u, a0) >> 5));
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

DEF_SUM2_GE(decomp_31ca_0d04, 0x43B3u, 0x07D8u, 0x43B3u, 0x0B08u, 140u)

DEF_SUM2_GE(decomp_31ca_0e96, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)

DEF_SUM2_GE(decomp_31ca_2016, 0x43B3u, 0x0BB6u, 0x43B3u, 0x0B08u, 140u)

DEF_SUM2_GE(decomp_31ca_3696, 0x31CAu, 0x3680u, 0x43B3u, 0x0B08u, 171u)

DEF_SUM2_GE(decomp_31ca_413e, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)

Vm38cdStatus decomp_31ca_3680(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
    if (call_w16_1(vm, 0x43B3u, 0x12CAu, a0) != 0u) v = (uint16_t)(v + 100u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3b22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x07D8u, a0) * 2u);
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 50u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

DEF_SUM3_GE(decomp_31ca_0258, 0x0886u, 0x0BB6u, 0x0B08u, 210u)

DEF_SUM3_GE(decomp_31ca_2826, 0x0886u, 0x0A6Cu, 0x0B08u, 210u)

DEF_SUM3_GE(decomp_31ca_2840, 0x0886u, 0x07D8u, 0x0B08u, 210u)

Vm38cdStatus decomp_31ca_2310(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_346c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_2288(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod18 31CA:0E1A (0x32ABA, 18 insns): prompt gold amount input for corps */
Vm38cdStatus decomp_31ca_0e1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_263a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_553e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0c12(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3058(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3280(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_13b4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_1c70(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2116(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod18 31CA:0AFC (0x3279C, 37 insns): select corps target & execute 31CA:0A22 */
Vm38cdStatus decomp_31ca_0afc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_44ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_511a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3374(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_29c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_1b72(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_315e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod18 31CA:2E4A (0x34AEA, 16 insns): diplomacy action cost (cmd + 2*fame)/4 */
Vm38cdStatus decomp_31ca_2e4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_2e68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_14bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_14d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t war = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x0922u, &a0, 1u, &war);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)war < 100u) ? 1u : 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1328(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x0010u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_133A; }
    stk[sp++] = 0xFFFFu;
    goto L_1348;
L_133A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3358u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_1342; }
    stk[sp++] = 0xFFFFu;
    goto L_1348;
L_1342: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x12EAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_1348: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1958(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 142u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 142u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1408u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_196A; }
    stk[sp++] = 0x000Cu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_196A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_475e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x4726u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94CEu);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_476D; }
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94CEu, (uint8_t)(_v & 0xFFu)); }
L_476D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x564Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x564Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x486Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x486Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5708u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B0Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4782; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x46B4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4782: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5708u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B0Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_478B; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x46B4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_478B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_487c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 206u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 206u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
L_4882: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
L_4883: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94CEu, (uint8_t)(_v & 0xFFu)); }
L_4885: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4886: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4887: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
L_4888: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4889: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_488A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
L_488B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_488C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_488D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_488E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_488F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4890: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_4891: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
L_4892: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_b + (48)), _v); }
L_4894: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_4895: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_4896: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_4897: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_4898: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
L_489A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x5F42u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_489C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_489D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_489E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
L_489F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0F2Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48A0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_48A1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_48A2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
L_48A3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0F2Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48A4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_48AD; }
L_48A6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_48A7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_48A8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_48A9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_48AC; }
L_48AB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_48AC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_48B3;
L_48AD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
L_48AE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_48AF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_48B0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_48B3; }
L_48B2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_48B3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_b + (30)), _v); }
L_48B5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94B6u);
L_48B7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
L_48B8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_490E; }
L_48BA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_48BB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (42))); }
L_48BD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_48BE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_48C0; }
L_48BF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_48C0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
L_48C2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x48CBu: goto L_48CB; case 0x48D5u: goto L_48D5; case 0x4923u: goto L_4923; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
L_48C3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_490E; }
L_48C5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_48C6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_48C7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 42u)); }
L_48C9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x48CBu; goto L_48BD; }
L_48CB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_490E; }
L_48CD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_48CE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_48CF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_p + 35u)); }
L_48D1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x005Au;
L_48D3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x48D5u; goto L_48BE; }
L_48D5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_490E; }
L_48D7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
L_48D9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48DB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
L_48DD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_490E; }
L_48DF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_48E0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
L_48E2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48E4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
L_48E6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0BB6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48E8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
L_48E9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_48EC; }
L_48EB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_48EC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
L_48EE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_490E; }
L_48F0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x003Du;
L_48F2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_48F3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_p + 35u), (uint8_t)(_v & 0xFFu)); }
L_48F6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_48F7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
L_48F9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x13AEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48FB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
L_48FD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_48FF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0BCBu;
L_4902: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0BCAu;
L_4905: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (16))); }
L_4907: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_4908: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
L_490A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
L_490C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6E8Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_490E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_490F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_4910: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
L_4911: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_4912: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_4913: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
L_4914: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4915: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5806u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4917: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (42))); }
L_4919: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_491A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_4924; }
L_491C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_491D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
L_491F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5632u);
L_4921: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x4923u; goto L_48BE; }
L_4923: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_4928; }
L_4924: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4925: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_p + 46u)); }
L_4927: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_492C;
L_4928: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4929: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_p + 46u)); }
L_492B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v << 1); }
L_492C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    /* BITF_LD nb=0 */
L_492E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_492F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4931: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_493F;
L_4933: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_4934: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4935: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x46B4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4936: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _t = (sp > 0) ? stk[--sp] : 0u; switch (_t) { case 0x4882u: goto L_4882; case 0x4883u: goto L_4883; case 0x4885u: goto L_4885; case 0x4886u: goto L_4886; case 0x4887u: goto L_4887; case 0x4888u: goto L_4888; case 0x4889u: goto L_4889; case 0x488Au: goto L_488A; case 0x488Bu: goto L_488B; case 0x488Cu: goto L_488C; case 0x488Du: goto L_488D; case 0x488Eu: goto L_488E; case 0x488Fu: goto L_488F; case 0x4890u: goto L_4890; case 0x4891u: goto L_4891; case 0x4892u: goto L_4892; case 0x4894u: goto L_4894; case 0x4895u: goto L_4895; case 0x4896u: goto L_4896; case 0x4897u: goto L_4897; case 0x4898u: goto L_4898; case 0x489Au: goto L_489A; case 0x489Cu: goto L_489C; case 0x489Du: goto L_489D; case 0x489Eu: goto L_489E; case 0x489Fu: goto L_489F; case 0x48A0u: goto L_48A0; case 0x48A1u: goto L_48A1; case 0x48A2u: goto L_48A2; case 0x48A3u: goto L_48A3; case 0x48A4u: goto L_48A4; case 0x48A6u: goto L_48A6; case 0x48A7u: goto L_48A7; case 0x48A8u: goto L_48A8; case 0x48A9u: goto L_48A9; case 0x48ABu: goto L_48AB; case 0x48ACu: goto L_48AC; case 0x48ADu: goto L_48AD; case 0x48AEu: goto L_48AE; case 0x48AFu: goto L_48AF; case 0x48B0u: goto L_48B0; case 0x48B2u: goto L_48B2; case 0x48B3u: goto L_48B3; case 0x48B5u: goto L_48B5; case 0x48B7u: goto L_48B7; case 0x48B8u: goto L_48B8; case 0x48BAu: goto L_48BA; case 0x48BBu: goto L_48BB; case 0x48BDu: goto L_48BD; case 0x48BEu: goto L_48BE; case 0x48BFu: goto L_48BF; case 0x48C0u: goto L_48C0; case 0x48C2u: goto L_48C2; case 0x48C3u: goto L_48C3; case 0x48C5u: goto L_48C5; case 0x48C6u: goto L_48C6; case 0x48C7u: goto L_48C7; case 0x48C9u: goto L_48C9; case 0x48CBu: goto L_48CB; case 0x48CDu: goto L_48CD; case 0x48CEu: goto L_48CE; case 0x48CFu: goto L_48CF; case 0x48D1u: goto L_48D1; case 0x48D3u: goto L_48D3; case 0x48D5u: goto L_48D5; case 0x48D7u: goto L_48D7; case 0x48D9u: goto L_48D9; case 0x48DBu: goto L_48DB; case 0x48DDu: goto L_48DD; case 0x48DFu: goto L_48DF; case 0x48E0u: goto L_48E0; case 0x48E2u: goto L_48E2; case 0x48E4u: goto L_48E4; case 0x48E6u: goto L_48E6; case 0x48E8u: goto L_48E8; case 0x48E9u: goto L_48E9; case 0x48EBu: goto L_48EB; case 0x48ECu: goto L_48EC; case 0x48EEu: goto L_48EE; case 0x48F0u: goto L_48F0; case 0x48F2u: goto L_48F2; case 0x48F3u: goto L_48F3; case 0x48F6u: goto L_48F6; case 0x48F7u: goto L_48F7; case 0x48F9u: goto L_48F9; case 0x48FBu: goto L_48FB; case 0x48FDu: goto L_48FD; case 0x48FFu: goto L_48FF; case 0x4902u: goto L_4902; case 0x4905u: goto L_4905; case 0x4907u: goto L_4907; case 0x4908u: goto L_4908; case 0x490Au: goto L_490A; case 0x490Cu: goto L_490C; case 0x490Eu: goto L_490E; case 0x490Fu: goto L_490F; case 0x4910u: goto L_4910; case 0x4911u: goto L_4911; case 0x4912u: goto L_4912; case 0x4913u: goto L_4913; case 0x4914u: goto L_4914; case 0x4915u: goto L_4915; case 0x4917u: goto L_4917; case 0x4919u: goto L_4919; case 0x491Au: goto L_491A; case 0x491Cu: goto L_491C; case 0x491Du: goto L_491D; case 0x491Fu: goto L_491F; case 0x4921u: goto L_4921; case 0x4923u: goto L_4923; case 0x4924u: goto L_4924; case 0x4925u: goto L_4925; case 0x4927u: goto L_4927; case 0x4928u: goto L_4928; case 0x4929u: goto L_4929; case 0x492Bu: goto L_492B; case 0x492Cu: goto L_492C; case 0x492Eu: goto L_492E; case 0x492Fu: goto L_492F; case 0x4931u: goto L_4931; case 0x4933u: goto L_4933; case 0x4934u: goto L_4934; case 0x4935u: goto L_4935; case 0x4936u: goto L_4936; case 0x4937u: goto L_4937; case 0x4938u: goto L_4938; case 0x4939u: goto L_4939; case 0x493Au: goto L_493A; case 0x493Bu: goto L_493B; case 0x493Cu: goto L_493C; case 0x493Du: goto L_493D; case 0x493Eu: goto L_493E; case 0x493Fu: goto L_493F; case 0x4941u: goto L_4941; case 0x4942u: goto L_4942; case 0x4943u: goto L_4943; case 0x4944u: goto L_4944; case 0x4946u: goto L_4946; case 0x4948u: goto L_4948; case 0x4949u: goto L_4949; default: break; } }
L_4937: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_4938: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_4939: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x4798u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_493A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _t = (sp > 0) ? stk[--sp] : 0u; switch (_t) { case 0x4882u: goto L_4882; case 0x4883u: goto L_4883; case 0x4885u: goto L_4885; case 0x4886u: goto L_4886; case 0x4887u: goto L_4887; case 0x4888u: goto L_4888; case 0x4889u: goto L_4889; case 0x488Au: goto L_488A; case 0x488Bu: goto L_488B; case 0x488Cu: goto L_488C; case 0x488Du: goto L_488D; case 0x488Eu: goto L_488E; case 0x488Fu: goto L_488F; case 0x4890u: goto L_4890; case 0x4891u: goto L_4891; case 0x4892u: goto L_4892; case 0x4894u: goto L_4894; case 0x4895u: goto L_4895; case 0x4896u: goto L_4896; case 0x4897u: goto L_4897; case 0x4898u: goto L_4898; case 0x489Au: goto L_489A; case 0x489Cu: goto L_489C; case 0x489Du: goto L_489D; case 0x489Eu: goto L_489E; case 0x489Fu: goto L_489F; case 0x48A0u: goto L_48A0; case 0x48A1u: goto L_48A1; case 0x48A2u: goto L_48A2; case 0x48A3u: goto L_48A3; case 0x48A4u: goto L_48A4; case 0x48A6u: goto L_48A6; case 0x48A7u: goto L_48A7; case 0x48A8u: goto L_48A8; case 0x48A9u: goto L_48A9; case 0x48ABu: goto L_48AB; case 0x48ACu: goto L_48AC; case 0x48ADu: goto L_48AD; case 0x48AEu: goto L_48AE; case 0x48AFu: goto L_48AF; case 0x48B0u: goto L_48B0; case 0x48B2u: goto L_48B2; case 0x48B3u: goto L_48B3; case 0x48B5u: goto L_48B5; case 0x48B7u: goto L_48B7; case 0x48B8u: goto L_48B8; case 0x48BAu: goto L_48BA; case 0x48BBu: goto L_48BB; case 0x48BDu: goto L_48BD; case 0x48BEu: goto L_48BE; case 0x48BFu: goto L_48BF; case 0x48C0u: goto L_48C0; case 0x48C2u: goto L_48C2; case 0x48C3u: goto L_48C3; case 0x48C5u: goto L_48C5; case 0x48C6u: goto L_48C6; case 0x48C7u: goto L_48C7; case 0x48C9u: goto L_48C9; case 0x48CBu: goto L_48CB; case 0x48CDu: goto L_48CD; case 0x48CEu: goto L_48CE; case 0x48CFu: goto L_48CF; case 0x48D1u: goto L_48D1; case 0x48D3u: goto L_48D3; case 0x48D5u: goto L_48D5; case 0x48D7u: goto L_48D7; case 0x48D9u: goto L_48D9; case 0x48DBu: goto L_48DB; case 0x48DDu: goto L_48DD; case 0x48DFu: goto L_48DF; case 0x48E0u: goto L_48E0; case 0x48E2u: goto L_48E2; case 0x48E4u: goto L_48E4; case 0x48E6u: goto L_48E6; case 0x48E8u: goto L_48E8; case 0x48E9u: goto L_48E9; case 0x48EBu: goto L_48EB; case 0x48ECu: goto L_48EC; case 0x48EEu: goto L_48EE; case 0x48F0u: goto L_48F0; case 0x48F2u: goto L_48F2; case 0x48F3u: goto L_48F3; case 0x48F6u: goto L_48F6; case 0x48F7u: goto L_48F7; case 0x48F9u: goto L_48F9; case 0x48FBu: goto L_48FB; case 0x48FDu: goto L_48FD; case 0x48FFu: goto L_48FF; case 0x4902u: goto L_4902; case 0x4905u: goto L_4905; case 0x4907u: goto L_4907; case 0x4908u: goto L_4908; case 0x490Au: goto L_490A; case 0x490Cu: goto L_490C; case 0x490Eu: goto L_490E; case 0x490Fu: goto L_490F; case 0x4910u: goto L_4910; case 0x4911u: goto L_4911; case 0x4912u: goto L_4912; case 0x4913u: goto L_4913; case 0x4914u: goto L_4914; case 0x4915u: goto L_4915; case 0x4917u: goto L_4917; case 0x4919u: goto L_4919; case 0x491Au: goto L_491A; case 0x491Cu: goto L_491C; case 0x491Du: goto L_491D; case 0x491Fu: goto L_491F; case 0x4921u: goto L_4921; case 0x4923u: goto L_4923; case 0x4924u: goto L_4924; case 0x4925u: goto L_4925; case 0x4927u: goto L_4927; case 0x4928u: goto L_4928; case 0x4929u: goto L_4929; case 0x492Bu: goto L_492B; case 0x492Cu: goto L_492C; case 0x492Eu: goto L_492E; case 0x492Fu: goto L_492F; case 0x4931u: goto L_4931; case 0x4933u: goto L_4933; case 0x4934u: goto L_4934; case 0x4935u: goto L_4935; case 0x4936u: goto L_4936; case 0x4937u: goto L_4937; case 0x4938u: goto L_4938; case 0x4939u: goto L_4939; case 0x493Au: goto L_493A; case 0x493Bu: goto L_493B; case 0x493Cu: goto L_493C; case 0x493Du: goto L_493D; case 0x493Eu: goto L_493E; case 0x493Fu: goto L_493F; case 0x4941u: goto L_4941; case 0x4942u: goto L_4942; case 0x4943u: goto L_4943; case 0x4944u: goto L_4944; case 0x4946u: goto L_4946; case 0x4948u: goto L_4948; case 0x4949u: goto L_4949; default: break; } }
L_493B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_493C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
L_493D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x47F4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_493E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _t = (sp > 0) ? stk[--sp] : 0u; switch (_t) { case 0x4882u: goto L_4882; case 0x4883u: goto L_4883; case 0x4885u: goto L_4885; case 0x4886u: goto L_4886; case 0x4887u: goto L_4887; case 0x4888u: goto L_4888; case 0x4889u: goto L_4889; case 0x488Au: goto L_488A; case 0x488Bu: goto L_488B; case 0x488Cu: goto L_488C; case 0x488Du: goto L_488D; case 0x488Eu: goto L_488E; case 0x488Fu: goto L_488F; case 0x4890u: goto L_4890; case 0x4891u: goto L_4891; case 0x4892u: goto L_4892; case 0x4894u: goto L_4894; case 0x4895u: goto L_4895; case 0x4896u: goto L_4896; case 0x4897u: goto L_4897; case 0x4898u: goto L_4898; case 0x489Au: goto L_489A; case 0x489Cu: goto L_489C; case 0x489Du: goto L_489D; case 0x489Eu: goto L_489E; case 0x489Fu: goto L_489F; case 0x48A0u: goto L_48A0; case 0x48A1u: goto L_48A1; case 0x48A2u: goto L_48A2; case 0x48A3u: goto L_48A3; case 0x48A4u: goto L_48A4; case 0x48A6u: goto L_48A6; case 0x48A7u: goto L_48A7; case 0x48A8u: goto L_48A8; case 0x48A9u: goto L_48A9; case 0x48ABu: goto L_48AB; case 0x48ACu: goto L_48AC; case 0x48ADu: goto L_48AD; case 0x48AEu: goto L_48AE; case 0x48AFu: goto L_48AF; case 0x48B0u: goto L_48B0; case 0x48B2u: goto L_48B2; case 0x48B3u: goto L_48B3; case 0x48B5u: goto L_48B5; case 0x48B7u: goto L_48B7; case 0x48B8u: goto L_48B8; case 0x48BAu: goto L_48BA; case 0x48BBu: goto L_48BB; case 0x48BDu: goto L_48BD; case 0x48BEu: goto L_48BE; case 0x48BFu: goto L_48BF; case 0x48C0u: goto L_48C0; case 0x48C2u: goto L_48C2; case 0x48C3u: goto L_48C3; case 0x48C5u: goto L_48C5; case 0x48C6u: goto L_48C6; case 0x48C7u: goto L_48C7; case 0x48C9u: goto L_48C9; case 0x48CBu: goto L_48CB; case 0x48CDu: goto L_48CD; case 0x48CEu: goto L_48CE; case 0x48CFu: goto L_48CF; case 0x48D1u: goto L_48D1; case 0x48D3u: goto L_48D3; case 0x48D5u: goto L_48D5; case 0x48D7u: goto L_48D7; case 0x48D9u: goto L_48D9; case 0x48DBu: goto L_48DB; case 0x48DDu: goto L_48DD; case 0x48DFu: goto L_48DF; case 0x48E0u: goto L_48E0; case 0x48E2u: goto L_48E2; case 0x48E4u: goto L_48E4; case 0x48E6u: goto L_48E6; case 0x48E8u: goto L_48E8; case 0x48E9u: goto L_48E9; case 0x48EBu: goto L_48EB; case 0x48ECu: goto L_48EC; case 0x48EEu: goto L_48EE; case 0x48F0u: goto L_48F0; case 0x48F2u: goto L_48F2; case 0x48F3u: goto L_48F3; case 0x48F6u: goto L_48F6; case 0x48F7u: goto L_48F7; case 0x48F9u: goto L_48F9; case 0x48FBu: goto L_48FB; case 0x48FDu: goto L_48FD; case 0x48FFu: goto L_48FF; case 0x4902u: goto L_4902; case 0x4905u: goto L_4905; case 0x4907u: goto L_4907; case 0x4908u: goto L_4908; case 0x490Au: goto L_490A; case 0x490Cu: goto L_490C; case 0x490Eu: goto L_490E; case 0x490Fu: goto L_490F; case 0x4910u: goto L_4910; case 0x4911u: goto L_4911; case 0x4912u: goto L_4912; case 0x4913u: goto L_4913; case 0x4914u: goto L_4914; case 0x4915u: goto L_4915; case 0x4917u: goto L_4917; case 0x4919u: goto L_4919; case 0x491Au: goto L_491A; case 0x491Cu: goto L_491C; case 0x491Du: goto L_491D; case 0x491Fu: goto L_491F; case 0x4921u: goto L_4921; case 0x4923u: goto L_4923; case 0x4924u: goto L_4924; case 0x4925u: goto L_4925; case 0x4927u: goto L_4927; case 0x4928u: goto L_4928; case 0x4929u: goto L_4929; case 0x492Bu: goto L_492B; case 0x492Cu: goto L_492C; case 0x492Eu: goto L_492E; case 0x492Fu: goto L_492F; case 0x4931u: goto L_4931; case 0x4933u: goto L_4933; case 0x4934u: goto L_4934; case 0x4935u: goto L_4935; case 0x4936u: goto L_4936; case 0x4937u: goto L_4937; case 0x4938u: goto L_4938; case 0x4939u: goto L_4939; case 0x493Au: goto L_493A; case 0x493Bu: goto L_493B; case 0x493Cu: goto L_493C; case 0x493Du: goto L_493D; case 0x493Eu: goto L_493E; case 0x493Fu: goto L_493F; case 0x4941u: goto L_4941; case 0x4942u: goto L_4942; case 0x4943u: goto L_4943; case 0x4944u: goto L_4944; case 0x4946u: goto L_4946; case 0x4948u: goto L_4948; case 0x4949u: goto L_4949; default: break; } }
L_493F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4949u;
L_4941: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
L_4942: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
L_4943: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5918u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4944: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
L_4946: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (242))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
L_4948: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
L_4949: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_519e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x469Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x516Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x501Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_51B6; }
    stk[sp++] = 0x0002u;
    goto L_51B8;
L_51B6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x501Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v - 1u); }
L_51B8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94B4u, _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x0940u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3dc0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 238u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 238u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x3CB4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3E87;
    stk[sp++] = 0x017Fu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1A42u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3DFA;
L_3DE8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = 0x0032u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3E02u: goto L_3E02; case 0x3E80u: goto L_3E80; case 0x3E85u: goto L_3E85; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_3DF1; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_3DF1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3DFA;
    stk[sp++] = 0x017Du;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    goto L_3E0D;
L_3DFA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1A68u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3E0D;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3E02u; goto L_3DE8; }
L_3E02: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_3E06; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_3E06: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3E0D;
    stk[sp++] = 0x017Eu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_3E0D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (384)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_3E3C; }
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (386)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_3E29: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3E02u: goto L_3E02; case 0x3E80u: goto L_3E80; case 0x3E85u: goto L_3E85; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0184u;
L_3E31: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3E02u: goto L_3E02; case 0x3E80u: goto L_3E80; case 0x3E85u: goto L_3E85; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_3E86;
L_3E3C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x3D82u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3E70;
    stk[sp++] = 0x0186u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0188u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x170Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0189u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x28FDu, 0x5D50u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7A1Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0078u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0006u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B68u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    goto L_3E86;
L_3E70: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0185u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7F9Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3E7D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_3E7D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3E80u; goto L_3E29; }
L_3E80: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0187u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3E85u; goto L_3E31; }
L_3E85: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x28FDu, 0x5D50u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3E86: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3E8C;
L_3E87: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x017Cu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3E8C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3eae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2E98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3EC0;
    stk[sp++] = 0x0177u;
    goto L_3ECC;
L_3EC0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6560u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3ECF;
    stk[sp++] = 0x0178u;
L_3ECC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D60u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_3EE3;
L_3ECF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0176u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5278u;
L_3ED7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = 0x8790u;
    { st = call_sub_ostk(vm, 0x28FDu, 0x77E8u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3F09u: goto L_3F09; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3EE3;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    goto L_3EE5;
L_3EE3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3EF2;
L_3EE5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6560u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3EF5;
    stk[sp++] = 0x0178u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D60u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3EF2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    goto L_3F46;
L_3EF5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x413Eu;
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1630u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x31CAu;
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6A3Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x000Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x55A4u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3F09u; goto L_3ED7; }
L_3F09: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3F45;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = 0x1388u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x77C6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_3F45; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51FAu);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x017Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D8Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3F45;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6B04u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x3DC4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3F43;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6C86u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3F43: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
L_3F45: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_3F46: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3fae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0064u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x257Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5B0Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0886u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3FCA;
    { uint16_t _c = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22))); vm->tmp = _c; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)((int)_c + (10))); }
L_3FCA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2E98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3FD1;
    { uint16_t _c = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22))); vm->tmp = _c; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)((int)_c + (5))); }
L_3FD1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_509e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x05ACu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_50A9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_50E0; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0013u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_50B6; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x05FAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_50B6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x7DFEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_50BB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_50C9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x0000u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x7EB4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _c = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(_c + 1u)); }
    goto L_50BB;
L_50C9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x00A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x5C82u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x739Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50D6;
    { st = call_sub_ostk(vm, 0x31CAu, 0x5080u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_50D6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x501Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50DD;
    stk[sp++] = 0x0000u;
    goto L_50E1;
L_50DD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _c = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22))); vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(_c + 1u)); }
    goto L_50A9;
L_50E0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_50E1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_26be(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 268u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 268u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
L_26C4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x265Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x5224u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    { st = call_sub_ostk(vm, 0x28FDu, 0x76FEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x0D00u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2700; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (3327)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_26E3; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_26E3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-52)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2700;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_o + 0xF300u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x551Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << 1); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _cs = stk[--sp], _ip = stk[--sp]; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_cs != 0u || _ip != 0u) { st = call_sub_ostk(vm, _cs, _ip, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } else { stk[sp++] = 0u; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6B5Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_2707;
L_2700: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0B01u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_2707; }
    goto L_2721;
L_2707: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2710;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_2714;
L_2710: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2718;
L_2714: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    goto L_2721;
L_2718: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x8000u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_271F;
    goto L_2721;
L_271F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26C4;
L_2721: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod18 31CA:11BC (0x32E5C) insns=107 */

Vm38cdStatus decomp_31ca_11bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 210u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 210u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2D30u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_11D2;
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[--sp] : 0u);
L_11D2: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
L_11D4: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x755Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_11E8;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { int _t = 0; if (cmp_v) { _t = (cmp_a != cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a != _b); } if (_t) goto L_11DF; }
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
L_11DF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F72u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (2))); }
    goto L_11D4;
L_11E8: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_11EA: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_11FD; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x750Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F92u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_11F9;
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[--sp] : 0u);
    goto L_11FD;
L_11F9: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
    goto L_11EA;
L_11FD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6EB2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_121A;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_121A;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0050u;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_1212; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_1212: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_121A;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6FCCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_121A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[--sp] : 0u);
L_121C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x755Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1235;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7BDAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1118u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F82u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0FB2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (2))); }
    goto L_121C;
L_1235: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0xFFFFu;
    { int _t = 0; if (cmp_v) { _t = (cmp_a == cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = (_a == _b); } if (_t) goto L_1247; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1243;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_1247;
L_1243: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_1247: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

