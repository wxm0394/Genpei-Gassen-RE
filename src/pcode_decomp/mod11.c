/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod11 (41 functions) */
#include "../pcode_decomp_internal.h"

/* 7) 28FD:1700 (0x2A6D0, Mod 11, 15 insns) — officer active in clan & stat >= 140 (V47) */
Vm38cdStatus decomp_28fd_1700(Vm38cd *vm, const uint16_t *args,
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

/* 350..359) mod11_seg28FD (+10 -> 11/75) */
Vm38cdStatus decomp_28fd_0e50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x28FD0u, out_ret); }

Vm38cdStatus decomp_28fd_362c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2B564u, out_ret); }

Vm38cdStatus decomp_28fd_3d5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2C8D8u, out_ret); }

Vm38cdStatus decomp_28fd_4272(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2CF02u, out_ret); }

Vm38cdStatus decomp_28fd_60a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2E992u, out_ret); }

/* 355) 28FD:3D52 (0x2CD22, Mod 11, 3 insns) — DS:4EBE = 0 */
Vm38cdStatus decomp_28fd_3d52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x4EBEu, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3636(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x92C0u, out_ret); }

Vm38cdStatus decomp_28fd_427c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93E4u, out_ret); }

Vm38cdStatus decomp_28fd_60aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9400u, out_ret); }

/* 359) 28FD:16F0 (0x2A6C0, Mod 11, 7 insns) — 18A6:275A(arg0) == arg1 ? 1 : 0 */
Vm38cdStatus decomp_28fd_16f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t v  = call_w16_1(vm, 0x18A6u, 0x275Au, a0);
    if (out_ret) *out_ret = (v == a1) ? 1u : 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_202a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_00ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_39ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x4EC6u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC2u, 0x158Au);
    vm38cd_wr16(vm, vm->ds, 0x4EC4u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x4EF0u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 385) 28FD:5A00 (0x2E9D0, Mod 11, 19 insns) — set CWin text ptr & measure box dims */
Vm38cdStatus decomp_28fd_5a00(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_761e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[4] = { 0x51F6u, vm->ss, 3u, 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x544Fu, 0x04ACu, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 387) 28FD:762E (0x305FE, Mod 11, 13 insns) — zero DS:51FA[0..2] */
Vm38cdStatus decomp_28fd_762e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    for (uint16_t i = 0u; i < 3u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(0x51FAu + i * 2u), 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_1460(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_13e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_15fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_166c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_545a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1566(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0ed2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3c50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_28fd_5d1e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3398(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2e78(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_203a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_318e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_331e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_089a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_24d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_35b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2bf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0fcc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_342e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3ac6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_28fd_2656(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_2668; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x92BEu, (uint8_t)(_v & 0xFFu)); }
L_2668: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BEu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_2674; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BEu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x92BEu, (uint8_t)(_v & 0xFFu)); }
L_2674: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 64u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_268A; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 66u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_2682; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 240u); }
L_2682: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9556u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x7C5Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_2694;
L_268A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9556u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x7DCAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2694: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0060u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_269F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_26BE; }
    stk[sp++] = 0x49B6u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x49BAu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x8209u;
    stk[sp++] = 0x93A8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3042u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_269F;
L_26BE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0EE6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5B0Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7F9Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_26EB; }
    stk[sp++] = 0x0068u;
L_26D0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x26E6u: goto L_26E6; case 0x26E9u: goto L_26E9; case 0x26F2u: goto L_26F2; case 0x26F5u: goto L_26F5; case 0x2700u: goto L_2700; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    stk[sp++] = 0x4990u;
L_26D9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4F70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x26E6u: goto L_26E6; case 0x26E9u: goto L_26E9; case 0x26F2u: goto L_26F2; case 0x26F5u: goto L_26F5; case 0x2700u: goto L_2700; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 224u); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x26E6u; goto L_26D0; }
L_26E6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x499Au;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x26E9u; goto L_26D9; }
L_26E9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2700;
L_26EB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 80u); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x26F2u; goto L_26D0; }
L_26F2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x49A0u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x26F5u; goto L_26D9; }
L_26F5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00E8u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (52))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x49A6u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2700u; goto L_26D9; }
L_2700: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x271Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5e18(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 72u)); }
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

Vm38cdStatus decomp_28fd_0a24(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-500));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x310Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x35A2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_0A34; }
    goto L_0A70;
L_0A34: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-498)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x35A2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x2152u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-506)), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)), _v); }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)), _v); }
L_0A4B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-506)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_0A66; }
L_0A51: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0A5Du: goto L_0A5D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1B22u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A5B;
    goto L_0A66;
L_0A5B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x0A5Du; goto L_0A51; }
L_0A5D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1B8Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A63;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)), _v); }
L_0A63: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_0A4B;
L_0A66: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x4362u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_0A70: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

