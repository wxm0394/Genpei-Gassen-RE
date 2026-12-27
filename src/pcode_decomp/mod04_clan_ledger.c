/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod04 (mod04_clan_ledger: Clan Flags, Castle/Officer Ledger & Rolls, 67 functions) */
#include "../pcode_decomp_internal.h"

Vm38cdStatus decomp_18a6_002e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    if (out_ret) *out_ret = (nargs > 0) ? args[0] : 0u;
    return VM38CD_OK;
}

/* 61) 18A6:335E (0x1BDBE, Mod 4, 2 insns) — forwarder -> 18A6:2E0E (V50) */
Vm38cdStatus decomp_18a6_335e_fwd_18a6_2e0e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    return decomp_18a6_2e0e_init_rect_9166(vm, NULL, 0u, out_ret, NULL);
}

/* mod04 18A6:02C4 (0x18D24): empty stub */
DEF_RET_CONST(decomp_18a6_02c4_noop_stub, 0u)

/* mod04 18A6:5D60 (0x1E7C0): return DS:3F68 */
Vm38cdStatus decomp_18a6_5d60_get_flag_3f68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x3F68u);
    return VM38CD_OK;
}

/* mod04 18A6:5D48 (0x1E7A8): DS:3F68 = 1 */
Vm38cdStatus decomp_18a6_5d48_set_flag_3f68_on(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F68u, 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:5D54 (0x1E7B4): DS:3F68 = 0 */
Vm38cdStatus decomp_18a6_5d54_set_flag_3f68_off(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F68u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:2BA8 (0x1B608): check DS:1A5D == 3 */
Vm38cdStatus decomp_18a6_2ba8_is_mode_1a5d_3(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 3u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod04 18A6:28B0 (0x1B310): init rect DS:0x9038 via 3B1A:001A */
Vm38cdStatus decomp_18a6_28b0_init_rect_9038(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9038u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:3368 (0x1BDC8): init rect DS:0x9170 via 3B1A:001A */
Vm38cdStatus decomp_18a6_3368_init_rect_9170(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9170u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:56C0 (0x1E120): init rect DS:0x91A0 via 3B1A:001A */
Vm38cdStatus decomp_18a6_56c0_init_rect_91a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91A0u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod04 18A6:0038 (0x18A98): 43B3:19D6(DS:1A51, a0) */
Vm38cdStatus decomp_18a6_0038_check_clan_1a51(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t p[2] = { vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A28u + 41u)), a0 };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x19D6u, p, 2u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod04 18A6:0048 (0x18AA8): 43B3:1C2A(a0) != 0 */
Vm38cdStatus decomp_18a6_0048_is_clan_flag_1c2a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1C2Au, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod00 1055:283E (0x12D8E) insns=70 */
Vm38cdStatus decomp_1055_283e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 312u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 312u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x3458u, 22);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x61EEu;
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (0)), _v); }
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (54)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (54)));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_p + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2855;
    stk[sp++] = 0u;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_285B; }
L_2855: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (54)));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x598Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_285B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + 78u), (uint8_t)(_v & 0xFFu)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2867: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 10u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_288C; }
L_286C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (54)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_p + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2876;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_288C; }
L_2876: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_286C; }
R_0: ;
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x0EE6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2881; }
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 1; if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_286C; }
R_1: ;
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x0EE6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2881: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 78u);
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_p + (0))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr8(vm, vm->ds, _p, (uint8_t)(_v & 0xFFu)); }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(_p + 1u)); }
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_2867; }
L_288C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 16u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 24u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * (int16_t)_b); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod00 1055:72D2 (0x17822) insns=16 */
Vm38cdStatus decomp_1055_72d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8038u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_72E4;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8038u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x8038u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_72E4: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0B62u;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x7282u, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7702 (0x17C52) insns=16 */
Vm38cdStatus decomp_1055_7702(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8042u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7714;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8042u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x8042u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_7714: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0C48u;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x76B4u, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod08 2078:11AC (0x2192C) insns=17 */
Vm38cdStatus decomp_2078_11ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91CEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_11BE;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91CEu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x91CEu, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_11BE: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[478] = (uint8_t)(_v & 0xFFu); lmem[479] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod08 2078:640C (0x26B8C) insns=37 */
Vm38cdStatus decomp_2078_640c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 78u;
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6424;
    stk[sp++] = 0u;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_6429; }
L_6424: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x0001u;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP_SAFE(0x2078u, 0x5258u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6429: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (sp > 0) sp--;
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-30);
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(-30);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_643B;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_6440; }
L_643B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-32);
    if (sp > 0) sp--;
L_6440: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod11 28FD:5E94 (0x2EE64) insns=37 */
Vm38cdStatus decomp_28fd_5e94(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 76u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 216u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 74u)); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 84u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * (int16_t)_b); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 35u;
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5EB4;
    stk[sp++] = 0u;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_5EC4; }
L_5EB4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3328));
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = 100u;
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP_SAFE(0x18A6u, 0x6574u, 8);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5EC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 62u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod18 31CA:2BCA (0x3486A) insns=43 */
Vm38cdStatus decomp_31ca_2bca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[480] = (uint8_t)(_v & 0xFFu); lmem[481] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[480] | ((uint16_t)lmem[481] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1A24u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BE1;
    stk[sp++] = 243u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2BE4; }
L_2BE1: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 244u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
L_2BE4: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BEA;
    { uint16_t _p = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8)); vm->tmp = _p; { uint16_t _v = (uint16_t)((int)_p + (2)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); } }
L_2BEA: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 4);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BFB;
    stk[sp++] = 248u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2BFE; }
L_2BFB: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 247u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
L_2BFE: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:2AA8 (0x34748) insns=114 */
Vm38cdStatus decomp_31ca_2aa8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2AB6; }
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B4A; }
L_2AB6: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
L_2ABC: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0111u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; case 2: goto R_2; case 3: goto R_3; case 4: goto R_4; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2ACC;
    stk[sp++] = 0x010Fu;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2ACC: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = 200u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2ADA; }
    stk[sp++] = 0x0110u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2ADA: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2AFA;
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2AE3: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 50u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2AE9; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2AE9: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; case 2: goto R_2; case 3: goto R_3; case 4: goto R_4; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2AFA;
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2AE3; }
R_0: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2AFA;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 1; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2ABC; }
R_1: ;
    stk[sp++] = 0x0001u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2AFA: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1A24u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B0D;
L_2AFF: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1C18u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; case 2: goto R_2; case 3: goto R_3; case 4: goto R_4; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B0D;
    stk[sp++] = 0x0112u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 2u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2B0D: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x19D6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 60u;
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; case 2: goto R_2; case 3: goto R_3; case 4: goto R_4; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2B21; }
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 2; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2AFF; }
R_2: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B21;
    stk[sp++] = 0x0113u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0x0003u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2B21: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1A24u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B37;
L_2B26: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1C18u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2B2B;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2B2B: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; case 1: goto R_1; case 2: goto R_2; case 3: goto R_3; case 4: goto R_4; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B37;
    stk[sp++] = 0x0114u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 4u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B45; }
L_2B37: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 3; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B0D; }
R_3: ;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2B45; }
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 4; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2B26; }
R_4: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B45;
    stk[sp++] = 0x0115u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0x0005u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_2B45: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
L_2B4A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod20 31CA:33B8 (0x35058) insns=8 */
Vm38cdStatus decomp_31ca_33b8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[480] = (uint8_t)(_v & 0xFFu); lmem[481] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod22 3B1A:2D10 (0x3DEB0) insns=5 */
Vm38cdStatus decomp_3b1a_2d10(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x31CAu, 0x598Fu, 3);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_011e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u); stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_012A;
    stk[sp++] = 0xFFFFu;
    goto L_013D;
L_012A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { uint32_t _h2 = ((sp > 0) ? stk[--sp] : 0u), _l2 = ((sp > 0) ? stk[--sp] : 0u), _h1 = ((sp > 0) ? stk[--sp] : 0u), _l1 = ((sp > 0) ? stk[--sp] : 0u); uint32_t _r = (uint32_t)((int32_t)((_h1 << 16) | _l1) * (int32_t)((_h2 << 16) | _l2)); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)(_r >> 16); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u); stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint32_t _h2 = ((sp > 0) ? stk[--sp] : 0u), _l2 = ((sp > 0) ? stk[--sp] : 0u), _h1 = ((sp > 0) ? stk[--sp] : 0u), _l1 = ((sp > 0) ? stk[--sp] : 0u); int32_t _d = (int32_t)((_h2 << 16) | _l2); if (_d == 0) return VM38CD_ERR_DIV_ZERO; uint32_t _r = (uint32_t)((int32_t)((_h1 << 16) | _l1) / _d); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)(_r >> 16); }
    { uint16_t _lo = (sp >= 2) ? stk[sp - 2] : 0u, _hi = (sp >= 1) ? stk[sp - 1] : 0u; { uint16_t _v = (uint16_t)(_lo); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); } { uint16_t _v = (uint16_t)(_hi); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); } }
    stk[sp++] = 0u;
    stk[sp++] = 0xFFFFu;
    { uint32_t _h2 = ((sp > 0) ? stk[--sp] : 0u), _l2 = ((sp > 0) ? stk[--sp] : 0u), _h1 = ((sp > 0) ? stk[--sp] : 0u), _l1 = ((sp > 0) ? stk[--sp] : 0u); cmp_a = (int32_t)((_h1 << 16) | _l1); cmp_b = (int32_t)((_h2 << 16) | _l2); cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a <= _b) goto L_013C; }
    stk[sp++] = 0xFFFFu;
    goto L_013D;
L_013C: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
L_013D: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_493e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1022u, 1);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4961;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x024Cu;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4959: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 2u;
    stk[sp++] = 0u;
    stk[sp++] = 255u;
    stk[sp++] = 0x158Au;
    { st = call_sub(vm, 0x28FDu, 0x5C92u, NULL, 0u, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
L_4961: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4973;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x024Bu;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; goto L_4959; }
LR_0: ;
L_4973: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7D16u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2b7a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = 250u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0x0102u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    goto L_2BA8;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (261));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0x010Bu;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    { uint16_t _jt = ((sp > 0) ? stk[--sp] : 0u); switch (_jt) { case 0x2BB3u: goto L_2BB3; default: return VM38CD_ERR_STEP_LIMIT; } }
    stk[sp++] = 250u;
L_2B96: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0x0101u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; case 1: goto LR_1; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    { uint16_t _jt = ((sp > 0) ? stk[--sp] : 0u); switch (_jt) { case 0x2BB3u: goto L_2BB3; default: return VM38CD_ERR_STEP_LIMIT; } }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 251u);
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; goto L_2B96; }
LR_0: ;
    { uint16_t _jt = ((sp > 0) ? stk[--sp] : 0u); switch (_jt) { case 0x2BB3u: goto L_2BB3; default: return VM38CD_ERR_STEP_LIMIT; } }
    stk[sp++] = 249u;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 1; goto L_2B96; }
LR_1: ;
    { uint16_t _jt = ((sp > 0) ? stk[--sp] : 0u); switch (_jt) { case 0x2BB3u: goto L_2BB3; default: return VM38CD_ERR_STEP_LIMIT; } }
L_2BA8: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x2BB3u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    vm38cd_wr8(vm, vm->ds, 0x47F4u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
    { uint16_t _hi = ((sp > 0) ? stk[--sp] : 0u), _lo = ((sp > 0) ? stk[--sp] : 0u); { uint16_t _v = (uint16_t)(_lo); lmem[242] = (uint8_t)(_v & 0xFFu); lmem[243] = (uint8_t)(_v >> 8); } { uint16_t _v = (uint16_t)(_hi); lmem[244] = (uint8_t)(_v & 0xFFu); lmem[245] = (uint8_t)(_v >> 8); } }
    stk[sp++] = ((uint16_t)lmem[468] | ((uint16_t)lmem[469] << 8));
L_2BB3: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2BC1;
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
L_2BC1: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1018(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1057;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1041;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = 100u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_1034; }
    stk[sp++] = 92u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_103C;
L_1034: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 89u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_103C: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x5D6Au, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_1056;
L_1041: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_1053; }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 90u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x5D6Au, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_1056;
L_1053: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 91u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x5D7Au, 12);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1056: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    goto L_1059;
L_1057: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0009u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x5D5Cu, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1059: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3a14(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3A26;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    vm38cd_wr8(vm, vm->ds, 0x945Du, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_3A26: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3A32;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    vm38cd_wr8(vm, vm->ds, 0x945Du, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_3A32: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 4u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3A3E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 4u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    vm38cd_wr8(vm, vm->ds, 0x945Du, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_3A3E: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 8u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3A4A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 8u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    vm38cd_wr8(vm, vm->ds, 0x945Du, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_3A4A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 16u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3A58;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Du);
    stk[sp++] = 16u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    vm38cd_wr8(vm, vm->ds, 0x945Du, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_3A58: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x55B4u;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2eac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 192u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 192u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2EC0; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x31CAu, 0x2E4Au, 18);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_2EC4;
L_2EC0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x31CAu, 0x2E68u, 18);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2EC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2EEE;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2EDB;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x014Bu;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D6Au, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2EDB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    if (sp > 0 && sp < 255) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = 0x0280u;
    stk[sp++] = 0x0190u;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = ((sp > 0) ? stk[--sp] : 0u); for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = 0u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB0(0x3B1Au, 0x088Eu);
    goto L_2F03;
L_2EEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2EFE;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2EFA; }
    stk[sp++] = 0x014Cu;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D5Cu, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2EFE;
L_2EFA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x014Fu;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D5Cu, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2EFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    PCODE_PUSH_BP16(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x31CAu, 0x29C0u, 18);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2F03: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_3b1a_685c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    if (sp >= 2) { uint16_t _lo = stk[sp - 2], _hi = stk[sp - 1]; stk[sp++] = _lo; stk[sp++] = _hi; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = ((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _hi = ((sp > 0) ? stk[--sp] : 0u), _lo = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr32(vm, vm->ds, _p, ((uint32_t)_hi << 16) | _lo); }
    { uint16_t _o = ((sp > 0) ? stk[--sp] : 0u), _s = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 0u)); }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6d9e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 192u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 192u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    { uint16_t _off = (uint16_t)(vm->bp + 0x000Au); stk[sp++] = _off; stk[sp++] = vm->ds; }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x6D84u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_500a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 220u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 220u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), 0u);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-26);
L_5014: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 4u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_5025; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + _i)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint8_t)(_w & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_5014;
L_5025: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] ^ _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0u;
    PCODE_POP_BP16(-26);
L_502E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 4u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_5055; }
L_5033: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 0u)); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5042; default: break; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, _s, (uint16_t)(_o + 0u), (uint8_t)(_v & 0xFFu)); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_5033; }
L_5042: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, _s, (uint16_t)(_o + 0u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, _s, (uint16_t)(_o + 0u), (uint8_t)(_v & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    { uint16_t _a = (uint16_t)(vm->bp + 0x000Au); uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm->tmp = _c; vm38cd_wr16(vm, vm->ds, _a, (uint16_t)(_c + 1u)); }
    { uint16_t _a = (uint16_t)(vm->bp + 0x0006u); uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm->tmp = _c; vm38cd_wr16(vm, vm->ds, _a, (uint16_t)(_c + 1u)); }
    goto L_502E;
L_5055: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5bd0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 102u), _v); }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5A04u);
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5BF2;
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 98u);
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 56u);
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 24u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 100u), _v); }
L_5BF2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5C0E;
    stk[sp++] = 128u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 98u), _v); }
L_5BFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 100u);
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5C10; default: break; } }
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 102u)); }
    stk[sp++] = 24u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
L_5C0E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_5BFE; }
L_5C10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 4u);
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0x8007u;
    stk[sp++] = 0u;
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    if (sp > 0) sp--;
    stk[sp++] = 4u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x294Eu, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5f66(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5F42u);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 80u)); }
    stk[sp++] = 84u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0190u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 78u)); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 78u), _v); }
    stk[sp++] = 0x0120u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 76u)); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 76u), _v); }
    stk[sp++] = 0x8001u;
    stk[sp++] = 0u;
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 76u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 78u)); }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5E98u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5EFCu);
    stk[sp++] = 4u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x294Eu, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2f0c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 210u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x31CAu, 0x2EB0u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_437e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 144u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 144u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_43B8;
    stk[sp++] = 0x0FE7u;
    stk[sp++] = 0x0FE6u;
L_4394: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x4178u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_43A6; case 1: goto L_43AE; case 2: goto L_43B8; case 3: goto L_4406; case 4: goto L_4408; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a <= (uint32_t)_b) : (_a <= _b)) goto L_43B0; }
    stk[sp++] = 0x0FE9u;
    stk[sp++] = 0x0FE8u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_4394; }
L_43A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0FEBu;
    stk[sp++] = 0x0FEAu;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_4394; }
L_43AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_43B8;
L_43B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0FEBu;
    stk[sp++] = 0x0FE8u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 2; goto L_4394; }
L_43B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_43C4; }
    stk[sp++] = 0x0FF2u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_43CD;
L_43C4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0FECu;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_43D5;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_43D8;
L_43D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4404;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x9388u;
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 2u;
    stk[sp++] = 0u;
    stk[sp++] = 0x00FFu;
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_43A6; case 1: goto L_43AE; case 2: goto L_43B8; case 3: goto L_4406; case 4: goto L_4408; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0FEDu;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x5C96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0FEFu;
    stk[sp++] = 0x0FEEu;
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x4178u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0FF0u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0FF1u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_43A6; case 1: goto L_43AE; case 2: goto L_43B8; case 3: goto L_4406; case 4: goto L_4408; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4409;
L_4404: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 3; goto L_43E2; }
L_4406: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 4; goto L_43FD; }
L_4408: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x28FDu, 0x5C96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4409: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5218(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 206u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x004Au;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5226;
    stk[sp++] = 0u;
    goto L_5228;
L_5226: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x2078u, 0x5056u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5228: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-22);
    stk[sp++] = 0u;
    stk[sp++] = 0x7DA8u;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x2C98u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x2078u, 0x50BEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x5DFCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x2078u, 0x512Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 2u;
    stk[sp++] = 0x7DA8u;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x2C98u, 2);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08A8u, _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_524A;
    goto L_524F;
L_524A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    if (sp > 0) sp--;
L_524F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_690a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(12);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x0064u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x388Au, 2);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3A4Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5A38u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3ABAu, 2);
    stk[sp++] = 0x000Bu;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 5u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3A8Au, 2);
    stk[sp++] = 0x0005u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 3) ? 3 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x2078u, 0x49CCu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 10u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1B26u, 3);
    PCODE_PUSH_BP16(8);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5834u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0821u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D7Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_76aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 138u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x28FDu, 0x59DCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x28FDu, 0x5C30u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D0u);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_76D3; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x43B3u, 0x44E8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D0u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x43B3u, 0x47B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D2u, _w); }
L_76D3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D2u);
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x28FDu, 0x5A5Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x5DFCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-128);
    PCODE_PUSH_BP16(-96);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D0u, _w); }
    PCODE_PUSH_BP16(-94);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D2u, _w); }
    PCODE_PUSH_BP_ADDR(-124);
    PCODE_CALL_SUB0(0x28FDu, 0x5A96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3752u, 0);
    PCODE_PUSH_BP16(-128);
    PCODE_POP_BP16(-126);
    PCODE_PUSH_BP_ADDR(-124);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x459Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-126);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_776e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 200u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x5E06u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x7632u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x5FBAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D0u);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_7798; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-288));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D0u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x43B3u, 0x4802u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D2u, _w); }
L_7798: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D2u);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x5E5Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x5DFCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    PCODE_PUSH_BP16(-74);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D0u, _w); }
    PCODE_PUSH_BP16(-72);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x52D2u, _w); }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x764Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x601Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3752u, 0);
    PCODE_PUSH_BP16(-106);
    PCODE_POP_BP16(-104);
    PCODE_PUSH_BP_ADDR(-102);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x47F6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-104);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4006(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-24);
    stk[sp++] = 10u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 4u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(12);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = 0xC350u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x7442u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4042;
    stk[sp++] = 0x0005u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_4042: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x3FB2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0FF2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_404F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (10))); }
L_404F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 10u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_4056; }
    stk[sp++] = 0u;
    PCODE_POP_BP16(-24);
L_4056: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    /* BITF_LD nb=0 no-op */
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4099;
    PCODE_PUSH_BP16(-22);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4099;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2854u, 2);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2948u, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2886u, 2);
    stk[sp++] = 6u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 5u);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x01F4u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
L_4084: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1B26u, 3);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_409C; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    goto L_40A2;
L_4099: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 10u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_4084; }
L_409C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_40A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6982(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 164u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6996;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(8);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 38u);
    PCODE_CALL_SUB0(0x3B1Au, 0x2EE8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6996: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 38u);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x291Eu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6cd0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 186u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6CE4;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(8);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 38u);
    PCODE_CALL_SUB0(0x3B1Au, 0x2EE8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6CE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 38u);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x291Eu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6d52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 184u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x39F8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0xFFFFu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6948u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A12u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_6a64(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 424u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 424u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0001u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_c & 15u)); }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0005u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x66E2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (3)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (-1))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (4)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (-1))); }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (33));
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x3908u, 5);
    PCODE_PUSH_BP16(6);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) {  default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_66b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x1566u, 1);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x167Cu, 2);
    stk[sp++] = 0x0000u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) {  default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_3ee0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
L_3EE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3F25; }
    stk[sp++] = 0x3B44u;
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x3B54u;
    PCODE_PUSH_BP16(-26);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-34);
L_3EF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3F15u: goto L_3F15; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_3EFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-28);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3F10; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D20u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3F0C;
    stk[sp++] = 0x0010u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C6Eu, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-34);
L_3F0C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3EFE;
L_3F10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3F15u; } goto L_3EF9; }
L_3F15: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-32);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3F1E; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3F15;
L_3F1E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0010u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3EE8;
L_3F25: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0x2D1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, _sg, (uint16_t)((int32_t)_bo + (53)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = 0u; stk[sp++] = 0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3D3Cu, _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x08AAu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-412)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD3Du);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1990u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3F41; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3F41; }
    goto L_3F47;
L_3F41: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB0(0x18A6u, 0x3E3Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-38);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3F49; }
L_3F47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3F50;
L_3F49: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-38);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D20u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3F53; }
L_3F50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    goto L_3F86;
L_3F53: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C6Eu, 2);
    PCODE_PEEK_BP16(-36);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3F63; }
    PCODE_PUSH_BP16(-36);
    PCODE_POP_BP16(-24);
L_3F63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3F65: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3F85; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3F73; }
    goto L_3F85;
L_3F73: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3F82; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint8_t)(_w & 0xFFu)); }
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-30);
L_3F82: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3F65;
L_3F85: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
L_3F86: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-204);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x1A5Au); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x1A5Au, (uint16_t)((int)_ov + (-105))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6033u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x793Bu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD3Du);
    stk[sp++] = 0x3EA3u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0010u;
    PCODE_CALL_SUB0(0x18A6u, 0x3E3Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3F9F;
    goto L_3FCB;
L_3F9F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_3FA1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3FCB; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D20u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3FC2; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x158Au);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a % (int16_t)_b); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3FBC; }
L_3FB7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_3FA1;
L_3FBC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3EA3u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C6Eu, 2);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
L_3FC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
    goto L_3FB7;
L_3FCB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x5A5Bu;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6246u);
    PCODE_POP_BP16(-30);
    PCODE_POP_BP16(-44);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-193)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3FDA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3FF1; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x1A2Fu;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x008Cu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3FEE;
    stk[sp++] = 0x1A2Fu;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2C54u, 2);
L_3FEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3FDA;
L_3FF1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0x2D1Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x18A6u, 0x3E3Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5258(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 206u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x31A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x72E6u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9234u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5271;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9234u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9234u, (uint8_t)(_w & 0xFFu)); }
L_5271: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_527A; }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(5);
L_527A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x1055u, 0x0EE6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x00F0u;
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 112u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0090u;
    stk[sp++] = 0x0018u;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 44u);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
L_529C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0014u;
    PCODE_CALL_SUB_POP(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x52B8u: goto L_52B8; case 0x5301u: goto L_5301; case 0x5307u: goto L_5307; case 0x5313u: goto L_5313; case 0x534Au: goto L_534A; case 0x535Au: goto L_535A; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_52A6;
    stk[sp++] = 0x0000u;
    goto L_52B0;
L_52A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0D00u;
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 56u);
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x30C0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_52B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 70u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1B20u, 2);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x52B8u; } goto L_529C; }
L_52B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_52BC;
    stk[sp++] = 0x0000u;
    goto L_52C6;
L_52BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0D01u;
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 104u);
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x30C0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_52C6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 68u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1B20u, 2);
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 224u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 74u), _v); }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
L_52D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_5319; }
    stk[sp++] = 0x0023u;
    PCODE_CALL_SUB_POP(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_52E8;
    stk[sp++] = 0x0000u;
    goto L_530B;
L_52E8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3330));
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 34u);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0064u;
L_52F8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x52B8u: goto L_52B8; case 0x5301u: goto L_5301; case 0x5307u: goto L_5307; case 0x5313u: goto L_5313; case 0x534Au: goto L_534A; case 0x535Au: goto L_535A; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5301u; } goto L_52F8; }
L_5301: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x445Eu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5307u; } goto L_52F8; }
L_5307: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB0(0x18A6u, 0x6578u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_530B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 62u);
    PCODE_PUSH_BP16(-26);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x52B8u: goto L_52B8; case 0x5301u: goto L_5301; case 0x5307u: goto L_5307; case 0x5313u: goto L_5313; case 0x534Au: goto L_534A; case 0x535Au: goto L_535A; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5313u; } goto L_530B; }
L_5313: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1B20u, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_52D8;
L_5319: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 72u), _v); }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 76u), _v); }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-220)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-44);
    PCODE_POP_BP16(-36);
    PCODE_POP_BP16(-40);
    PCODE_POP_BP16(-38);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-44);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x620Du);
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xFCFDu;
    stk[sp++] = 0x0030u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 70u)); }
L_5339: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-26);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_533F;
    goto L_5344;
L_533F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    if (sp > 0) sp--;
L_5344: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x52B8u: goto L_52B8; case 0x5301u: goto L_5301; case 0x5307u: goto L_5307; case 0x5313u: goto L_5313; case 0x534Au: goto L_534A; case 0x535Au: goto L_535A; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x534Au; } goto L_5339; }
L_534A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_534C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_535D; }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 62u);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x535Au; } goto L_5339; }
L_535A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_534C;
L_535D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1B20u, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x2078u, 0x491Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_53f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0009u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_53FF; }
    stk[sp++] = 0x0008u;
    PCODE_POP_BP16(6);
L_53FF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (62)), _w); }
    stk[sp++] = 0x4464u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x54FCu; stk[sp++] = 0x0001u;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0x93A8u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x4464u;
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5414: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x541Du: goto L_541D; case 0x5487u: goto L_5487; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x4464u;
    PCODE_PUSH_BP16(12);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x541Du; } goto L_5414; }
L_541D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x932Eu;
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x93A8u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x1055u, 0x0704u, 4);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x00B0u;
    stk[sp++] = 0x0090u;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1C1Eu, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5EFEu);
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_POP_BP16(-512);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2975u);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP_ADDR(-26);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = 0x5EB0u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x1055u, 0x0704u, 4);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x44A2u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x00A0u;
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x9241u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1C1Eu, 2);
    stk[sp++] = 0x44A2u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x0004u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x00FFu) | ((_v << 0u) & 0x00FFu))); }
    stk[sp++] = 0xDD8Cu;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2078u);
    PCODE_POP_BP16(-32711);
    stk[sp++] = 0x5EB0u;
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB0(0x2078u, 0x47AAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x00E8u;
    stk[sp++] = 0x0078u;
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP(0x1055u, 0x0704u, 4);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1C1Eu, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x0004u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x07FFu) | ((_v << 0u) & 0x07FFu))); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5487u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_5487: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_1b56(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 224u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (60)), _w); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_1B8F; }
    stk[sp++] = 0x0001u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B3Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 188u), _v); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x13BEu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1B71: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 2);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1B8Du: goto L_1B8D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x11C4u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x1ABCu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x42E2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x0006u); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 188u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AA4u, 4);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1B8Du; } goto L_1B71; }
L_1B8D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x13BEu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x11C4u, 2);
L_1B8F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x28FDu, 0x074Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x0D70u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x31C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x1FDEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x288Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7D66u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-30);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_1B9E; }
    PCODE_PUSH_BP_ADDR(-36);
L_1B9E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (62)), _w); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_1BC4; }
    stk[sp++] = 0x0001u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x1ABCu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 188u), _v); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x42E2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AA4u, 4);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x13BEu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x0006u); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 188u);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 2);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x11C4u, 2);
L_1BC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_1f68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 182u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0441u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3E98u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1EF0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1F81;
    stk[sp++] = 0x043Du;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3E98u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_1FCF;
L_1F81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-414);
L_1F85: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1E1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1F8B;
    goto L_1FCD;
L_1F8B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_CALL_SUB0(0x1055u, 0x6F4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0191u;
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB0(0x1055u, 0x6F4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1788u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-415);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1FA4;
    goto L_1FCD;
L_1FA4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    stk[sp++] = 0x48DEu;
    stk[sp++] = 0x48BFu;
    PCODE_PUSH_BP16(-414);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_PUSH_BP_ADDR(-822);
    PCODE_CALL_SUB0(0x28FDu, 0x1D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1FC2;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1F3Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FC1;
    goto L_1FCD;
L_1FC1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_1FC7;
L_1FC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-413);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1E32u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1FC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-414);
    goto L_1F85;
L_1FCD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1F1Eu);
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
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_40e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x23CCu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_40F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_410C; }
L_40F4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4115u: goto L_4115; case 0x4118u: goto L_4118; case 0x414Cu: goto L_414C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4108; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7998u, 2);
L_4101: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    PCODE_PUSH_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4115u: goto L_4115; case 0x4118u: goto L_4118; case 0x414Cu: goto L_414C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7928u, 2);
L_4108: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_40F0;
L_410C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_410F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_411D; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4115u; } goto L_40F4; }
L_4115: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4119; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4118u; } goto L_4101; }
L_4118: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74FAu, 1);
L_4119: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_410F;
L_411D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0006u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(-(int16_t)stk[sp - 1]);
    PCODE_POP_BP16(-28);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 0u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xC000u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x177Eu);
    PCODE_POP_BP16(16712);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_412E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4147; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4144;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_413E; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_413E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4144;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x4F0Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4144: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_412E;
L_4147: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x51FAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x414Cu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_414C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA208u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x6076u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x168Eu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-106);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4176;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_POP_BP16(-22);
L_415F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4176; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7928u, 2);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74FAu, 1);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_415F;
L_4176: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_417A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4186; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_417A;
L_4186: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x51FAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_PUSH_BP_ADDR(-26);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x49BAu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-430);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x168Eu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_4196: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_41A7; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_41A4; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
L_41A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4196;
L_41A7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x51FAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xDD0Eu, _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9380u, _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x492Eu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x177Eu);
    PCODE_POP_BP16(-34);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_41B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4990u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41C1;
    PCODE_CALL_SUB0(0x28FDu, 0x92BDu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41BF;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x4990u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    goto L_41C1;
L_41BF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_41B2;
L_41C1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4EC2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 284u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8001u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7838u);
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x177Eu);
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x28FDu, 0x4670u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x0012u;
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x28FDu, 0x46C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x544Fu, 0x0632u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x18A6u, 0x085Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_41F5; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x478Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41EE;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BA4u, 2);
    goto L_41F4;
L_41EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_41F4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_41F9;
L_41F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_41F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2ED6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x020Du;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3C32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB0(0x18A6u, 0x637Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FBAu, 1);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6FCCu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Fu;
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    stk[sp++] = 0x4990u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0041u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_423D;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0223u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3C32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB0(0x43B3u, 0x4676u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x3432u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x410Au, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x26D4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4244;
L_423D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x4990u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2A28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4244: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x2928u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7928u, 2);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74FAu, 1);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0013u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4267; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0014u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4260; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4260: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4267;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
L_4267: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    PCODE_PUSH_BP16(-492);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, _sg, (uint16_t)((int32_t)_bo + (18)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(-34);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (1))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_4302(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 180u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0237u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    goto L_4394;
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4325; }
    stk[sp++] = 0x0244u;
    PCODE_POP_BP16(-22);
    goto L_4329;
L_4325: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0245u;
    PCODE_POP_BP16(-22);
L_4329: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x43A0u: goto L_43A0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4336; }
    stk[sp++] = 0x0247u;
    PCODE_POP_BP16(-22);
    goto L_4345;
L_4336: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4341; }
    stk[sp++] = 0x0248u;
    PCODE_POP_BP16(-22);
    goto L_4345;
L_4341: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0249u;
    PCODE_POP_BP16(-22);
L_4345: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x43A0u: goto L_43A0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4368;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4355; }
    stk[sp++] = 0x023Au;
    PCODE_POP_BP16(-22);
    goto L_4366;
L_4355: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4360; }
    stk[sp++] = 0x023Bu;
    PCODE_POP_BP16(-22);
    goto L_4366;
L_4360: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (572));
    PCODE_POP_BP16(-22);
L_4366: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4383;
L_4368: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4374; }
    stk[sp++] = 0x0237u;
    PCODE_POP_BP16(-22);
    goto L_4383;
L_4374: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_437F; }
    stk[sp++] = 0x0238u;
    PCODE_POP_BP16(-22);
    goto L_4383;
L_437F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0239u;
    PCODE_POP_BP16(-22);
L_4383: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x43A0u: goto L_43A0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x003Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_438F; }
    stk[sp++] = 0x0240u;
    PCODE_POP_BP16(-22);
    goto L_4393;
L_438F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0241u;
    PCODE_POP_BP16(-22);
L_4393: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x43A0u: goto L_43A0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4394: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x43A0u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_439A; }
    PCODE_PUSH_BP16(-42);
L_439A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    PCODE_PUSH_BP16(-162);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_o + 242u)); }
    PCODE_PUSH_BP16(-42);
L_43A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0D00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_43B0; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Bu;
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x61B0u, 3);
    goto L_43B3;
L_43B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
L_43B3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0xB602u;
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_CALL_SUB_POP(0x28FDu, 0x61B0u, 3);
    PCODE_PEEK_BP16(-350);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4EC2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC17u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_43C5;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F0Bu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_43C9;
L_43C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x4A12u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43C9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x36B8u);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xCD09u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5E8Du);
    stk[sp++] = 0x93FEu;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0010u;
    PCODE_CALL_SUB0(0x28FDu, 0x53A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_43E0;
    goto L_4408;
L_43E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5A26u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_43E8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4408; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4404; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4404;
    stk[sp++] = 0x93FEu;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x2078u, 0x4A12u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4404: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_43E8;
L_4408: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    PCODE_POP_BP16(-46);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    PCODE_PUSH_BP16(-38);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xD800u);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_CALL_SUB0(0x28FDu, 0x36B8u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5E8Du);
    stk[sp++] = 0x4EC0u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0010u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4422;
    goto L_4475;
L_4422: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3840u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_442E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4459; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1672u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3EEEu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x2078u, 0x49EAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4450;
    stk[sp++] = 0x4EC0u;
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-38);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-28);
    goto L_4455;
L_4450: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4455: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    PCODE_POP_BP16(-22);
    goto L_442E;
L_4459: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4475;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0232u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4472;
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_446E;
    stk[sp++] = 0x0234u;
    PCODE_POP_BP16(-24);
    goto L_4472;
L_446E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0233u;
    PCODE_POP_BP16(-24);
L_4472: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB0(0x2078u, 0x4A12u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4475: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (13)), _w); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_43ce(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x8DD4u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0010u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x66DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_43E0;
    goto L_4408;
L_43E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_43E8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4408; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4404; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4404;
    stk[sp++] = 0x8DD4u;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
L_4404: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_43E8;
L_4408: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    PCODE_POP_BP16(-46);
    PCODE_CALL_SUB0(0x28FDu, 0xB718u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-38);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9A01u);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_CALL_SUB0(0x28FDu, 0x200Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8C14u);
    stk[sp++] = 0x4874u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0010u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x22F0u, 1);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4422;
    goto L_4475;
L_4422: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x531Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_442E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4459; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1148u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x407Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x412Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x40EAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4450;
    stk[sp++] = 0x4874u;
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB_POP(0x28FDu, 0x689Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-38);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-28);
    goto L_4455;
L_4450: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4455: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    PCODE_POP_BP16(-22);
    goto L_442E;
L_4459: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4475;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0232u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4472;
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_446E;
    stk[sp++] = 0x0234u;
    PCODE_POP_BP16(-24);
    goto L_4472;
L_446E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0233u;
    PCODE_POP_BP16(-24);
L_4472: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
L_4475: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (13)), _w); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A28u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-472)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4484;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8C14u);
L_4484: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x3B1Au, 0x3042u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x0072u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x000Bu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x1055u, 0x3882u);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44B4;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    stk[sp++] = 0x0252u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x217Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0A66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_44B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-36);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB0(0x28FDu, 0x2F5Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP_ADDR(-12130);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD20u);
    PCODE_POP_BP16(-46);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0400u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3E98u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44E4;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0253u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x4942u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0A66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44E2;
L_44DB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44E6u: goto L_44E6; case 0x4518u: goto L_4518; case 0x4592u: goto L_4592; case 0x4606u: goto L_4606; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0001u;
    goto L_44E7;
L_44E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_44E7;
L_44E4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x44E6u; } goto L_44DB; }
L_44E6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_44E7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    PCODE_PUSH_BP16(-44);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (1))); }
    PCODE_PUSH_BP16(-42);
    PCODE_PUSH_BP16(-34);
    PCODE_POP_BP16(-42);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7C00u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PEEK_BP16(-484);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x174Fu);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_44F8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_450D; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_44F8;
L_450D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6206u);
    PCODE_POP_BP16(-22);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4518u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4518: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-142);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4523; }
    goto L_45B8;
L_4523: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0xDD20u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3ACAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-140);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4530;
    goto L_45B8;
L_4530: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0820u;
    stk[sp++] = 0xDD20u;
    PCODE_CALL_SUB0(0x28FDu, 0x3950u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-140);
    stk[sp++] = 0x0005u;
    PCODE_PUSH_BP16(-142);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x39AEu, 1);
    PCODE_POP_BP16(-124);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-146);
    PCODE_CALL_SUB_POP(0x544Fu, 0x0632u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4553;
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0xDD20u;
    PCODE_PUSH_BP16(-124);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0xDD20u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_45B8;
L_4553: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-124);
    stk[sp++] = 0x0250u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x217Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x9378u;
    stk[sp++] = 0x0A66u;
    PCODE_PUSH_BP16(-124);
    PCODE_PUSH_BP_ADDR(-138);
    stk[sp++] = 0xDD20u;
    PCODE_CALL_SUB_POP(0x18A6u, 0x1672u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-144);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_45B4;
    PCODE_PUSH_BP_ADDR(-138);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-138);
    PCODE_PEEK_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_45B3; }
L_4579: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-122);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44E6u: goto L_44E6; case 0x4518u: goto L_4518; case 0x4592u: goto L_4592; case 0x4606u: goto L_4606; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x28FDu, 0x50E8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-126);
L_4587: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_45A2; }
    stk[sp++] = 0x168Bu;
    PCODE_PUSH_BP_ADDR(-122);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4592u; } goto L_4579; }
L_4592: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
    PCODE_PUSH_BP16(-126);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_459B; }
    stk[sp++] = 0x7933u;
    PCODE_PUSH_BP_ADDR(-122);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
L_459B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-126)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4587;
L_45A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-122);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x5080u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0252u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x217Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0A66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_45B3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_45B8;
L_45B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0251u;
    PCODE_CALL_SUB0(0x28FDu, 0x5AD0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_45B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x603Eu;
    stk[sp++] = 0x7C00u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-34);
    PCODE_PUSH_BP16(-36);
    PCODE_CALL_SUB0(0x28FDu, 0x2F5Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x174Fu);
    PCODE_PUSH_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9378u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x820Du);
    stk[sp++] = 0x0008u;
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-320);
    PCODE_POP_BP16(-36);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3E98u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    PCODE_CALL_SUB0(0x28FDu, 0x4296u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x6F4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_45DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4618; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3ACAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x206Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-34);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4614; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x2138u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1DA0u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4600;
    stk[sp++] = 0x0005u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 85u);
L_45F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x44E6u: goto L_44E6; case 0x4518u: goto L_4518; case 0x4592u: goto L_4592; case 0x4606u: goto L_4606; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_4606;
L_4600: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0005u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 50u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4606u; } goto L_45F9; }
L_4606: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_4613; }
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-24);
L_4613: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_4614: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    PCODE_POP_BP16(-22);
    goto L_45DE;
L_4618: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_463F;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4621; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4621: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-38);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_463F;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x1D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x024Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3114u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x4942u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x0A66u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x024Fu;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x28FDu, 0x2236u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_463F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x1812u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x1722u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_465C; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x18A6u, 0x2836u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x278Cu, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_465A; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
L_465A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4663;
L_465C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4663; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7B8Eu, 2);
L_4663: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = 0xFFFFu;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_4c40(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0050u;
    PCODE_PEEK_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4C4E;
    goto L_4C91;
L_4C4E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1CB0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4C59; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_4C59: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    PCODE_POP_BP16(-26);
L_4C5F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4C6F; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7C2Au, 2);
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-26);
    goto L_4C5F;
L_4C6F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2714u, 2);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x37A6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x27B4u, 2);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3840u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2854u, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4C91;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34CEu, 1);
L_4C91: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x8B8Bu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-362);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (-55))); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4C9Au; } goto L_4CE1; }
L_4C9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2516u);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP_ADDR(-40);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (76))); }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34CEu, 1);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xD1DFu);
    PCODE_POP_BP16(-30);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1690u);
    PCODE_PUSH_BP16(12);
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (-3)), _w); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1052u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1148u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7D66u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4CFE; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x487Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_4CC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4CF5; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x4F2Cu;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-30);
    goto L_4CE3;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-22);
L_4CE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4CE3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4CEDu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_CALL_SUB0(0x28FDu, 0x430Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-270))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-42);
L_4CED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    PCODE_PUSH_BP16(-26);
    PCODE_POP_BP16(-22);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4CC4;
L_4CF5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0050u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4CFE; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34CEu, 1);
L_4CFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-50);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x28FDu, 0x290Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x7316u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x14B9u);
    PCODE_POP_BP16(-24);
    PCODE_POP_BP16(-122);
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-320)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0xFFFFu;
    PCODE_PEEK_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
L_4D1F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4D69; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0000u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    stk[sp++] = 0xE875u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-30);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-38);
    goto L_4D5A;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4D41;
    PCODE_PUSH_BP16(-22);
    PCODE_PEEK_BP16(-32);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x3650u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4D41: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1072u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1052u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_4D59: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4CEDu: goto L_4CED; case 0x4D64u: goto L_4D64; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4D5A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4D64u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_CALL_SUB0(0x28FDu, 0x430Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(6);
    goto L_4D59;
L_4D64: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_POP_BP16(-22);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4D1F;
L_4D69: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4D7A; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-32);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4D76; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4D76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4D9F;
L_4D7A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    stk[sp++] = 0xDD8Cu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4D81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x94B4u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x34CEu, 1);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4C9Au: goto L_4C9A; case 0x4DC0u: goto L_4DC0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4D92;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x28FDu, 0x4192u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4D9D;
L_4D92: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0050u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4D9B; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4D9D;
L_4D9B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A8Au, 2);
L_4D9D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4DC0;
L_4D9F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4DC0;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4DC0;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x0000u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4DAE; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4DAE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4DC0;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    stk[sp++] = 0x022Du;
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x79EEu, 3);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4DC0u; } goto L_4D81; }
L_4DC0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP16(-34);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-32);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0bde(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0BE8;
    goto L_0C0A;
L_0BE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0BF8; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B2Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B9Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
L_0BF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x51ACu;
L_0BFC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0C0Au: goto L_0C0A; case 0x0C69u: goto L_0C69; case 0x0CB8u: goto L_0CB8; case 0x0CE6u: goto L_0CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x51C4u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0C0Au; } goto L_0BFC; }
L_0C0A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0C11; }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
L_0C11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x43B3u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_0C1A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0C29; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_0C1A;
L_0C29: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-188)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xF815u);
    stk[sp++] = 0x044Eu;
    PCODE_POP_BP16(-40);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB0(0x31CAu, 0x5568u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_0C3D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0C7A; }
    PCODE_PUSH_BP16(6);
L_0C43: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x92E0u;
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0C0Au: goto L_0C0A; case 0x0C69u: goto L_0C69; case 0x0CB8u: goto L_0CB8; case 0x0CE6u: goto L_0CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0C77;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x9380u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x7D66u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0C72; }
    stk[sp++] = 0x9444u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(8);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0C69u; } goto L_0C43; }
L_0C69: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B2Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(-34);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B9Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    goto L_0C76;
L_0C72: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
L_0C76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_0C77: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_0C3D;
L_0C7A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x004Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = 0x5238u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    vm->tmp = (sp > 0) ? stk[--sp] : 0u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x31CAu, 0x5013u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-30);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7218u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    PCODE_POP_BP16(-8);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0C99; }
    goto L_0CC7;
L_0C99: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x5614u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xC350u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0CC9; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CA6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xC350u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0CAD; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0CAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-32);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0C0Au: goto L_0C0A; case 0x0C69u: goto L_0C69; case 0x0CB8u: goto L_0CB8; case 0x0CE6u: goto L_0CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CC9;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6302u, 3);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0CB8u; } goto L_0CA6; }
L_0CB8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CC9;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0051u;
L_0CBE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    PCODE_CALL_SUB_POP(0x31CAu, 0x1972u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0C0Au: goto L_0C0A; case 0x0C69u: goto L_0C69; case 0x0CB8u: goto L_0CB8; case 0x0CE6u: goto L_0CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x31CAu, 0x19EAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0CDD;
L_0CC9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0CF8; }
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB0(0x31CAu, 0x53D6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0CE0;
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CDD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    goto L_0CF9;
L_0CE0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x004Fu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0CE6u; } goto L_0CBE; }
L_0CE6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x93A0u);
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x31CAu, 0x5568u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B2Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CF8;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x31CAu, 0x561Au, 7);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0050u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-22);
L_0CF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_0CF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x003Eu) | ((_v << 1u) & 0x003Eu))); }
    PCODE_PUSH_BP16(-48);
    PCODE_POP_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0D04; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xE6D6u);
    stk[sp++] = 0x0007u;
L_0D04: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    PCODE_CALL_SUB0(0x31CAu, 0x5013u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-42);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x008Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0D16; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0D16: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x3446u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = 0x0004u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2078u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7E38u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    PCODE_PUSH_BP16(-42);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0xDD0Eu;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-38);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0D2F;
    stk[sp++] = 0x000Bu;
    goto L_0D3B;
L_0D2F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x93B0u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x001Au;
    PCODE_CALL_SUB_POP(0x43B3u, 0x23F2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0D3D;
    stk[sp++] = 0x004Bu;
L_0D3B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0D44;
L_0D3D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0FA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0D48;
    stk[sp++] = 0x004Cu;
L_0D44: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x2BB4u, 2);
    PCODE_PUSH_BP16(-30);
    goto L_0D73;
L_0D48: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x18A6u, 0x2CDEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Cu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x9496u;
    stk[sp++] = 0x936Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0xDD0Eu;
    PCODE_CALL_SUB0(0x31CAu, 0x5568u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0D72;
    stk[sp++] = 0x004Du;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x936Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x93B0u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2B2Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0D72;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x31CAu, 0x561Au, 7);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
L_0D72: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
L_0D73: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x5568u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    PCODE_CALL_SUB0(0x31CAu, 0x3446u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-38);
    PCODE_POP_BP16(-46);
    PCODE_POP_BP16(-328);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x044Eu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0f2e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 224u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-32);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0320u;
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0F47;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (5600));
L_0F47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-38);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_0F4A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0FEA; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0F57; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x05AAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
L_0F57: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB0(0x31CAu, 0x0F1Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-38);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0F76;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
L_0F76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0FD8;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0FB7; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-36);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0FA6; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-34);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0718u, 2);
L_0FA6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0FB5; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-36);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_POP_BP16(-28);
L_0FB5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0FD7;
L_0FB7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x5CBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0FD4;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-40);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0FD4;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0FCE; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0FCE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-40);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0FD4;
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-26);
    goto L_0FD7;
L_0FD4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2972u, 2);
L_0FD7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0FDA;
L_0FD8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-26);
L_0FDA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0FE0;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-28);
L_0FE0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_0F4A;
L_0FEA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0FF2; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(12);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
L_0FF2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0034u;
    stk[sp++] = 0x0000u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0082u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    PCODE_PEEK_BP16(-496);
    PCODE_PUSH_BP16(-36);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0082u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xCFDFu);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-36);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = 0x0003u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1f52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-32);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_1F61: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_1FF2; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FDC;
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_1F7D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1F98u: goto L_1F98; case 0x1FBEu: goto L_1FBE; case 0x20F6u: goto L_20F6; case 0x2187u: goto L_2187; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1F9A; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-34);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1F98u; } goto L_1F7D; }
L_1F98: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D9Cu, 2);
L_1F9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1F98u: goto L_1F98; case 0x1FBEu: goto L_1FBE; case 0x20F6u: goto L_20F6; case 0x2187u: goto L_2187; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1FAA; }
    stk[sp++] = 0x0005u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x07B4u, 2);
L_1FAA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7442u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FCD;
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-28);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1FBEu; } goto L_1F9A; }
L_1FBE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1FC8; }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FCD;
L_1FC8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7452u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_1FCD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FDC;
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_1FDB; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-32);
L_1FDB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_1FDC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1FE1;
    stk[sp++] = 0x000Au;
    PCODE_POP_BP16(-26);
    goto L_1FE3;
L_1FE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-26);
L_1FE3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_1F61;
L_1FF2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_1FFA; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
L_1FFA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-32);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_POP_BP16(-34);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x6603u;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x02F5u);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2013; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2013: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x30B4u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 464u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 138u)); }
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP_ADDR(-26);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x008Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2028; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2028: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x30B4u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP16(-42);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8B16u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x85FEu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-484)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9310u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_203E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9310u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9310u, (uint8_t)(_w & 0xFFu)); }
L_203E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9310u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_204A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9310u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9310u, (uint8_t)(_w & 0xFFu)); }
L_204A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_205C;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x0586u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-419);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_205C;
    stk[sp++] = 0x00DCu;
    goto L_206A;
L_205C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00F0u;
    stk[sp++] = 0x85FEu;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-417);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_206C;
    stk[sp++] = 0x000Bu;
L_206A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2079;
L_206C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_207D;
    stk[sp++] = 0x00DBu;
L_2079: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    goto L_2109;
L_207D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Cu;
    stk[sp++] = 0x85FEu;
    PCODE_CALL_SUB0(0x31CAu, 0x1CACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0190u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-417);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0001u;
L_2091: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1F98u: goto L_1F98; case 0x1FBEu: goto L_1FBE; case 0x20F6u: goto L_20F6; case 0x2187u: goto L_2187; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x9496u;
    stk[sp++] = 0x5238u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-826);
    stk[sp++] = 0x85FEu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-418);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2108;
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_CALL_SUB_POP(0x43B3u, 0x067Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-416);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_20BB; }
    PCODE_PUSH_BP16(-413);
    PCODE_POP_BP16(-416);
L_20BB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00DDu;
    PCODE_PUSH_BP16(-416);
    PCODE_CALL_SUB0(0x544Fu, 0x0C66u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_20CA;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x6057u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_20CE;
L_20CA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x109Au;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_20CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-830);
    PCODE_PUSH_BP_ADDR(-826);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7E9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-414);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x94B6u;
    PCODE_CALL_SUB0(0x28FDu, 0x76FEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-414);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2104;
    PCODE_PUSH_BP16(-415);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_20F8; }
    PCODE_PUSH_BP16(-414);
    PCODE_PUSH_BP16(-415);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E74u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00DEu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x20F6u; } goto L_2091; }
L_20F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2100;
L_20F8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51FAu);
    stk[sp++] = 0x0007u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2100: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5238u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    goto L_2106;
L_2104: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0009u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2106: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-22);
L_2108: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_2109: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-216);
    PCODE_CALL_SUB_POP(0x31CAu, 0x30B4u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x37F0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x550Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_CALL_SUB0(0x31CAu, 0x5080u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2078u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9179u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-53))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x00C8u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_2127: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2149; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2135; }
L_2131: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-22);
    goto L_2127;
L_2135: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2147; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2147; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-30);
L_2147: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2131;
L_2149: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x30B4u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 232u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-360))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-36);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-991));
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_POP_BP16(-32);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_2160: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2194; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_216E; }
L_216A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    PCODE_POP_BP16(-22);
    goto L_2160;
L_216E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2192; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_217A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_217C;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_217C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-34);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1F98u: goto L_1F98; case 0x1FBEu: goto L_1FBE; case 0x20F6u: goto L_20F6; case 0x2187u: goto L_2187; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2192;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0008u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2187u; } goto L_217A; }
L_2187: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2192;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_2192; }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-30);
L_2192: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_216A;
L_2194: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x30B4u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-40);
    PCODE_POP_BP16(-42);
    PCODE_POP_BP16(-44);
    PCODE_POP_BP16(-46);
    PCODE_POP_BP16(38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6012u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x6113u);
    stk[sp++] = 0x0000u;
    vm->tmp = (sp > 0) ? stk[--sp] : 0u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-36);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4BA4u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD12u);
    PCODE_POP_BP16(8688);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_21C7;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x76AEu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_21C3; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_21C3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_21EE;
L_21C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_21E2; }
    stk[sp++] = 0x00CCu;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x6FDAu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00CDu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00CEu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_21EC;
L_21E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00B4u;
    stk[sp++] = 0x00B3u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00B5u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_21EC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    goto L_21EF;
L_21EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_21EF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_21F6;
    PCODE_CALL_SUB0(0x31CAu, 0x8318u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x31CAu, 0x260Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_21F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_285a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 162u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_286C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9448u, (uint8_t)(_w & 0xFFu)); }
L_286C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2878;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9448u, (uint8_t)(_w & 0xFFu)); }
L_2878: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2884;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9448u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9448u, (uint8_t)(_w & 0xFFu)); }
L_2884: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-62);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2893;
    stk[sp++] = 0x000Bu;
    goto L_28C2;
L_2893: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5550u;
L_289B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x8790u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1630u, 4);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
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
    stk[sp++] = 0x8E24u;
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x28FDu, 0x67C0u, 3);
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
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C64u, 2);
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0140u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-42);
    stk[sp++] = 0x8E24u;
    PCODE_CALL_SUB0(0x28FDu, 0x781Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-58);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2979;
    PCODE_PUSH_BP16(-42);
    PCODE_PEEK_BP16(-56);
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x555Cu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x28EAu; } goto L_289B; }
L_28EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-38);
    stk[sp++] = 0x000Cu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5542u;
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB0(0x28FDu, 0x77E8u);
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
    PCODE_CALL_SUB_POP(0x43B3u, 0x26D4u, 1);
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
    PCODE_CALL_SUB0(0x28FDu, 0x77C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-50);
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2933; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51FAu);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2932;
    stk[sp++] = 0x0006u;
L_2930: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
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
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6B04u, 3);
    goto L_2945;
L_2940: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x31CAu, 0x27A4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2945: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2979;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_295D; }
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x37C4u, 1);
    stk[sp++] = 0x0013u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
    goto L_2977;
L_295D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x2078u, 0x01B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-48);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x5568u;
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-24);
L_2977: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
L_2979: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
L_297A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2980u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2980: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x2434u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-103)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x2008u); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x2008u, (uint16_t)((int)_ov + (105))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8790u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_298D;
    PCODE_POP_BP16(-42);
    PCODE_PUSH_BP16(6);
L_298D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_29AA;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x00C8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
L_29A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_29B8;
L_29AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0258u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x29B8u; } goto L_29A2; }
L_29B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-205)));
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP16(-42);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0062u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-30);
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_29F3;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_29E3; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0117u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 2);
    goto L_29EE;
L_29E3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0116u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 3);
L_29EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1A2Du;
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2A12;
L_29F3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2A05;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0118u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 3);
    goto L_2A0F;
L_2A05: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0119u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1222u, 2);
L_2A0F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1A2Du;
    PCODE_CALL_SUB0(0x2078u, 0x01B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2A12: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    PCODE_POP_BP16(-46);
    PCODE_POP_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    PCODE_PUSH_BP16(-34);
    PCODE_POP_BP16(-44);
    PCODE_POP_BP16(-36);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9448u);
    PCODE_POP_BP16(-36);
    PCODE_POP_BP16(-38);
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x31CAu, 0x307Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    stk[sp++] = vm->ss;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x00A2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9448u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x18A6u, 0x16E6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x3B3Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2A66;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1708u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB0(0x2078u, 0x01B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2A6C;
L_2A66: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
L_2A6C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0062u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x3261u);
    PCODE_CALL_SUB0(0x31CAu, 0xB718u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u; stk[sp++] = 0u;
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x01B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x00FAu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD16u);
    PCODE_CALL_SUB_POP(0x31CAu, 0x2434u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92E0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9448u);
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-362);
    PCODE_POP_BP16(-38);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2AB6; }
    PCODE_PUSH_BP16(-22);
    goto L_2B4A;
L_2AB6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C86u, 1);
    PCODE_POP_BP16(-28);
L_2ABC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0111u;
    PCODE_POP_BP16(-24);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2ACC;
    stk[sp++] = 0x010Fu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2ACC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x00C8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2ADA; }
    stk[sp++] = 0x0110u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2ADA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x217Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2AFA;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2AE3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2AE9; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2AE9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2AFA;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2AF3u; } goto L_2AE3; }
L_2AF3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2AFA;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2AF6u; } goto L_2ABC; }
L_2AF6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2AFA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B0D;
L_2AFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B0D;
    stk[sp++] = 0x0112u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2B0D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x003Cu;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2B21; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B18u; } goto L_2AFF; }
L_2B18: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B21;
    stk[sp++] = 0x0113u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2B21: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B37;
L_2B26: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2B2B;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2B2B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x28EAu: goto L_28EA; case 0x2980u: goto L_2980; case 0x29B8u: goto L_29B8; case 0x2AF3u: goto L_2AF3; case 0x2AF6u: goto L_2AF6; case 0x2B18u: goto L_2B18; case 0x2B39u: goto L_2B39; case 0x2B3Eu: goto L_2B3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B37;
    stk[sp++] = 0x0114u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-22);
    goto L_2B45;
L_2B37: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B39u; } goto L_2B0D; }
L_2B39: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_2B45; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2B3Eu; } goto L_2B26; }
L_2B3E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B45;
    stk[sp++] = 0x0115u;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0005u;
    PCODE_POP_BP16(-22);
L_2B45: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x2078u, 0x01B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
L_2B4A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0004u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xE80Eu;
    PCODE_PUSH_BP_ADDR(-40);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp >= 2) vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-330)), ((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]);
    PCODE_POP_BP16(-38);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0xB317u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xE618u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2a2e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 246u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(12);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x31CAu, 0x298Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2A66;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1AEAu, 3);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2714u, 2);
    goto L_2A6C;
L_2A66: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1B26u, 3);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-24);
L_2A6C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-46);
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP16(-50);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6012u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8E14u);
    PCODE_CALL_SUB0(0x31CAu, 0x51F8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u; stk[sp++] = 0u;
    PCODE_POP_BP16(-40);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2714u, 2);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1B26u, 3);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x00FAu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1667u);
    PCODE_CALL_SUB_POP(0x31CAu, 0x298Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2d46(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_2D50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2DB1; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2D63;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7FAAu, 1);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7DC2u, 2);
L_2D63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2D7A; }
L_2D70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2D7Cu: goto L_2D7C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 30u);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AF8u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2D80;
L_2D7A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2D7Cu; } goto L_2D70; }
L_2D7C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 50u);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AF8u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2D80: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7E9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2DA3; }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2D97; }
    stk[sp++] = 0x0064u;
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AF8u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2DA3;
L_2D97: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2DA3; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74EAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DA3;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x74FAu, 1);
L_2DA3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B68u, 2);
    stk[sp++] = 0x0032u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0E02u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x10A8u, 2);
    PCODE_PUSH_BP16(-30);
    PCODE_POP_BP16(-22);
    goto L_2D50;
L_2DB1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x325Eu, _w); }
    PCODE_PUSH_BP16(-26);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x56AAu, (uint8_t)(_w & 0xFFu)); }
    PCODE_POP_BP16(-28);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3802(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_381C;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x26D4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_381C;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2774u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_381C;
    stk[sp++] = 0x0000u;
    goto L_3854;
L_381C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0004u;
L_3828: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
L_3835: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(10);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_383F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (10))); }
L_383F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E98u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_384D;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3847: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3849;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3849: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3850;
L_384D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (5))); }
L_3850: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3854: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) {  default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP_ADDR(-40);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    stk[sp++] = 0xBF7Fu;
    PCODE_PUSH_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    PCODE_POP_BP16(-26);
    PCODE_CALL_SUB0(0x31CAu, 0x3E0Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x386Cu; } goto L_3835; }
L_386C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3871;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (10))); }
L_3871: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x01E0u);
    PCODE_POP_BP16(-26);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xF225u);
    goto L_387F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(6);
L_387F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3888;
    stk[sp++] = 0x0000u;
    goto L_38B1;
L_3888: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0003u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3892u; } goto L_3828; }
L_3892: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x389Au; } goto L_3835; }
L_389A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_389F;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (10))); }
L_389F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E98u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_38AA;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x38A9u; } goto L_3847; }
L_38A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38AD;
L_38AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (5))); }
L_38AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_38B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_POP_BP16(-26);
    PCODE_POP_BP16(-28);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_POP_BP16(-22);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1790u);
    PCODE_POP_BP16(-44);
    PCODE_POP_BP16(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_38C5; }
    goto L_38DD;
L_38C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38CE;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E98u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38D0;
L_38CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_38DD;
L_38D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38D5;
    goto L_38DD;
L_38D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_38DA;
    goto L_38DD;
L_38DA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_38DD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_CALL_SUB0(0x31CAu, 0x228Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-448)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (-106))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (36)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-24))); }
    PCODE_PUSH_BP16(-50);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_392A;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A4Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_38F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 5u);
    PCODE_PUSH_BP16(8);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3908: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(8);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x31CAu, 0x1080u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3913u; } goto L_38F5; }
L_3913: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1C2Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x391Au; } goto L_3908; }
L_391A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x391Eu; } goto L_38F5; }
L_391E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0x0062u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x5FB0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0014u;
    PCODE_POP_BP16(-22);
    goto L_393C;
L_392A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A4Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 15u);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-22);
L_393C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1BEAu, 2);
    PCODE_PEEK_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3950;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x5FB0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3973;
L_3950: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
L_3957: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E98u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(12);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3968;
    stk[sp++] = 0x0166u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3971;
L_3968: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0167u;
    PCODE_POP_BP16(-26);
L_396C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x386Cu: goto L_386C; case 0x3892u: goto L_3892; case 0x389Au: goto L_389A; case 0x38A9u: goto L_38A9; case 0x3913u: goto L_3913; case 0x391Au: goto L_391A; case 0x391Eu: goto L_391E; case 0x397Au: goto L_397A; case 0x3986u: goto L_3986; case 0x3989u: goto L_3989; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_3971: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3989;
L_3973: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3987;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x397Au; } goto L_3957; }
L_397A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3980;
    stk[sp++] = 0x0168u;
    PCODE_POP_BP16(-26);
    goto L_3984;
L_3980: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0169u;
    PCODE_POP_BP16(-26);
L_3984: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3986u; } goto L_396C; }
L_3986: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3989;
L_3987: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3989u; } goto L_396C; }
L_3989: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    stk[sp++] = 0x5E05u;
    PCODE_PUSH_BP16(-44);
    PCODE_POP_BP16(-22);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-30);
    PCODE_POP_BP16(-34);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3992(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_39A4;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2DE6u, 2);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    goto L_39AE;
L_39A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1B26u, 3);
    stk[sp++] = 0x0001u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
L_39AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-110)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_39B6;
L_39B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x55B4u);
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-42);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x68DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(12);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_39FF;
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x18A6u, 0x2A60u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0E02u, 2);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_39EE; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x18A6u, 0x2AFAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_39E5; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_39E5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_39EE;
    stk[sp++] = 0x0174u;
    PCODE_POP_BP16(-22);
    goto L_39FD;
L_39EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_39F9; }
    stk[sp++] = 0x0172u;
    PCODE_POP_BP16(-22);
    goto L_39FD;
L_39F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0173u;
    PCODE_POP_BP16(-22);
L_39FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3A0B;
L_39FF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2DE6u, 2);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1B26u, 3);
L_3A0B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(-32);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    PCODE_CALL_SUB0(0x31CAu, 0x1C0Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_544f_0502(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 190u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = 0x0004u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0523; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
L_0523: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0572; }
    stk[sp++] = 0x5AEAu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0572; }
    PCODE_PUSH_BP_ADDR(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x3FFFu;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x4000u;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _l2 = ((uint32_t)_bh << 16) | _bl; if (_l2 == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_ah << 16) | _al) / (int32_t)_l2); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    if (sp > 0) sp--;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_CALL_SUB0(0x544Fu, 0x01F8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0572; }
    stk[sp++] = 0x5ADAu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0001u;
    goto L_05AD;
L_0572: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_05AC; }
    PCODE_PUSH_BP_ADDR(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x000Fu;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0010u;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _l2 = ((uint32_t)_bh << 16) | _bl; if (_l2 == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_ah << 16) | _al) / (int32_t)_l2); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    if (sp > 0) sp--;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x1055u, 0x0A33u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x0000u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_05AC; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0001u;
    goto L_05AD;
L_05AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_05AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x6256u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_2936(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 222u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
L_293C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5E20u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PEEK_BP16(-30);
    stk[sp++] = 0x0100u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2971; }
    PCODE_PUSH_BP16(-30);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (-256)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    { st = call_sub_ostk(vm, 0x31CAu, 0x5E20u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (3)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    PCODE_PUSH_BP16(-32);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
L_2953: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_2969; }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm38cd_rd8(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu));
L_295E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)(vm->bp + 0x0006u); uint16_t _lo = vm38cd_rd16(vm, vm->ds, _a); uint16_t _hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); vm->tmp = (uint32_t)_lo; vm->tmp_seg = _hi; vm38cd_wr16(vm, vm->ds, _a, (uint16_t)(_lo + (uint16_t)(int16_t)(1))); }
    { uint16_t _v = stk[--sp]; vm38cd_wr8(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu), (uint8_t)(_v & 0xFFu)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2977u: goto L_2977; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_2953;
L_2969: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-28);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (5)), _v); }
    goto L_297B;
L_2971: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9040u;
    PCODE_PUSH_BP16(-30);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2977u; goto L_295E; }
L_2977: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (10)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-1))); }
L_297B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2980;
    goto L_293C;
L_2980: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_5318(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9190u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_532A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9190u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9190u, (uint8_t)(_v & 0xFFu)); }
L_532A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9190u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5336;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9190u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9190u, (uint8_t)(_v & 0xFFu)); }
L_5336: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-90);
    { st = call_sub_ostk(vm, 0x43B3u, 0x43C0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)), _v); }
L_533C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-92);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_534C; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-92);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-92)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_533C;
L_534C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP_ADDR(-90);
    { st = call_sub_ostk(vm, 0x18A6u, 0x500Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x3DD0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_535E; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (-472)); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3DD0u, _v); }
L_535E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x3DD2u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_5369; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 168u); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3DD2u, _v); }
L_5369: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x3DD0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x3DD2u);
    PCODE_PUSH_BP_ADDR(-90);
    { st = call_sub_ostk(vm, 0x18A6u, 0x51F2u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x1055u, 0x5DFCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), _v); }
    PCODE_PUSH_BP16(-62);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3DD0u, _v); }
    PCODE_PUSH_BP16(-60);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3DD2u, _v); }
    PCODE_PUSH_BP_ADDR(-90);
    { st = call_sub_ostk(vm, 0x18A6u, 0x525Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_538C; }
    stk[sp++] = 0x0001u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), _v); }
L_5384: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-90);
    PCODE_CALL_OSTK(0x43B3u, 0x43D0u, 1, 1024, VM38CD_RET_W16);
    PCODE_PUSH_BP16(-94);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x5391u: goto L_5391; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_5395;
L_538C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), _v); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x5391u; goto L_5384; }
L_5391: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5395;
L_5395: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* V86 mod04 18A6:3DB8 (0x1C818) fidx=0x6B bx=0x3DDE insns=26 */
Vm38cdStatus decomp_18a6_3db8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 278u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3DC0: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)_a; cmp_b = (int32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_3DDD; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x221Eu, 1, 1024, VM38CD_RET_W16);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3DDA;
    stk[sp++] = 0x18A6u; stk[sp++] = 0x3D20u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x2238u, 1, 1024, VM38CD_RET_W16);
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x3D3Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x18A6u; stk[sp++] = 0x3D2Cu;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x2238u, 1, 1024, VM38CD_RET_W16);
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x3D3Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x3C90u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x3C90u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_3DDA: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_3DC0;
L_3DDD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* V86 mod04 18A6:3E38 (0x1C898) fidx=0x66 bx=0x3E53 insns=18 */
Vm38cdStatus decomp_18a6_3e38(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 268u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3E40: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)_a; cmp_b = (int32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_3E52; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x2238u, 1, 1024, VM38CD_RET_W16);
    { st = call_sub_ostk(vm, 0x18A6u, 0x3E1Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x238Au, 1, 1024, VM38CD_RET_W16);
    { st = call_sub_ostk(vm, 0x18A6u, 0x3E1Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x23CCu, 1, 1024, VM38CD_RET_W16);
    { st = call_sub_ostk(vm, 0x18A6u, 0x3E1Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_3E40;
L_3E52: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

