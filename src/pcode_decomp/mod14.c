/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod14 (42 functions) */
#include "../pcode_decomp_internal.h"

/* 69) 28FD:2910 (0x2B8E0, Mod 14, 7 insns) — ring counter DS:49E4 = (DS:49E4 + 1) % arg0 (V50) */
Vm38cdStatus decomp_28fd_2910(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_28fd_4ff4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x93ECu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 71) 28FD:59B8 (0x2E988, Mod 14, 2 insns) — forwarder -> 28FD:4FF4 (V50) */
Vm38cdStatus decomp_28fd_59b8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_28fd_4ff4(vm, NULL, 0u, out_ret, NULL);
}

/* 372..374) mod14_seg28FD (+3 -> 6/80) */
/* 372) 28FD:2588 (0x2B558, Mod 14, 3 insns) — static init 28FD:1698 + 28FD:1CFA */
Vm38cdStatus decomp_28fd_2588(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2A668u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x2ACCAu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

Vm38cdStatus decomp_28fd_59c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x93F6u, out_ret); }

/* 374) 28FD:3978 (0x2C948, Mod 14, 11 insns) — stream byte push *(u16*)DS:4EC2++ = (u8)arg0, ++DS:4EC6, >=254 -> DS:4EF0=1 */
Vm38cdStatus decomp_28fd_3978(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 396) 28FD:16AE (0x2A67E, Mod 14, 6 insns) — clear officer a0 court slot (43B3:0304) & assign w29=a1 (43B3:02AE) */
Vm38cdStatus decomp_28fd_16ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_43bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1196(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1fda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 423) 28FD:4BEA (0x2DBBA, Mod 14, 9 insns) — if (28FD:4B88(a0,a1)) 28FD:4B2A(a0,a1,a2) */
Vm38cdStatus decomp_28fd_4bea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_77e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_531a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_5eda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2f32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 434) 28FD:5D4C (0x2ED1C, Mod 14, 6 insns) — 28FD:5C92(a0, 19, 0, 2) */
Vm38cdStatus decomp_28fd_5d4c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t ca[4] = { (nargs > 0) ? args[0] : 0u, 19u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2EC62u, ca, 4u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 459) 28FD:4126 (0x2D0F6, Mod 14, 23 insns) — apply 28FD:40B2 to active units matching clan a0 */
Vm38cdStatus decomp_28fd_4126(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2c24(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_33de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2eb4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 495) 28FD:2924 (0x2B8F4, Mod 14, 8 insns) — random msg 1125+rand(6) -> 28FD:2782 */
Vm38cdStatus decomp_28fd_2924(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2d3a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4e78(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_32d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0efa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_325c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_31c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 532) 28FD:40AE (0x2D07E, Mod 14, 34 insns) — disperse defeated unit's officers to castle (V65) */
Vm38cdStatus decomp_28fd_40ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_149e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_0d6c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_13a4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_3b92(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_30be(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_15ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1088(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_23fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1312(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_28fd_3e94(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_5e58(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_42a6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_28fd_45c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 166u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 166u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x238Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_45DE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_4618; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x750Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_4614; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7ADAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x74EAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_4600; }
    stk[sp++] = 0x0005u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 85u); }
L_45F9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x597Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0B68u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x4606u: goto L_4606; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    goto L_4606;
L_4600: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0005u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 50u); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x4606u; goto L_45F9; }
L_4606: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0578u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a <= (int16_t)_b); } if (_tk) goto L_4613; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_4613: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
L_4614: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    goto L_45DE;
L_4618: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_463F; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_4621; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_4621: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_463F; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2074u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x024Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x158Au;
    { st = call_sub_ostk(vm, 0x28FDu, 0x5C96u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x024Fu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6122u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_463F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub_ostk(vm, 0x28FDu, 0x4516u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2ED6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_465C; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7FBAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x6FCCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_465A; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_465A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4663;
L_465C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_4663; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7DC2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4663: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_288a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3418u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x308Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0008u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = 0x0007u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4A08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

