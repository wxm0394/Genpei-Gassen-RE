/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod19 (58 functions) */
#include "../pcode_decomp_internal.h"

/* 72) 31CA:37EC (0x3548C, Mod 19, 7 insns) — crect_4arg(&DS:9454, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_31ca_37ec(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9454u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 73) 31CA:537E (0x3701E, Mod 19, 7 insns) — crect_4arg(&DS:9558, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_31ca_537e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9558u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 243) 31CA:5720 (0x373C0, Mod 19, 1 insn) — empty void RET (V57) */
Vm38cdStatus decomp_31ca_5720(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 244) 31CA:5728 (0x373C8, Mod 19, 1 insn) — empty void RET (V57) */
Vm38cdStatus decomp_31ca_5728(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 245) 31CA:37E2 (0x35482, Mod 19, 2 insns) — forwarder -> 31CA:2732 (crect DS:944A) (V57) */
Vm38cdStatus decomp_31ca_37e2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x343D2u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 246) 31CA:012E (0x31DCE, Mod 19, 6 insns) — 43B3:07D8(oid) + 43B3:09D0(oid) (V57) */
Vm38cdStatus decomp_31ca_012e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (uint16_t)(a + b);
    return VM38CD_OK;
}

/* 247) 31CA:44AC (0x3614C, Mod 19, 5 insns) — *(u8*)(43B3:707A(DS:9496, arg0) + 0x2F) (V57) */
Vm38cdStatus decomp_31ca_44ac(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t idx  = (nargs > 0) ? args[0] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t ptr  = call_w16_2(vm, 0x43B3u, 0x707Au, base, idx);
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, (uint16_t)(ptr + 0x2Fu));
    return VM38CD_OK;
}

/* --- mod20: 11 strategic/diplomacy/battle functions (31CA:*) --- */
Vm38cdStatus decomp_31ca_313e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = (a0 == 0x00FCu || a0 == 0x00FDu || a0 == 0x00FEu || a0 == 0x00FFu) ? 1u : 0u;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

/* ==================== Batch 25 (V70) Wave A: mod17..mod19 (+62 functions) ==================== */

Vm38cdStatus decomp_31ca_5716(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x18A6u, 0x2C8Eu, NULL, 0u, NULL);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

DEF_WRAP_A0_K(decomp_31ca_022a, 0x31CAu, 0x01C2u, 0u)

DEF_WRAP_A0_K(decomp_31ca_0236, 0x31CAu, 0x01C2u, 1u)

DEF_WRAP_A0_K(decomp_31ca_08dc, 0x31CAu, 0x083Eu, 4u)

DEF_WRAP_A0_K(decomp_31ca_08e8, 0x31CAu, 0x083Eu, 1u)

DEF_WRAP_A0_K(decomp_31ca_2476, 0x31CAu, 0x2430u, 0u)

DEF_WRAP_A0_K(decomp_31ca_2482, 0x31CAu, 0x2430u, 1u)

DEF_WRAP_A0_K(decomp_31ca_256c, 0x31CAu, 0x2430u, 2u)

DEF_WRAP_A0A1_K(decomp_31ca_044a, 0x31CAu, 0x03A4u, 0u)

Vm38cdStatus decomp_31ca_0ffc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x0F2Eu, a0, a1, 0u, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_100a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x0F2Eu, a0, a1, 1u, a2);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2fae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_0328(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t s1 = call_w16_1(vm, 0x43B3u, 0x0BB6u, a0);
    uint16_t s2 = call_w16_1(vm, 0x43B3u, 0x0886u, a0);
    if (out_ret) *out_ret = (uint16_t)(((uint16_t)(s1 + s2 * 2u)) >> 6);
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_033a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t s1 = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
    uint16_t s2 = call_w16_1(vm, 0x43B3u, 0x09D0u, a0);
    if (out_ret) *out_ret = (uint16_t)(((uint16_t)(s1 + s2 * 2u)) >> 6);
    return VM38CD_OK;
}

DEF_SUM2_GE(decomp_31ca_0242, 0x43B3u, 0x09D0u, 0x43B3u, 0x0B08u, 140u)

DEF_SUM2_GE(decomp_31ca_172a, 0x43B3u, 0x07D8u, 0x43B3u, 0x0B08u, 140u)

DEF_SUM2_GE(decomp_31ca_3af4, 0x43B3u, 0x0886u, 0x43B3u, 0x09D0u, 140u)

DEF_SUM2_GE(decomp_31ca_3e98, 0x43B3u, 0x0886u, 0x43B3u, 0x0B08u, 140u)

Vm38cdStatus decomp_31ca_2a1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_3b0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x07D8u, a0));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 17u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3c98(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x09D0u, a0) + call_w16_1(vm, 0x43B3u, 0x0D12u, a0));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a0) != 0u) v = (uint16_t)(v + 13u);
    if (out_ret) *out_ret = v;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_5394(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_40ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_507c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_5314(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_3442(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_5504(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_013e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0548(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_30b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_06ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_31ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_17b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_3d7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_0016(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_49e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod19 31CA:1ABA (0x3375A, 82 insns): select envoy & gold to recruit officer a1 */
Vm38cdStatus decomp_31ca_1aba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* mod19 31CA:2986 (0x34626, 35 insns): diplomacy mission points by cmd/fame & mode */
Vm38cdStatus decomp_31ca_2986(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_1cca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_22f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_31ca_4e7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

Vm38cdStatus decomp_31ca_18b2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_18C0; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    goto L_1906;
L_18C0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0074u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D8Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_1905; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5258u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0073u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_18FA; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7FD6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_18FA; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7F6Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0BA4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B92u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_18FA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x3532u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x187Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_1905: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
L_1906: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1bca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 168u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 168u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_1BD8; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    goto L_1C2A;
L_1BD8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x008Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D8Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_1C29; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x525Cu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0073u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x158Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x1B76u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = 0x8DD4u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0010u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x66DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_1C11; }
    stk[sp++] = 0x8DD4u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_1C11: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x170Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7E9Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_1C21; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x74FAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_1C21: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x10A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7B42u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_1C29: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
L_1C2A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4952(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 156u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 156u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B2Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x947Eu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 16u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v - 1u); }
    { if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
    { st = call_sub_ostk(vm, 0x31CAu, 0x44EEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x000Fu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0F0Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x000Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 5u); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x555Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_499D; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4982: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x498Du: goto L_498D; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x70DCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x498Du; goto L_4982; }
L_498D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4820u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x00C8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0D12u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_499D; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0862u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_499D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x005Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_49AE; }
    stk[sp++] = 0x0000u;
    goto L_49B4;
L_49AE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (16))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_49B4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0C17u;
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6CC0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_49D0; }
    goto L_49D7;
L_49D0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 38u); }
    { if (sp > 0) sp--; }
L_49D7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4b4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x62FCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x659Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x005Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_4B65; }
    stk[sp++] = 0x0000u;
    goto L_4B6A;
L_4B65: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4B6A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (16))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6FEEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0C15u;
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6CC0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_4B8F; }
    goto L_4B96;
L_4B8F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 38u); }
    { if (sp > 0) sp--; }
L_4B96: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x49E4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0446u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4BA2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_4BFB; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_4BA9; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_4BA9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4BFB; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5944u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5A76u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4850u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x485Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5944u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5A76u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (44))); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_4BF1; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 44u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_4BD6; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_4BD6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4BF1; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0D12u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4BDD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0D12u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x4C0Cu: goto L_4C0C; case 0x4C1Du: goto L_4C1D; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_4BEC; }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (44))); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v - 1u); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    goto L_4BF1;
L_4BEC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 44u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v - 1u); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
L_4BF1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B0Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x5B0Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    goto L_4BA2;
L_4BFB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4C16; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_4C00: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x46B4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x000Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 5u); }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x4C0Cu: goto L_4C0C; case 0x4C1Du: goto L_4C1D; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x555Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x00C8u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x4C0Cu; goto L_4BDD; }
L_4C0C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_4C14; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 40u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0862u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4C14: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4C2C;
L_4C16: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4C2C; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x4C1Du; goto L_4C00; }
L_4C1D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x555Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x00C8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0D12u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_4C2C; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (40))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0862u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4C2C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_5630(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 248u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 248u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0C66u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0010u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x003Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x5E9Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x53B4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x541Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5568u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5594u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5508u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5610u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x28FDu, 0x3D48u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_56a6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x19C8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x1055u, 0x4712u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x9388u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x023Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3026u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x027Fu;
    stk[sp++] = 0x018Fu;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x57E4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_56E9; }
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0D7Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_56E9; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0DC2u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    /* BITF_LD nb=0 */
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_56E2; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_56E2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_56E9; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x565Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_56F7;
L_56E9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_56F7; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0D98u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_56F2; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_56F2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_56F7; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5682u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_56F7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0E6Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5542u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x53D6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x31CAu, 0x53CAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0026u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5708; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5708: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9568u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x0CBAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3878(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 200u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 200u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    goto L_387E;
L_3828: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0064u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x257Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5B0Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
L_3835: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_383F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (10))); }
L_383F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2E98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_384D;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3847: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3849;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (1)); }
L_3849: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3850;
L_384D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (5))); }
L_3850: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_387E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x257Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3888;
    stk[sp++] = 0x0000u;
    goto L_38B1;
L_3888: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x07D8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x09D0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0003u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3892u; goto L_3828; }
L_3892: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x257Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5B0Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x389Au; goto L_3835; }
L_389A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_389F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (10))); }
L_389F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2E98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_38AA;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x38A9u; goto L_3847; }
L_38A9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38AD;
L_38AA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_o + (5))); }
L_38AD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_38B1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod19 31CA:1B3A (0x337DA) insns=31 */

Vm38cdStatus decomp_31ca_1b3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
    stk[sp++] = 0x0624u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0084u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6560u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1B54;
    stk[sp++] = 0x007Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D60u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    goto L_1B6A;
L_1B54: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x007Du;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5278u;
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = 0x8790u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x77E8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B69;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x31CAu, 0x1ABEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[--sp] : 0u);
L_1B69: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_1B6A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* V86 mod19 31CA:5730 (0x373D0) fidx=0x4F bx=0x5755 insns=21 */
Vm38cdStatus decomp_31ca_5730(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 222u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 222u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { st = call_sub_ostk(vm, 0x31CAu, 0x5634u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x43B3u, 0x30C2u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5738: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 0x0040u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5746;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 0x1000u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5747;
L_5746: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x18A6u, 0x5614u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5747: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x18A6u, 0x2CDEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x18A6u, 0x6520u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 0x0400u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5750;
    { st = call_sub_ostk(vm, 0x31CAu, 0x571Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5750: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5738;
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

