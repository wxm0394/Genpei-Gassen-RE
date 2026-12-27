/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod05 (49 functions) */
#include "../pcode_decomp_internal.h"

/* 62) 18A6:0016 (0x18A76, Mod 5, 2 insns) — return 0 (V50) */
Vm38cdStatus decomp_18a6_0016(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 63) 18A6:03A6 (0x18E06, Mod 5, 2 insns) — return 0 (V50) */
Vm38cdStatus decomp_18a6_03a6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:5D3E (0x1E79E): return DS:3F6A */
Vm38cdStatus decomp_18a6_5d3e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x3F6Au);
    return VM38CD_OK;
}

/* mod05 18A6:5D26 (0x1E786): DS:3F6A = 1 */
Vm38cdStatus decomp_18a6_5d26(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F6Au, 1u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:5D32 (0x1E792): DS:3F6A = 0 */
Vm38cdStatus decomp_18a6_5d32(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x3F6Au, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:2B8C (0x1B5EC): check DS:1A5D == 1 */
Vm38cdStatus decomp_18a6_2b8c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:2B9A (0x1B5FA): check DS:1A5D == 2 */
Vm38cdStatus decomp_18a6_2b9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = (vm38cd_rd8(vm, vm->ds, 0x1A5Du) == 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:401A (0x1CA7A): init rect DS:0x917C via 3B1A:001A */
Vm38cdStatus decomp_18a6_401a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x917Cu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:655E (0x1EFBE): init rect DS:0x91C4 via 3B1A:001A */
Vm38cdStatus decomp_18a6_655e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91C4u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:03B0 (0x18E10): init list DS:0x8086 (cnt=9) via 3B1A:3B7E */
Vm38cdStatus decomp_18a6_03b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8086u, 0x0E07u, 0x17F2u, 9u, 0x0E08u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod05 18A6:0020 (0x18A80): 43B3:1D44(a0) != 0 */
Vm38cdStatus decomp_18a6_0020(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x1D44u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* mod05 18A6:3E0A (0x1C86A): if off flag20 b5 set (7442), toggle via 7452 */
Vm38cdStatus decomp_18a6_3e0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x7442u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        st = call_sub(vm, 0x3B1Au, 0x7452u, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4010 (0x1CA70): static init wrapper -> 18A6:3368 */
Vm38cdStatus decomp_18a6_4010(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x3368u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod00 1055:7244 (0x17794) insns=34 */
Vm38cdStatus decomp_1055_7244(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 162u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 162u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 100u;
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7253;
    stk[sp++] = 0u;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_7262; }
L_7253: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = 160u;
    stk[sp++] = 32u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[8] = {0}; int _n = (sp < 8) ? sp : 8; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x6F84u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_7262: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (sp > 0) sp--;
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7274;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_7279; }
L_7274: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
L_7279: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod00 1055:767A (0x17BCA) insns=33 */
Vm38cdStatus decomp_1055_767a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 100u;
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7689;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_7691; }
L_7689: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _ca[6] = {0}; int _n = (sp < 6) ? sp : 6; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x7388u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_7691: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    if (sp > 0) sp--;
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, ((sp > 0) ? stk[--sp] : 0u));
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    if (sp > 0) sp--;
    st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_76A8;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_76AD; }
L_76A8: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    if (sp > 0) sp--;
L_76AD: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:034E (0x18DAE) insns=29 */
Vm38cdStatus decomp_18a6_034e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 100u;
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_035D;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_0365; }
L_035D: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _ca[6] = {0}; int _n = (sp < 6) ? sp : 6; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x18A6u, 0x00A6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0365: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    if (sp > 0) sp--;
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    if (sp > 0) sp--;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0377;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_037C; }
L_0377: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    if (sp > 0) sp--;
L_037C: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:063C (0x1909C) insns=29 */
Vm38cdStatus decomp_18a6_063c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 100u;
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_064B;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_0653; }
L_064B: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _ca[6] = {0}; int _n = (sp < 6) ? sp : 6; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x18A6u, 0x0400u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0653: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    if (sp > 0) sp--;
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    if (sp > 0) sp--;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0665;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_066A; }
L_0665: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    if (sp > 0) sp--;
L_066A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod07 2078:134E (0x21ACE) insns=72 */
Vm38cdStatus decomp_2078_134e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x3250u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x711Au;
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (0)), _v); }
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (52)), _v); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (54)), _v); }
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-22));
    { uint16_t _ca[2] = {0}; int _n = (sp < 2) ? sp : 2; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x598Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 64u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 66u), _v); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1375;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (56)), _v); }
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_137E; }
L_1375: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 32u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (56)), _v); }
L_137E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 20u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * (int16_t)_b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 40u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a <= _b) goto L_1396; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 40u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (5)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_1399; }
L_1396: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 40u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_1399: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (58)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 32u);
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (60)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint16_t _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (62)), _v); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (56)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (58)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (60)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (62)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[5] = {0}; int _n = (sp < 5) ? sp : 5; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 8u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[2] = {0}; int _n = (sp < 2) ? sp : 2; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    if (sp > 0) sp--;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod19 31CA:2F28 (0x34BC8) insns=49 */
Vm38cdStatus decomp_31ca_2f28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x7F9Au, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F41;
    stk[sp++] = 0x0142u;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x28FDu, 0x6302u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2F47; }
L_2F41: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0141u;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x28FDu, 0x6302u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
L_2F47: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2F50; }
    stk[sp++] = 0x0143u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2F54; }
L_2F50: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x014Eu;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
L_2F54: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x28FDu, 0x6302u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    { uint16_t _ca[2] = {0}; int _n = (sp < 2) ? sp : 2; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x43B3u, 0x1A24u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F63;
    stk[sp++] = 0x0144u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x28FDu, 0x6302u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2F69; }
L_2F63: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0145u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x28FDu, 0x6302u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
L_2F69: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_2078_057a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0585;
    goto L_05BA;
L_0585: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 128u;
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x5C7Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_058C;
    goto L_05BA;
L_058C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 2u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (_b == 0) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] / _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-96)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 14u));
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 2u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (_b == 0) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] / _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_059D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 14u));
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x2078u, 0x0296u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[9] = {0}; int _n = (sp < 9) ? sp : 9; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x2078u, 0x02C2u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[23] = {0}; int _n = (sp < 23) ? sp : 23; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x43B3u, 0x44F0u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-96)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)));
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_059D; }
LR_0: ;
    { uint16_t _ca[7] = {0}; int _n = (sp < 7) ? sp : 7; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x2078u, 0x02F6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[2] = {0}; int _n = (sp < 2) ? sp : 2; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[23] = {0}; int _n = (sp < 23) ? sp : 23; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x43B3u, 0x458Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_05BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_7816(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 14u));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7825;
    stk[sp++] = 0x0003u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_7825: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x8074u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[6] = {0}; int _n = (sp < 6) ? sp : 6; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x18A6u, 0x00A6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[21] = {0}; int _n = (sp < 21) ? sp : 21; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x3C40u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[1] = {0}; int _n = (sp < 1) ? sp : 1; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x291Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-126)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[2] = {0}; int _n = (sp < 2) ? sp : 2; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-126)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-124)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[22] = {0}; int _n = (sp < 22) ? sp : 22; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x3D16u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-124)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_77fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7809;
    stk[sp++] = 0x0003u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
L_7809: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0xFFFFu;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[6] = {0}; int _n = (sp < 6) ? sp : 6; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x1055u, 0x76B4u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3e84(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u); stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _ca[5] = {0}; int _n = (sp < 5) ? sp : 5; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x6D84u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_393e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 14u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 12u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[5] = {0}; int _n = (sp < 5) ? sp : 5; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = 8u;
    { uint16_t _cnt = ((sp > 0) ? stk[--sp] : 0u), _dst = ((sp > 0) ? stk[--sp] : 0u), _src = ((sp > 0) ? stk[--sp] : 0u); uint32_t _sl = ((uint32_t)vm->ss << 4) + _src, _dl = ((uint32_t)vm->ss << 4) + _dst; if (_cnt > 0u && _sl + _cnt <= VM38CD_RAM_SIZE && _dl + _cnt <= VM38CD_RAM_SIZE) memmove(vm->ram + _dl, vm->ram + _sl, _cnt); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_2078_4fb8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 104u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4FC6;
    stk[sp++] = 0u;
    goto L_4FC8;
L_4FC6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { st = call_sub(vm, 0x2078u, 0x4CB4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4FC8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = 0u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x1055u, 0x2C98u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x2078u, 0x4D4Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x1055u, 0x5DFCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x2078u, 0x4E3Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 2u;
    stk[sp++] = 0x7DA8u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x1055u, 0x2C98u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08A8u, _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4FEC;
    goto L_4FF1;
L_4FEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) sp--;
L_4FF1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5c2c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 162u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 162u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5BD4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5B36u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5BA0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5fb6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5F42u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 80u)); }
    stk[sp++] = 84u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (16));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = 0x0190u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 78u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 78u), _v); }
    stk[sp++] = 0x0120u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 76u)); }
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x597Eu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 76u), _v); }
    stk[sp++] = 0x8001u;
    stk[sp++] = 0u;
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 76u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 78u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5EDEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5EFCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 4u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_4c6a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 132u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 132u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x006Cu;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4C78;
    stk[sp++] = 0u;
    goto L_4C7A;
L_4C78: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { st = call_sub(vm, 0x2078u, 0x4A8Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4C7A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x18A6u, 0x1A8Eu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4C8F;
L_4C7F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4C86;
    goto L_4C8B;
L_4C86: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) sp--;
L_4C8B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_4CA8; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0xFFFFu;
    goto L_4CA9;
L_4C8F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x2078u, 0x4B26u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x1055u, 0x5DFCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08A8u, _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_4C7F; }
L_4CA8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_4CA9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3e3c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 212u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 212u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x39F8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0xFFFFu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    { st = call_sub(vm, 0x43B3u, 0x4790u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = 0u; stk[sp++] = 0u;
    if (sp >= 2) { uint16_t _lo = stk[sp - 2], _hi = stk[sp - 1]; stk[sp++] = _lo; stk[sp++] = _hi; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    { st = call_sub(vm, 0x43B3u, 0x477Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (16));
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    { st = call_sub(vm, 0x3B1Au, 0x6948u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-74));
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A12u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_7850(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 154u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 154u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_785F;
    stk[sp++] = 0x0003u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), _w); }
L_785F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)));
    stk[sp++] = 0x00A0u;
    stk[sp++] = 0x0020u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-130));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { st = call_sub(vm, 0x1055u, 0x7AB6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x291Eu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x1055u, 0x5DFCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-126)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 0; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x3752u, _ca, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-126)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-124)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3CC4u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-124)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_30bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 184u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 184u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = 0u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x31F0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x600Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3F2Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_31ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x2568u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x2782u, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x5F2Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3E00u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3dfc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x2A3Cu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0018u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { int _n = (sp >= 5) ? 5 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3942u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3726u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x333Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3f26(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 272u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 272u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (18)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_o + _idx * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3E00u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6d84(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-76));
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_5e52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 174u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 174u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5E91;
    stk[sp++] = 0x0000u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
L_5E62: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3908u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_5E70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5E87; case 1: goto L_5E95; case 2: goto L_5E9E; case 3: goto L_5EA1; case 4: goto L_5EAA; case 5: goto L_5EAD; case 6: goto L_5EAF; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_5E76: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3908u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5E87; case 1: goto L_5E95; case 2: goto L_5E9E; case 3: goto L_5EA1; case 4: goto L_5EAA; case 5: goto L_5EAD; case 6: goto L_5EAF; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_5E7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5E87; case 1: goto L_5E95; case 2: goto L_5E9E; case 3: goto L_5EA1; case 4: goto L_5EAA; case 5: goto L_5EAD; case 6: goto L_5EAF; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-2));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_5E76; }
L_5E87: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3908u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_5EAF;
L_5E91: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_5E62; }
L_5E95: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3908u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x2D14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 2; goto L_5E70; }
L_5E9E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 3; goto L_5E70; }
L_5EA1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x3908u, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_5E87; case 1: goto L_5E95; case 2: goto L_5E9E; case 3: goto L_5EA1; case 4: goto L_5EAA; case 5: goto L_5EAD; case 6: goto L_5EAF; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 4; goto L_5E7E; }
L_5EAA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 5; goto L_5E70; }
L_5EAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 6; goto L_5EA1; }
L_5EAF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_50ba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x0072u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-40));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x254Au, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 64u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 66u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 70u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 72u), _v); }
    stk[sp++] = 0x009Du;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _ca[16] = {0}; int _pn = (2 > sp) ? sp : 2; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x661Cu, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 70u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    { st = call_sub(vm, 0x2078u, 0x4FFEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    stk[sp++] = 0x0000u;
    { st = call_sub(vm, 0x1055u, 0x22FEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x1055u, 0x44F4u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 72u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { st = call_sub(vm, 0x1055u, 0x67BAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_c & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (64));
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-56));
    stk[sp++] = 0x0008u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (62))); }
    { uint16_t _ca[16] = {0}; int _pn = (3 > sp) ? sp : 3; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A44u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0280u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0002u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (_b == 0) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(int16_t)(_a / _b); }
    stk[sp++] = 0x0078u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x0012u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (40));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 5; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, 5u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1C1Eu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3cb0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 188u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 188u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x31CAu, 0x3C6Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0FF2u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3CC7;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (10))); }
L_3CC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5C02u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D70;
    stk[sp++] = 0x0064u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0B08u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-22));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5B0Cu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_c & 15u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0886u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_c & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x01F4u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x7E9Au, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = 0xFFFFu;
    if (cmp_a == cmp_b) goto L_3CF3;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    goto L_3CF5;
L_3CF3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
L_3CF5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (cmp_a != cmp_b) goto L_3D02;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    goto L_3D19;
L_3D02: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (cmp_a == cmp_b) goto L_3D19;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x74EAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3D17;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0B08u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b)) goto L_3D14;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3D14: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D19;
L_3D17: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_3D19: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x18BAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D22;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x18A4u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3D2F;
L_3D22: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x18BAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D2C;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x18A4u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D2C;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3D2C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D32;
L_3D2F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Au;
    stk[sp++] = (uint16_t)((int)vm->bp + (-22));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5B0Cu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3D32: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5C02u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D68;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x7A1Eu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0078u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0B08u, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0006u;
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5C1Cu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (cmp_a != cmp_b) goto L_3D52;
    stk[sp++] = 0x0064u;
    stk[sp++] = 0x0014u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x5AF8u, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3D52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x0B68u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x43B3u, 0x2746u, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0014u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x6CFAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x6CFAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_3D6F;
L_3D68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
L_3D6A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x28FDu, 0x6CFAu, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_3D74; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_3D6F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3D74;
L_3D70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_3D6A; }
L_3D74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_5946(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 232u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 232u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)), _w); }
L_5952: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_596A; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x595Eu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x3042u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (4)), _w); }
    goto L_5952;
L_596A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = 0x0000u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_0694(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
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
    { st = call_sub(vm, 0x3B1Au, 0x31A0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x6C1Eu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0108u;
    stk[sp++] = 0x0078u;
L_06A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0070u;
    stk[sp++] = 0x0088u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0708u: goto L_0708; case 0x0745u: goto L_0745; case 0x07A3u: goto L_07A3; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 0x0004u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_06BF;
    stk[sp++] = 0x0000u;
    goto L_06C8;
L_06BF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0D00u;
    stk[sp++] = 0x0038u;
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_06C8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (62)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x18A6u, 0x3418u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (50)), _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 17u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    { st = call_sub(vm, 0x18A6u, 0x3418u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x6238u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_06E8;
    goto L_06ED;
L_06E8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
L_06ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x18A6u, 0x3418u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6F62u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 94u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 64u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0704;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0704: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0708u; } goto L_06A9; }
L_0708: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA39Au);
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8BFCu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2920u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x0013u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0724; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_0724: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x257Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2ED6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0060u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_0730: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0708u: goto L_0708; case 0x0745u: goto L_0745; case 0x07A3u: goto L_07A3; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2408u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x24DCu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = 0x0070u;
    stk[sp++] = 0x0007u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0745u; } goto L_0730; }
L_0745: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x31A0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x08AAu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x1A5Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x001Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x1A2Du;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x1A2Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x0028u;
    stk[sp++] = 0x0040u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0030u;
    stk[sp++] = 0x1A5Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6246u);
    stk[sp++] = 0x0009u;
    stk[sp++] = 0x0005u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_079A; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0D00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0798; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3B54u, _w); }
L_078E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    if (sp > 0) sp--;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0708u: goto L_0708; case 0x0745u: goto L_0745; case 0x07A3u: goto L_07A3; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_0798: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_07A3;
L_079A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_07A3; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3B54u, _w); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x07A3u; } goto L_078E; }
L_07A3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = (uint16_t)((int)vm->bp + (-40));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_01b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D3u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_01C2;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D3u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91D3u, (uint8_t)(_w & 0xFFu)); }
L_01C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8209u;
    stk[sp++] = 0x93A8u;
    { st = call_sub(vm, 0x3B1Au, 0x04BCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xD2F3u;
    stk[sp++] = 0x932Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-102)), _w); }
L_01D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_01DE; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_01DF;
L_01DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_01DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0219u: goto L_0219; case 0x0291u: goto L_0291; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0211; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_01ED; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_01ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0211;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0211;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-102)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x170Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00F2u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x158Au;
    { st = call_sub(vm, 0x28FDu, 0x5C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0211: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { st = call_sub(vm, 0x2078u, 0x001Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0219u; } goto L_01D5; }
L_0219: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0224; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x10D2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0225;
L_0224: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_0225: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-100)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { st = call_sub(vm, 0x43B3u, 0x451Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x10D2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-100)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { st = call_sub(vm, 0x43B3u, 0x4528u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { st = call_sub(vm, 0x43B3u, 0x4536u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { st = call_sub(vm, 0x43B3u, 0x454Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9388u;
    { st = call_sub(vm, 0x43B3u, 0x436Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-98)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0255; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-92)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5D3Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0257;
L_0255: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Cu;
L_0257: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x3B1Au, 0x5ED0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x291Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x3B1Au, 0x5EC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x37C4u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x4084u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-96)), _w); }
    { st = call_sub(vm, 0x3B1Au, 0x5ED0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-98)));
    stk[sp++] = 0x9388u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x01DEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x18A6u, 0x2E44u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-96)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x4572u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { st = call_sub(vm, 0x2078u, 0x8517u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-484)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0291u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_0291: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-52)), 1u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x416Cu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_029E;
    { st = call_sub(vm, 0x2078u, 0x7205u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x5ED0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_029E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4654u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(_o + 68u), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 64u), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 66u), _v); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) sp--;
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1092u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_1014(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 196u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 196u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { st = call_sub(vm, 0x28FDu, 0x59DCu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_101E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00B0u;
    stk[sp++] = 0x0090u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1080u: goto L_1080; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x2078u, 0x029Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 176u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-204)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-232));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-198)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { st = call_sub(vm, 0x2078u, 0x02C6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { st = call_sub(vm, 0x43B3u, 0x44F4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { st = call_sub(vm, 0x28FDu, 0x5BD4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { st = call_sub(vm, 0x43B3u, 0x44E8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-202)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-198)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 160u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-200)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0012u));
    stk[sp++] = 0x0019u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1072; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0012u));
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x0446u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1072: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-202)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-200)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { st = call_sub(vm, 0x28FDu, 0x5A5Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-204)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-198)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1080u; } goto L_101E; }
L_1080: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x2078u, 0x02FAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { st = call_sub(vm, 0x28FDu, 0x5A96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0012u));
    stk[sp++] = 0x0019u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_1093; }
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x045Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1093: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-92));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x4592u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-196));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x459Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 168u)); }
    stk[sp++] = 0x998Du;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_471a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 182u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 182u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1022u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4766; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x7D16u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0064u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x0B08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-22));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5B0Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 30u);
    stk[sp++] = 0x000Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x0B68u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x0FB2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4764;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2074u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x023Fu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x158Au;
    { st = call_sub(vm, 0x28FDu, 0x5C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4764: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4781;
L_4766: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CB0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (3)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0x8DD4u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0010u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x66DEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_477D;
    stk[sp++] = 0x8DD4u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_477D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x7D38u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4781: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-364)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0x4748u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1052u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-378)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) ^ (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1B60u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1630u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_47A7; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub(vm, 0x28FDu, 0x5080u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x0072u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_47A7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = 0x4EC0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0010u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_47BA;
    stk[sp++] = 0x4EC0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_47BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x1CA2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_47D6;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_47D6;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { st = call_sub(vm, 0x28FDu, 0x5D50u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x024Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x9390u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CB0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_47D6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x66DEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_47E5; }
    stk[sp++] = 0x001Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x7D38u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_47E5;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_47E5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x93E4u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x47F6u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x28FDu, 0x5C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0EE6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { st = call_sub(vm, 0x28FDu, 0x5D50u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4816;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CB0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x66DEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0242u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x7D38u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x3C32u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4816: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-512)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2e10(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)), _w); }
L_2E1C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2E34; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2E28u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x3042u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (4)), _w); }
    goto L_2E1C;
L_2E34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm->ss; stk[sp++] = (uint16_t)((int)vm->bp + (-512));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3eac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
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
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1822u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_3EB5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1822u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3EBD;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1822u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    goto L_3EB5;
L_3EBD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x2AC2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3EE5;
    stk[sp++] = 0x0000u;
L_3EC3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x2898u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3EE4u: goto L_3EE4; case 0x3F05u: goto L_3F05; case 0x3F0Eu: goto L_3F0E; case 0x3F16u: goto L_3F16; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_3EC8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3ECA;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3ECA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3EE4u: goto L_3EE4; case 0x3F05u: goto L_3F05; case 0x3F0Eu: goto L_3F0E; case 0x3F16u: goto L_3F16; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3EE5;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub(vm, 0x3B1Au, 0x1660u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x1806u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x15F0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x7D66u;
    { st = call_sub(vm, 0x3B1Au, 0x0BEEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3EE4u; } goto L_3EC8; }
L_3EE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3EE8;
L_3EE5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_3F1C;
L_3EE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    stk[sp++] = 0x0001u;
L_3EEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3726u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x16B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1690u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3EE4u: goto L_3EE4; case 0x3F05u: goto L_3F05; case 0x3F0Eu: goto L_3F0E; case 0x3F16u: goto L_3F16; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_3EF7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x26E8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3F10;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3712u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3F05u; } goto L_3EC3; }
L_3F05: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3F0E; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3712u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3F0C;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3F0C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3F0Eu; } goto L_3EEC; }
L_3F0E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3EF7;
L_3F10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3712u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3F1B;
    stk[sp++] = 0x0000u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3F16u; } goto L_3EEC; }
L_3F16: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x19DAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
L_3F1B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_3F1C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 118u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8571u);
    stk[sp++] = vm->ss; stk[sp++] = (uint16_t)((int)vm->bp + (-304));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7D66u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (18)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x6E56u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x3712u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_4204(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x381Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x43FAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFF07u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6e8a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { st = call_sub(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0xFFFFu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6FEEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Cu); stk[sp++] = _o; stk[sp++] = vm->ds; }
L_6EA8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00D5u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x6ECCu: goto L_6ECC; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6EB1;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 213u);
L_6EB1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0085u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-212));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6CD4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0xFFFFu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { st = call_sub(vm, 0x3B1Au, 0x6FEEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Eu); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6ECCu; } goto L_6EA8; }
L_6ECC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6ECF;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 213u);
L_6ECF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x010Au;
    stk[sp++] = (uint16_t)((int)vm->bp + (-212));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { st = call_sub(vm, 0x3B1Au, 0x6C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-76));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-170));
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-76));
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x3B1Au, 0x3CFAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8E4Eu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x3B1Au, 0x3E00u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-128));
    { st = call_sub(vm, 0x3B1Au, 0x2E14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-128));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-130)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-90));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x1952u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-130)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x66E8u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x1952u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-290));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _o = (uint16_t)(vm->bp + 0x0006u); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x3B1Au, 0x2E14u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* V87 mod05 18A6:2B0C (0x1B56C) fidx=38 bx=0x2B59 insns=39 */
Vm38cdStatus decomp_18a6_2b0c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 140u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 140u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK;
    { uint16_t _off = (uint16_t)(vm->bp + (uint16_t)(0xFDF6u << 1)); stk[sp++] = _off; stk[sp++] = vm->ds; }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, 0x9144u, ((uint32_t)_hi << 16) | (uint32_t)_lo); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9142u, _w); }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9141u, (uint8_t)(_w & 0xFFu)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9140u, (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + 6));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9152u, _w); }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3A60u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + 14));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9036u, _w); }
    stk[sp++] = 0x0010u;
    stk[sp++] = vm->ss;
    stk[sp++] = 0x9040u;
    stk[sp++] = 0x0100u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9152u);
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 4) ? 4 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0632u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + 8));
    stk[sp++] = 0x000Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + 272);
    { uint16_t _off = (uint16_t)(vm->bp + (uint16_t)(0xFDF6u << 1)); stk[sp++] = _off; stk[sp++] = vm->ds; }
    stk[sp++] = 0x000Cu;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9152u);
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 4) ? 4 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0632u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-524) * 2);
    stk[sp++] = 0x914Eu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-522) * 2);
    { st = call_sub_ostk(vm, 0x18A6u, 0x2988u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm->bp = (uint16_t)(_nsp - 6u); vm->sp = (uint16_t)(_nsp - 156u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-524)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + 10)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x293Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x3A60u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + 14));
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* V87 mod05 18A6:4EF4 (0x1D954) fidx=97 bx=0x4F36 insns=43 */
Vm38cdStatus decomp_18a6_4ef4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 258u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 258u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 22), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 28), _w); }
L_4F04: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_4F35; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 26), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    stk[sp++] = 0xFFD8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 24), _w); }
L_4F14: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 26));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_4F2F; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 28));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x0050u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0xE2A0u;
    stk[sp++] = 0x934Eu;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 9) ? 9 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3042u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp - 26); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp - 24); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + 80)); }
    goto L_4F14;
L_4F2F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp - 22); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp - 28); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + 80)); }
    goto L_4F04;
L_4F35: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    (void)cmp_v;
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

