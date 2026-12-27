/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod12 (44 functions) */
#include "../pcode_decomp_internal.h"

/* 8) 28FD:17F0 (0x2A7C0, Mod 12, 16 insns) — count clan qualified officers [0..399] (V47) */
Vm38cdStatus decomp_28fd_17f0(Vm38cd *vm, const uint16_t *args,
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

/* 360..364) mod12_seg28FD (+5 -> 6/69) */
/* 360) 28FD:3624 (0x2C5F4, Mod 12, 1 insn) — empty void RET */
Vm38cdStatus decomp_28fd_3624(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 361) 28FD:3ABC (0x2CA8C, Mod 12, 2 insns) — return 0 */
Vm38cdStatus decomp_28fd_3abc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 362) 28FD:39AA (0x2C97A, Mod 12, 5 insns) — DS:4EC0 -= arg0 */
Vm38cdStatus decomp_28fd_39aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t cur = vm38cd_rd16(vm, vm->ds, 0x4EC0u);
    vm38cd_wr16(vm, vm->ds, 0x4EC0u, (uint16_t)(cur - a0));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_7608(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9410u, out_ret); }

/* 364) 28FD:3936 (0x2C906, Mod 12, 9 insns) — pop from DS:4DBC[--DS:4EBC] or 0 */
Vm38cdStatus decomp_28fd_3936(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 388) 28FD:1A7E (0x2AA4E, Mod 12, 21 insns) — treasure category stat query */
Vm38cdStatus decomp_28fd_1a7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_39b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_6006(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_7690(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 411) 28FD:4C9A (0x2DC6A, Mod 12, 4 insns) — 28FD:4C40(28FD:4AC4(a2)) */
Vm38cdStatus decomp_28fd_4c9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3d44(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3ec6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0eaa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_5d7a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[2] = { (nargs > 0) ? args[0] : 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2ED04u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 452) 28FD:3406 (0x2C3D6, Mod 12, 30 insns) — random word-array shuffle */
Vm38cdStatus decomp_28fd_3406(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0da6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_28fd_5e02(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3300(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0b28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2d6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_328e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0274(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3208(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4f2a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4e22(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_5b6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1d88(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_03f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_28fd_0d34(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_0c22(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_11ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1b02(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_3f48(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_2078_63c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 220u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 220u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x638Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_63CC;
    stk[sp++] = 0x0000u;
    goto L_63E4;
L_63CC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1874u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_63D9;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x5EDAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_63E4;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x6262u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_63E4;
L_63D9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x63E3u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_63E2;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (504))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x2078u, 0x6322u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_63E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_63E4;
    stk[sp++] = 0x0000u;
L_63E4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_6b34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 252u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 252u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1874u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_6B4D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x68B0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B4Du: goto L_6B4D; case 0x6B56u: goto L_6B56; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x6976u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B4Du: goto L_6B4D; case 0x6B56u: goto L_6B56; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x6AAAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B4Du: goto L_6B4D; case 0x6B56u: goto L_6B56; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_6B4D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6B56u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (478))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_6B56: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_6b5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 140u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 140u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x6484u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_6B76;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x66B8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B76u: goto L_6B76; case 0x6B7Fu: goto L_6B7F; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x67A2u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B76u: goto L_6B76; case 0x6B7Fu: goto L_6B7F; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x2078u, 0x6B38u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B76u: goto L_6B76; case 0x6B7Fu: goto L_6B7F; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_6B76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6B7Fu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (478))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_6B7F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_0650(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 152u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 152u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x03F4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_065F;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x042Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0662;
L_065F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    goto L_067D;
L_0662: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1874u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0673;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x0462u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_067D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x0530u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_067D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x061Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_067D;
L_0673: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x067Cu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (478))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
L_067D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1a4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 234u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 234u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub(vm, 0x31CAu, 0x195Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0x0086u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    goto L_1A6D;
    stk[sp++] = 0x0086u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1A6Du: goto L_1A6D; case 0x1A7Eu: goto L_1A7E; case 0x1A8Fu: goto L_1A8F; case 0x1A99u: goto L_1A99; case 0x1AA6u: goto L_1AA6; case 0x1AACu: goto L_1AAC; case 0x1AB0u: goto L_1AB0; case 0x1AB1u: goto L_1AB1; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0087u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1A6Du: goto L_1A6D; case 0x1A7Eu: goto L_1A7E; case 0x1A8Fu: goto L_1A8F; case 0x1A99u: goto L_1A99; case 0x1AA6u: goto L_1AA6; case 0x1AACu: goto L_1AAC; case 0x1AB0u: goto L_1AB0; case 0x1AB1u: goto L_1AB1; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0088u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x1A6Du: goto L_1A6D; case 0x1A7Eu: goto L_1A7E; case 0x1A8Fu: goto L_1A8F; case 0x1A99u: goto L_1A99; case 0x1AA6u: goto L_1AA6; case 0x1AACu: goto L_1AAC; case 0x1AB0u: goto L_1AB0; case 0x1AB1u: goto L_1AB1; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_1A6D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1A7Eu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x31CAu, 0x247Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x31CAu, 0x247Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
    stk[sp++] = (uint16_t)vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-11)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (256))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (242))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
L_1A7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x6122u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub(vm, 0x31CAu, 0x1972u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1AA6;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x19D8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
L_1A8F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x19FCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x71C2u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_1AAC; case 1: goto L_1AB0; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0082u;
L_1A99: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (2 > sp) ? sp : 2; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_1AAC; case 1: goto L_1AB0; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    goto L_1AB1;
L_1AA6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x19EAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_1A8F; }
L_1AAC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0089u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_1A99; }
L_1AB0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x28FDu, 0x5D50u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1AB1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3536(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 234u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 234u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x26D4u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_354D;
    stk[sp++] = 0x000Au;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    { st = call_sub(vm, 0x28FDu, 0x5D50u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_355C;
L_354D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x6560u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_355F;
    stk[sp++] = 0x000Bu;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D60u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_355C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    goto L_3588;
L_355F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x21A8u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1B90u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x011Au;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (2 > sp) ? sp : 2; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x5272u;
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _pn = (4 > sp) ? sp : 4; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x76AEu, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    goto L_357D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x3522u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x354Du: goto L_354D; case 0x355Cu: goto L_355C; case 0x355Fu: goto L_355F; case 0x357Du: goto L_357D; case 0x3587u: goto L_3587; case 0x3588u: goto L_3588; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x352Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x354Du: goto L_354D; case 0x355Cu: goto L_355C; case 0x355Fu: goto L_355F; case 0x357Du: goto L_357D; case 0x3587u: goto L_3587; case 0x3588u: goto L_3588; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_357D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3587u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3588;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3587;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (242))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
L_3587: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_3588: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6b00(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    goto L_6B35;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Eu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0014u;
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-38));
    { st = call_sub(vm, 0x3B1Au, 0x68ECu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B2Au: goto L_6B2A; case 0x6B34u: goto L_6B34; case 0x6B35u: goto L_6B35; case 0x6B40u: goto L_6B40; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    goto L_6B2A;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (62)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B2Au: goto L_6B2A; case 0x6B34u: goto L_6B34; case 0x6B35u: goto L_6B35; case 0x6B40u: goto L_6B40; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (62)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B2Au: goto L_6B2A; case 0x6B34u: goto L_6B34; case 0x6B35u: goto L_6B35; case 0x6B40u: goto L_6B40; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_6B2A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6B34u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6B35;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6B34;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (242))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
L_6B34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x6B2Au: goto L_6B2A; case 0x6B34u: goto L_6B34; case 0x6B35u: goto L_6B35; case 0x6B40u: goto L_6B40; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_6B35: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6B40u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-504)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 0x79D2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
L_6B40: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_196a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92A4u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_197C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92A4u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x92A4u, (uint8_t)(_v & 0xFFu)); }
L_197C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3418u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    stk[sp++] = 0x0008u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9556u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x7DCAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x308Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0058u;
L_1990: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
L_1991: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x478Au;
L_199A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4F70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x00D0u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19A4u; goto L_1990; }
L_19A4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0EB6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x478Du;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19AAu; goto L_199A; }
L_19AA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
L_19AB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0062u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x4795u;
L_19B2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x49A0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (58))); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_19C9; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (58))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x2726u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x479Bu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4F70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_19DD;
L_19C9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (56))); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_19D9; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (56))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x2726u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x479Eu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4F70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_19DD;
L_19D9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x47A1u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19DDu; goto L_19B2; }
L_19DD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00A8u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19E1u; goto L_19AB; }
L_19E1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x07D8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47AEu;
L_19E7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4F70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0074u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19F2u; goto L_1991; }
L_19F2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0578u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47B8u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19F8u; goto L_19E7; }
L_19F8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00A8u;
    stk[sp++] = 0x0074u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x19FEu; goto L_1991; }
L_19FE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x09D0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47C4u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A04u; goto L_19E7; }
L_1A04: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0086u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A09u; goto L_1991; }
L_1A09: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0886u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47CEu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A0Fu; goto L_19E7; }
L_1A0F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00A8u;
    stk[sp++] = 0x0086u;
L_1A13: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x4808u;
    stk[sp++] = 0x0000u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x19A4u: goto L_19A4; case 0x19AAu: goto L_19AA; case 0x19DDu: goto L_19DD; case 0x19E1u: goto L_19E1; case 0x19F2u: goto L_19F2; case 0x19F8u: goto L_19F8; case 0x19FEu: goto L_19FE; case 0x1A04u: goto L_1A04; case 0x1A09u: goto L_1A09; case 0x1A0Fu: goto L_1A0F; case 0x1A23u: goto L_1A23; case 0x1A28u: goto L_1A28; case 0x1A2Eu: goto L_1A2E; case 0x1A34u: goto L_1A34; case 0x1A3Du: goto L_1A3D; case 0x1A42u: goto L_1A42; case 0x1A47u: goto L_1A47; case 0x1A55u: goto L_1A55; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1300u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1A1E;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_1A1E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x47D8u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A23u; goto L_19E7; }
L_1A23: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0098u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A28u; goto L_1991; }
L_1A28: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0A6Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47E1u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A2Eu; goto L_19E7; }
L_1A2E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00A8u;
    stk[sp++] = 0x0098u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A34u; goto L_1A13; }
L_1A34: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x12CAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1A38;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_1A38: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x47EBu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A3Du; goto L_19E7; }
L_1A3D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x00AAu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A42u; goto L_1991; }
L_1A42: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x47F4u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A47u; goto L_19E7; }
L_1A47: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00A8u;
    stk[sp++] = 0x00AAu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x306Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x4808u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x47FEu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x1A55u; goto L_19E7; }
L_1A55: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x1BD0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x1C8Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_0056(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3C32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0066;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
L_0066: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x38EAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3840u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3A4Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x39E6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x397Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x001Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3C32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5A38u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5A38u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _v); }
    stk[sp++] = 0x0032u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5A0Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5A38u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5A38u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_h1 << 16) | _l1) + (((uint32_t)_h2 << 16) | _l2); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_h1 << 16) | _l1) + (((uint32_t)_h2 << 16) | _l2); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_h1 << 16) | _l1) + (((uint32_t)_h2 << 16) | _l2); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0002u;
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _d = ((uint32_t)_h2 << 16) | _l2; if (_d == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_h1 << 16) | _l1) / (int32_t)_d); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_h1 << 16) | _l1) + (((uint32_t)_h2 << 16) | _l2); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    { uint32_t _v = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0005u;
    { uint16_t _h2 = (sp > 0) ? stk[--sp] : 0u, _l2 = (sp > 0) ? stk[--sp] : 0u, _h1 = (sp > 0) ? stk[--sp] : 0u, _l1 = (sp > 0) ? stk[--sp] : 0u; uint32_t _d = ((uint32_t)_h2 << 16) | _l2; if (_d == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_h1 << 16) | _l1) / (int32_t)_d); stk[sp++] = (uint16_t)_r; stk[sp++] = (uint16_t)(_r >> 16); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    if (sp > 0) sp--;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

