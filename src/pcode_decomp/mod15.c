/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod15 (45 functions) */
#include "../pcode_decomp_internal.h"

/* 10) 28FD:0326 (0x292F6, Mod 15, 37 insns) — kassen_officer_avg_power */
Vm38cdStatus decomp_28fd_0326(Vm38cd *vm, const uint16_t *args,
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

/* 375..381) mod15_seg28FD (+7 -> 8/84) */
Vm38cdStatus decomp_28fd_168e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x29E2Au, out_ret); }

Vm38cdStatus decomp_28fd_364c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2C606u, out_ret); }

Vm38cdStatus decomp_28fd_4fea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2D24Cu, out_ret); }

Vm38cdStatus decomp_28fd_60c0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2F07Au, out_ret); }

/* 379) 28FD:2902 (0x2B8D2, Mod 15, 4 insns) — DS:49E4 = rand(6) via 3B1A:5C1C(6) */
Vm38cdStatus decomp_28fd_2902(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t v = call_w16_1(vm, 0x3B1Au, 0x5C1Cu, 6u);
    vm38cd_wr16(vm, vm->ds, 0x49E4u, v);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_0e5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9292u, out_ret); }

Vm38cdStatus decomp_28fd_1698(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x929Au, out_ret); }

/* 400) 28FD:1828 (0x2A7F8, Mod 15, 17 insns) — count court slots (0..255) matching clan a0 */
Vm38cdStatus decomp_28fd_1828(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2b84(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_7646(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 428) 28FD:5600 (0x2E5D0, Mod 15, 4 insns) — 28FD:5512(43B3:3572(a0)) */
Vm38cdStatus decomp_28fd_5600(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2E4E2u, &v, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 429) 28FD:560E (0x2E5DE, Mod 15, 4 insns) — 28FD:5586(43B3:3572(a0)) */
Vm38cdStatus decomp_28fd_560e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t v = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x2E556u, &v, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 430) 28FD:161A (0x2A5EA, Mod 15, 16 insns) — AI clan elimination: !1CA2 && 1EB6 -> 15AC + 112A */
Vm38cdStatus decomp_28fd_161a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_5478(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1588(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 434) 28FD:5F3E (0x2EF0E, Mod 15, 23 insns) — measure string a1 via 3B1A:598E & populate box fields +48..+4E */
Vm38cdStatus decomp_28fd_5f3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_171e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 463) 28FD:3962 (0x2C932, Mod 15, 10 insns) — read 16-bit encoded msg value */
Vm38cdStatus decomp_28fd_3962(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2e96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_32b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_77c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3a5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_3232(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_01a4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_116a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_5b9c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_029c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_2b0c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 502) 28FD:010A (0x290DA, Mod 15, 9 insns) — pct_u16(muldiv_u16(a0, 1000-a1, 1000), a2) */
Vm38cdStatus decomp_28fd_010a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1aa4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_418e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_4e54(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_137c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_1400(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_0428(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
Vm38cdStatus decomp_28fd_052c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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

/* 524) 28FD:25EA (0x2B5BA, Mod 15, 8 insns) — CWin dtor (vtable=74BA, free this+0x36) (V65) */
Vm38cdStatus decomp_28fd_25ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_2fa4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_5b32(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_0e70(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_1ab8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_3cf2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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
Vm38cdStatus decomp_28fd_05be(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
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

Vm38cdStatus decomp_28fd_54fe(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (6));
    stk[sp++] = 0x7DA8u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0BEEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_550F; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_550F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

