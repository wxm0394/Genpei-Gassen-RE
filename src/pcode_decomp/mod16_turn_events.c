/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod16 (mod16_turn_events: Turn Quota, Planar Tile Blit & Strategic Events, 22 functions) */
#include "../pcode_decomp_internal.h"

/* 11) 28FD:180E (0x2A7DE, Mod 16, 13 insns) — turn_clan_quota (V47) */
Vm38cdStatus decomp_28fd_180e_turn_clan_quota(Vm38cd *vm, const uint16_t *args,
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

/* 54) 28FD:0000 (0x28FD0, Mod 16, 7 insns) — crect_4arg(&DS:9288, 16, 280, 376, 216) (V49) */
DEF_CRECT_4ARG(decomp_28fd_0000_init_rect_9288, 0x9288u, 16u, 280u, 376u, 216u)

/* 55) 28FD:3D68 (0x2CD38, Mod 16, 7 insns) — crect_4arg(&DS:93D4, 16, 280, 376, 216) (V49) */
DEF_CRECT_4ARG(decomp_28fd_3d68_init_rect_93d4, 0x93D4u, 16u, 280u, 376u, 216u)

/* 143) 28FD:28F2 (0x2B8C2, Mod 16, 5 insns) — format officer name via 43B3:170E + 28FD:3E98 (V53) */
Vm38cdStatus decomp_28fd_28f2_fmt_officer_name(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_28fd_5058_planar_tile_blit(Vm38cd *vm, const uint16_t *args,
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

/* 146) 28FD:147A (0x2A44A, Mod 16, 21 insns) — castle active lord eligibility check (V53) */
Vm38cdStatus decomp_28fd_147a_castle_lord_eligible(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_28fd_3ef2_fmt_msg_158a(Vm38cd *vm, const uint16_t *args,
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

/* 152) 28FD:23D2 (0x2B3A2, Mod 16, 22 insns) — randomize +0x45 stat for officers in clan (V54) */
Vm38cdStatus decomp_28fd_23d2_rand_clan_off_stat45(Vm38cd *vm, const uint16_t *args,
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

/* 154) 28FD:4DCA (0x2DD9A, Mod 16, 56 insns) — battle/duel side setup writing DS:4F2A..4F34 (V54) */
Vm38cdStatus decomp_28fd_4dca_setup_battle_sides(Vm38cd *vm, const uint16_t *args,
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
Vm38cdStatus decomp_28fd_0b44_find_castle_pair_target(Vm38cd *vm, const uint16_t *args,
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

Vm38cdStatus decomp_1055_26e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_26FF; }
L_26F3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x1055u, 0x25A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2814;
L_26FF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27D0; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    goto L_278B;
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
L_270B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2715: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
L_2716: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x2078u, 0x550Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_271F;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_271F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2721u; } goto L_270B; }
L_2721: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2723u; } goto L_2715; }
L_2723: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x5854u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x272Bu; } goto L_270B; }
L_272B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x272Du; } goto L_2715; }
L_272D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x5E52u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2735u; } goto L_2715; }
L_2735: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x638Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2739;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2739: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x273Bu; } goto L_270B; }
L_273B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x273Du; } goto L_2715; }
L_273D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x63C4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2745u; } goto L_2715; }
L_2745: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x644Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2749;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2749: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x274Bu; } goto L_270B; }
L_274B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x274Du; } goto L_2715; }
L_274D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x6B62u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2755u; } goto L_2715; }
L_2755: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x6C50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2759;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2759: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x275Bu; } goto L_270B; }
L_275B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x275Du; } goto L_2715; }
L_275D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x6CA6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2765u; } goto L_2715; }
L_2765: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x6D3Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2769;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2769: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x276Bu; } goto L_270B; }
L_276B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x276Du; } goto L_2715; }
L_276D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x6D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-3591));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x277Du; } goto L_2715; }
L_277D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x22B6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2784u; } goto L_26F3; }
L_2784: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2786u; } goto L_2716; }
L_2786: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x22EAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_278A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_278B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x279Du;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2791;
    PCODE_PUSH_BP16(-40);
L_2791: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xFD20u, _w); }
    goto L_2797;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2798; }
L_2797: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
L_2798: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = (uint32_t)(int32_t)(int16_t)_w; stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = (uint32_t)(int32_t)(int16_t)_w; stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    goto L_278A;
L_279D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27C2; }
    PCODE_PUSH_BP16(6);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27A4u; } goto L_2716; }
L_27A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_27B5;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27AAu; } goto L_26F3; }
L_27AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27ACu; } goto L_2716; }
L_27AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3C22u, 1);
    PCODE_PUSH_BP16(6);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27B1u; } goto L_2716; }
L_27B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3F46u, 1);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_27B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x011Au;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x1055u, 0x2630u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27C0;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08A8u, _w); }
L_27C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_27CE;
L_27C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27CE;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27C7u; } goto L_26F3; }
L_27C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27C9u; } goto L_2716; }
L_27C9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x24CCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_27CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2814;
L_27D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27DE; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27DAu; } goto L_270B; }
L_27DA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2814;
L_27DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0008u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2814; }
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 82u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x2284u);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27F5; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB0(0x3B1Au, 0x0CD4u);
L_27F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2814; }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 86u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 84u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1494u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2814; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0119u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x1055u, 0x236Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2814;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x2660u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2814: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-410)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-24);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x007Cu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 130u)); }
    PCODE_POP_BP16(-48);
    PCODE_POP_BP16(-44);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x01FEu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 186u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x00D8u;
    stk[sp++] = 0x0178u;
    stk[sp++] = 0x0118u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0xE9E8u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x060Au);
    stk[sp++] = 0x258Fu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x4D77u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(12);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (54)), _w); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2855;
    stk[sp++] = 0x0000u;
    goto L_285B;
L_2855: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_285B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(6);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_o + 78u), (uint8_t)(_v & 0xFFu)); }
    PCODE_PEEK_BP16(-24);
    PCODE_POP_BP16(-22);
L_2867: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_288C; }
L_286C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2876;
    goto L_288C;
L_2876: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2879u; } goto L_286C; }
L_2879: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2881; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x287Fu; } goto L_286C; }
L_287F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
L_2881: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 78u);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_2867;
L_288C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0010u;
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(-30);
L_289B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0018u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
L_28A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 89u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (78))); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28AFu; } goto L_289B; }
L_28AF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 89u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28B3u; } goto L_28A2; }
L_28B3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 91u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 91u);
L_28B9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 81u);
L_28BD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-24);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 32u);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 79u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 79u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28D5u; } goto L_28B9; }
L_28D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_CALL_SUB_POP(0x43B3u, 0x429Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
L_28DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 79u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-26);
L_28E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 4u);
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 83u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28EEu; } goto L_28DC; }
L_28EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28F1u; } goto L_28E2; }
L_28F1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 87u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x002Cu);
    if (sp > 0) sp--;
    stk[sp++] = 0x000Fu;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x002Cu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8044u;
    PCODE_CALL_SUB0(0x1055u, 0x212Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_2904: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (78))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_294E; }
    stk[sp++] = 0x003Du;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2915;
    stk[sp++] = 0x0000u;
    goto L_2936;
L_2915: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3328));
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 87u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 89u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0018u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-24);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = 0x0018u;
    { uint16_t _o = (uint16_t)(vm->bp + 0x0006u); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 54u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2936: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
L_2937: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 56u);
    PCODE_PUSH_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2942u; } goto L_2937; }
L_2942: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (sp > 0) sp--;
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2949u; } goto L_2937; }
L_2949: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x1055u, 0x236Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_2904;
L_294E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC60u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2974;
    stk[sp++] = 0x0014u;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_295B;
    stk[sp++] = 0x0000u;
    goto L_2967;
L_295B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x01FFu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2960u; } goto L_28DC; }
L_2960: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 64u);
    stk[sp++] = 0x000Cu;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB0(0x1055u, 0x2660u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2967: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 76u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    if (sp > 0) sp--;
L_2974: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-32);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 500u), _v); }
    PCODE_PUSH_BP16(-34);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDAA0u);
    stk[sp++] = 0xBFF2u;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_POP_BP16(-42);
    stk[sp++] = 0x4D77u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_298A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x298Cu; } goto L_2904; }
L_298C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_29A2; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2991u; } goto L_2937; }
L_2991: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
L_2992: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-26);
    PCODE_PEEK_BP16(-24);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2999;
    goto L_299F;
L_2999: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    if (sp > 0) sp--;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_299F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_298A;
L_29A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC60u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_29AF;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x29ABu; } goto L_2992; }
L_29AB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_29AD;
    goto L_29AF;
L_29AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x29AFu; } goto L_2999; }
L_29AF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0xBFF2u;
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x236Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB0(0x1055u, 0x2660u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0007u;
    if (sp > 0) sp--;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 83u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    stk[sp++] = 0x0008u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x29E4u; } goto L_28BD; }
L_29E4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0003u);
    stk[sp++] = 0xBFF2u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), _w); }
    PCODE_POP_BP16(-44);
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2A1F; }
L_29F1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0D00u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2A11; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (78))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3328));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2A06; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2A06: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2A11;
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-3328));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x7D66u, _w); }
    goto L_2A1E;
L_2A11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x01FFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2A1E; }
L_2A18: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x029Eu, _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x7D66u, _w); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_2A1E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2A25;
L_2A1F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2A25; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2A25u; } goto L_2A18; }
L_2A25: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x934Eu);
    stk[sp++] = 0xBFF2u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(8);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xFC60u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC60u);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2A4D; }
L_2A38: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x005Du;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2A42;
    stk[sp++] = 0x0000u;
    goto L_2A4A;
L_2A42: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x00C8u;
L_2A45: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0070u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_2A4A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-22);
    goto L_2A58;
L_2A4D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2A4Fu; } goto L_2A38; }
L_2A4F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2A52;
    stk[sp++] = 0x0000u;
    goto L_2A57;
L_2A52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x00A8u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2A57u; } goto L_2A45; }
L_2A57: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-22);
L_2A58: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (sp > 0) sp--;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(-22);
L_2A64: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2A6A;
    goto L_2A6C;
L_2A6A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2A6Cu; } goto L_2999; }
L_2A6C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PEEK_BP16(-24);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 466u), _v); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5629u);
    stk[sp++] = 0xFC16u;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2B16;
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x68EAu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x66E2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x80E0u);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1FE8u);
    stk[sp++] = 0xFC16u;
    PCODE_POP_BP16(-40);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8044u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 32u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x8044u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-46);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8BFCu);
    stk[sp++] = 0xFC16u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2ABC;
    PCODE_POP_BP16(-40);
L_2ABC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
L_2AC3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(54274);
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0003u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x258Fu, _w); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-230)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) sp--;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x66E2u);
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(-36);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-176)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-352);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-246)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2AFC; }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2AFC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-32);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-230)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
L_2B11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x7D66u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
L_2B16: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-205);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2B21; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-16);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B24;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x7D66u, _w); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2B21: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-238)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_2B24: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B28u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2B28: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-234))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-300)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x07C8u);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B37u; } goto L_29F1; }
L_2B37: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B3F;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_POP_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
L_2B3F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2B46; }
    PCODE_POP_BP16(-20223);
L_2B46: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-44);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2B4D;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-36);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
L_2B4D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2B52; }
    PCODE_POP_BP16(1534);
L_2B52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0009u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B5B;
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0007u;
L_2B5B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-2)), ((uint32_t)_h << 16) | _lo); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(308);
    PCODE_POP_BP16(6705);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B69u; } goto L_2A64; }
L_2B69: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 4u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2B71; }
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_2B71: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-224)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-256);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-14);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B83u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2B83: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B89;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-26);
L_2B89: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1FE8u);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-490)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-38);
    stk[sp++] = 0x0003u;
    goto L_2B9E;
L_2B9E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0003u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BAC;
    PCODE_CALL_SUB0(0x2078u, 0x0E34u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-220)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-26);
L_2BAC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2BB0u; } goto L_2A6C; }
L_2BB0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 8u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2BBC; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    PCODE_PUSH_BP16(12);
L_2BBC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-224)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3360u);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-490)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 0x0003u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = 0x0003u;
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-510)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0003u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BE6;
    PCODE_PUSH_BP16(-338);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-220)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-26);
L_2BE6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2BEAu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2BEA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 5u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2BF3; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    PCODE_PUSH_BP16(12);
L_2BF3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-224)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-178)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2C0A;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2C07u; } goto L_2AC3; }
L_2C07: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2C0Au; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2C0A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(27138);
    PCODE_PUSH_BP16(-38);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(12);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (11)), _w); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2C19; }
    stk[sp++] = 0x005Fu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C1B;
L_2C19: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C1E;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C1B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C22;
L_2C1E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_2C22: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 3u) & 0x000Fu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2C32; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C32: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-372);
    PCODE_PUSH_BP16(12);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-2)), 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 139u)); }
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C52;
L_2C4D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
L_2C50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_2C52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 4u) & 0x0003u);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C63;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_2C63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x005Fu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C74;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 255u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-226)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C84;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C84: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 255u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C97;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C9A;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C97: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
L_2C9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 139u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    PCODE_PUSH_BP16(4);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x007Fu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2CA8u; } goto L_2B11; }
L_2CA8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-14078);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2CB0;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
L_2CB0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 87u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_POP_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2CBA;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
L_2CB7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-48);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_2CBA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2CBDu; } goto L_2CB7; }
L_2CBD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-496);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2CC5; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-512);
L_2CC5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_POP_BP16(-38);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(53456);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-496);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2CDB; }
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
L_2CDB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xAB9Fu);
    PCODE_PUSH_BP16(-30);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2CF0; }
    PCODE_PUSH_BP_ADDR(30348);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(-48);
L_2CF0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    if (sp > 0) sp--;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) sp--;
L_2CF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2CFFu; } goto L_2CF9; }
L_2CFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-142)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
L_2D0C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2D18;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x3C4Fu, (uint8_t)(_w & 0xFFu)); }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2D18: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    PCODE_POP_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-50);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2D25;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2D25;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2D25: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_POP_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0036u, (uint8_t)(_w & 0xFFu)); }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2D41;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-38);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
L_2D41: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-176)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 13u);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-176)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    stk[sp++] = 0xBFF2u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(12);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9221u);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-12);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-8)), 0u);
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2D91; }
L_2D91: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2D93u; } goto L_2C4D; }
L_2D93: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2D96u; } goto L_2C50; }
L_2D96: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(262);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2D9Au; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2D9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x7D66u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DB0;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_POP_BP16(32387);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_2DB0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x7D66u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 3u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DCA;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2DCA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x7B38u, (uint8_t)(_w & 0xFFu)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
L_2DD2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-50);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2DDAu; } goto L_2DD2; }
L_2DDA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x7D66u, (uint8_t)(_w & 0xFFu)); }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
L_2DE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    PCODE_POP_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-46);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2DE9u; } goto L_2DE1; }
L_2DE9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DEF;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2DEF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_POP_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x55FCu, (uint8_t)(_w & 0xFFu)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2DFDu; } goto L_2CFF; }
L_2DFD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 11u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2E0Au; } goto L_2D0C; }
L_2E0A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E13; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2E13: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
L_2E1A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2E22u; } goto L_2E1A; }
L_2E22: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-300)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0119u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E3A; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0119u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
L_2E3A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-38);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E3F; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    stk[sp++] = 0x0009u;
L_2E3F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E43; }
    PCODE_PUSH_BP_ADDR(8202);
L_2E43: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2E5F; }
    PCODE_POP_BP16(-38);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0009u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2E53;
    PCODE_PUSH_BP_ADDR(53408);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2E53: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, _s, (uint16_t)(_o + 106u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_2E5F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0119u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    PCODE_POP_BP16(-38);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E68; }
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
L_2E68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0009u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E6E; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x08A8u);
    PCODE_PUSH_BP_ADDR(-26);
L_2E6E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 62u);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0119u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E85; }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-38);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
L_2E85: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2E8E; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, _s, (uint16_t)(_o + 44u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_2E8E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-68))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0009u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_2EAB; }
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0009u;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2EB2;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 278u), _v); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-18)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_2EAB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
L_2EB2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6260u);
    PCODE_PUSH_BP16(8);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(12);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-12);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-8)), 0u);
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0003u;
L_2ED8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2EE2u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2EE2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x6021u, (uint8_t)(_w & 0xFFu)); }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 9u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-244)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2EF6;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-300))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
L_2EF6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
L_2EF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2F00u; } goto L_2EF8; }
L_2F00: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-38);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-176)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xBFF2u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 13u);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-176)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    stk[sp++] = 0xBFF2u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(12);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0000u);
    PCODE_PUSH_BP16(-34);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(54274);
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-230)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x003Fu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x000Fu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x0003u);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-114)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 9u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-244)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F6B;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-324))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2F6D;
L_2F6B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2F70;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2F6D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2F72;
L_2F70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
L_2F72: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F76;
    PCODE_PUSH_BP16(12);
L_2F76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0xDD8Eu;
    PCODE_PUSH_BP_ADDR(-38);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-34);
    goto L_2F83;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F88;
L_2F83: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0xDD8Eu;
L_2F88: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-38);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-22);
    goto L_2F91;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 101u);
L_2F91: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC31u);
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-110)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-36);
    goto L_2FA5;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
L_2FA5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-34);
    goto L_2FB3;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FB8;
L_2FB3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-38);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
L_2FB8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-254)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(12);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    PCODE_POP_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FC8;
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FC9;
L_2FC8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-28);
L_2FC9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-204)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_2FD1;
    PCODE_PUSH_BP_ADDR(-30);
    goto L_2FD4;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
L_2FD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FD9;
L_2FD4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-42);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
L_2FD9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-34);
    goto L_2FE1;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x258Fu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FE6;
L_2FE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-42);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-372);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
L_2FE6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x7D66u;
    PCODE_PUSH_BP_ADDR(-38);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 150u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x005Fu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) sp--;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5677u);
    PCODE_PUSH_BP16(12);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    stk[sp++] = 0xFFFFu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x300Eu; } goto L_2ED8; }
L_300E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-27340)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (125))); }
    PCODE_POP_BP16(-22);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (-22)), _w); }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3035; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    stk[sp++] = 0x7D66u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_3035: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-62)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xFD20u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_304A;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    stk[sp++] = 0x7D66u;
L_304A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-244)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3055; }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
L_3055: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_313F; }
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-44);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-62)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(12);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; case 0x2879u: goto L_2879; case 0x287Fu: goto L_287F; case 0x28AFu: goto L_28AF; case 0x28B3u: goto L_28B3; case 0x28D5u: goto L_28D5; case 0x28EEu: goto L_28EE; case 0x28F1u: goto L_28F1; case 0x2942u: goto L_2942; case 0x2949u: goto L_2949; case 0x2960u: goto L_2960; case 0x298Cu: goto L_298C; case 0x2991u: goto L_2991; case 0x29ABu: goto L_29AB; case 0x29AFu: goto L_29AF; case 0x29E4u: goto L_29E4; case 0x2A25u: goto L_2A25; case 0x2A4Fu: goto L_2A4F; case 0x2A57u: goto L_2A57; case 0x2A6Cu: goto L_2A6C; case 0x2B28u: goto L_2B28; case 0x2B37u: goto L_2B37; case 0x2B69u: goto L_2B69; case 0x2B83u: goto L_2B83; case 0x2BB0u: goto L_2BB0; case 0x2BEAu: goto L_2BEA; case 0x2C07u: goto L_2C07; case 0x2C0Au: goto L_2C0A; case 0x2CA8u: goto L_2CA8; case 0x2CBDu: goto L_2CBD; case 0x2CFFu: goto L_2CFF; case 0x2D93u: goto L_2D93; case 0x2D96u: goto L_2D96; case 0x2D9Au: goto L_2D9A; case 0x2DDAu: goto L_2DDA; case 0x2DE9u: goto L_2DE9; case 0x2DFDu: goto L_2DFD; case 0x2E0Au: goto L_2E0A; case 0x2E22u: goto L_2E22; case 0x2EE2u: goto L_2EE2; case 0x2F00u: goto L_2F00; case 0x300Eu: goto L_300E; case 0x3249u: goto L_3249; case 0x331Eu: goto L_331E; case 0x333Cu: goto L_333C; case 0x333Fu: goto L_333F; case 0x3345u: goto L_3345; case 0x3362u: goto L_3362; case 0x3384u: goto L_3384; case 0x33B4u: goto L_33B4; case 0x33B8u: goto L_33B8; case 0x33EAu: goto L_33EA; case 0x343Du: goto L_343D; case 0x3473u: goto L_3473; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (26))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x00C9u;
    if (sp > 0) sp--;
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    stk[sp++] = 0x0003u;
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x8054u); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x8054u, (uint16_t)((int)_ov + (-118))); }
    PCODE_PUSH_BP_ADDR(-30);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_309D;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_309D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-204);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-251)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_POP_BP16(6710);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-44);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 208u), _v); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(61648);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 124u), _v); }
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_311F;
    PCODE_PEEK_BP16(-512);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3124;
L_311F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x3360u); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x3360u, (uint16_t)((int)_ov + (104))); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
L_3124: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
L_313F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x258Fu, _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_POP_BP16(-40);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) - (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0x7D66u;
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-38);
    stk[sp++] = 0x0003u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = 0x7849u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3169; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) sp--;
L_3169: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 174u), _v); }
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0003u;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
L_31E9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 24u), _v); }
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
L_31F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_31FF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) sp--;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0AB8u);
    PCODE_PUSH_BP16(12);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x39E8u);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
L_320F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x80E0u);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0046u);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xFE30u);
    PCODE_PUSH_BP16(-40);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0014u);
    PCODE_PUSH_BP16(-40);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3227;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_322A;
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3227: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
L_322A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 139u)); }
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3234;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3234: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 139u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    PCODE_PUSH_BP16(96);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3244;
    PCODE_POP_BP16(-28);
L_3244: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3249u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_3249: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_324D;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3250;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_324D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
L_324E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 278u)); }
L_3250: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 86u)); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
L_3264: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(54274);
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Eu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0003u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3297;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_PUSH_BP16(12);
L_3297: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 4u) & 0x000Fu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_32A4; }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_32A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-109)), 0u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Cu;
    stk[sp++] = 0xFC16u;
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 308u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDDFCu);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x00C9u;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB0(0x1055u, 0x1FBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_32EA;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-20);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-142)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 0x7D66u;
    stk[sp++] = 0x0003u;
L_32EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x258Fu, _w); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-154)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x003Fu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x000Fu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x0003u);
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x003Fu);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((stk[sp - 1] >> 0u) & 0x000Fu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-240)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3312; }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3316;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
L_3312: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
L_3316: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7D66u);
L_3318: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x331Eu; } goto L_3318; }
L_331E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x258Fu, _w); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-18)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3331;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x6392u, (uint8_t)(_w & 0xFFu)); }
L_3331: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x333Cu; } goto L_31F6; }
L_333C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x333Fu; } goto L_31E9; }
L_333F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-234)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-20);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3345u; } goto L_31FF; }
L_3345: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3351; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
L_3351: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-244)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3362; }
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3362u; } goto L_3264; }
L_3362: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_CALL_SUB0(0x1055u, 0xA815u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_336C; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_336F;
    stk[sp++] = 0x0003u;
L_336C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3372;
    stk[sp++] = 0x0007u;
L_336F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
L_3372: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
L_3375: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_337E; }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_337E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP_ADDR(-36);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3384u; } goto L_320F; }
L_3384: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1681u);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x105Eu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-20);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-6)), 0u);
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x33B4u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_33B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x33B8u; } goto L_324E; }
L_33B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xE304u);
    PCODE_PUSH_BP16(-42);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8E21u);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-112)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0007u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7902u);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x005Fu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_33E0;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_33E3;
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_33E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_33E3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x33EAu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_33EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5472u);
    if (sp > 0) sp--;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-490)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_PUSH_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-200)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-36);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    PCODE_PUSH_BP_ADDR(-7914);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_POP_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3405;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-174)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
L_3405: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, 0x0405u, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1504u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0DBDu);
    PCODE_POP_BP16(-42);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3418; }
    PCODE_CALL_SUB0(0x1055u, 0x8D00u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(12);
L_3418: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(12);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3427;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
L_3427: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-28);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-174)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x005Fu;
    if (sp > 0) sp--;
L_3435: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x343Du; } goto L_3435; }
L_343D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-16);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-142)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-40);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0119u);
    PCODE_CALL_SUB0(0x1055u, 0x7800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-72)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    PCODE_PUSH_BP_ADDR(5814);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_345C;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xFD23u, (uint8_t)(_w & 0xFFu)); }
L_345C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-16);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-4);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-4)), 0u);
    stk[sp++] = 0xDD8Eu;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-38);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3473u; } goto L_3375; }
L_3473: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_7070(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 350u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    PCODE_POP_BP16(-24);
L_7078: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x000Du;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PEEK_BP16(-24);
    goto L_708A;
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x000Bu;
    PCODE_POP_BP16(-24);
L_7089: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_708A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7096u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-50);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (498))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    goto L_7089;
L_7096: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_709E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-34);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_70D0; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_70CD; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_70CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_709E;
L_70D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_70D5;
    goto L_7078;
L_70D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_70DC; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_70DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_70E2;
    goto L_7078;
L_70E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_3194(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 136u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x002Du;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_31AF; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
L_31A1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_31A5; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_31A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x31D8u: goto L_31D8; case 0x3221u: goto L_3221; case 0x3250u: goto L_3250; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_31AF;
    PCODE_CALL_SUB0(0x18A6u, 0x46F4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(4);
L_31AF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x3060u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_31C2;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3245;
L_31C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_31D0; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1102u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x310Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3245;
L_31D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FD6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_321B;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-28);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x31D8u; } goto L_31A1; }
L_31D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_321B;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_321B;
L_31E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x31D8u: goto L_31D8; case 0x3221u: goto L_3221; case 0x3250u: goto L_3250; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_31F0;
    goto L_3219;
L_31F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3212; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8790u);
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3210;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0220u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3210: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3219;
L_3212: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8790u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FBAu, 1);
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x18A6u, 0x2FA8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3219: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3245;
L_321B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FD6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3243;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3221u; } goto L_31E1; }
L_3221: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_322E;
    goto L_3242;
L_322E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3236; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8790u);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    goto L_3242;
L_3236: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6DF0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_323F; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8790u);
    PCODE_POP_BP16(-24);
L_323F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
L_3242: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3245;
L_3243: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3245: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FD6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3250u; } goto L_3250; }
L_3250: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7C02u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Bu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_POP_BP16(-22);
L_3258: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3269; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3265;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3265: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_3258;
L_3269: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0x0006u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(498);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0547u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3272; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Bu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_3272: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0xB838u;
    PCODE_CALL_SUB0(0x18A6u, 0x7D16u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0x5217u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8254u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) sp--;
    PCODE_POP_BP16(-22);
L_3282: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_32CA; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x26E8u, 4);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_32B4;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FD6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3296; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3296: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_32B4;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_32B2; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0062u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x3B1Au, 0x19DAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
L_32B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_32C7;
L_32B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FD6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_32C7; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x016Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0068u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
L_32C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3282;
L_32CA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0x5217u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x02DDu, (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x33B8u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_16b4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 164u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_CALL_SUB0(0x43B3u, 0x31ACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_16C2; }
    goto L_1746;
L_16C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_16D0;
    goto L_1746;
L_16D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x8790u;
    PCODE_POP_BP16(-24);
L_16D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_16D7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_170A; }
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1705;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74BAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_16E7;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_16E7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1705;
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_1705; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_16FE; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_16FE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1705;
    PCODE_PUSH_BP16(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_POP_BP16(-22);
    goto L_170A;
L_1705: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_16D5;
L_170A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_1743; }
    stk[sp++] = 0x0005u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PEEK_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BA4u, 2);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_1743; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74CAu, 1);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1732;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0226u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_173C;
L_1732: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0227u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_173C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5C96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1743: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x2078u;
    PCODE_CALL_SUB0(0x18A6u, 0x2E64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1746: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x380Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-234);
    PCODE_CALL_SUB0(0x18A6u, 0x2E64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x1FF00u) | ((_v << 8u) & 0x1FF00u))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDA00u);
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_1756: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1764; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_1761; }
    PCODE_PUSH_BP16(-22);
    goto L_1765;
L_1761: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_1756;
L_1764: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_1765: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x380Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8E02u, _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x416Cu);
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x2078u, 0x3118u);
    PCODE_PUSH_BP16(24599);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-22);
L_1774: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0010u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1792; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_178F; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_178F; }
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-24);
L_178F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_1774;
L_1792: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x380Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (208))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9244u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_POP_BP16(6150);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x43B3u, 0x31ACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x2078u, 0x503Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_17AB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0010u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_17CB; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_17BC; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_17C8;
L_17BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_17C8; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_17C8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_17AB;
L_17CB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74BAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1618u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x63C6u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BA4u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_17DF;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74CAu, 1);
    goto L_17E2;
L_17DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x1055u, 0x0704u, 4);
L_17E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1801;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_17EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1800; }
L_17EF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9258u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 43u);
    PCODE_PUSH_BP16(-24);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x17FBu: goto L_17FB; case 0x1809u: goto L_1809; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_17FD; }
    PCODE_PUSH_BP16(8);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x17FBu; } goto L_17EF; }
L_17FB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    goto L_1800;
L_17FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_17EA;
L_1800: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1805;
L_1801: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x5C96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x2E64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1805: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1809u; } goto L_16D7; }
L_1809: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x18A6u, 0x2E64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0xFFFFu) | ((_v << 0u) & 0xFFFFu))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8C00u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 4u);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP_ADDR(26304);
L_1816: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1827; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_1824; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1824: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_1816;
L_1827: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5e4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9243u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5E60;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9243u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9243u, (uint8_t)(_w & 0xFFu)); }
L_5E60: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x2078u, 0x503Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5E68;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 5u);
L_5E68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4588u);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_o + 5u), (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x4588u;
    stk[sp++] = 0x457Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x76AEu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5E7D;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x5A64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5E87;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x5E1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5E87;
L_5E7D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5E86u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
L_5E80: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5E88;
    PCODE_PUSH_BP16(-42);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5E87;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (478))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_5E87: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
L_5E88: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDE07u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xF50Du);
    PCODE_CALL_SUB0(0x3B1Au, 0x30C0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    goto L_5E80;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0728u);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP_ADDR(-26);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-162)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_CALL_SUB0(0x2078u, 0x5E1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x4A5Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5EA1; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA013u);
    PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0A00u);
L_5EA1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x005Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x0178u;
    stk[sp++] = 0x0118u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x418Eu;
    PCODE_CALL_SUB0(0x2078u, 0x5E1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x4A5Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0000u);
    PCODE_PEEK_BP16(-468);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x7416u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x2078u, 0x503Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5ECF;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x5E1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x76AEu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5ECA;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x5E1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x2078u, 0x5A64u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5ECB;
L_5ECA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5ECB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5ECF;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5ECF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x7D66u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-32);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5ED4; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_5ED4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_PUSH_BP16(-36);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_1f36(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 212u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x042Cu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1E1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1F46;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 18u);
L_1F46: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1F5F;
    stk[sp++] = 0x043Fu;
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1F52;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_1F52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    goto L_1F60;
L_1F5F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1F60: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x089Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x2E7Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x576Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x00F2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x0A28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x1464u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xAE01u);
    stk[sp++] = 0x0008u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x0441u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x0A28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1F81;
    stk[sp++] = 0x043Du;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x0A28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_1FCF;
L_1F81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-414);
L_1F85: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1F8B;
    goto L_1FCD;
L_1F8B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0191u;
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0CEEu, 2);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-415);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1FA4;
    goto L_1FCD;
L_1FA4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x79EEu, 2);
    stk[sp++] = 0x93E4u;
    stk[sp++] = 0xDD60u;
    PCODE_PUSH_BP16(-414);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F28u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1FC2;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FC1;
    goto L_1FCD;
L_1FC1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1FC7;
L_1FC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-413);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1E1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1FC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-414);
    goto L_1F85;
L_1FCD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1FCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FD4;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1FD4u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_1FD4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP16(-46);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0EB8u);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB0(0x28FDu, 0x2E7Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (62))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_1FE2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1FF7; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FF4;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FF4;
    stk[sp++] = 0x0001u;
    goto L_1FF8;
L_1FF4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_1FE2;
L_1FF7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1FF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x089Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_o + 472u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9378u);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_PEEK_BP16(-448);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_200E; }
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    goto L_201E;
L_200E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_201A; }
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_POP_BP16(-22);
    goto L_201E;
L_201A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x28FDu, 0x3D90u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    PCODE_POP_BP16(-22);
L_201E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 0x0449u)); }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x089Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2578(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9444u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_258A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9444u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9444u, (uint8_t)(_w & 0xFFu)); }
L_258A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D30u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_25AC;
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
L_259B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5512u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D50u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x00E4u;
L_25A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_25B5;
L_25AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00E3u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_25B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x5512u;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x76AEu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    goto L_25D1;
    stk[sp++] = 0x1000u;
    PCODE_POP_BP16(-22);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x25DDu: goto L_25DD; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x2000u;
    PCODE_POP_BP16(-22);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x25DDu: goto L_25DD; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x3000u;
    PCODE_POP_BP16(-22);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x25DDu: goto L_25DD; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x25DDu: goto L_25DD; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_25D1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x25DDu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_25D7; }
    PCODE_PUSH_BP16(-42);
L_25D7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 240u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_25DD;
    PCODE_PUSH_BP16(242);
    PCODE_PUSH_BP16(-42);
L_25DD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2628;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_25F3; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00E8u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    goto L_2624;
L_25F3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0020u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    PCODE_PEEK_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_261C; }
    PCODE_PUSH_BP16(-26);
    PCODE_PEEK_BP16(-32);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_261C;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2618; }
    stk[sp++] = 0x00E5u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    goto L_261C;
L_2618: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00E6u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
L_261C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x261Eu; } goto L_259B; }
L_261E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00E7u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2622u; } goto L_25A4; }
L_2622: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2624: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8000u;
    PCODE_POP_BP16(-30);
L_2628: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x1055u, 0x3F02u, 1);
    PCODE_PUSH_BP16(-30);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC2Fu);
    PCODE_PUSH_BP16(21778);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x003Eu) | ((_v << 1u) & 0x003Eu))); }
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PUSH_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_263C;
    PCODE_POP_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_263C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9429u);
L_263C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x158Au);
    stk[sp++] = 0x0006u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_2643: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2653; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_264F; }
    stk[sp++] = 0x0001u;
    goto L_2654;
L_264F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_2643;
L_2653: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_2654: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-46);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x01E2u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2684; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
L_2668: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2676; }
    PCODE_PUSH_BP16(-26);
L_266E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_2668;
L_2676: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2684;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2684;
    stk[sp++] = 0x0005u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2682u; } goto L_266E; }
L_2682: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26AC;
L_2684: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_268B;
    stk[sp++] = 0x0006u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2689u; } goto L_266E; }
L_2689: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26AC;
L_268B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0014u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_269C; }
    stk[sp++] = 0x008Eu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_269C;
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x269Au; } goto L_266E; }
L_269A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26AC;
L_269C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_26AC; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x936Au);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_26A6; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_26A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_26AC;
    stk[sp++] = 0x0008u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x26ACu; } goto L_266E; }
L_26AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_26B2;
    stk[sp++] = 0x0009u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x26B2u; } goto L_266E; }
L_26B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C8u);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x060Eu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0004u);
    PCODE_POP_BP16(-434);
L_26C4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP_ADDR(-46);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    PCODE_PEEK_BP16(-50);
    stk[sp++] = 0x5590u;
    PCODE_PUSH_BP_ADDR(-46);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0x0D00u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2700; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-50);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3327));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_26E3; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_26E3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-52);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2700;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 0xF300u)); }
    PCODE_PUSH_BP_ADDR(-46);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x5322u;
    PCODE_PUSH_BP16(-48);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2707;
L_2700: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0B01u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2707; }
    goto L_2721;
L_2707: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2710;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x94C0u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2714;
L_2710: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2718;
L_2714: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    goto L_2721;
L_2718: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x8000u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_271F;
    goto L_2721;
L_271F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26C4;
L_2721: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x32CEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x6704u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x2FB2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4C60u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51FAu);
    PCODE_POP_BP16(-28);
    PCODE_POP_BP16(-46);
    PCODE_CALL_SUB_POP(0x31CAu, 0x0BE2u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x6704u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-48);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C2u);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-434);
    stk[sp++] = 0x00D8u;
    stk[sp++] = 0x0178u;
    stk[sp++] = 0x0118u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x51FAu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x6704u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0082u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0xBE92u;
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x01E2u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0008u;
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7218u);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-506);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-217)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2774; }
    goto L_277A;
L_2774: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_277C; }
L_277A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2784;
L_277C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2787;
L_2784: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    goto L_2797;
L_2787: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x158Au);
    PCODE_PEEK_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2796; }
    PCODE_PUSH_BP16(-22);
    goto L_2797;
L_2796: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_2797: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D50u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_POP_BP16(-48);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8516u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x31CAu, 0x32CEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_27AB;
    goto L_281E;
L_27AB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00ECu;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27DE;
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27BE;
    stk[sp++] = 0x00EFu;
    PCODE_POP_BP16(-22);
    goto L_27DC;
L_27BE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x00C8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_27C9; }
    stk[sp++] = 0x00F0u;
    PCODE_POP_BP16(-22);
    goto L_27DC;
L_27C9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_27D9; }
    stk[sp++] = 0x00ECu;
    PCODE_POP_BP16(-22);
    goto L_27DC;
L_27D9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00EDu;
    PCODE_POP_BP16(-22);
L_27DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_281B;
L_27DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_27EC; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0005u;
L_27E5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27E7; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_27E7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2806;
L_27EC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x00C8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_27F7; }
    stk[sp++] = 0x00F0u;
    PCODE_POP_BP16(-22);
    goto L_2804;
L_27F7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2801; }
    stk[sp++] = 0x00ECu;
    PCODE_POP_BP16(-22);
    goto L_2804;
L_2801: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00EDu;
    PCODE_POP_BP16(-22);
L_2804: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_281B;
L_2806: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2818; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2813u; } goto L_27E5; }
L_2813: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2818;
    stk[sp++] = 0x00ECu;
    PCODE_POP_BP16(-22);
    goto L_281B;
L_2818: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00EDu;
    PCODE_POP_BP16(-22);
L_281B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_281E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-36);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_POP_BP16(-26);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4BB2u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x00D2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_283B; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_283B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94CEu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (-42)), _w); }
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x00D2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2855; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2855: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = 0x0004u;
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0062u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-26);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_POP_BP16(-42);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_286C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5324u, (uint8_t)(_w & 0xFFu)); }
L_286C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2878;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5324u, (uint8_t)(_w & 0xFFu)); }
L_2878: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2884;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5324u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5324u, (uint8_t)(_w & 0xFFu)); }
L_2884: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x5512u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-62);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2893;
    stk[sp++] = 0x000Bu;
    goto L_28C2;
L_2893: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x5512u;
    PCODE_CALL_SUB0(0x31CAu, 0x1CACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x525Cu;
L_289B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x5512u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x261Eu: goto L_261E; case 0x2622u: goto L_2622; case 0x2682u: goto L_2682; case 0x2689u: goto L_2689; case 0x269Au: goto L_269A; case 0x26ACu: goto L_26AC; case 0x26B2u: goto L_26B2; case 0x2813u: goto L_2813; case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0C64u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74EAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_28B0;
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 0x0040u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    PCODE_POP_BP16(-30);
L_28B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8DD4u;
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB0(0x43B3u, 0x4850u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-44);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_28C4;
    stk[sp++] = 0x00EAu;
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_28C0;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
L_28C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-60);
L_28C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2930;
L_28C4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00E9u;
    stk[sp++] = 0x5512u;
    PCODE_CALL_SUB0(0x43B3u, 0x485Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0140u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5238u;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-42);
    stk[sp++] = 0x8DD4u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-58);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2979;
    PCODE_PUSH_BP16(-42);
    PCODE_PEEK_BP16(-56);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6B5Au, 1);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x1A5Cu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28EAu; } goto L_289B; }
L_28EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-38);
    stk[sp++] = 0x000Cu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x94CEu;
    stk[sp++] = 0x5238u;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 0x5512u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-54);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2979;
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2919; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_290C; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_290C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-52);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2919;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2916;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2916: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-52);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_291D;
L_2919: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    goto L_2936;
L_291D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x2710u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x43B3u, 0x5B2Cu);
    PCODE_PEEK_BP16(-50);
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2933; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9568u);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2932;
    stk[sp++] = 0x0006u;
L_2930: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2933;
L_2932: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2936;
L_2933: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    goto L_297A;
L_2936: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-38);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2940; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x5512u;
    PCODE_CALL_SUB0(0x31CAu, 0x44EEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2945;
L_2940: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0F0Cu, 2);
L_2945: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94BEu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2979;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB0(0x43B3u, 0x555Au);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_295D; }
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB0(0x43B3u, 0x70DCu);
    stk[sp++] = 0x0013u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x544Fu, 0x0C66u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
    goto L_2977;
L_295D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D50u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-48);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x947Eu;
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-24);
L_2977: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D40u, 1);
L_2979: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
L_297A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D50u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2980u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2980: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x0BE2u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-103)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_44bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 182u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_44E0; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
L_44C8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Du;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_44CD; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_44CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_44E0;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_44D8; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_44D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_44E0;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x44DFu; } goto L_44C8; }
L_44DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44E2;
L_44E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_44E7;
L_44E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    PCODE_CALL_SUB0(0x43B3u, 0x7020u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_44E7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x3FC000u) | ((_v << 14u) & 0x3FC000u))); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-26);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x60F6u);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_44F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_451F; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_44F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x9388u;
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_451C; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x9380u;
L_4504: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4519; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x9378u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4512u; } goto L_4504; }
L_4512: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4517;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4517: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4520;
L_4519: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_44F9;
L_451C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_44F2;
L_451F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_4520: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9496u);
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP_ADDR(-34);
    stk[sp++] = 0xB760u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x60F6u);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    PCODE_PUSH_BP16(8);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_4534; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4532;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_4532: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4552;
L_4534: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4549; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5322u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4546;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4543; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4543: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4547;
L_4546: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4547: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4552;
L_4549: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4551;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5322u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4550;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_4550: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4552;
L_4551: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_4552: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x93A8u);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-372);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x707Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x1310u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x4BA4u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_POP_BP16(-76);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A38u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-74);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_4571: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_45B8; }
    PCODE_PUSH_BP16(-46);
    stk[sp++] = 0x253Eu;
L_4578: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9378u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4584u; } goto L_4578; }
L_4584: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0624u;
L_4586: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_458C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
L_4590: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4597u; } goto L_4584; }
L_4597: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-46);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_45B5; }
    PCODE_PUSH_BP16(-46);
    PCODE_CALL_SUB_POP(0x43B3u, 0x27E6u, 2);
    stk[sp++] = 0x932Eu;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-44)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_POP_BP16(-46);
L_45B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4571;
L_45B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-44);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x92C8u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x9388u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x4C60u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_45E6; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x5682u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_45CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-76);
    PCODE_PUSH_BP16(-74);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_45D2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x253Eu;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP_ADDR(-70);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP_ADDR(-164);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B2Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-164);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B9Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4663;
L_45E6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x5682u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x45EBu; } goto L_45D2; }
L_45EB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0004u;
    PCODE_CALL_SUB0(0x43B3u, 0x6E26u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4606;
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x18A6u, 0x2C92u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x69C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4606: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4610u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    stk[sp++] = 0x46FCu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (478))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_4610: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x43B3u, 0x7020u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x43B3u, 0x7020u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x03A8u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-72);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_461A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-44);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4635; }
L_461F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0624u;
    PCODE_PUSH_BP16(-72);
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x462Au; } goto L_4586; }
L_462A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x462Cu; } goto L_458C; }
L_462C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x462Eu; } goto L_461F; }
L_462E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4630u; } goto L_4586; }
L_4630: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4632u; } goto L_4597; }
L_4632: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_461A;
L_4635: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_4637: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-44);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4663; }
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB0(0x43B3u, 0x6E26u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-42);
L_4641: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-58);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44DFu: goto L_44DF; case 0x4512u: goto L_4512; case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP16(-48);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x464Cu; } goto L_4590; }
L_464C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-58);
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP16(-48);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP_ADDR(-32);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4655u; } goto L_4641; }
L_4655: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-48);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(-58);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-48);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4637;
L_4663: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_4665: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x9388u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4688; }
    stk[sp++] = 0x253Eu;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x467Eu; } goto L_45CD; }
L_467E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-70);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5238u);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4665;
L_4688: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-60);
    stk[sp++] = 0x9342u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(120);
    PCODE_PUSH_BP16(-48);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    if (sp > 0) sp--;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2078u);
    PCODE_PUSH_BP_ADDR(-38);
    stk[sp++] = 0xDD8Bu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-320);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x43B3u, 0x7020u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x43B3u, 0x7020u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9388u);
    PCODE_CALL_SUB0(0x43B3u, 0x6E26u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-36);
    PCODE_POP_BP16(-34);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4fde(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    PCODE_CALL_SUB_POP(0x4C33u, 0x62FCu, 1);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    PCODE_CALL_SUB_POP(0x4C33u, 0x659Cu, 1);
L_4FEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    PCODE_PUSH_BP_ADDR(-118);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x500Cu: goto L_500C; case 0x5158u: goto L_5158; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0C64u;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6DA2u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9470u);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0C65u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x500Cu; } goto L_4FEC; }
L_500C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-76);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x8916u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_POP_BP16(-24);
    PCODE_POP_BP16(-26);
    PCODE_POP_BP16(-28);
    PCODE_POP_BP16(-30);
    PCODE_POP_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F88u);
    PCODE_PUSH_BP16(-26);
    PCODE_POP_BP16(-42);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0xDD8Cu;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C4u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5027;
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-22);
L_5027: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0F3Au);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_502E;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    PCODE_POP_BP16(-22);
L_502E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x7816u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F22u);
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB0(0x31CAu, 0xC800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    stk[sp++] = 0xDD8Cu;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x0F88u, _w); }
    stk[sp++] = 0x51A0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_504A;
    PCODE_PUSH_BP16(6);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94BAu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6DA2u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_506F;
L_504A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDA99u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0F88u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDD8Cu;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDA99u);
    stk[sp++] = 0x0127u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-26);
L_505B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0FFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_5066; }
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0xDD8Cu;
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_505B;
L_5066: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDA99u);
    stk[sp++] = 0x0127u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD8Cu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_506F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5076;
    PCODE_PUSH_BP16(32102);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0008u;
L_5076: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, 0x10D6u, ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(170);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (0))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0ECFu);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_POP_BP16(-30);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x0F88u, _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x055Au);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_508D; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9470u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5095;
L_508D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x055Au);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5095; }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x9470u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5095: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x055Au, (uint8_t)(_w & 0xFFu)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_512F; }
    PCODE_CALL_SUB0(0x31CAu, 0x7816u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8EC7u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1654u);
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-38);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) - (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0xDD8Cu;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_50A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_50E0; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0013u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_50B6; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB0(0x18A6u, 0x5D4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_50B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_50BB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_50C9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_50BB;
L_50C9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6DA2u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9568u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50D6;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_50D6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9568u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0xC800u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50DD;
    stk[sp++] = 0x0000u;
    goto L_50E1;
L_50DD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_50A9;
L_50E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_50E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1172));
    PCODE_POP_BP16(-42);
    stk[sp++] = 0x8DC7u;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50EC;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_50EB;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
L_50EB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
L_50EC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5348u);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_CALL_SUB0(0x31CAu, 0x8916u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-32);
    stk[sp++] = 0xDA99u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6DA2u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1072u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0F73u);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0BB8u;
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    PCODE_PUSH_BP_ADDR(-116);
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x7816u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5117;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-198);
L_5117: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ds, 0x1072u); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F88u);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0xDA99u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0F3Au);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5143;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0F3Au);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5143;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
L_512F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5143;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5368u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6CC0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 44u)); }
    stk[sp++] = 0x03E8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_513F; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_513F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5143;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5143: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x0F3Au, _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_515E;
L_5148: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x500Cu: goto L_500C; case 0x5158u: goto L_5158; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0C62u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5158u; } goto L_5148; }
L_5158: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0C63u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD8Cu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_515E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(19972);
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-88)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    PCODE_POP_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_4042(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 156u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x423Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_404F;
    goto L_4152;
L_404F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_4052: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm->sp = (uint16_t)(vm->sp - 4u);
    PCODE_POP_BP16(-34);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-34);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12B2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (18))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    stk[sp++] = 0x0010u;
    PCODE_PUSH_BP_ADDR(-46);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x2876u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12FEu, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x18B2u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12DEu, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x2876u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x2876u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x422Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_40CF;
L_4090: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    if (sp > 0) sp--;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_4095: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-26);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_409C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x4208u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40A8u; } goto L_4095; }
L_40A8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_40B7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = 0x80E0u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_40BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_40BF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x41E4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40C6u; } goto L_4052; }
L_40C6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-34);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12B2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12C6u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4110;
L_40CF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40D1u; } goto L_4090; }
L_40D1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40D3u; } goto L_4095; }
L_40D3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40D9u; } goto L_40B7; }
L_40D9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x4208u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40DEu; } goto L_4095; }
L_40DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40E0u; } goto L_40A8; }
L_40E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40E2u; } goto L_40B7; }
L_40E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40E4u; } goto L_40BC; }
L_40E4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40E9u; } goto L_40BF; }
L_40E9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40EDu; } goto L_40B7; }
L_40ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x41E4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_40EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-28);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-30);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
L_40F8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_PUSH_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_40FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(-32);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-26);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4106u; } goto L_409C; }
L_4106: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x410Cu; } goto L_40F8; }
L_410C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x41E4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4110: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) sp--;
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    PCODE_PUSH_BP_ADDR(-24);
    if (sp > 0) sp--;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4120u; } goto L_40EE; }
L_4120: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-26);
L_4125: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-30);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4137u; } goto L_40FD; }
L_4137: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(-30);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x413Eu; } goto L_4125; }
L_413E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x41E4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4147u; } goto L_413E; }
L_4147: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4149: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x41E4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40A8u: goto L_40A8; case 0x40C6u: goto L_40C6; case 0x40D1u: goto L_40D1; case 0x40D3u: goto L_40D3; case 0x40D9u: goto L_40D9; case 0x40DEu: goto L_40DE; case 0x40E0u: goto L_40E0; case 0x40E2u: goto L_40E2; case 0x40E4u: goto L_40E4; case 0x40E9u: goto L_40E9; case 0x40EDu: goto L_40ED; case 0x4106u: goto L_4106; case 0x410Cu: goto L_410C; case 0x4120u: goto L_4120; case 0x4137u: goto L_4137; case 0x413Eu: goto L_413E; case 0x4147u: goto L_4147; case 0x4152u: goto L_4152; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4152u; } goto L_4149; }
L_4152: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (164))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-22);
    PCODE_POP_BP16(-38);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_544f_022a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x5AEEu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_024D; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x5AF0u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0244; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
L_0244: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(-24);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_024D; }
    goto L_028C;
L_024D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x5AEEu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
L_0258: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5AF0u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    goto L_0265;
L_025F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
L_0265: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_028C; }
    stk[sp++] = 0x5ADAu;
    PCODE_PUSH_BP_ADDR(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(6);
L_027E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    PCODE_PUSH_BP_ADDR(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP_ADDR(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    goto L_025F;
L_028C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_02A8;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x1055u, 0x094Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_032A; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02A4;
    PCODE_POP_BP16(-48);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_CALL_SUB0(0x544Fu, 0x072Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x02A3u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
L_02A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x1055u, 0x094Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_02A8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0338; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02B2;
    PCODE_POP_BP16(-48);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x02B0u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(282);
L_02B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Au;
    PCODE_CALL_SUB_POP(0x1055u, 0x094Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0345; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02BF;
    PCODE_POP_BP16(-48);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_CALL_SUB0(0x544Fu, 0x072Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x02BEu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
L_02BF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Au;
    PCODE_CALL_SUB_POP(0x1055u, 0x094Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0353; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02CD;
    PCODE_POP_BP16(-48);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x02CBu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-234)), ((uint32_t)_h << 16) | _lo); }
L_02CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02D2;
L_02D2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-10)), 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02DA;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x02DAu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_02DA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-119)), (uint8_t)(_w & 0xFFu)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_02DF;
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
L_02DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02E7;
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02E8;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-8)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
L_02E7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-36);
L_02E8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 32u)); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), 0u);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    stk[sp++] = 0x00F4u;
    PCODE_CALL_SUB0(0x544Fu, 0x928Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02F9;
    PCODE_PUSH_BP16(-30);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-8)), 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_02FC;
L_02F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
L_02FC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0302u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, _s, (uint16_t)(_o + 274u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x030Cu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0397u;
    stk[sp++] = 0x00ECu;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0316;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-8)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    PCODE_PUSH_BP16(-36);
L_0316: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 32u)); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), 0u);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    stk[sp++] = 0x00ECu;
    PCODE_CALL_SUB0(0x544Fu, 0x928Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_PUSH_BP16(-30);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-18)), 0u);
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    stk[sp++] = 0x00F0u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) sp--;
L_032A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    PCODE_CALL_SUB0(0x544Fu, 0x928Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xBD0Fu, (uint8_t)(_w & 0xFFu)); }
L_032E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0331u; } goto L_032E; }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5AEAu, (uint8_t)(_w & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB0(0x544Fu, 0x928Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0338: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xB10Fu, (uint8_t)(_w & 0xFFu)); }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB0(0x544Fu, 0x072Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x7985u;
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-20);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E62u, 2);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
L_0345: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(278);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E62u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0350u; } goto L_0258; }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), 0u);
L_0353: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ds, 0x0000u); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-28);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xB80Fu, (uint8_t)(_w & 0xFFu)); }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB0(0x544Fu, 0x072Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x7985u;
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-20);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E62u, 2);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(6);
L_036B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(-40);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-117)), 0u);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E62u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0376u; } goto L_027E; }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x544Fu, 0x928Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0379u; } goto L_036B; }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x2B00u;
    PCODE_CALL_SUB_POP(0x31CAu, 0x6063u, 3);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-242)), 0u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ds, 0x0000u); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-28);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5AF8u, (uint8_t)(_w & 0xFFu)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x00C9u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_544f_05b2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    goto L_05E1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x607Du, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_05CE; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
L_05CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_05ED;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x1055u, 0x0A46u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_05DC; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
L_05DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_05ED;
    stk[sp++] = 0x0001u;
    goto L_05ED;
L_05E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x05ECu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x544Fu, 0x0D8Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x544Fu, 0x0D8Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 221u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 8u), _v); }
    PCODE_PUSH_BP16(478);
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_05ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x544Fu, 0x0946u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP_ADDR(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

