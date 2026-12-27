/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod13 (45 functions) */
#include "../pcode_decomp_internal.h"

/* 9) 28FD:035E (0x2932E, Mod 13, 16 insns) — kassen_army_power (V47) */
Vm38cdStatus decomp_28fd_035e(Vm38cd *vm, const uint16_t *args,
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

/* 365..371) mod13_seg28FD (+7 -> 8/84) */
Vm38cdStatus decomp_28fd_3f28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2CD38u, out_ret); }

Vm38cdStatus decomp_28fd_7892(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x305D8u, out_ret); }

/* 367) 28FD:1CFA (0x2ACCA, Mod 13, 7 insns) — MenuTable init 3B1A:3B7E(&DS:92A6, &DS:4850, &DS:4874, 21, &DS:0A66) */
Vm38cdStatus decomp_28fd_1cfa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x92A6u, 0x4850u, 0x4874u, 21u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

Vm38cdStatus decomp_28fd_2594(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x92B2u, out_ret); }

Vm38cdStatus decomp_28fd_3908(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93CAu, out_ret); }

Vm38cdStatus decomp_28fd_3f32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93DCu, out_ret); }

/* 371) 28FD:1846 (0x2A816, Mod 13, 8 insns) — (int16_t)1055:775C(arg0) <= (int16_t)arg1 ? 1 : 0 */
Vm38cdStatus decomp_28fd_1846(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x17CACu, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((int16_t)(r & 0xFFFFu) <= (int16_t)a1) ? 1u : 0u;
    return VM38CD_OK;
}

/* 393) 28FD:01CC (0x2919C, Mod 13, 9 insns) — write 2D battle matrix DS:9482[a0*10 + a1*2] = a2 */
Vm38cdStatus decomp_28fd_01cc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(0x9482u + a0 * 10u + a1 * 2u), a2);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 394) 28FD:391E (0x2C8EE, Mod 13, 10 insns) — push a0 onto DS:4DBC[DS:4EBC++] if < 128 */
Vm38cdStatus decomp_28fd_391e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3996(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 416) 28FD:5D5C (0x2ED2C, Mod 13, 4 insns) — 28FD:5D34(a0, 19) */
Vm38cdStatus decomp_28fd_5d5c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[2] = { (nargs > 0) ? args[0] : 0u, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2ED04u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 417) 28FD:03D8 (0x293A8, Mod 13, 14 insns) — compare unit a0 troops < unit a1 troops * 3 / 2 */
Vm38cdStatus decomp_28fd_03d8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4bfc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3602(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_143a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0254(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2cce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 433) 28FD:5D6A (0x2ED3A, Mod 13, 6 insns) — 28FD:5C92(a0, 18, 0, 2) */
Vm38cdStatus decomp_28fd_5d6a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[4] = { (nargs > 0) ? args[0] : 0u, 18u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2EC62u, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 454) 28FD:1FFC (0x2AFCC, Mod 13, 26 insns) — officer stat-tiered message ID roll */
Vm38cdStatus decomp_28fd_1ffc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0f22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1eec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2206(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_16be(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 484) 28FD:31F4 (0x2C1C4, Mod 13, 8 insns) — random msg 1161+rand(6) -> 28FD:2782 */
Vm38cdStatus decomp_28fd_31f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4af6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_17d4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2d4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2e5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_487a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0d16(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_00d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_59d8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0b02(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_045e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 515) 28FD:4B08 (0x2DAD8, Mod 13, 19 insns) — castle capture transfer (V65) */
Vm38cdStatus decomp_28fd_4b08(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_47ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1df6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_2316(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1746(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1858(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_04e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_0562(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_28fd_41c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 146u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 146u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9388u;
    { st = call_sub_ostk(vm, 0x43B3u, 0x436Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x026Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x10D2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_41F5; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1032u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_41EE; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x79EEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_41F4;
L_41EE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1102u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x785Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_41F4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_41F9;
L_41F5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7690u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_41F9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7F28u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x020Du;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x2078u, 0x1158u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x001Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x36D0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x28FDu, 0x41B0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x000Fu;
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0041u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x68DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_423D; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0223u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x28FDu, 0x5C96u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x4150u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x4192u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3FAAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_4244;
L_423D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x4004u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4244: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x02DCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x10A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x10E8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1118u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x1055u, 0x379Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0013u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_4267; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0014u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_4260; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_4260: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4267; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4267: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5acc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3B5Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x0008u;
    { uint16_t _cnt = (sp > 0) ? stk[--sp] : 0u, _dst = (sp > 0) ? stk[--sp] : 0u, _src = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = ((uint32_t)vm->ss << 4) + _src, _dl = ((uint32_t)vm->ss << 4) + _dst; if (_sl + _cnt <= VM38CD_RAM_SIZE && _dl + _cnt <= VM38CD_RAM_SIZE && _cnt > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _cnt); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x0000u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (36))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1916u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3B32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3B1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x308Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 94u)); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x35C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3B32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

